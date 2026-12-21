#include "../../tools/attribsys/runtime/attribsys.h"
#include "../../tools/attribsys/runtime/attribloadandgo.h"
#include <map>
#include <cstdint>

// Original CPP-local type FDR20/012E5EEC; native value stride is12.
class FileRecord
{
public:
    // Own inline source line10 occurs inside AddDepFile and AddVault.
    FileRecord(void* data, unsigned int bytes)
        : mRefCount(0), mData(data), mBytes(bytes) {}
    unsigned int mRefCount;
    void* mData;
    unsigned int mBytes;
};

// Original standard containers. Their historical compiler ABI remains open;
// no fabricated node or container representation is substituted here.
class VaultMap : public std::map<unsigned int, Attrib::Vault*> {};
class FileMap : public std::map<unsigned int, FileRecord> {};
#pragma bss_seg(push, ".bss$X22")
static VaultMap gVaults;
#pragma bss_seg(pop)
static FileMap gFiles;

// PC00663F40. Existing records are left unchanged.
bool AddDepFile(const char* filename, void* data, unsigned int bytes)
{
    unsigned int assetID = Attrib::StringToAssetID(filename);
    FileMap::iterator result = gFiles.find(assetID);
    if (result == gFiles.end())
    {
        gFiles.insert(FileMap::value_type(assetID, FileRecord(data, bytes)));
        return true;
    }
    return false;
}

// PC00663FC0. Native code intentionally dereferences the find result without
// first checking end(); a missing-file check would change this implementation.
bool RemoveDepFile(const char* filename)
{
    unsigned int assetID = Attrib::StringToAssetID(filename);
    FileMap::iterator iter = gFiles.find(assetID);
    if (iter->second.mRefCount > 0)
        return false;
    gFiles.erase(iter);
    return true;
}

class FileGarbageCollector : public Attrib::IGarbageCollector
{
    // PC0065F4F0; table8A8C2C is installed in original gFileCollector.
    void ReleaseData(unsigned int id, void* data , unsigned int bytes ) 
    {
        FileMap::iterator iter = gFiles.find(id);
        --iter->second.mRefCount;
    }
};

class VaultGarbageCollector : public Attrib::IGarbageCollector
{
    // PC00659200; the original Vault::Release boundary is inlined in native.
    void ReleaseData(unsigned int id , void* data, unsigned int bytes ) 
    {
        Attrib::Vault* vault = static_cast<Attrib::Vault*>(data);
        if (--vault->mRefCount == 0) {
            vault->Attrib::Vault::~Vault();
            Attrib::FreeAttributeData(vault, sizeof(Attrib::Vault), 0);
        }
    }
};

static FileGarbageCollector gFileCollector;
static VaultGarbageCollector gVaultCollector;

// PC00664010. The extra initial-lookup local has a registered temporary name.
Attrib::Vault* AddVault(const char* filename, void* data, unsigned int bytes)
{
    unsigned int headerID = Attrib::StringToAssetID(filename);
    VaultMap::iterator pc_existing_vault;
    pc_existing_vault = gVaults.find(headerID);
    if (pc_existing_vault != gVaults.end())
        return pc_existing_vault->second;

    FileMap::iterator fileIter = gFiles.insert(FileMap::value_type(
        Attrib::StringToAssetID(filename), FileRecord(data, bytes))).first;
    ++fileIter->second.mRefCount;

    Attrib::Vault* vault = new Attrib::Vault(
        Attrib::Database::GetExportPolicies(), headerID, data, bytes, &gFileCollector);
    unsigned int numdeps;
    const unsigned int* dependencies = vault->GetDependencyList(numdeps);
    for (unsigned int i = 0; i < numdeps; ++i)
    {
        unsigned int depID = dependencies[i];
        if (vault->IsAssetDependency(i))
        {
            VaultMap::iterator vIter = gVaults.find(depID);
            if (vIter != gVaults.end())
            {
                vault->AddRef();
                vault->ResolveDependency(i, vIter->second, 0, &gVaultCollector);
            }
            else
            {
                FileMap::iterator depIter = gFiles.find(depID);
                if (depIter != gFiles.end())
                {
                    ++depIter->second.mRefCount;
                    vault->ResolveDependency(i, depIter->second.mData,
                        depIter->second.mBytes, &gFileCollector);
                }
                else
                    vault->ResolveDependency(i, 0, 0, 0);
            }
        }
    }
    vault->Initialize();
    gVaults.insert(VaultMap::value_type(headerID, vault));
    return vault;
}

// PC006641F0. Removing the vault-map entry precedes the dependency-file release.
void RemoveVault(const char* filename)
{
    unsigned int headerID = Attrib::StringToAssetID(filename);
    VaultMap::iterator existing = gVaults.find(headerID);
    if (existing != gVaults.end())
        gVaults.erase(existing);
    RemoveDepFile(filename);
}

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(FileRecord) == 12, "native FileRecord value layout");
static_assert(sizeof(Attrib::Vault) == 60, "native Vault allocation size");
static_assert(sizeof(FileGarbageCollector) == 4, "native file collector layout");
static_assert(sizeof(VaultGarbageCollector) == 4, "native vault collector layout");
#endif
