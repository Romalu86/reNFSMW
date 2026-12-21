#pragma once
#include "../World/WWorldPos.h"
#include <cstddef>
#include "../Sim/SimSurface.h"
class IRigidBody;
class Wheel {
public:
    enum eWheelFlags { WF_SMOOTHING=1 };
    static void* operator new(std::size_t size);
    static void operator delete(void* mem, std::size_t size);
    Wheel(unsigned int); ~Wheel();
    void UpdateTime(float); void Reset();
    bool InitPosition(const IRigidBody&,float);
    bool UpdatePosition(const UMath::Vector3&,const UMath::Vector3&,const UMath::Matrix4&,const UMath::Vector3&,float,float,bool,const WCollider*,float);
    float GetRoughness() const;
    const UMath::Vector4& GetNormal() const;
    const UMath::Vector3& GetPosition() const;
    const UMath::Vector3& GetVelocity() const;
    void SetVelocity(UMath::Vector3&); void SetY(float); void SetPosition(UMath::Vector3&);
    float GetCompression() const; void SetCompression(float); bool IsOnGround() const;
    const UMath::Vector3& GetForce() const; void SetForce(const UMath::Vector3&);
    const WWorldPos& GetWorld() const; void ClearWorldPos();
    const SimSurface& GetSurface() const; void SetSurface(const SimSurface&); void UpdateSurface(const SimSurface&);
    void SetAirTime(float); void IncAirTime(float); float GetAirTime();
    void SetLocalArm(const UMath::Vector3&); const UMath::Vector3& GetLocalArm() const; const UMath::Vector3& GetWorldArm() const;
protected:
    WWorldPos mWorldPos;
    UMath::Vector4 mNormal; UMath::Vector3 mPosition; unsigned int mFlags;
    UMath::Vector3 mForce; float mAirTime;
    UMath::Vector3 mLocalArm; float mCompression;
    UMath::Vector3 mWorldArm; int pad;
    UMath::Vector3 mVelocity; int pad2;
    SimSurface mSurface; float mSurfaceStick; UMath::Vector4 mIntegral;
};

// Native Tire cleanup006A93FE destroys only the original SimSurface member;
// all remaining Wheel members have trivial destruction.
inline Wheel::~Wheel() {}


inline const UMath::Vector3& Wheel::GetPosition() const
{
    return mPosition;
}


inline const UMath::Vector3& Wheel::GetLocalArm() const
{
    return mLocalArm;
}


inline float Wheel::GetCompression() const
{
    return mCompression;
}


inline const UMath::Vector4& Wheel::GetNormal() const
{
    return mNormal;
}


inline const SimSurface& Wheel::GetSurface() const
{
    return mSurface;
}


inline const UMath::Vector3& Wheel::GetVelocity() const
{
    return mVelocity;
}


inline bool Wheel::IsOnGround() const
{
    return mCompression>0.0f;
}


inline void Wheel::SetForce(const UMath::Vector3& force)
{
    mForce.x=force.x;mForce.y=force.y;mForce.z=force.z;
}


inline void Wheel::SetCompression(float c) { mCompression=c>0.0f?c:0.0f; }

// Original Wheel.h own scopes; complete native inline effects in named carriers.
inline void Wheel::SetVelocity(UMath::Vector3& velocity)
{
    mVelocity.x=velocity.x; mVelocity.y=velocity.y; mVelocity.z=velocity.z;
}
inline void Wheel::SetPosition(UMath::Vector3& position)
{
    mPosition.x=position.x; mPosition.y=position.y; mPosition.z=position.z;
}
inline void Wheel::SetY(float y) { mPosition.y=y; }
inline void Wheel::SetAirTime(float time) { mAirTime=time; }
inline void Wheel::IncAirTime(float dT) { mAirTime+=dT; }
inline void Wheel::SetLocalArm(const UMath::Vector3& arm)
{
    mLocalArm.x=arm.x; mLocalArm.y=arm.y; mLocalArm.z=arm.z;
}
inline void Wheel::ClearWorldPos()
{
    mWorldPos=WWorldPos(0.02500000037252902984619140625f);
}

#include "../../libs/support/utility/FastMem.h"

inline void* Wheel::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}

inline void Wheel::operator delete(void* mem,std::size_t size)
{
    if(mem)gFastMem.Free(mem,static_cast<unsigned int>(size),0);
}

inline const UMath::Vector3& Wheel::GetForce() const { return mForce; }
inline const UMath::Vector3& Wheel::GetWorldArm() const { return mWorldArm; }
