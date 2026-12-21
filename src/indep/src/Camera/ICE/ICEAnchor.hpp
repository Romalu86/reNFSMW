#pragma once
#include "ICEMath.hpp"
// Original type FDR4 0094E128; PC constructor 0046D500 establishes size90,
// byte booleans7C/88/89 and natural alignment of floats80/8C.
class ICEAnchor
{
public:
    ICEAnchor();
    void Update(float,const ICE::Matrix4&,const ICE::Vector3&,const ICE::Vector3&);
    ICE::Vector3* GetVelocity(); float GetVelocityMagnitude();
    ICE::Vector3* GetForwardVector(); ICE::Vector3* GetUpVector();
    ICE::Vector3* GetGeometryPosition(); ICE::Vector3* GetAcceleration();
    ICE::Matrix4* GetGeometryOrientation();
    float GetTopSpeed() const; void SetTopSpeed(float);
    float GetRPM() const; void SetRPM(float);
    bool GetNumWheels() const; void SetNumWheels(bool);
    int IsTouchingGround() const; void SetTouchingGround(bool);
    float GetForwardSlip() const; void SetForwardSlip(float);
    float GetSlipAngle() const; void SetSlipAngle(float);
    bool IsNosEngaged() const; void SetNosEngaged(bool);
    float GetNosPercentageLeft() const; void SetNosPercentageLeft(float);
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
