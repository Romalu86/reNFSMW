#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
class IDisposable : public UTL::COM::IUnknown,
                    public UTL::Collections::Listable<IDisposable,160>
{
public:
    static void* _IHandle();
    virtual bool IsRequired() const = 0;
protected:
    IDisposable(UTL::COM::Object* object);
    virtual ~IDisposable();
private:
    IDisposable(const IDisposable& disposable);
    IDisposable& operator=(const IDisposable& other);
};

inline void* IDisposable::_IHandle() { return reinterpret_cast<void*>(&IDisposable::_IHandle); }

inline IDisposable::IDisposable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IDisposable::~IDisposable() {}
