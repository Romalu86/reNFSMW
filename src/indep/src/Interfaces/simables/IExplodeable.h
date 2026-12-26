#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class IExplosion;
class IExplodeable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool OnExplosion(const UMath::Vector3& normal,const UMath::Vector3& position,float dT,IExplosion* explosion)=0;
protected:
    IExplodeable(UTL::COM::Object* object);
    virtual ~IExplodeable();
private:
    IExplodeable(const IExplodeable& explodeable);
    IExplodeable& operator=(const IExplodeable& other);
};

inline void* IExplodeable::_IHandle() { return reinterpret_cast<void*>(&IExplodeable::_IHandle); }

inline IExplodeable::IExplodeable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IExplodeable::~IExplodeable() {}
