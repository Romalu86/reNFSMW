#include "../AITarget.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../../libs/support/utility/UTLVector.h"
#include <algorithm>

// Names: FDR0 007A0228/007A0258/007A027C. PC vtable 008915B8: 00424900 and 00424910 return 20.
typedef UTL::FixedVector<ISimable*, 20, 16> ValidTargetList;
ValidTargetList TheValidTargets;
#pragma bss_seg(push, ".bss$W84")
bTList<AITarget> TheAITargets;
#pragma bss_seg(pop)


bool AITarget::CanAquire(const ISimable* who)
{
    return (std::find(TheValidTargets.begin(), TheValidTargets.end(), who) != TheValidTargets.end()) ? true : false;
}


void AITarget::Register(ISimable* who)
{
    TheValidTargets.push_back(who);
}


#pragma optimize("y", off)
void AITarget::UnRegister(ISimable* who)
{
    ISimable** found = std::find(TheValidTargets.begin(), TheValidTargets.end(), who);
    TheValidTargets.erase(found);
    for (bNode* node = TheAITargets.HeadNode.Next; node != &TheAITargets.HeadNode; node = node->Next)
    {
        AITarget* target = static_cast<AITarget*>(node);
        if (target->mTargetSimable == who)
            target->Clear();
    }
}
#pragma optimize("", on)


void AITarget::Track(const ISimable* who)
{
    for (AITarget* target = TheAITargets.GetHead(); target != TheAITargets.EndOfList(); target = target->GetNext())
    {
        if (target->mTargetSimable == who || target->mOwner == who)
            target->TrackInternal();
    }
}


void AITarget::TrackAll()
{
    for (AITarget* target = TheAITargets.GetHead(); target != TheAITargets.EndOfList(); target = target->GetNext())
        target->TrackInternal();
}


AITarget::AITarget(ISimable* owner)
    : mOwner(owner), mTargetPosition(UMath::Vector3::kZero), mTargetSimable(0),
      mTargetDirection(UMath::Vector3::kZero), mValid(false)
{
    TheAITargets.AddTail(this);
}


AITarget::~AITarget()
{
    Remove();
}


void AITarget::Clear()
{
    mValid = false;
    mTargetSimable = 0;
    mTargetPosition = UMath::Vector3::kZero;
    mTargetDirection = UMath::Vector3::kZero;
    mDistTo = 0.0f;
    mDirTo = UMath::Vector3::kZero;
}


void AITarget::Aquire(ISimable* target)
{
    if (target == mTargetSimable)
        return;
    Clear();
    if (CanAquire(target))
    {
        mTargetSimable = target;
        mValid = true;
        TrackInternal();
    }
}


void AITarget::Aquire(const UMath::Vector3& position)
{
    Clear();
    mTargetSimable = 0;
    mTargetPosition = position;
    mTargetDirection = UMath::Vector3::kZero;
    mValid = true;
    TrackInternal();
}


void AITarget::Aquire(const UMath::Vector3& position, const UMath::Vector3& direction)
{
    Clear();
    mTargetSimable = 0;
    mTargetDirection = direction;
    mTargetPosition = position;
    mValid = true;
    TrackInternal();
}


void AITarget::Aquire(const AITarget* aitarget)
{
    if (aitarget != this && aitarget && aitarget->mValid)
    {
        if (aitarget->mTargetSimable)
            Aquire(aitarget->mTargetSimable);
        else
            Aquire(aitarget->mTargetPosition);
    }
}


float AITarget::GetSpeed() const
{
    return mTargetSimable ? mTargetSimable->GetRigidBody()->GetSpeedXZ() : 0.0f;
}


const UMath::Vector3& AITarget::GetLinearVelocity() const
{
    return mTargetSimable ? mTargetSimable->GetRigidBody()->GetLinearVelocity() : UMath::Vector3::kZero;
}

bool AITarget::IsTarget(const AITarget* aitarget) const
{
    if(!aitarget||!aitarget->mValid||!mValid) return false;
    if(aitarget->mTargetSimable) return aitarget->mTargetSimable==mTargetSimable;
    return PcDistanceUMathVector3(mTargetPosition,aitarget->mTargetPosition)<0.10000000149011612f;
}

void AITarget::TrackInternal()
{
    if(!mValid) return;
    if(mTargetSimable)
    {
        mTargetPosition=mTargetSimable->GetPosition();
        mTargetSimable->GetRigidBody()->GetForwardVector(mTargetDirection);
    }
    if(mOwner)
    {
        mDistTo=PcDistanceUMathVector3(mOwner->GetPosition(),mTargetPosition);
        const UMath::Vector3& position=mOwner->GetPosition();
        mDirTo.x=mTargetPosition.x-position.x;
        mDirTo.y=mTargetPosition.y-position.y;
        mDirTo.z=mTargetPosition.z-position.z;
        PcNormalizeUMathVector3Threshold(mDirTo,mDirTo);
    }
}
