#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCollections.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../IAttachable.h"
namespace UMath { struct Vector3; struct Matrix4; }
namespace Attrib { class Instance; }
namespace Sim { class Param; class IEntity; }
namespace EventSequencer { class IEngine; }
class IPlayer; class IRigidBody; class IModel; class WWorldPos;
struct HSIMABLE__; typedef HSIMABLE__* HSIMABLE;
struct HCAUSE__; typedef HCAUSE__* HCAUSE;
enum SimableType { SIMABLE_INVALID=0,SIMABLE_VEHICLE=1,SIMABLE_SMACKABLE=2,
    SIMABLE_EXPLOSION=3,SIMABLE_HUMAN=4,SIMABLE_WEAPON=5,SIMABLE_NEWTON=6,
    SIMABLE_SENTRY=7,SIMABLE_FRAGMENT=8 };

// Original virtual method declarations only. No guessed PC vtable slots.
class ISimable : public UTL::COM::IUnknown, public UTL::Collections::Instanceable<HSIMABLE, ISimable, 160>, public UTL::COM::Factory<Sim::Param, ISimable, UCrc32>
{
public:
    static void* _IHandle();
    virtual SimableType GetSimableType() const = 0;
    virtual void Kill() = 0;
    virtual bool Attach(UTL::COM::IUnknown *object) = 0;
    virtual bool Detach(UTL::COM::IUnknown *object) = 0;
    virtual const IAttachable::List *GetAttachments() const = 0;
    virtual void AttachEntity(Sim::IEntity *e) = 0;
    virtual void DetachEntity() = 0;
    virtual IPlayer *GetPlayer() const = 0;
    virtual bool IsPlayer() const = 0;
    virtual bool IsOwnedByPlayer() const = 0;
    virtual Sim::IEntity *GetEntity() const = 0;
    virtual void DebugObject() = 0;
    virtual HSIMABLE GetOwnerHandle() const = 0;
    virtual ISimable *GetOwner() const = 0;
    virtual bool IsOwnedBy(ISimable *queriedOwner) const = 0;
    virtual void SetOwnerObject(ISimable *pOwner) = 0;
    virtual const Attrib::Instance &GetAttributes() const = 0;
    virtual WWorldPos &GetWPos() = 0;
    virtual const WWorldPos &GetWPos() const = 0;
    virtual IRigidBody *GetRigidBody() = 0;
    virtual const IRigidBody *GetRigidBody() const = 0;
    virtual bool IsRigidBodySimple() const = 0;
    virtual bool IsRigidBodyComplex() const = 0;
    virtual const UMath::Vector3 &GetPosition() const = 0;
    virtual void GetTransform(UMath::Matrix4 &matrix) const = 0;
    virtual void GetLinearVelocity(UMath::Vector3 &velocity) const = 0;
    virtual void GetAngularVelocity(UMath::Vector3 &velocity) const = 0;
    virtual unsigned int GetWorldID() const = 0;
    virtual EventSequencer::IEngine *GetEventSequencer() = 0;
    virtual void ProcessStimulus(unsigned int stimulus) = 0;
    virtual IModel *GetModel() = 0;
    virtual const IModel *GetModel() const = 0;
    virtual void SetCausality(HCAUSE from, float time) = 0;
    virtual HCAUSE GetCausality() const = 0;
    virtual float GetCausalityTime() const = 0;
protected:
    ISimable(UTL::COM::Object* owner);
    virtual ~ISimable();
private:
    ISimable(const ISimable&);
    ISimable& operator=(const ISimable&);
};


inline void* ISimable::_IHandle() { return reinterpret_cast<void*>(&ISimable::_IHandle); }


inline ISimable::ISimable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ISimable::~ISimable() {}
