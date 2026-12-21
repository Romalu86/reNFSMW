#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class IExplosion;
class IExplodeable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool OnExplosion(const UMath::Vector3&,const UMath::Vector3&,float,IExplosion*)=0;
protected:
    IExplodeable(UTL::COM::Object*);
    virtual ~IExplodeable();
private:
    IExplodeable(const IExplodeable&);
    IExplodeable& operator=(const IExplodeable&);
};


inline void* IExplodeable::_IHandle() { return reinterpret_cast<void*>(&IExplodeable::_IHandle); }


inline IExplodeable::IExplodeable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IExplodeable::~IExplodeable() {}
