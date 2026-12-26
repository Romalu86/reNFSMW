#pragma once
#include <set>
#include "../attribsys.h"
#include "../attribloadandgo.h"
#include "../vechashmap64.h"
#include "../../../../libs/support/utility/UStandard.h"

namespace std {
template<> inline __declspec(noinline)
void vector<const Attrib::TypeDesc*, UTL::Std::StlAllocator<const Attrib::TypeDesc*> >::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0, _Mylast = 0, _Myend = 0;
}

template<> __forceinline
_Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>,
    UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::_Nodeptr
_Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>,
    UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::_Min(_Nodeptr node)
{
    while (!_Isnil(_Left(node)))
        node = _Left(node);
    return node;
}

template<> inline __declspec(noinline)
void _Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>,
    UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::clear()
{
    _Erase(_Root());
    _Root() = _Myhead, _Mysize = 0;
    _Lmost() = _Myhead, _Rmost() = _Myhead;
}
template<> inline __declspec(noinline)
void _Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>,
    UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::const_iterator::_Inc()
{
    if (_Isnil(_Ptr))
        ;
    else if (!_Isnil(_Right(_Ptr)))
        _Ptr = _Min(_Right(_Ptr));
    else {
        _Nodeptr parent;
        while (!_Isnil(parent = _Parent(_Ptr)) && _Ptr == _Right(parent))
            _Ptr = parent;
        _Ptr = parent;
    }
}
}

#if defined(_MSC_VER) && _MSC_VER == 1310
template __declspec(noinline) VecHashMap<unsigned int, Attrib::Collection, Attrib::Class::TablePolicy, true, 40>::VecHashMap(unsigned int capacity);
template __declspec(noinline) VecHashMap<unsigned int, Attrib::Class, Attrib::Class::TablePolicy, false, 16>::VecHashMap(unsigned int capacity);
#endif

#if defined(_MSC_VER) && _MSC_VER == 1310

namespace std {
template __declspec(noinline) bool vector<const Attrib::TypeDesc*, UTL::Std::StlAllocator<const Attrib::TypeDesc*> >::_Buy(size_type);
template __declspec(noinline) void vector<const Attrib::TypeDesc*, UTL::Std::StlAllocator<const Attrib::TypeDesc*> >::push_back(const Attrib::TypeDesc* const&);
template __declspec(noinline) _Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>, UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::_Tree(const key_compare&, const allocator_type&);
template __declspec(noinline) void _Tree<_Tset_traits<Attrib::TypeDesc, less<Attrib::TypeDesc>, UTL::Std::StlAllocator<Attrib::TypeDesc>, false> >::_Init();
template __declspec(noinline) list<const Attrib::Collection*, UTL::Std::StlAllocator<const Attrib::Collection*> >::list();
template __declspec(noinline) list<const Attrib::Class*, UTL::Std::StlAllocator<const Attrib::Class*> >::list();
}
#endif

namespace Attrib {

void *AllocateAttributeData(unsigned int size, const char *name);
void FreeAttributeData(void *memory, unsigned int size, const char *name);

struct ClassLoadData {
    unsigned int mClass;
    unsigned int mCollectionReserve;
    unsigned int mNumDefinitions;
    Definition *mDefinitions;
    unsigned int mLayoutSize;
    unsigned int mLayoutKeyShift;
    unsigned int mLayoutCount;
};
struct DatabaseLoadData {
    unsigned int mNumClasses;
    unsigned int mDefaultDataSize;
    unsigned int mNumTypes;
    const char *mTypenames;
    unsigned int* GetTypeSizes() const;
};
struct CollectionLoadData {
    struct AttribEntry {
        unsigned int mKey;
        void* mData;
        unsigned short mType;
        unsigned char mNodeFlags;
        unsigned char mEntryFlags;
    };
    unsigned int mKey;
    unsigned int mClass;
    unsigned int mParent;
    unsigned int mTableReserve;
    unsigned int mTableKeyShift;
    unsigned int mNumEntries;
    unsigned int mNumTypes;
    void *mLayout;
    unsigned int* GetTypes() const;
    AttribEntry* GetEntries() const;
};

class ClassPrivate : public Class {
public:
    static __declspec(noinline) void *operator new(size_t size);
    static void operator delete(void *memory, size_t size);
    ClassPrivate(const ClassLoadData &load, Vault *privates);
    class CollectionHashMap : public VecHashMap<unsigned int, Collection, Class::TablePolicy, true, 40> {
    public:

        CollectionHashMap(unsigned int reserve) : VecHashMap<unsigned int, Collection, Class::TablePolicy, true, 40>(reserve) {}

    };
    HashMap mLayoutTable;
    CollectionHashMap mCollections;
    unsigned short mLayoutSize;
    unsigned short mNumDefinitions;
    Definition *mDefinitions;
    Vault *mSource;
    const char *mNamePtr;
    ~ClassPrivate();
};

class ClassTable : public VecHashMap<unsigned int, Class, Class::TablePolicy, false, 16> {
public:

    ~ClassTable() {}
    ClassTable(unsigned int reserve)
        : VecHashMap<unsigned int, Class, Class::TablePolicy, false, 16>(reserve) {}
};

class TypeDescPtrVec : public std::vector<const TypeDesc*,
    UTL::Std::StlAllocator<const TypeDesc*> > {};
class TypeTable : public std::set<TypeDesc, std::less<TypeDesc>,
    UTL::Std::StlAllocator<TypeDesc> > {

    struct Parameters {
        const key_compare& compare;
        const allocator_type& allocator;
        Parameters(const key_compare& order, const allocator_type& memory)
            : compare(order), allocator(memory) {}
    };
public:
    explicit TypeTable(const Parameters& args = Parameters(key_compare(), allocator_type()))
        : std::set<TypeDesc, key_compare, allocator_type>(args.compare, args.allocator) {}
    ~TypeTable() {}

    void clear() {
        _Erase(_Root());
        _Root() = _Myhead, _Mysize = 0;
        _Lmost() = _Myhead, _Rmost() = _Myhead;
    }
};
class CollectionList : public std::list<const Collection *,
    UTL::Std::StlAllocator<const Collection *> > {
public:
    ~CollectionList() {}
};
class ClassList : public std::list<const Class *,
    UTL::Std::StlAllocator<const Class *> > {
public:
    ~ClassList() {}
};
class DatabasePrivate : public Database {
public:
    static __declspec(noinline) void *operator new(size_t size);
    static void operator delete(void *memory, size_t size);
    DatabasePrivate(const DatabaseLoadData &privates);
    ClassTable mClasses;
    unsigned int mNumCompiledTypes;
    TypeDescPtrVec mCompiledTypes;
    TypeTable mTypes;
    CollectionList mGarbageCollections;
    ClassList mGarbageClasses;
    ~DatabasePrivate();
};

template<class Table>
unsigned int ScanForValidKey(const Table &table, unsigned int index) {
    index = table.GetNextValidIndex(index);
    return table.ValidIndex(index) ? table.GetKeyAtIndex(index) : 0u;
}

template<>
__declspec(noinline) inline unsigned int ScanForValidKey<ClassPrivate::CollectionHashMap>(
    const ClassPrivate::CollectionHashMap &table, unsigned int index) {
    return table.GetKeyAtIndex(table.GetNextValidIndex(index));
}

template<>
__declspec(noinline) inline unsigned int ScanForValidKey<ClassTable>(
    const ClassTable &table, unsigned int index) {
    return table.GetKeyAtIndex(table.GetNextValidIndex(index));
}

inline unsigned int Collection::GetKey() const { return mKey; }

inline void Collection::Release() const {
    if (mRefCount > 1u)
        --mRefCount;
    else {
        mRefCount = 0;
        Database::sThis->Delete(this);
    }
}

}

inline unsigned int* Attrib::DatabaseLoadData::GetTypeSizes() const
{
    return reinterpret_cast<unsigned int*>(const_cast<DatabaseLoadData*>(this) + 1);
}

inline unsigned int* Attrib::CollectionLoadData::GetTypes() const
{
    return reinterpret_cast<unsigned int*>(const_cast<CollectionLoadData*>(this) + 1);
}

inline Attrib::CollectionLoadData::AttribEntry* Attrib::CollectionLoadData::GetEntries() const
{
    return reinterpret_cast<AttribEntry*>(GetTypes() + mNumTypes);
}

template<>
void VecHashMap<unsigned int, Attrib::Collection, Attrib::Class::TablePolicy, true, 40>::Clear();
