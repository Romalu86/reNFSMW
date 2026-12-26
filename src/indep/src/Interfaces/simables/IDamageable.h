#pragma once
#include "../../../libs/support/utility/UCOM.h"
namespace DamageZone { struct Info; }
class IDamageable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetInShock(float inShock)=0;
    virtual void SetShockForce(float shockForce)=0;
    virtual float InShock() const=0;
    virtual void ResetDamage()=0;
    virtual float GetHealth() const=0;
    virtual bool IsDestroyed() const=0;
    virtual void Destroy()=0;
    virtual DamageZone::Info GetZoneDamage() const=0;
protected:
    IDamageable(UTL::COM::Object* object);
    virtual ~IDamageable();
private:
    IDamageable(const IDamageable& damageable);
    IDamageable& operator=(const IDamageable& other);
};

namespace VehicleFX { enum ID; }
class IDamageableVehicle : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual bool IsLightDamaged(VehicleFX::ID idx) const=0;
    virtual void DamageLight(VehicleFX::ID idx,bool b)=0;
protected:
    IDamageableVehicle(UTL::COM::Object* object);
    virtual ~IDamageableVehicle();
private:
    IDamageableVehicle(const IDamageableVehicle& damageableVehicle);
    IDamageableVehicle& operator=(const IDamageableVehicle& other);
};

inline void* IDamageableVehicle::_IHandle() { return reinterpret_cast<void*>(&IDamageableVehicle::_IHandle); }

inline void* IDamageable::_IHandle() { return reinterpret_cast<void*>(&IDamageable::_IHandle); }

inline IDamageable::IDamageable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IDamageable::~IDamageable() {}

inline IDamageableVehicle::IDamageableVehicle(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object,_IHandle()) {}

inline IDamageableVehicle::~IDamageableVehicle() {}
