#include "ICEAnchor.hpp"
#include <cmath>

ICEAnchor::ICEAnchor()
{
    mVelMag = 0.0f;
    mTopSpeed = 0.0f;
    mRPM = 0.0f;
    mNumWheels = false;
    mForwardSlip = 0.0f;
    mSlipAngle = 0.0f;
    mIsTouchingGround = true;
    mIsNosEngaged = false;
    mNosPercentageLeft = 0.0f;
    ICE::Matrix4& matrix=mGeomRot;
    matrix.v0.x = 1.0f; matrix.v0.y = 0.0f; matrix.v0.z = 0.0f; matrix.v0.w = 0.0f;
    matrix.v1.x = 0.0f; matrix.v1.y = 1.0f; matrix.v1.z = 0.0f; matrix.v1.w = 0.0f;
    matrix.v2.x = 0.0f; matrix.v2.y = 0.0f; matrix.v2.z = 1.0f; matrix.v2.w = 0.0f;
    matrix.v3.x = 0.0f; matrix.v3.y = 0.0f; matrix.v3.z = 0.0f; matrix.v3.w = 1.0f;
}

#pragma optimize("y", off)
void ICEAnchor::Update(float elapsed,const ICE::Matrix4& orientpos,const ICE::Vector3& velocity,const ICE::Vector3& acceleration)
{
    const float dx=mGeomPos.x-orientpos.v3.x,dy=mGeomPos.y-orientpos.v3.y,dz=mGeomPos.z-orientpos.v3.z;
    const float distance=std::sqrt((dz*dz+dy*dy)+dx*dx);
    PcCopyMatrix4(reinterpret_cast<bMatrix4*>(&mGeomRot),reinterpret_cast<const bMatrix4*>(&orientpos));
    mGeomRot.v3.x=0.0f;mGeomRot.v3.y=0.0f;mGeomRot.v3.z=0.0f;
    mGeomPos.x=orientpos.v3.x;mGeomPos.y=orientpos.v3.y;mGeomPos.z=orientpos.v3.z;
    mVelocity.x=velocity.x;mVelocity.y=velocity.y;mVelocity.z=velocity.z;
    const float previousSpeed=mVelMag;
    mVelMag=std::sqrt((velocity.z*velocity.z+velocity.y*velocity.y)+velocity.x*velocity.x);
    if(elapsed>0.0f && distance/elapsed<300.0f) {
        const float local=(mVelMag-previousSpeed)/elapsed;
        mAccel.x=(mGeomRot.v0.x*local+mGeomRot.v1.x*0.0f)+mGeomRot.v2.x*0.0f;
        mAccel.y=(mGeomRot.v0.y*local+mGeomRot.v1.y*0.0f)+mGeomRot.v2.y*0.0f;
        mAccel.z=(mGeomRot.v0.z*local+mGeomRot.v1.z*0.0f)+mGeomRot.v2.z*0.0f;
    }
    else { mAccel.x=0.0f;mAccel.y=0.0f;mAccel.z=0.0f; }
}
#pragma optimize("", on)
