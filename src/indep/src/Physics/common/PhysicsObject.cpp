#include <algorithm>
#include "../../World/WorldConn.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simmodels/IModel.h"
#include "../../interfaces/simentities/IEntity.h"
#include "../../Sim/Simulation.h"
#include "../../Sim/SimTypes.h"
#include "../../World/WWorldPos.h"
#include "../../interfaces/simentities/IPlayer.h"

// Native006883E0..00688626, including its three COM registrations,
// collector membership, owning behavior storage and collision participant.
PhysicsObject::PhysicsObject(const Attrib::Instance& attribs, SimableType objType,
                             unsigned int wuid, unsigned int num_interfaces)
    : Sim::Object(num_interfaces + 3), ISimable(this), IBody(this), IAttachable(this),
      mWPos(new WWorldPos(0.025f)), mObjType(objType), mOwner(0),
      mAttributes(attribs.GetConstCollection(), 0, 0), mRigidBody(0), mEntity(0), mPlayer(0),
      mBodyService(0), mWorldID(reinterpret_cast<unsigned int>(GetInstanceHandle()) | 0x01000000u),
      mAttachments(new Sim::Attachments(this))
{
    if (wuid)
        mWorldID = wuid;
    mSimulateTask = AddTask(UCrc32("Physics"), 1.0f, 0.0f, static_cast<Sim::TaskMode>(0));
    Sim::ProfileTask(mSimulateTask, "Physics");
    Sim::Collision::AddParticipant(GetInstanceHandle());
}

// Native0067B520..0067B641; the body connection is opened only once.
void PhysicsObject::OnBehaviorChange(const UCrc32& mechanic)
{
    if (mechanic == UCrc32(BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32()))
    {
        mRigidBody = static_cast<ISimable*>(this)->PcQueryInterface<IRigidBody>();
        if (!mBodyService && mRigidBody)
        {
            UMath::Matrix4 mat;
            mRigidBody->GetMatrix4(mat);
            const UMath::Vector3& position = mRigidBody->GetPosition();
            mat.v3.x = position.x;
            mat.v3.y = position.y;
            mat.v3.z = position.z;
            WorldConn::Pkt_Body_Open pkt(mWorldID, mat);
            mBodyService = OpenService(UCrc32(0x998C21C0u), &pkt);
        }
    }
    mBehaviors.Changed(mechanic);
}

// Native00686C20..00686DDA; ordinary reverse member/base destruction follows.
PhysicsObject::~PhysicsObject()
{
    ReleaseBehaviors();
    RemoveTask(mSimulateTask);
    DetachEntity();
    DetachAll();
    if (mBodyService)
    {
        CloseService(mBodyService);
        mBodyService = 0;
    }
    delete mWPos;
    Sim::Collision::RemoveParticipant(GetInstanceHandle());
}

// Full native inline00686C96..00686CAC and00687EC3..00687EDD.
void PhysicsObject::DetachAll()
{
    if (mAttachments)
    {
        delete mAttachments;
        mAttachments = 0;
    }
}

// Native006809F0..00680AD1; map entries remain present with null values.
#pragma optimize("y", off)
#pragma auto_inline(off)
void PhysicsObject::ReleaseBehaviors()
{
    for (Mechanics::iterator iter = mMechanics.begin(); iter != mMechanics.end(); ++iter)
    {
        Behavior* beh = iter->second;
        if (beh)
        {
            const UCrc32 mechanic(iter->first);
            mBehaviors.Remove(beh);
            DestroyElement(*beh);
            iter->second = 0;
            OnBehaviorChange(mechanic);
        }
    }
}
#pragma auto_inline(on)
#pragma optimize("", on)

// Native00684AE0..00684B5C.
void PhysicsObject::ReleaseBehavior(const UCrc32& mechanic)
{
    const unsigned int key = mechanic.GetValue();
    if (mMechanics.find(key) != mMechanics.end())
    {
        Behavior* beh = mMechanics[key];
        if (beh)
        {
            mBehaviors.Remove(beh);
            DestroyElement(*beh);
            mMechanics[key] = 0;
            OnBehaviorChange(mechanic);
        }
    }
}

// Native00684BB0..00684C5C. Reusing a matching signature preserves its instance.
Behavior* PhysicsObject::LoadBehavior(const UCrc32& mechanic,
                                     const UCrc32& behavior, Sim::Param params)
{
    if (!IsDirty()) {
        Behavior* beh = FindBehavior(mechanic);
        if (beh && beh->GetSignature() == behavior)
            return beh;
        ReleaseBehavior(mechanic);
        if (behavior == UCrc32::kNull)
            return 0;
        const unsigned int key = mechanic.GetValue();
        beh = BuildElement(behavior, BehaviorParams(params, this, behavior, mechanic));
        if (!beh)
        {
            return 0;
        }
        mMechanics[key] = beh;
        mBehaviors.Add(beh);
        OnBehaviorChange(mechanic);
        return beh;
    }
    return 0;
}


void PhysicsObject::GetTransform(UMath::Matrix4& matrix) const
{
    if(mRigidBody) {
        mRigidBody->GetMatrix4(matrix);
        UMath::Vector3 position=mRigidBody->GetPosition();
        matrix.v3.x=position.x;matrix.v3.y=position.y;matrix.v3.z=position.z;matrix.v3.w=1.0f;
    } else matrix=UMath::Matrix4::kIdentity;
}


void PhysicsObject::GetLinearVelocity(UMath::Vector3& velocity) const
{
    if(mRigidBody) {
        velocity=mRigidBody->GetLinearVelocity();
        return;
    }
    velocity=UMath::Vector3::kZero;
}


void PhysicsObject::GetAngularVelocity(UMath::Vector3& velocity) const
{
    if(mRigidBody) {
        velocity=mRigidBody->GetAngularVelocity();
        return;
    }
    velocity=UMath::Vector3::kZero;
}


void PhysicsObject::GetDimension(UMath::Vector3& dim) const
{
    if(mRigidBody) mRigidBody->GetDimension(dim); else dim=UMath::Vector3::kZero;
}


float PhysicsObject::GetCausalityTime() const
{
    const IModel* model=GetModel();
    return model ? model->GetCausalityTime() : 0.0f;
}


void PhysicsObject::SetCausality(HCAUSE from,float time)
{
    IModel* model=GetModel();
    if(model) model->SetCausality(from,time);
}


HCAUSE PhysicsObject::GetCausality() const
{
    const IModel* model=GetModel();
    return model ? model->GetCausality() : 0;
}


void PhysicsObject::DetachEntity()
{
    if(mEntity) { Detach(mEntity);mPlayer=0;mEntity=0; }
}


void PhysicsObject::AttachEntity(Sim::IEntity* entity)
{
    if(!entity) DetachEntity(); else Attach(entity);
}


void PhysicsObject::ProcessStimulus(unsigned int stimulus)
{
    if(GetEventSequencer()) GetEventSequencer()->ProcessStimulus(stimulus,Sim::GetTime(),0,EventSequencer::QUEUE_ALLOW);
}


void PhysicsObject::SetOwnerObject(ISimable* owner)
{
    if (owner) mOwner=owner->GetInstanceHandle();
    else mOwner=0;
}


bool PhysicsObject::IsOwnedByPlayer() const
{
    ISimable* owner=ISimable::FindInstance(mOwner);
    while(owner) {
        if(owner->IsPlayer()) return true;
        if(!owner->GetOwnerHandle()) return false;
        HSIMABLE ownHandle=owner->GetInstanceHandle();
        if(owner->GetOwnerHandle()==ownHandle) return false;
        ISimable* next=ISimable::FindInstance(owner->GetOwnerHandle());
        if(owner==next) return false;
        owner=next;
    }
    return false;
}


bool PhysicsObject::IsOwnedBy(ISimable* queriedOwner) const
{
    if(queriedOwner)
    {
        const HSIMABLE qSig=queriedOwner->GetInstanceHandle();
        ISimable* potentialOwner=ISimable::FindInstance(mOwner);
        while(potentialOwner)
        {
            if(potentialOwner->GetInstanceHandle()==qSig) return true;
            ISimable* nextInChain=ISimable::FindInstance(potentialOwner->GetOwnerHandle());
            if(potentialOwner==nextInChain) break;
            potentialOwner=nextInChain;
        }
    }
    return false;
}


void PhysicsObject::OnAttached(IAttachable* other)
{
    mBehaviors.OnAttach(other);
}


void PhysicsObject::OnDetached(IAttachable* other)
{
    mBehaviors.OnDetach(other);
}


bool PhysicsObject::OnService(HSIMSERVICE hConn, Sim::Packet* pkt)
{
    if (hConn == mBodyService)
    {
        UMath::Matrix4 mat;
        mRigidBody->GetMatrix4(mat);
        const UMath::Vector3& position = mRigidBody->GetPosition();
        mat.v3.x = position.x;
        mat.v3.y = position.y;
        mat.v3.z = position.z;
        static_cast<WorldConn::Pkt_Body_Service*>(pkt)->SetMatrix(mat);
        static_cast<WorldConn::Pkt_Body_Service*>(pkt)->SetVelocity(mRigidBody->GetLinearVelocity());
        return true;
    }
    return false;
}


void PhysicsObject::Behaviors::Add(Behavior* beh)
{
    int pri = beh->GetPriority();
    iterator iter = begin();
    for (; iter != end(); ++iter)
        if ((*iter)->GetPriority() > pri) break;
    insert(iter,beh);
}


#pragma optimize("s", on)
void PhysicsObject::Behaviors::Remove(Behavior* beh)
{
    iterator iter = std::remove(begin(),end(),beh);
    if (iter != end()) erase(iter);
}
#pragma optimize("", on)


bool PhysicsObject::OnTask(HSIMTASK htask,float dT)
{
    if (htask == mSimulateTask) {
        if (!IsDirty())
        {
            OnTaskSimulate(dT);
            mBehaviors.Simulate(dT);
        }
        return true;
    }
    return false;
}


void PhysicsObject::PauseBehavior(const UCrc32& mechanic,bool pause)
{
    unsigned int key = mechanic.GetValue();
    if (mMechanics.find(key) != mMechanics.end())
    {
        Behavior* beh = mMechanics[key];
        if (beh) beh->Pause(pause);
    }
}


bool PhysicsObject::ResetBehavior(const UCrc32& mechanic)
{
    unsigned int key = mechanic.GetValue();
    Behavior* beh = 0;
    if (mMechanics.find(key) != mMechanics.end())
        beh = mMechanics[key];
    if (!beh) return false;
    beh->Reset();
    return true;
}


Behavior* PhysicsObject::FindBehavior(const UCrc32& mechanic)
{
    unsigned int key = mechanic.GetValue();
    if (mMechanics.find(key) != mMechanics.end())
    {
        Behavior* beh = mMechanics[key];
        if (beh) return beh;
    }
    return 0;
}


bool PhysicsObject::HasBehavior(const UCrc32& mechanic) const
{
    unsigned int key = mechanic.GetValue();
    if (mMechanics.find(key) != mMechanics.end()) return true;
    return false;
}


bool PhysicsObject::IsBehaviorActive(const UCrc32& mechanic) const
{
    unsigned int key = mechanic.GetValue();
    Mechanics::const_iterator iter = mMechanics.find(key);
    if (iter == mMechanics.end()) return false;
    Behavior* beh = iter->second;
    if (!beh) return false;
    if (!beh->IsPaused()) return true;
    return false;
}


void PhysicsObject::Kill()
{
    ReleaseGC();
    if(mBodyService){CloseService(mBodyService);mBodyService=0;}
}

// Native00670820..006708AB; receiver is the actual ISimable subobject.
bool PhysicsObject::Attach(UTL::COM::IUnknown* object)
{
    if(!mAttachments) return false;
    if(UTL::COM::Comparator(object)(mEntity)) return false;
    Sim::IEntity* entity=object->PcQueryInterface<Sim::IEntity>();
    if(entity)
    {
        if(mEntity)
        {
            Detach(mEntity);
            mEntity=0;
            mPlayer=0;
        }
        mEntity=entity;
        mPlayer=entity->PcQueryInterface<IPlayer>();
    }
    return mAttachments->Attach(object);
}

// Native006697C0..00669811; both-null COM identities take the same clear path.
bool PhysicsObject::Detach(UTL::COM::IUnknown* object)
{
    if(!mAttachments) return false;
    if(UTL::COM::Comparator(object)(mEntity))
    {
        mEntity=0;
        mPlayer=0;
    }
    return mAttachments->Detach(object);
}

// Native00669770..0066977F; no null check precedes the actual virtual call.
void PhysicsObject::DebugObject()
{
    GetRigidBody()->Debug();
}

