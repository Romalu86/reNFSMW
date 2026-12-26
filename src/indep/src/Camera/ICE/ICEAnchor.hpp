#pragma once
#include "ICEMath.hpp"

class ICEAnchor
{
public:
    ICEAnchor();
    void Update(float elapsed,const ICE::Matrix4& orientpos,const ICE::Vector3& velocity,const ICE::Vector3& acceleration);
    ICE::Vector3* GetVelocity(); float GetVelocityMagnitude();
    ICE::Vector3* GetForwardVector(); ICE::Vector3* GetUpVector();
    ICE::Vector3* GetGeometryPosition(); ICE::Vector3* GetAcceleration();
    ICE::Matrix4* GetGeometryOrientation();
    float GetTopSpeed() const; void SetTopSpeed(float value);
    float GetRPM() const; void SetRPM(float value);
    bool GetNumWheels() const; void SetNumWheels(bool value);
    int IsTouchingGround() const; void SetTouchingGround(bool touchingGround);
    float GetForwardSlip() const; void SetForwardSlip(float value);
    float GetSlipAngle() const; void SetSlipAngle(float value);
    bool IsNosEngaged() const; void SetNosEngaged(bool value);
    float GetNosPercentageLeft() const; void SetNosPercentageLeft(float value);
private:
    ICE::Vector3 mGeomPos;
    ICE::Matrix4 mGeomRot;
    ICE::Vector3 mVelocity,mAccel;
    float mVelMag,mTopSpeed,mRPM;
    bool mNumWheels;
    float mForwardSlip,mSlipAngle;
    bool mIsTouchingGround,mIsNosEngaged;
    float mNosPercentageLeft;
};

inline float ICEAnchor::GetVelocityMagnitude()
{
    return mVelMag;
}

inline float ICEAnchor::GetTopSpeed() const
{
    return mTopSpeed;
}

inline float ICEAnchor::GetRPM() const
{
    return mRPM;
}

inline float ICEAnchor::GetForwardSlip() const
{
    return mForwardSlip;
}

inline float ICEAnchor::GetSlipAngle() const
{
    return mSlipAngle;
}

inline bool ICEAnchor::IsNosEngaged() const
{
    return mIsNosEngaged;
}

inline float ICEAnchor::GetNosPercentageLeft() const
{
    return mNosPercentageLeft;
}

inline void ICEAnchor::SetSlipAngle(float value)
{
    mSlipAngle=value;
}

inline void ICEAnchor::SetRPM(float value)
{
    mRPM=value;
}

inline void ICEAnchor::SetNosEngaged(bool value)
{
    mIsNosEngaged=value;
}

inline void ICEAnchor::SetNosPercentageLeft(float value)
{
    mNosPercentageLeft=value;
}

inline void ICEAnchor::SetForwardSlip(float value)
{
    mForwardSlip=value;
}

inline void ICEAnchor::SetTopSpeed(float value) { mTopSpeed=value; }
inline void ICEAnchor::SetNumWheels(bool value) { mNumWheels=value; }

inline ICE::Matrix4* ICEAnchor::GetGeometryOrientation()
{
    return &mGeomRot;
}

inline ICE::Vector3* ICEAnchor::GetForwardVector()
{
    return reinterpret_cast<ICE::Vector3*>(&mGeomRot.v0);
}

inline ICE::Vector3* ICEAnchor::GetGeometryPosition()
{
    return &mGeomPos;
}

inline ICE::Vector3* ICEAnchor::GetAcceleration()
{
    return &mAccel;
}

inline ICE::Vector3* ICEAnchor::GetVelocity()
{
    return &mVelocity;
}
