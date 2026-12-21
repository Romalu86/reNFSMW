#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class IResetable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool HasResetPosition()=0;
    virtual bool ResetVehicle(bool)=0;
    virtual void SetResetPosition(const UMath::Vector3&,const UMath::Vector3&)=0;
    virtual void ClearResetPosition()=0;
protected:
    IResetable(UTL::COM::Object*);
    virtual ~IResetable();
private:
    IResetable(const IResetable&);
    IResetable& operator=(const IResetable&);
};


inline void* IResetable::_IHandle() { return reinterpret_cast<void*>(&IResetable::_IHandle); }

inline IResetable::IResetable(UTL::COM::Object* object)
    :UTL::COM::IUnknown(object,_IHandle())
{
}

// Automatic IUnknown unregistration006A443D..006A4451, no extra authored work.
inline IResetable::~IResetable() {}
