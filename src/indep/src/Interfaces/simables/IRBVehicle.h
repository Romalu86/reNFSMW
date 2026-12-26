#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../generated/attribsys/classes/collisionreactions.h"
#include "../../../libs/support/utility/UMath.h"
enum eInvulnerablitiy {
    INVULNERABLE_NONE=0,INVULNERABLE_FROM_MANUAL_RESET=1,INVULNERABLE_FROM_RESET=2,
    INVULNERABLE_FROM_CONTROL_SWITCH=3,INVULNERABLE_FROM_PHYSICS_SWITCH=4
};
class IRBVehicle : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void SetCollisionMass(float collisionMass)=0;
    virtual void SetCollisionCOG(const UMath::Vector3& cog)=0;
    virtual void EnableObjectCollisions(bool enable)=0;
    virtual void SetInvulnerability(eInvulnerablitiy state,float timeValue)=0;
    virtual eInvulnerablitiy GetInvulnerability() const=0;
    virtual void SetPlayerReactions(const Attrib::Gen::collisionreactions& reactions)=0;
    virtual const Attrib::Gen::collisionreactions& GetPlayerReactions() const=0;
protected:
    IRBVehicle(UTL::COM::Object* owner);
    virtual ~IRBVehicle();
private:
    IRBVehicle(const IRBVehicle& irbVehicle);
    IRBVehicle& operator=(const IRBVehicle& other);
};

inline void* IRBVehicle::_IHandle() { return reinterpret_cast<void*>(&IRBVehicle::_IHandle); }

inline IRBVehicle::IRBVehicle(UTL::COM::Object* owner)
    : UTL::COM::IUnknown(owner,_IHandle()) {}
inline IRBVehicle::~IRBVehicle() {}
