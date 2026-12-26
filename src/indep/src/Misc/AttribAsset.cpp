#include "../../tools/attribsys/runtime/attribsys.h"
#include "../../tools/attribsys/runtime/attribloadandgo.h"
#include <map>
#include <cstdint>

class FileRecord
{
public:

    FileRecord(void* data, unsigned int bytes)
        : mRefCount(0), mData(data), mBytes(bytes) {}
    unsigned int mRefCount;
    void* mData;
    unsigned int mBytes;
};

class VaultMap : public std::map<unsigned int, Attrib::Vault*> {};
class FileMap : public std::map<unsigned int, FileRecord> {};
#pragma bss_seg(push, ".bss$X22")
static VaultMap gVaults;
#pragma bss_seg(pop)
static FileMap gFiles;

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

    void ReleaseData(unsigned int id, void* data , unsigned int bytes )
    {
        FileMap::iterator iter = gFiles.find(id);
        --iter->second.mRefCount;
    }
};

class VaultGarbageCollector : public Attrib::IGarbageCollector
{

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

void RemoveVault(const char* filename)
{
    unsigned int headerID = Attrib::StringToAssetID(filename);
    VaultMap::iterator existing = gVaults.find(headerID);
    if (existing != gVaults.end())
        gVaults.erase(existing);
    RemoveDepFile(filename);
}
