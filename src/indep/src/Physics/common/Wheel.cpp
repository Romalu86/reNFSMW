#include "../Wheel.h"
extern "C" float rsqrt(float);


void Wheel::UpdateTime(float dT)
{
    if(mSurfaceStick>0.0f && dT<mSurfaceStick) mSurfaceStick-=dT;
    else mSurfaceStick=0.0f;
}


Wheel::Wheel(unsigned int flags)
    : mWorldPos(0.02500000037252902984619140625f),mNormal(UMath::Vector4::kZero),mPosition(UMath::Vector3::kZero),
      mFlags(flags),mForce(UMath::Vector3::kZero),mAirTime(0.0f),mLocalArm(UMath::Vector3::kZero),mCompression(0.0f),
      mWorldArm(UMath::Vector3::kZero),mVelocity(UMath::Vector3::kZero),mSurface(SimSurface::kNull),
      mSurfaceStick(0.0f),mIntegral(UMath::Vector4::kZero)
{}


void Wheel::Reset()
{
    mIntegral=UMath::Vector4::kZero;
    mSurfaceStick=0.0f;mAirTime=0.0f;
    mVelocity=UMath::Vector3::kZero;mCompression=0.0f;
    mNormal=UMath::Vector4::kZero;mForce=UMath::Vector3::kZero;
    mSurface=SimSurface::kNull;
    mWorldPos=WWorldPos(0.02500000037252902984619140625f);
}


void Wheel::UpdateSurface(const SimSurface& surface)
{
    if(mSurfaceStick<=0.0f)
    {
        mSurface=surface;
        mSurfaceStick=surface.STICK();
    }
    else if(surface==mSurface)mSurfaceStick=surface.STICK();
}

#include "../../interfaces/simables/IRigidBody.h"


bool Wheel::InitPosition(const IRigidBody& rb,float maxcompression)
{
    UMath::Matrix4 matrix;
    rb.GetMatrix4(matrix);
    const UMath::Vector3& currentPosition=rb.GetPosition();
    matrix.v3.x=currentPosition.x;matrix.v3.y=currentPosition.y;matrix.v3.z=currentPosition.z;matrix.v3.w=1.0f;
    const UMath::Vector3 dimension=rb.GetDimension();
    const float height=static_cast<float>((dimension.y)+dimension.y);
    const WCollider* collider=rb.GetWCollider();
    const UMath::Vector3& linearVelocity=rb.GetLinearVelocity();
    const UMath::Vector3& angularVelocity=rb.GetAngularVelocity();
    return UpdatePosition(angularVelocity,linearVelocity,matrix,UMath::Vector3::kZero,0.0f,maxcompression,false,collider,height);
}

#include "../../../bware/inc/bMath.hpp"

// Native00671530..00671727; original own definition013B64F4.
bool Wheel::UpdatePosition(const UMath::Vector3& body_av,const UMath::Vector3& body_lv,
    const UMath::Matrix4& body_matrix,const UMath::Vector3& cog,float dT,float wheel_radius,
    bool usecache,const WCollider* collider,float vehicle_height)
{
    PcRotateVector3ByMatrix4(mLocalArm,body_matrix,mWorldArm);
    mPosition.x=static_cast<float>((body_matrix.v3.x)+mWorldArm.x);
    mPosition.y=static_cast<float>((body_matrix.v3.y)+mWorldArm.y);
    mPosition.z=static_cast<float>((body_matrix.v3.z)+mWorldArm.z);
    const float arm_x=(mWorldArm.x)-cog.x;
    const float arm_y=(mWorldArm.y)-cog.y;
    const float arm_z=(mWorldArm.z)-cog.z;
    UMath::Vector3 pVel;
    pVel.x=static_cast<float>(arm_z*body_av.y-arm_y*body_av.z);
    pVel.y=static_cast<float>(arm_x*body_av.z-arm_z*body_av.x);
    pVel.z=static_cast<float>(arm_y*body_av.x-arm_x*body_av.y);
    pVel.x=static_cast<float>((pVel.x)+body_lv.x);
    pVel.y=static_cast<float>((pVel.y)+body_lv.y);
    pVel.z=static_cast<float>((pVel.z)+body_lv.z);
    mVelocity=pVel;
    mPosition.x=static_cast<float>((mWorldArm.x)+body_matrix.v3.x);
    mPosition.y=static_cast<float>((mWorldArm.y)+body_matrix.v3.y);
    mPosition.z=static_cast<float>((mWorldArm.z)+body_matrix.v3.z);
    const float descent=-((pVel.y)*dT);
    const float vertical_tolerance=descent>0.0f?static_cast<float>(descent):0.0f;
    const float speed_squared=static_cast<float>((pVel.z)*pVel.z+
        (pVel.x)*pVel.x);
    const float tolerance=(rsqrt(speed_squared))*dT+
        vertical_tolerance+wheel_radius;
    const float maximum_tolerance=static_cast<float>((vehicle_height)*0.5f);
    mWorldPos.SetTolerance(tolerance<maximum_tolerance?static_cast<float>(tolerance):maximum_tolerance);
    const bool result=mWorldPos.Update(mPosition,mNormal,mCompression>0.0f && usecache,collider,true);
    const SimSurface surface(mWorldPos.GetSurface());
    UpdateSurface(surface);
    return result;
}
