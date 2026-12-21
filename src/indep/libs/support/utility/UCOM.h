#pragma once
#include "UStandard.h"
#include "UCrc.h"
#include <cstdint>

struct _type_UComObject;

namespace UTL { namespace COM {

class IUnknown;

class Object
{
    friend class IUnknown;
public:
    struct _IPair
    {
        void* handle;
        IUnknown* ref;

        _IPair(void* value, IUnknown* object) : handle(value), ref(object) {}
        bool operator<(const _IPair& other) const
        {
            return reinterpret_cast<std::uintptr_t>(handle) < reinterpret_cast<std::uintptr_t>(other.handle);
        }

        struct _Finder
        {
            const IUnknown* ref;
            // R26 native inline constructor in _IList::Remove; one-pointer
            // predicate capture. Original own definition binding is provisional.
            _Finder(const IUnknown* object) : ref(object) {}
            bool operator()(const _IPair& pair) const { return ref == pair.ref; }
        };
    };

    class _IList : public UTL::Std::vector<_IPair, _type_UComObject>
    {
    public:
        explicit _IList(unsigned int reserve);
        void Add(void* handle, IUnknown* object);
        IUnknown* Find(void* handle);
        void* Find(const IUnknown* object) const;
        void Remove(IUnknown* object);
    };

protected:
    explicit Object(unsigned int reserve) : _mInterfaces(reserve) {}
#if defined(UTL_COM_OUT_OF_LINE_DESTRUCTOR)
    __declspec(noinline)
#endif
    ~Object() {}

private:
    _IList _mInterfaces;
};

} }

namespace UTL { namespace Std {
template<>
__declspec(noinline) void NativeVector<COM::Object::_IPair, Allocator<COM::Object::_IPair, ::_type_UComObject> >::ReleaseStorage();
} }

namespace UTL { namespace COM {

class IUnknown
{
    friend class Comparator;
public:
    // R25 provisional name for the real inline UCOM.h283/284 operation.
    // Object already grants IUnknown access; original private fields stay private.
    template<class Interface>
    Interface* PcQueryInterface() const
    {
        Object* object = _mCOMObject;
        void* handle = Interface::_IHandle();
        return static_cast<Interface*>(object->_mInterfaces.Find(handle));
    }
    // R25: native695810 and695830 are two instantiations of one output-pointer operation.
    template<class Interface>
    bool PcQueryInterface(Interface** output) const
    {
        Interface* result=static_cast<Interface*>(_mCOMObject->_mInterfaces.Find(Interface::_IHandle()));
        *output=result;
        return result!=0;
    }
protected:
    IUnknown(Object* object, void* handle) : _mCOMObject(object)
    {
        _mCOMObject->_mInterfaces.Add(handle, this);
    }
    virtual ~IUnknown()
    {
        _mCOMObject->_mInterfaces.Remove(this);
    }

private:
    Object* _mCOMObject;
    IUnknown(const IUnknown&);
    IUnknown& operator=(const IUnknown&);
};

class Comparator
{
public:
    const IUnknown* _MyPtr;
    Comparator(const IUnknown* object) : _MyPtr(object) {}
    bool operator()(const IUnknown* object)
    {
        if (object && _MyPtr)
            return object->_mCOMObject == _MyPtr->_mCOMObject;
        return object == 0 && _MyPtr == 0;
    }
};

template<class PARAMS, class INSTANCE, class SIGNATURE>
class Factory
{
public:
    class Prototype
    {
        friend class Factory;
        static Prototype* mHead;
        SIGNATURE mSignature;
        INSTANCE* (*mConstructor)(PARAMS);
        Prototype* mTail;
    public:
        Prototype(const SIGNATURE& signature, INSTANCE* (*constructor)(PARAMS))
            : mSignature(signature), mConstructor(constructor), mTail(mHead)
        {
            mHead = this;
        }
        static Prototype* GetHead() { return mHead; }
        Prototype* GetNext() const { return mTail; }
    };

    static INSTANCE* CreateInstance(SIGNATURE signature, PARAMS params)
    {
        for (Prototype* prototype = Prototype::GetHead(); prototype;
             prototype = prototype->GetNext())
            if (prototype->mSignature == signature)
                return prototype->mConstructor(params);
        return 0;
    }
protected:
    Factory() {}
    ~Factory() {}
};

template<class PARAMS, class INSTANCE, class SIGNATURE>
typename Factory<PARAMS, INSTANCE, SIGNATURE>::Prototype*
    Factory<PARAMS, INSTANCE, SIGNATURE>::Prototype::mHead = 0;

} }

// R25 provisional name for native cdecl00401F50; no private layout access is introduced.
inline bool PcCompareCOMIdentity(const UTL::COM::IUnknown* first,const UTL::COM::IUnknown* second)
{
    return UTL::COM::Comparator(first)(second);
}

template<class Interface>
inline Interface* QueryInterfaceOrNull(UTL::COM::IUnknown* pUnk)
{
    Interface* ptr = 0;
    if (pUnk)
        ptr = pUnk->PcQueryInterface<Interface>();
    return ptr;
}

// R25: one generic native predicate; the three emitted interface instances add no extra credit.
template<class Interface>
inline bool PcHasInterface(const UTL::COM::IUnknown* unknown)
{
    return unknown && unknown->PcQueryInterface<Interface>()!=0;
}
