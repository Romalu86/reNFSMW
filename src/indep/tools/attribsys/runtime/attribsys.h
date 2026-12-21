#pragma once
#include <stddef.h>
#include "../../../src/misc/AttribAlloc.h"

namespace UTL { namespace COM { class IUnknown; } }

namespace Attrib {
class ClassPrivate;
class DatabasePrivate;
class Vault;
class Collection;
class Class;
class Definition;
class Instance;
namespace Gen { class GenericAccessor; }
struct StringKey {
    // PC StringPool::Startup element construction at 005D8740..005D874F.
    StringKey() : mHash64(0), mHash32(0), mString("") {}
    StringKey(const char* string);
    StringKey(const StringKey& other, const char* string)
        : mHash64(other.mHash64), mHash32(other.mHash32), mString(string) {}
    StringKey(const StringKey*& source)
        : mHash64(source->mHash64), mHash32(source->mHash32), mString(source->mString) {}
    bool IsEmpty() const { return mString ? !mString[0] : 1; }
    bool IsNotEmpty() const { return !IsEmpty(); }
    bool operator==(const StringKey&) const;
    const char* GetString() const;
    unsigned int GetHash32() const;
    bool IsValid() const;
    unsigned __int64 mHash64;
    unsigned int mHash32;
    const char *mString;
};
static_assert(sizeof(StringKey) == 16, "StringKey layout");
class Attribute;
class AttributeIterator;
class RefSpec;
class ExportManager;
class Blob {
public:
    unsigned int GetSize() const { return mSize; }
    const void* GetData() const { return mData; }
private:
    unsigned int mSize;
    const void* mData;
};
struct CollectionLoadData;
class ITypeHandler {
public:
    virtual void *Retain(void *data) = 0;
    virtual void *Clone(void *data) = 0;
    virtual void Clean(void *data) = 0;
    virtual void Release(void *data) = 0;
};
class TypeDesc {
public:
    unsigned int mType;
    const char *mName;
    unsigned int mSize;
    // R26 correction: raw TypeDesc and both PC constructors store 32 bits.
    unsigned int mIndex;
    ITypeHandler *mHandler;
    TypeDesc(unsigned int type);
    bool operator<(const TypeDesc &other) const;
    static ITypeHandler *Lookup(unsigned int type);
    static unsigned int NameToType(const char *name);
    unsigned int GetType() const;
    const char* GetName() const;
    unsigned int GetSize() const;
    unsigned short GetIndex() const;
    ITypeHandler* GetHandler() const;
private:
    // The native DatabasePrivate constructor creates both private forms.
    // Reconstruct that access relation without exposing either constructor.
    // DatabasePrivate is incomplete here, so a member-specific constructor
    // friend cannot be declared; the original friend syntax is unproved.
    friend class DatabasePrivate;
    TypeDesc();
    TypeDesc(const char* name, unsigned int size, unsigned int index);
};
class Database {
public:
    DatabasePrivate *mPrivates;
    static Database *sThis;
    // PC 004025F0; original individual header owner.
    static Database *Get() { return sThis; }
    // PC00502650..0050265D, original own IsInitialized scope.
    static bool IsInitialized() { return sThis!=0; }
    static ExportManager& GetExportPolicies();
    static void ReleaseExportPolicies();
    Database(DatabasePrivate &privates);
    virtual ~Database();
    static void operator delete(void *memory, size_t size);
    const Class *GetClass(unsigned int key) const;
    unsigned int GetNumClasses() const;
    unsigned int GetFirstClass() const;
    unsigned int GetNextClass(unsigned int key) const;
    unsigned int GetNumIndexedTypes() const;
    const TypeDesc *GetIndexedTypeDesc(unsigned short index) const;
    const TypeDesc *GetTypeDesc(unsigned int type) const;
    bool AddClass(Class *value);
    void RemoveClass(const Class *value);
    void Delete(const Collection *value);
    void Delete(const Class *value);
    void CollectGarbage();
};
class Class {
public:
    class TablePolicy {
    public:
        static void *Alloc(unsigned int size);
        static void Free(void *memory, unsigned int size);
        static unsigned int GrowRequest(unsigned int capacity, bool collisionOverflow);
    };
    unsigned int mKey;
    mutable unsigned int mRefCount;
    ClassPrivate *mPrivates;
    Class(unsigned int key, ClassPrivate &privates);
    void AddRef() const;
    unsigned int GetKey() const;
    ~Class();
    void Release() const;
    const Definition *GetDefinition(unsigned int key) const;
    unsigned int GetNumDefinitions() const;
    unsigned int GetFirstDefinition() const;
    unsigned int GetNextDefinition(unsigned int key) const;
    const Collection *GetCollection(unsigned int key) const;
    const Collection *GetCollectionWithDefault(unsigned int key) const;
    unsigned int GetNumCollections() const;
    unsigned int GetFirstCollection() const;
    unsigned int GetNextCollection(unsigned int key) const;
    void Reserve(unsigned int count);
    void SetTableBuffer(void *buffer, unsigned int size);
    unsigned int GetTableNodeSize() const;
    bool AddCollection(Collection *collection);
    bool RemoveCollection(Collection *collection);
    void *AllocLayout() const;
    void *CloneLayout(void *source) const;
    void CopyLayout(void *source, void *destination) const;
    void FreeLayout(void *layout) const;
    void Delete() const;
};
class Definition {
public:
    unsigned int mKey;
    unsigned int mType;
    unsigned short mOffset;
    unsigned short mSize;
    unsigned short mMaxCount;
    unsigned char mFlags;
    unsigned char mAlignment;
    unsigned int GetType() const;
    unsigned int GetOffset() const;
    bool InLayout() const;
    bool IsArray() const;
    bool GetFlag(unsigned int mask) const;
    bool operator<(const Definition &other) const;
    unsigned int GetKey() const;
    unsigned int GetSize() const;
    unsigned int GetMaxCount() const;
};

unsigned int StringHash32(const char *k);
unsigned int StringHash32(const void *k, unsigned int bytes);
unsigned __int64 StringHash64(const char *k);
unsigned __int64 StringHash64(const void *k, unsigned int bytes);
unsigned int StringToKey(const char *str);
unsigned int StringToKey(const char *str, unsigned int len);
unsigned int StringToLowerCaseKey(const char *str);
unsigned int StringToAssetID(const char *text);
unsigned int StringToExportID(const char *text);
unsigned int StringToTypeID(const char *text);
unsigned int RegisterString(const char *text);
void PrepareToAddStrings(unsigned int count);
const char *KeyToString(unsigned int key);
void AllocationAccounting(unsigned int size, bool allocated);
inline void *AllocateAttributeData(unsigned int size, const char *name) {
    AllocationAccounting(size, true);
    return size > 0u ? AttribAlloc::Allocate(size, name) : 0;
}
inline void FreeAttributeData(void *memory, unsigned int size, const char *name) {
    AllocationAccounting(size, false);
    if (memory && size > 0u)
        AttribAlloc::Free(memory, size, name);
}

unsigned int PeakMemory();
unsigned int CurrMemory();
unsigned int CacheLineCount();
unsigned int TotalAttribNodes();
unsigned int ByValueBytes();
__declspec(align(32)) extern unsigned char gDefaultDataArea[2048];
void *DefaultDataArea(unsigned int bytes);
const Collection *FindCollection(unsigned int classKey, unsigned int collectionKey);
const Collection *FindCollectionWithDefault(unsigned int classKey, unsigned int collectionKey);
unsigned int GetCollectionKey(const Collection *collection);
unsigned int GetCollectionClassKey(const Collection *collection);
const Collection *GetCollectionParent(const Collection *collection);
unsigned int AdjustHashTableSize(unsigned int size);
void SetEditNotifier(void (*notifier)(const Collection *, unsigned int));
void SetMessageSender(void (*sender)(const char *));
void TweakAttribute(Attribute& a, unsigned int index, const char* fieldName, const char* value);
void TweakAttribute(Attribute& a, unsigned int index, const char* fieldName, const void* data, unsigned int bytes);
bool DecodeLiveLinkMessage(const char* data);
}

#include "common/attribhashmap.h"

namespace Attrib {
class Collection {
public:
    HashMap mTable;
    const Collection *mParent;
    Class *mClass;
    void *mLayout;
    mutable unsigned int mRefCount;
    unsigned int mKey;
    Vault *mSource;
    const char *mNamePtr;
    Collection(Class *cls, const Collection *parent, unsigned int key, unsigned int reserve);
    Collection(const CollectionLoadData &load, Vault *source);
    Collection(const Collection &from, unsigned int key);
    static void *operator new(size_t size);
    static void operator delete(void *memory, size_t size);
    ~Collection();
    const Collection* Parent() const;
    Class* ContainingClass() const;
    void AddRef() const;
    bool IsReferenced() const;
    bool IsDynamic() const;
    unsigned int GetClass() const;
    void Release() const;
    unsigned int GetKey() const;
    void* GetLayout() const;
    Node *GetNode(unsigned int key, const Collection *&owner) const;
    Attribute Get(const Instance &instance, unsigned int key) const;
    void *GetData(unsigned int key, unsigned int index) const;
    unsigned int Count() const;
    bool Contains(unsigned int key) const;
    unsigned int FirstKey(bool &inLayout) const;
    unsigned int NextKey(unsigned int key, bool &inLayout) const;
    void SetParent(unsigned int key);
    bool AddAttribute(unsigned int key, unsigned int count);
    bool RemoveAttribute(unsigned int key);
    bool CopyAttribute(unsigned int key, const Collection &from);
    void FreeNodeData(bool array, void *data, bool release, const TypeDesc &type);
    void Reserve(unsigned int count);
    void Clear();
    void Clean() const;
    void Delete() const;
};
class Instance {
public:
    UTL::COM::IUnknown *mOwner;
    const Collection *mCollection;
    mutable void *mLayoutPtr;
    unsigned int mMsgPort;
    unsigned short mFlags;
    mutable unsigned short mLocks;
    Instance(const Collection *, unsigned int, UTL::COM::IUnknown *);
    Instance(const RefSpec &, unsigned int, UTL::COM::IUnknown *);
    Instance(const Instance &);
    ~Instance();
    Instance &operator=(const Instance &);
    // Complete native inline0066A4EE..0066A4FB and00694811..0069481F.
    bool operator==(const Instance& other) const { return mCollection==other.mCollection; }
    bool IsValid() const;
    bool IsDynamic() const;
    unsigned int GetClass() const;
    unsigned int GetCollection() const;
    Collection* GetDynamicCollection() const;
    const Collection* GetConstCollection() const;
    const Collection* GetParentCollection() const;
    unsigned int GetParent() const;
    void SetParent(unsigned int key);
    Attribute Get(unsigned int key) const;
    bool Lookup(unsigned int key, Attribute &attribute) const;
    bool Contains(unsigned int key) const;
    AttributeIterator Iterator() const;
    unsigned int LocalAttribCount() const;
    bool Add(unsigned int key, unsigned int count);
    bool Remove(unsigned int key);
    template<class T> bool Set(unsigned int attributeKey, const T* data, unsigned int count);
    // Original __rf overloads; native passes the unchanged Instance receiver
    // to its storage-free generated accessor. No separate body credit.
    Gen::GenericAccessor* operator->() { return reinterpret_cast<Gen::GenericAccessor*>(this); }
    const Gen::GenericAccessor* operator->() const { return reinterpret_cast<const Gen::GenericAccessor*>(this); }
    bool Modify(unsigned int key, unsigned int reserve);
    bool ModifyInternal(unsigned int classKey, unsigned int key, unsigned int reserve);
    void Unmodify();
    void Flatten();
    void Clone(const Instance &from);
    void Merge(const Instance &from);
    void MergeCollection(Collection *destination, const Instance &from, const Collection *collection, bool inherited);
    unsigned int GenerateUniqueKey(const char *text, bool useParent) const;
    unsigned int GUKeyInternal(unsigned int classKey, const char *text, bool useParent) const;
    void Reserve(unsigned int count);
    void Change(const Collection *collection);
    void Change(const RefSpec &reference);
    void ChangeWithDefault(const RefSpec &reference);
    void *GetAttributePointer(unsigned int key, unsigned int index) const;
protected:
    // Complete native inherited-key materialization; original method spelling
    // and source owner remain unproved and are recorded separately.
    Attribute GetWritableCollectionKeyAttribute(unsigned int key);
    void* GetLayoutPointer() const;
    void SetDefaultLayout(unsigned int size) const;
};
class Attribute {
public:
    const Instance *mInstance;
    const Collection *mCollection;
    Node *mInternal;
    void *mDataPointer;
    Attribute();
    Attribute(const Attribute &);
    Attribute(const Instance &, const Collection *, Node *);
    ~Attribute();
    Attribute &operator=(const Attribute &);
    bool operator==(const Attribute &) const;
    bool IsValid() const;
    bool IsInherited() const;
    bool IsMutable() const;
    bool IsLocatable() const;
    unsigned int GetKey() const;
    unsigned int GetType() const;
    const Instance *GetInstance() const;
    const Collection *GetCollection() const;
    unsigned int GetSize() const;
    unsigned int GetLength() const;
    bool SetLength(unsigned int length);
    void SendChangeMsg() const;
    void *GetInternalPointer(unsigned int) const;
    // PC standalone template family starts at 00609980; each instantiation
    // supplies sizeof(T) to the same original default-data operation.
    template <class T> const T &Get(unsigned int index) const {
        void *data = mDataPointer;
        if (data) {
            if (index != 0)
                data = 0;
        } else {
            data = GetInternalPointer(index);
        }
        if (!data)
            data = DefaultDataArea(sizeof(T));
        return *static_cast<const T *>(data);
    }
    // Native0067F44B..0067F469 and original inline attribsys.h239..280.
    // A missing element leaves the caller's result unchanged.
    template <class T> bool Get(unsigned int index, T& result) const {
        const T* resultptr = static_cast<const T*>(mDataPointer);
        if (resultptr) {
            if (index != 0)
                resultptr = 0;
        } else {
            resultptr = static_cast<const T*>(GetInternalPointer(index));
        }
        if (!resultptr)
            return false;
        result = *resultptr;
        return true;
    }
    // PC006762FF..00676317,0067639E..006763B7 and RefSpec assignment676448.
    // A missing element is left untouched; this operation sends no message.
    template<class T> bool Set(unsigned int index, const T& input) {
        T* resultptr = static_cast<T*>(mDataPointer);
        if (resultptr) {
            if (index != 0)
                resultptr = 0;
        } else {
            resultptr = static_cast<T*>(GetInternalPointer(index));
        }
        if (!resultptr)
            return false;
        *resultptr = input;
        return true;
    }
protected:
    // Original protected access; the derived LiveLink adapter uses this boundary.
    void* GetElementPointer(unsigned int index) const;
};
// Original TAttrib declaration; method implementations remain separately gated.
template <class T> class TAttrib : public Attribute {
public:
    TAttrib() : Attribute() {}
    TAttrib(const TAttrib&);
    TAttrib(const Attribute&);
    // Use implicit destruction and copy assignment. Attribute owns all state.
    TAttrib& operator=(const Attribute&);
    Attribute& GetBase();
    const Attribute& GetBase() const;
    unsigned int GetSize() const;
    const T& Get(unsigned int index) const;
    bool Get(unsigned int index, T& result) const;
    bool Set(unsigned int index, const T& value);
    const T* Locate() const;
};
class AttributeIterator {
public:
    unsigned int mCurrentKey;
    const Collection *mCollection;
    bool mInLayout;
    AttributeIterator(const Collection *collection);
    AttributeIterator(const AttributeIterator &from);
    AttributeIterator &operator=(const AttributeIterator &from);
    // Original raw01366D90; native PUPartNode677DC7/677DD7.
    unsigned int GetKey() const { return mCurrentKey; }
    bool Valid() { return mCurrentKey != 0; }
    bool Advance();
};
class RefSpec {
public:
    static void *operator new(size_t size);
    static void operator delete(void *memory, size_t size);
    unsigned int mClassKey;
    unsigned int mCollectionKey;
    mutable const Collection *mCollectionPtr;
#if defined(MW_INLINE_REFSPEC)
    RefSpec() : mClassKey(0), mCollectionKey(0), mCollectionPtr(0) {}
    ~RefSpec() { if (mCollectionPtr) Clean(); }
#else
    __declspec(noinline) RefSpec() : mClassKey(0), mCollectionKey(0), mCollectionPtr(0) {}
    __declspec(noinline) ~RefSpec() { if (mCollectionPtr) Clean(); }
#endif
    RefSpec(const RefSpec &);
    RefSpec &operator=(const RefSpec &);
    // Native00667990/006679B0 compare keys and ignore the cached pointer.
    bool operator==(const RefSpec& rhs) const
    { return mClassKey == rhs.mClassKey && mCollectionKey == rhs.mCollectionKey; }
    bool operator!=(const RefSpec& rhs) const { return !(*this == rhs); }
    void SetCollection(const Collection *collection);
    const Class *GetClass() const;
    const Collection *GetCollection() const;
    const Collection *GetCollectionWithDefault() const;
    // Original raw01366E08; complete inline key load006788E9.
    unsigned int GetClassKey() const { return mClassKey; }
    unsigned int GetCollectionKey() const;
    void Clean() const;
};

// The generated RefSpec handlers instantiate these allocation members in a
// translation unit that sees AllocationAccounting's external boundary.
inline __declspec(noinline) void* RefSpec::operator new(size_t size) {
    return AllocateAttributeData(static_cast<unsigned int>(size), 0);
}
inline __declspec(noinline) void RefSpec::operator delete(void* memory, size_t size) {
    FreeAttributeData(memory, static_cast<unsigned int>(size), 0);
}

// PC006760E0<int>/006763C0<RefSpec> are emissions of this one body.
// Add-or-existing succeeds even when an individual destination is absent.
template<class T>
inline bool Instance::Set(unsigned int attributeKey, const T* data, unsigned int count)
{
    if (!Add(attributeKey, count) && !Contains(attributeKey))
        return false;
    Attribute newattrib = Get(attributeKey);
    for (unsigned int i = 0; i < count; ++i)
        newattrib.Set(i, data[i]);
    return true;
}
class Private {
public:
    Array mData;
    unsigned int GetLength() const;
};

class IGarbageCollector {
public:
    virtual void ReleaseData(unsigned int asset, void *data, unsigned int size) = 0;
};
class IExportPolicy {
public:
    virtual void Initialize(Vault &vault, const unsigned int &type, const unsigned int &id,
                            const char *name, void *data, unsigned int size) = 0;
    virtual bool IsReferenced(const Vault &vault, const unsigned int &type, const unsigned int &id) = 0;
    virtual void Clean(Vault &vault, const unsigned int &type, const unsigned int &id) = 0;
    virtual void Deinitialize(Vault &vault, const unsigned int &type, const unsigned int &id) = 0;
};
class ExportManager {
public:
    static void* operator new(size_t bytes);
    static void operator delete(void* ptr, size_t bytes);
    class ExportPolicyPair {
    public:
        unsigned int mType;
        IExportPolicy *mPolicy;
        ExportPolicyPair(unsigned int type, IExportPolicy *policy) : mType(type), mPolicy(policy) {}
        bool operator<(const ExportPolicyPair &other) const;
    };
    ExportPolicyPair *mExportPolicys;
    unsigned int mReserve;
    unsigned int mCount;
    ExportManager(unsigned int reserve);
    ~ExportManager();
    void AddExportPolicy(unsigned int type, IExportPolicy *policy);
    void Seal();
    IExportPolicy *GetExportPolicy(unsigned int type) const;
    IExportPolicy *GetExportPolicyByIndex(unsigned int index) const;
    unsigned int GetExportPolicyTypeByIndex(unsigned int index) const;
    unsigned int GetExportPolicyIndex(unsigned int type) const;
};
class ChunkBlock {
public:
    unsigned int mType;
    unsigned int mSize;
    ChunkBlock *Next() { return reinterpret_cast<ChunkBlock *>(reinterpret_cast<unsigned char *>(this) + mSize); }
    void *Data() { return this + 1; }
};
class DependencyNode : public ChunkBlock {
public:
    unsigned int mCount;
};
class PointerNode : public ChunkBlock {};
class ExportEntry {
public:
    unsigned int mID;
    unsigned int mType;
    unsigned int mNameOffset;
    unsigned int mDataBytes;
    unsigned int mDataOffset;
};
class ExportNode : public ChunkBlock {
public:
    unsigned int mCount;
    ExportEntry *GetExports() { return reinterpret_cast<ExportEntry *>(this + 1); }
    const char *GetNames(unsigned int count) { return reinterpret_cast<const char *>(GetExports() + count); }
};
class DataBlock {
public:
    void *mData;
    IGarbageCollector *mGC;
    unsigned int mPolicyIndex;
    unsigned int mSize;
};
class Vault {
public:
    mutable unsigned int mRefCount;
    ExportManager *mExportMgr;
    DependencyNode *mDependencies;
    DataBlock *mDepData;
    unsigned int *mDepIDs;
    unsigned int mNumDependencies;
    unsigned int mResolvedCount;
    PointerNode *mPointers;
    void *mTransientData;
    ChunkBlock *mStrings;
    ExportNode *mExports;
    DataBlock *mExportData;
    unsigned int *mExportIDs;
    unsigned int mNumExports;
    bool mInited;
    bool mDeinited;
    Vault(ExportManager &manager, unsigned int asset, void *data, unsigned int size, IGarbageCollector *collector);
    ~Vault();
    static void* operator new(size_t bytes);
    static void operator delete(void* ptr, size_t bytes);
    void AddRef() const;
    bool Release() const;
    const unsigned int *GetDependencyList(unsigned int &count) const;
    const char *GetDependencyName(unsigned int index) const;
    bool IsAssetDependency(unsigned int index) const;
    void ResolveDependency(unsigned int index, void *data, unsigned int size, IGarbageCollector *collector);
    bool HasUnresolvedDependency() const;
    void Initialize();
    void Clean();
    void Deinitialize();
    void Export(const unsigned int &id, void *data, unsigned int size);
    unsigned int CountExports() const;
    unsigned int FindExportID(unsigned int id) const;
    unsigned int GetExportID(unsigned int index) const;
    unsigned int GetExportType(unsigned int index) const;
    const char *GetExportName(unsigned int index) const;
    void *GetExportData(unsigned int index) const;
    unsigned int GetExportSize(unsigned int index) const;
    bool IsExportReferenced(unsigned int index) const;
    bool ExportsReferenced() const;
    bool ExportsCleared() const;
};

// PC 0045A060; original own source record: attribsys.h.
inline void Class::Release() const {
    if (mRefCount > 1u)
        --mRefCount;
    else {
        mRefCount = 0;
        Database::sThis->Delete(this);
    }
}


// PC 004545F0; original individual owner: attribsys.h.
inline void Database::operator delete(void *memory, size_t size) {
    AllocationAccounting(static_cast<unsigned int>(size), false);
    if (memory && size > 0u)
        AttribAlloc::Free(memory, static_cast<unsigned int>(size), 0);
}

}


inline void* Attrib::Instance::GetLayoutPointer() const { return mLayoutPtr; }

// PC 00450F60; the observed flags byte is tested against the supplied mask.
inline bool Attrib::Definition::GetFlag(unsigned int mask) const
{
    return (mFlags & mask) != 0;
}

// R24 native effect and original own header definition scope.
template <class T>
inline Attrib::TAttrib<T>::TAttrib(const Attribute& nativeAttribute)
    : Attribute(nativeAttribute)
{

}

// PC 006961D3; R24 independent native audit in evidence.
template <class T>
inline const T& Attrib::TAttrib<T>::Get(unsigned int index) const
{
    const T* resultptr = static_cast<const T*>(mDataPointer);
    if (resultptr) {
        if (index != 0) resultptr = 0;
    } else {
        resultptr = static_cast<const T*>(GetInternalPointer(index));
    }
    if (resultptr)
        return *resultptr;
    return *static_cast<const T*>(DefaultDataArea(sizeof(T)));
}

// R26: complete PC TypeDesc operations. Exact original emitted owner binding
// remains provisional; the recorded native field widths are preserved.
inline Attrib::TypeDesc::TypeDesc(unsigned int type)
    : mType(type), mName(0), mSize(0), mIndex(0), mHandler(Lookup(type))
{
}

inline Attrib::TypeDesc::TypeDesc(const char* name, unsigned int size, unsigned int index)
    : mType(NameToType(name)), mName(name), mSize(size), mIndex(index),
      mHandler(Lookup(mType))
{
}

// The default constructor has no Lookup(0) call in its complete native fragment.
inline Attrib::TypeDesc::TypeDesc()
    : mType(0), mName(""), mSize(0), mIndex(0), mHandler(0)
{
}

inline bool Attrib::TypeDesc::operator<(const TypeDesc& other) const
{
    return mType < other.mType;
}

inline unsigned int Attrib::TypeDesc::GetType() const { return mType; }
inline const char* Attrib::TypeDesc::GetName() const { return mName; }
inline unsigned int Attrib::TypeDesc::GetSize() const { return mSize; }
inline unsigned short Attrib::TypeDesc::GetIndex() const
{
    return static_cast<unsigned short>(mIndex);
}
inline Attrib::ITypeHandler* Attrib::TypeDesc::GetHandler() const { return mHandler; }

// R26: complete native operation at00456160..0045617D. The original protected
// declaration allows the LiveLink derived adapter without exposing base internals.
inline void* Attrib::Attribute::GetElementPointer(unsigned int index) const
{
    if (mDataPointer)
        return index == 0 ? mDataPointer : 0;
    return GetInternalPointer(index);
}

// R26: original public accessor declarations, completed from their typed native
// inline operations in DecodeLiveLinkMessage and Instance::Merge.
inline unsigned int Attrib::Definition::GetType() const { return mType; }
inline unsigned int Attrib::Definition::GetOffset() const { return mOffset; }
inline bool Attrib::Definition::InLayout() const { return GetFlag(2u); }
inline bool Attrib::Definition::IsArray() const { return GetFlag(1u); }
inline void* Attrib::Collection::GetLayout() const { return mLayout; }
// Original Instance declaration names GetDynamicCollection; PC 00452C84..00452C9F
// retains this dynamic-bit guard when the accessor is expanded into IsInherited.
inline Attrib::Collection* Attrib::Instance::GetDynamicCollection() const
{
    if (IsDynamic())
        return const_cast<Collection*>(mCollection);
    return 0;
}
inline const Attrib::Collection* Attrib::Instance::GetConstCollection() const
{
    return mCollection;
}

// R26: complete native Class::TablePolicy dependency operations.
inline void* Attrib::Class::TablePolicy::Alloc(unsigned int size)
{
    return AttribAlloc::Allocate(size, 0);
}

inline void Attrib::Class::TablePolicy::Free(void* memory, unsigned int size)
{
    AttribAlloc::Free(memory, size, 0);
}

inline unsigned int Attrib::Class::TablePolicy::GrowRequest(
    unsigned int capacity, bool collisionOverflow)
{
    // Native 00451580 does not read the boolean argument. Multiply wraps in
    // 32 bits before the logical shift; this is not floating-point growth.
    (void)collisionOverflow;
    return (((capacity * 20u) >> 4) + 3u) & ~3u;
}

// R26: complete native descriptor reads and unsigned-key comparison.
inline unsigned int Attrib::Definition::GetKey() const { return mKey; }
inline unsigned int Attrib::Definition::GetSize() const { return mSize; }
inline unsigned int Attrib::Definition::GetMaxCount() const { return mMaxCount; }
inline bool Attrib::Definition::operator<(const Definition& other) const
{
    return mKey < other.mKey;
}

// Each consumer of StringKey must see its inline definitions.
#include "attribhash.h"
