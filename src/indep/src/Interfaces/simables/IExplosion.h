#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UMath.h"
#include "ICause.h"
struct HSIMABLE__; typedef HSIMABLE__* HSIMABLE;
// Original raw IExplosion and Listable<IExplosion,96> declarations.
class IExplosion : public UTL::COM::IUnknown,
                   public UTL::Collections::Listable<IExplosion,96>
{
public:
    static void* _IHandle();
    virtual const UMath::Vector3& GetOrigin() const = 0;
    virtual float GetExpansionSpeed() const = 0;
    virtual float GetMaximumRadius() const = 0;
    virtual float GetRadius() const = 0;
    virtual HCAUSE GetCausality() const = 0;
    virtual float GetCausalityTime() const = 0;
    virtual bool HasDamage() const = 0;
    virtual unsigned int GetTargets() const = 0;
    virtual HSIMABLE GetSource() const = 0;
protected:
    IExplosion(UTL::COM::Object*);
    virtual ~IExplosion();
private:
    IExplosion(const IExplosion&);
    IExplosion& operator=(const IExplosion&);
};


inline void* IExplosion::_IHandle() { return reinterpret_cast<void*>(&IExplosion::_IHandle); }


inline IExplosion::IExplosion(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IExplosion::~IExplosion() {}
