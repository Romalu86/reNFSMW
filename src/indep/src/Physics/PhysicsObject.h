#pragma once
#include "Behavior.h"
#include "../Sim/SimObject.h"
#include "../Sim/SimAttachable.h"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simables/IRigidBody.h"
#include "../interfaces/IBody.h"
#include "../../tools/attribsys/runtime/attribsys.h"
struct _type_ID_POBehaviors;
struct _type_ID_POMechanics;

class PhysicsObject : public Sim::Object, public ISimable, public IBody, public IAttachable,
    public UTL::Collections::GarbageNode<PhysicsObject,160>,
    protected UTL::Collections::Container<Behavior,_type_UContainer> {
public:
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    typedef UTL::Std::map<unsigned int,Behavior*,_type_ID_POMechanics> Mechanics;
    struct Behaviors : protected UTL::Std::list<Behavior*,_type_ID_POBehaviors> {
        void Add(Behavior* beh);
        void Remove(Behavior* beh);
        void Changed(const UCrc32& mechanic);
        void Simulate(float dT);
        void Reset();
        void OnAttach(IAttachable* pOther);
        void OnDetach(IAttachable* pOther);
    };
    virtual ~PhysicsObject();
    virtual void Kill();
    virtual bool Attach(UTL::COM::IUnknown* object);
    virtual bool Detach(UTL::COM::IUnknown* object);
    virtual EventSequencer::IEngine* GetEventSequencer() { return 0; }
    virtual IModel* GetModel() = 0;
    virtual const IModel* GetModel() const = 0;
    virtual void DebugObject();
    virtual Sim::IEntity* GetEntity() const;
    virtual bool IsPlayer() const;
    virtual IPlayer* GetPlayer() const;
    virtual SimableType GetSimableType() const;
    virtual const Attrib::Instance& GetAttributes() const;
    virtual const WWorldPos& GetWPos() const;
    virtual HSIMABLE GetOwnerHandle() const;
    virtual const IRigidBody* GetRigidBody() const;
    virtual unsigned int GetWorldID() const;
    virtual WWorldPos& GetWPos();
    virtual IRigidBody* GetRigidBody();
    virtual bool IsRigidBodySimple() const;
    virtual bool IsRigidBodyComplex() const;
    virtual bool IsAttached(const UTL::COM::IUnknown* pOther) const;
    virtual const IAttachable::List* GetAttachments() const;
    virtual ISimable* GetOwner() const;
    virtual const UMath::Vector3& GetPosition() const;
    virtual void GetTransform(UMath::Matrix4& matrix) const;
    virtual void GetLinearVelocity(UMath::Vector3& velocity) const;
    virtual void GetAngularVelocity(UMath::Vector3& velocity) const;
    virtual void GetDimension(UMath::Vector3& dimension) const;
    virtual float GetCausalityTime() const;
    virtual void SetCausality(HCAUSE from,float time);
    virtual HCAUSE GetCausality() const;
    virtual void DetachEntity();
    virtual void AttachEntity(Sim::IEntity* entity);
    virtual void ProcessStimulus(unsigned int stimulus);
    virtual void SetOwnerObject(ISimable* pOwner);
    virtual bool IsOwnedByPlayer() const;
    virtual bool IsOwnedBy(ISimable* queriedOwner) const;
    virtual void OnAttached(IAttachable* pOther);
    virtual void OnDetached(IAttachable* pOther);
protected:
    PhysicsObject(const Attrib::Instance& attribs,SimableType objType,unsigned int wuid,unsigned int num_interfaces);
    PhysicsObject(const char* className,const char* collectionName,SimableType type,HSIMABLE owner,unsigned int worldID);
    void DetachAll();
    void ReleaseBehavior(const UCrc32& mechanic);
    void ReleaseBehaviors();
    virtual bool OnService(HSIMSERVICE hConn,Sim::Packet* pkt);
    bool HasBehavior(const UCrc32& mechanic) const;
    bool IsBehaviorActive(const UCrc32& mechanic) const;
    void PauseBehavior(const UCrc32& mechanic,bool pause);
    bool ResetBehavior(const UCrc32& mechanic);
    Behavior* FindBehavior(const UCrc32& mechanic);
    Behavior* LoadBehavior(const UCrc32& mechanic,const UCrc32& behavior,Sim::Param params);
    virtual bool OnTask(HSIMTASK htask,float dT);
    virtual void Reset();
    virtual void OnTaskSimulate(float deltaTime)=0;
    virtual void OnBehaviorChange(const UCrc32& mechanic);
private:
    WWorldPos* mWPos;
    SimableType mObjType;
    HSIMABLE mOwner;
    Attrib::Instance mAttributes;
    IRigidBody* mRigidBody;
    HSIMTASK mSimulateTask;
    Sim::IEntity* mEntity;
    IPlayer* mPlayer;
    HSIMSERVICE mBodyService;
    unsigned int mWorldID;

    Mechanics mMechanics;
    Behaviors mBehaviors;
    Sim::Attachments* mAttachments;
};

inline Sim::IEntity* PhysicsObject::GetEntity() const
{
    return mEntity;
}

inline bool PhysicsObject::IsPlayer() const
{
    return mPlayer!=0;
}

inline IPlayer* PhysicsObject::GetPlayer() const
{
    return mPlayer;
}

inline SimableType PhysicsObject::GetSimableType() const
{
    return mObjType;
}

inline const Attrib::Instance& PhysicsObject::GetAttributes() const
{
    return mAttributes;
}

inline const WWorldPos& PhysicsObject::GetWPos() const
{
    return *mWPos;
}

inline HSIMABLE PhysicsObject::GetOwnerHandle() const
{
    return mOwner;
}

inline const IRigidBody* PhysicsObject::GetRigidBody() const
{
    return mRigidBody;
}

inline unsigned int PhysicsObject::GetWorldID() const
{
    return mWorldID;
}

inline WWorldPos& PhysicsObject::GetWPos()
{
    return *mWPos;
}

inline IRigidBody* PhysicsObject::GetRigidBody()
{
    return mRigidBody;
}

inline bool PhysicsObject::IsRigidBodySimple() const
{
    return mRigidBody ? mRigidBody->IsSimple() : false;
}

inline bool PhysicsObject::IsRigidBodyComplex() const
{
    return !IsRigidBodySimple();
}

inline bool PhysicsObject::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments ? mAttachments->IsAttached(pOther) : false;
}

inline const IAttachable::List* PhysicsObject::GetAttachments() const
{
    return mAttachments ? &mAttachments->GetList() : 0;
}

inline ISimable* PhysicsObject::GetOwner() const
{
    return ISimable::FindInstance(mOwner);
}

inline const UMath::Vector3& PhysicsObject::GetPosition() const
{ return mRigidBody ? mRigidBody->GetPosition() : UMath::Vector3::kZero; }

inline void PhysicsObject::Behaviors::Changed(const UCrc32& mechanic)
{
    for (iterator iter=begin(); iter!=end(); ++iter) (*iter)->BehaviorChanged(mechanic);
}

inline void PhysicsObject::Behaviors::Simulate(float dT)
{
    for (iterator iter=begin(); iter!=end(); ++iter) ((*iter)->*&Behavior::DoSimulate)(dT);
}

inline void PhysicsObject::Behaviors::OnAttach(IAttachable* pOther)
{
    for (iterator iter=begin(); iter!=end(); ++iter) (*iter)->OnOwnerAttached(pOther);
}

inline void PhysicsObject::Behaviors::OnDetach(IAttachable* pOther)
{
    for (iterator iter=begin(); iter!=end(); ++iter) (*iter)->OnOwnerDetached(pOther);
}

inline void PhysicsObject::Behaviors::Reset()
{ for (iterator iter=begin(); iter!=end(); ++iter) (*iter)->Reset(); }

inline void PhysicsObject::Reset() { mBehaviors.Reset(); }
