#pragma once
#include "../../../libs/support/utility/UCOM.h"
namespace DamageZone { struct Info; }
class IDamageable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInShock(float)=0;
    virtual void SetShockForce(float)=0;
    virtual float InShock() const=0;
    virtual void ResetDamage()=0;
    virtual float GetHealth() const=0;
    virtual bool IsDestroyed() const=0;
    virtual void Destroy()=0;
    virtual DamageZone::Info GetZoneDamage() const=0;
protected:
    IDamageable(UTL::COM::Object*);
    virtual ~IDamageable();
private:
    IDamageable(const IDamageable&);
    IDamageable& operator=(const IDamageable&);
};

namespace VehicleFX { enum ID; }
class IDamageableVehicle : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool IsLightDamaged(VehicleFX::ID) const=0;
    virtual void DamageLight(VehicleFX::ID,bool)=0;
protected:
    IDamageableVehicle(UTL::COM::Object*);
    virtual ~IDamageableVehicle();
private:
    IDamageableVehicle(const IDamageableVehicle&);
    IDamageableVehicle& operator=(const IDamageableVehicle&);
};


inline void* IDamageableVehicle::_IHandle() { return reinterpret_cast<void*>(&IDamageableVehicle::_IHandle); }


inline void* IDamageable::_IHandle() { return reinterpret_cast<void*>(&IDamageable::_IHandle); }


inline IDamageable::IDamageable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IDamageable::~IDamageable() {}

// Native006B9999..006B99B8 registers this real interface; destruction at
// 006B88AF..006B88C4 performs only the automatic IUnknown removal.
inline IDamageableVehicle::IDamageableVehicle(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}

inline IDamageableVehicle::~IDamageableVehicle() {}
