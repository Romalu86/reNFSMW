#pragma once
#include "../../libs/support/utility/UCOM.h"
struct _type_IAttachableList;
class IAttachable : public UTL::COM::IUnknown
{
public:
    typedef UTL::Std::list<IAttachable*, _type_IAttachableList> List;
    static void* _IHandle();
    virtual bool Attach(UTL::COM::IUnknown* object) = 0;
    virtual bool Detach(UTL::COM::IUnknown* object) = 0;
    virtual bool IsAttached(const UTL::COM::IUnknown* object) const = 0;
    virtual void OnAttached(IAttachable* other) = 0;
    virtual void OnDetached(IAttachable* other) = 0;
    virtual const List* GetAttachments() const = 0;
protected:
    IAttachable(UTL::COM::Object* owner);
    virtual ~IAttachable();
private:
    IAttachable(const IAttachable& attachment);
    IAttachable& operator=(const IAttachable& other);
};

inline void* IAttachable::_IHandle() { return reinterpret_cast<void*>(&IAttachable::_IHandle); }

inline IAttachable::IAttachable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IAttachable::~IAttachable() {}
