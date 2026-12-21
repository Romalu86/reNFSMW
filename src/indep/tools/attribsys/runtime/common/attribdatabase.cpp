#include "attribprivate.h"
#include <algorithm>
#include <cstring>

#if defined(_MSC_VER) && _MSC_VER == 1310
// DatabasePrivate calls the base destructors directly. Unwinding uses the derived destructors.
template __declspec(noinline) VecHashMap<unsigned int, Attrib::Class, Attrib::Class::TablePolicy, false, 16>::~VecHashMap();
namespace std {
template __declspec(noinline) list<const Attrib::Collection*, UTL::Std::StlAllocator<const Attrib::Collection*> >::~list();
template __declspec(noinline) list<const Attrib::Class*, UTL::Std::StlAllocator<const Attrib::Class*> >::~list();
template __declspec(noinline) set<Attrib::TypeDesc, less<Attrib::TypeDesc>, UTL::Std::StlAllocator<Attrib::TypeDesc> >::~set();
}
#endif

namespace Attrib {

// PC 0045ADC0..0045ADF7; DatabaseExportPolicy::Initialize supplies80bytes.
void* DatabasePrivate::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes > 0u ? AttribAlloc::Allocate(bytes, 0) : 0;
}

// PC 0045AE00..0045AE40, confirmed by constructor-unwind action 00869EB0.
void DatabasePrivate::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes > 0u)
        AttribAlloc::Free(memory, bytes, 0);
}

// PC 0045AE40..0045AFFB. The second table rebuild is present after all member
// constructors. Compiled indices retain insertion order even for duplicate
// type hashes, whose existing set node is appended to the vector again.
DatabasePrivate::DatabasePrivate(const DatabaseLoadData& load)
    : Database(*this), mClasses(load.mNumClasses) {
    mClasses.RebuildTable(load.mNumClasses);
    mNumCompiledTypes = load.mNumTypes + 1u;
    mCompiledTypes.reserve(mNumCompiledTypes);
    DefaultDataArea(load.mDefaultDataSize);

    const TypeDesc defaultType;
    mCompiledTypes.push_back(&*mTypes.insert(defaultType).first);

    const unsigned int* sizes = load.GetTypeSizes();
    const char* name = load.mTypenames;
    for (unsigned int index = 0; index < load.mNumTypes; ++index) {
        const unsigned int compiledIndex = mCompiledTypes.size();
        const unsigned int size = sizes[index];
        const TypeDesc type(name, size, compiledIndex);
        TypeTable::iterator descriptor = mTypes.insert(type).first;
        mCompiledTypes.push_back(&*descriptor);
        name += std::strlen(name) + 1u;
    }
}

// PC 0045BD70..0045BE27. The explicit body clears type nodes and releases
// compiled-type storage before reverse-order automatic member destruction.
DatabasePrivate::~DatabasePrivate() {
    mTypes.clear();
    mCompiledTypes.clear();
}

unsigned int StringToKey(const char* str)
{
    if (!str || !*str)
        return 0;
    return hash32(reinterpret_cast<const unsigned char*>(str),
                  static_cast<unsigned int>(std::strlen(str)), 0xabcdef00u);
}

unsigned int StringToKey(const char* str, unsigned int len)
{
    if (!str || len <= 0u)
        return 0;
    return hash32(reinterpret_cast<const unsigned char*>(str), len, 0xabcdef00u);
}

// PC 00455D1C..00455D58 in GUKeyInternal: registration in this retail build
// returns the string key without retaining the string or changing a registry.
unsigned int RegisterString(const char* text)
{
    return StringToKey(text);
}

Database *Database::sThis;
#pragma bss_seg(push, ".bss$A06")
static bool gDatabaseSelfDestruct;
#pragma bss_seg(pop)

// PC 00451750.
Database::Database(DatabasePrivate &privates) : mPrivates(&privates) {}

// PC 00451770. The original destructor only restores the Database vtable.
Database::~Database() {}

// PC 00455BC0.
const Class *Database::GetClass(unsigned int k) const {
    return mPrivates->mClasses.Find(k);
}

// PC 00454630.
unsigned int Database::GetNumClasses() const {
    return mPrivates->mClasses.Size();
}

// PC 00456C50.
unsigned int Database::GetFirstClass() const {
    return ScanForValidKey(mPrivates->mClasses, 0xffffffffu);
}

// PC 00456C70.
unsigned int Database::GetNextClass(unsigned int prev) const {
    unsigned int index = mPrivates->mClasses.FindIndex(prev);
    if (mPrivates->mClasses.ValidIndex(index))
        return ScanForValidKey(mPrivates->mClasses, index);
    return 0;
}

// PC 00451780.
unsigned int Database::GetNumIndexedTypes() const {
    return mPrivates->mNumCompiledTypes;
}

// PC 004574D0. Out-of-range indices select the compiled type at index zero.
const TypeDesc *Database::GetIndexedTypeDesc(unsigned short index) const {
    return mPrivates->mCompiledTypes[index < mPrivates->mNumCompiledTypes ? index : 0u];
}

// PC 004574F0.
const TypeDesc *Database::GetTypeDesc(unsigned int t) const {
    TypeDesc query(t);
    TypeTable::iterator found = mPrivates->mTypes.find(query);
    if (found != mPrivates->mTypes.end()) return &*found;
    const TypeDesc *fallback = mPrivates->mCompiledTypes[0];
    return fallback;
}

// PC 00457550.
bool Database::AddClass(Class *c) {
    const unsigned int key = c->GetKey();
    ClassTable &table = mPrivates->mClasses;
    return table.Add(key, c);
}

// PC 004575A0; callers discard the removal result.
void Database::RemoveClass(const Class *c) {
    ClassTable &table = mPrivates->mClasses;
    table.RemoveIndex(table.FindIndex(c->GetKey()));
}

template<class List>
__declspec(noinline) void QueueForDeletion(typename List::value_type c, List &bag);

template<class List>
void CollectUnreferenced(List &bag) {
    for (typename List::iterator iter = bag.begin(); iter != bag.end(); iter = bag.begin()) {
        typename List::value_type obj = *iter;
        if (obj->mRefCount <= 0u)
            obj->Delete();
        bag.pop_front();
    }
}

void Database::Delete(const Collection *c) {
    QueueForDeletion(c, mPrivates->mGarbageCollections);
}

void Database::Delete(const Class *c) {
    QueueForDeletion(c, mPrivates->mGarbageClasses);
}

void Database::CollectGarbage() {
    while (mPrivates->mGarbageCollections.size() > 0u || mPrivates->mGarbageClasses.size() > 0u) {
        CollectUnreferenced(mPrivates->mGarbageCollections);
        CollectUnreferenced(mPrivates->mGarbageClasses);
    }
    if (gDatabaseSelfDestruct) {
        delete sThis;
        sThis = 0;
        gDatabaseSelfDestruct = false;
    }
}


class DatabaseExportPolicy : public IExportPolicy {
public:
    static void* operator new(size_t bytes);
    static void operator delete(void* ptr, size_t bytes);
    void Initialize(Vault &, const unsigned int &, const unsigned int &, const char *, void *, unsigned int);
    bool IsReferenced(const Vault &, const unsigned int &, const unsigned int &);
    void Clean(Vault &, const unsigned int &, const unsigned int &);
    void Deinitialize(Vault &, const unsigned int &, const unsigned int &);
};
class ClassExportPolicy : public IExportPolicy {
public:
    static void* operator new(size_t bytes);
    static void operator delete(void* ptr, size_t bytes);
    void Initialize(Vault &, const unsigned int &, const unsigned int &, const char *, void *, unsigned int);
    bool IsReferenced(const Vault &, const unsigned int &, const unsigned int &);
    void Clean(Vault &, const unsigned int &, const unsigned int &);
    void Deinitialize(Vault &, const unsigned int &, const unsigned int &);
};
class CollectionExportPolicy : public IExportPolicy {
public:
    static void* operator new(size_t bytes);
    static void operator delete(void* ptr, size_t bytes);
    void Initialize(Vault &, const unsigned int &, const unsigned int &, const char *, void *, unsigned int);
    bool IsReferenced(const Vault &, const unsigned int &, const unsigned int &);
    void Clean(Vault &, const unsigned int &, const unsigned int &);
    void Deinitialize(Vault &, const unsigned int &, const unsigned int &);
};

// The three policies have independent original class allocation declarations.
// Their actual4-byte allocations are in GetExportPolicies, and their matching
// releases are in ReleaseExportPolicies. No policy destructor is fabricated.
void* DatabaseExportPolicy::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}
void DatabaseExportPolicy::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes)
        AttribAlloc::Free(memory, bytes, 0);
}
void* ClassExportPolicy::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}
void ClassExportPolicy::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes)
        AttribAlloc::Free(memory, bytes, 0);
}
void* CollectionExportPolicy::operator new(size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, true);
    return bytes ? AttribAlloc::Allocate(bytes, 0) : 0;
}
void CollectionExportPolicy::operator delete(void* memory, size_t size) {
    const unsigned int bytes = static_cast<unsigned int>(size);
    AllocationAccounting(bytes, false);
    if (memory && bytes)
        AttribAlloc::Free(memory, bytes, 0);
}

// Original static names and native initializer calls (00884B60/80/A0).
// Compiler-generated initializer thunks receive no source-definition credit.
#pragma bss_seg(push, ".bss$A07")
static unsigned int gDatabaseType = hash32(
    reinterpret_cast<const unsigned char*>("Attrib::DatabaseLoadData"), 24, 0xabcdef00u);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A08")
static unsigned int gClassType = hash32(
    reinterpret_cast<const unsigned char*>("Attrib::ClassLoadData"), 21, 0xabcdef00u);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A09")
static unsigned int gCollectionType = hash32(
    reinterpret_cast<const unsigned char*>("Attrib::CollectionLoadData"), 26, 0xabcdef00u);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$657")
static DatabaseExportPolicy* gDatabaseExportPolicy;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$658")
static ClassExportPolicy* gClassExportPolicy;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$659")
static CollectionExportPolicy* gCollectionExportPolicy;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$660")
static ExportManager* gExportPolicies;
#pragma bss_seg(pop)

// PC00459AE0. Every allocating class has its original class-new declaration;
// each policy has a complete native4-byte layout and its existing method table.
ExportManager& Database::GetExportPolicies()
{
    if (!gExportPolicies)
    {
        gExportPolicies = new ExportManager(3);
        gDatabaseExportPolicy = new DatabaseExportPolicy;
        gClassExportPolicy = new ClassExportPolicy;
        gCollectionExportPolicy = new CollectionExportPolicy;
        gExportPolicies->AddExportPolicy(gDatabaseType, gDatabaseExportPolicy);
        gExportPolicies->AddExportPolicy(gClassType, gClassExportPolicy);
        gExportPolicies->AddExportPolicy(gCollectionType, gCollectionExportPolicy);
        gExportPolicies->Seal();
    }
    return *gExportPolicies;
}

// PC 0045AD50.
void DatabaseExportPolicy::Initialize(Vault &vault, const unsigned int &, const unsigned int &id,
                                      const char *, void *data, unsigned int) {
    Database::sThis = new DatabasePrivate(*static_cast<const DatabaseLoadData *>(data));
    ++vault.mRefCount;
    vault.Export(id, Database::sThis, 0);
}
// PC 00455A20; FindExportID failure is not guarded in the PC body.
bool DatabaseExportPolicy::IsReferenced(const Vault &vault, const unsigned int &, const unsigned int &id) {
    const DatabasePrivate *database = static_cast<const DatabasePrivate *>(vault.GetExportData(vault.FindExportID(id)));
    if (database)
        return database->mClasses.mNumEntries > 0u;
    return false;
}
// PC 00454580 is an original ret 12 body.
void DatabaseExportPolicy::Clean(Vault &, const unsigned int &, const unsigned int &) {}
// PC 0045C610.
void DatabaseExportPolicy::Deinitialize(Vault &vault, const unsigned int &, const unsigned int &id) {
    Database::sThis->CollectGarbage();
    vault.Export(id, 0, 0);
    (void)vault.ExportsCleared();
    if (--vault.mRefCount == 0) {
        vault.Vault::~Vault();
        FreeAttributeData(&vault, sizeof(Vault), 0);
    }
    gDatabaseSelfDestruct = true;
}

// PC 0045C170.
void ClassExportPolicy::Initialize(Vault &vault, const unsigned int &, const unsigned int &id,
                                   const char *, void *data, unsigned int) {
    const ClassLoadData &load = *static_cast<const ClassLoadData *>(data);
    if (!Database::sThis->GetClass(load.mClass)) {
        ClassPrivate *cls = new ClassPrivate(load, &vault);
        vault.Export(id, cls, 0);
    }
}
// PC 00455A80.
bool ClassExportPolicy::IsReferenced(const Vault &vault, const unsigned int &, const unsigned int &id) {
    const Class *cls = static_cast<const Class *>(vault.GetExportData(vault.FindExportID(id)));
    if (cls)
        return cls->mRefCount > 1u;
    return false;
}
// PC 004545A0 is an original ret 12 body.
void ClassExportPolicy::Clean(Vault &, const unsigned int &, const unsigned int &) {}
// PC 0045A310.
void ClassExportPolicy::Deinitialize(Vault &vault, const unsigned int &, const unsigned int &id) {
    const Class *cls = static_cast<const Class *>(vault.GetExportData(vault.FindExportID(id)));
    if (cls) {
        vault.Export(id, 0, 0);
        cls->Release();
    }
}

// PC 004584F0.
void CollectionExportPolicy::Initialize(Vault &vault, const unsigned int &, const unsigned int &id,
                                        const char *name, void *data, unsigned int) {
    const CollectionLoadData &load = *static_cast<const CollectionLoadData *>(data);
    const Class *cls = Database::sThis->GetClass(load.mClass);
    if (cls && !cls->GetCollection(load.mKey)) {
        Collection *collection = new Collection(load, &vault);
        if (name)
            collection->mNamePtr = name;
        vault.Export(id, collection, 0);
    }
}
// PC 00455AE0.
bool CollectionExportPolicy::IsReferenced(const Vault &vault, const unsigned int &, const unsigned int &id) {
    const Collection *collection = static_cast<const Collection *>(vault.GetExportData(vault.FindExportID(id)));
    if (collection)
        return collection->mRefCount > 1u;
    return false;
}
// PC 00458600.
void CollectionExportPolicy::Clean(Vault &vault, const unsigned int &, const unsigned int &id) {
    const Collection *collection = static_cast<const Collection *>(vault.GetExportData(vault.FindExportID(id)));
    if (collection)
        collection->Clean();
}
// PC 0045A3A0.
void CollectionExportPolicy::Deinitialize(Vault &vault, const unsigned int &, const unsigned int &id) {
    const Collection *collection = static_cast<const Collection *>(vault.GetExportData(vault.FindExportID(id)));
    if (collection) {
        vault.Export(id, 0, 0);
        collection->Release();
    }
}

}

namespace Attrib {
// R26 complete native 00456B80..00456C41. Policy globals are intentionally not reset.
void Database::ReleaseExportPolicies()
{
    if (gExportPolicies)
    {
        delete gExportPolicies;
        gExportPolicies = 0;
        AllocationAccounting(4u, false);
        if (gDatabaseExportPolicy)
            AttribAlloc::Free(gDatabaseExportPolicy, 4u, 0);
        AllocationAccounting(4u, false);
        if (gClassExportPolicy)
            AttribAlloc::Free(gClassExportPolicy, 4u, 0);
        AllocationAccounting(4u, false);
        if (gCollectionExportPolicy)
            AttribAlloc::Free(gCollectionExportPolicy, 4u, 0);
    }
}

template<class List>
__declspec(noinline) void QueueForDeletion(typename List::value_type c, List &bag) {
    if (std::find(bag.begin(), bag.end(), c) == bag.end())
        bag.push_back(c);
}

}
