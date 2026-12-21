#pragma once
#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../EAXSoundTypes.h"
#include "../../../bware/inc/bMath.hpp"
#include "../../../libs/support/utility/UListable.h"
// Original enum identities; native values and width are independently proven.
enum MovementMode;
enum PlayerZones;
// Original named fields and native 160-byte allocation. Matrix alignment is
// explicit only where the PC constructor/allocator establish it.
class EAX_HeliState : public UTL::Collections::Listable<EAX_HeliState,20>
{
public:
    EAX_HeliState(const Attrib::Collection* atr, unsigned int wuid);
    ~EAX_HeliState();
    bool IsSimUpdating();
    bVector3* GetPosition();
    const bVector3* GetForwardVector();
    const bVector3* GetVelocity();
    float GetForwardSpeed();
    __declspec(align(16)) bMatrix4 mMatrix;
    bVector3 mVel0, mVel1, mAccel;
    float mFWSpeed;
    MovementMode mMovementMode;
    PlayerZones mPlayerZone;
    Attrib::Instance mAttributes;
    Sound::Context mContext;
    bool mSimUpdating;
    const unsigned int mWorldID;
};

static_assert(sizeof(EAX_HeliState) == 0xA0, "PC helicopter sound state");


inline bool EAX_HeliState::IsSimUpdating()
{
    return mSimUpdating;
}


inline bVector3* EAX_HeliState::GetPosition()
{
    return reinterpret_cast<bVector3*>(&mMatrix.v3);
}


inline const bVector3* EAX_HeliState::GetForwardVector()
{
    return reinterpret_cast<const bVector3*>(&mMatrix.v0);
}


inline const bVector3* EAX_HeliState::GetVelocity()
{
    return &mVel0;
}


inline float EAX_HeliState::GetForwardSpeed()
{
    return mFWSpeed;
}


inline EAX_HeliState::EAX_HeliState(const Attrib::Collection* atr, unsigned int wuid)
    : mAttributes((mVel0.x=0.0f, mVel0.y=0.0f, mVel0.z=0.0f,
                   mMovementMode=static_cast<MovementMode>(1), mPlayerZone=static_cast<PlayerZones>(0), atr),0,0),
      mWorldID(wuid)
{
    mSimUpdating=true;
    mVel1.x=mVel0.x; mVel1.y=mVel0.y; mVel1.z=mVel0.z;
    mMatrix.v0.y=0.0f; mMatrix.v0.z=0.0f; mMatrix.v0.w=0.0f;
    mMatrix.v1.x=0.0f; mMatrix.v1.z=0.0f; mMatrix.v1.w=0.0f;
    mMatrix.v2.x=0.0f; mMatrix.v2.y=0.0f; mMatrix.v2.w=0.0f;
    mMatrix.v3.x=0.0f; mMatrix.v3.y=0.0f; mMatrix.v3.z=0.0f;
    mMatrix.v0.x=1.0f; mMatrix.v1.y=1.0f; mMatrix.v2.z=1.0f; mMatrix.v3.w=1.0f;
}


inline EAX_HeliState::~EAX_HeliState()
{
    // Original empty destructor body; Attrib::Instance then Listable cleanup is implicit.
}
