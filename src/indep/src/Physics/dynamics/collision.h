#pragma once
#include "inertia.h"
namespace Dynamics {
class IEntity;
namespace Collision {
struct Friction
{
    enum State { None=0,Static=1,Dynamic=2 };
    Friction() { mUk=0.0f;mUs=0.0f; }
    Friction(float uk,float us) { mUk=uk;mUs=us; }
    void operator*=(float scale) { mUk*=scale;mUs*=scale; }
    State GetForce(const UVector3& p,float impulse,const UVector3& n,UVector3& Ff) const;
    float mUk,mUs;
};
struct Plane
{

    UVector3 point,normal;
    Friction friction;
};
struct Joint { UVector3 fulcrum; };

class Moment
{
public:
    Moment(const IEntity* rb);
    Moment(const UMath::Matrix4& orientation,float mass,const UMath::Vector3& inertia,const UMath::Vector3& cg,const UMath::Vector3& linearVel,const UMath::Vector3& angularVel,const UMath::Vector3& position);
    void SetMass(float mass);
    float GetMass() const { return mMass; }
    float GetOOMass() const { return mMass>0.0f?1.0f/mMass:0.0f; }
    void SetCG(const UMath::Vector3& cg);
    const UMath::Vector3& GetCG() const { return mCG; }
    void SetPosition(const UMath::Vector3& p) { mPosition=p; }
    const UMath::Vector3& GetPosition() const;
    void SetInertia(const UMath::Vector3& inertiaP);
    const Inertia::Tensor& GetInertia() const { return mInertiaP; }
    void SetInertiaScale(const UMath::Vector3& scale) { mInertialScale=scale; }
    const UMath::Vector3& GetInertiaScale() const;
    void MakeImmobile(bool b,float force) { mImmobile=b;mBrakingForce=force; }
    bool IsImmobile() const { return mImmobile; }
    float GetBreakingForce() const { return mBrakingForce; }
    void SetFixedCG(bool b) { mFixedCG=b; }
    bool IsFixedCG() const;
    bool React(Moment& other,const Plane& plane,int nSteps);
    bool React(const Plane& plane,int nSteps);
    bool React(Moment& other,const Joint& joint,int nSteps);
    bool React(const Joint& joint,int nSteps);
    void SetElasticity(float e) { mElasticity=e; }
    float GetElasticity() const { return mElasticity; }
    const UVector3& GetLinearVelocity() const { return mLinearVelocity; }
    void SetLinearVelocity(const UVector3& v) { mLinearVelocity=v; }
    const UVector3& GetAngularVelocity() const { return mAngularVelocity; }
    const UVector3& GetClosingVelocity() const { return mClosingVelocity; }
    const UVector3& GetSlidingVelocity() const { return mSlidingVelocity; }
    const UVector3& GetForce() const { return mForce; }
    const UVector3& GetFriction() const;
    Friction::State GetFrictionState() const { return mFrictionState; }
protected:
    void ResolveForce(const UVector3& force,const UVector3& arm,const UMath::Matrix4& inertia,UVector3& linearChange,UVector3& angularChange) const;
    void GetMomentumArm(const UVector3& bumpPoint,UVector3& arm) const;
    void GetPrincipalTensor(UMath::Matrix4& out) const
    {
        Inertia::Tensor inertia(mInertiaP);
        inertia.x*=mInertialScale.x;inertia.y*=mInertialScale.y;inertia.z*=mInertialScale.z;
        inertia.GetInverseWorldTensor(mOrientation,out);
    }
    void GetParallelTensor(const UMath::Vector3& arm,UMath::Matrix4& result) const;
private:
    UMath::Matrix4 mOrientation,mOrientationInv;
    Inertia::Tensor mInertiaP;
    UVector3 mCG,mLinearVelocity,mAngularVelocity,mPosition,mInertialScale;
    bool mImmobile;
    float mBrakingForce,mMass,mMassInv;
    UVector3 mClosingVelocity,mSlidingVelocity,mForce,mFriction;
    Friction::State mFrictionState;
    float mElasticity;
    bool mFixedCG;
};
class Geometry
{
public:
    enum Shape { UNKNOWN=0,BOX=1,SPHERE=2,MAXSHAPES=3 };
    Geometry();
    Geometry(const UMath::Matrix4& orient,const UMath::Vector3& position,const UMath::Vector3& dimension,Shape shape,const UMath::Vector3& delta);
    void Set(const UMath::Matrix4& orient,const UMath::Vector3& position,const UMath::Vector3& dimension,Shape shape,const UMath::Vector3& delta);
    static bool FindIntersection(const Geometry* a,const Geometry* b,Geometry* result);
    const UMath::Vector3& GetCollisionPoint() const { return reinterpret_cast<const UMath::Vector3&>(mCollision_point); }
    const UMath::Vector3& GetCollisionNormal() const { return reinterpret_cast<const UMath::Vector3&>(mCollision_normal); }
    float GetOverlap() const { return mOverlap; }
    bool PenetratesOther() const { return mPenetratesOther!=0; }
    void Move(const UMath::Vector3& deltaP);
    const UMath::Vector3& GetPosition() const { return reinterpret_cast<const UMath::Vector3&>(mPosition); }
    const UMath::Vector3& GetDimension() const { return reinterpret_cast<const UMath::Vector3&>(mDimension); }
    const UMath::Matrix4& GetOrientation() const { return reinterpret_cast<const UMath::Matrix4&>(mNormal[0]); }
    Shape GetShape() const;
private:
    UMath::Vector4 mPosition,mNormal[3],mExtent[3],mCollision_point,mCollision_normal;
    float mDimension[3];
    unsigned short mShape,mPenetratesOther;
    UMath::Vector3 mDelta;
    float mOverlap;
    static bool BoxVsBox(const Geometry* GeometryA,const Geometry* GeometryB,Geometry* result);
    static bool SphereVsBox(const Geometry* sphereA,const Geometry* boxB,Geometry* result);
    static bool SphereVsSphere(const Geometry* a,const Geometry* b,Geometry* result);
    static bool BoxVsSphere(const Geometry* boxA,const Geometry* sphereB,Geometry* result);
};
}}
