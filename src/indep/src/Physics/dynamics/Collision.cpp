#include "../../physics/dynamics/collision.h"
#include "../Dynamics.h"
namespace Dynamics { namespace Collision {
Moment::Moment(const IEntity* rb)
    : mInertiaP(rb->GetPrincipalInertia()), mCG(rb->GetCenterOfGravity()),
      mLinearVelocity(rb->GetLinearVelocity()), mAngularVelocity(rb->GetAngularVelocity()),
      mPosition(rb->GetPosition()), mInertialScale(1.0f,1.0f,1.0f),
      mImmobile(rb->IsImmobile()), mBrakingForce(0.0f), mMass(rb->GetMass()),
      mFrictionState(Friction::None), mElasticity(0.0f), mFixedCG(false)
{
    mOrientation=rb->GetRotation();
    PcTransposeMatrix4(mOrientation,mOrientationInv);
    mMassInv=1.0f/mMass;
}

Moment::Moment(const UMath::Matrix4& orientation,float mass,
    const UMath::Vector3& inertia,const UMath::Vector3& cg,
    const UMath::Vector3& linearVelocity,const UMath::Vector3& angularVelocity,
    const UMath::Vector3& position)
    : mInertiaP(inertia),mCG(cg),mLinearVelocity(linearVelocity),
      mAngularVelocity(angularVelocity),mPosition(position),mInertialScale(1.0f,1.0f,1.0f),
      mImmobile(false),mBrakingForce(0.0f),mMass(mass),
      mFrictionState(Friction::None),mElasticity(0.0f),mFixedCG(false)
{
    mOrientation=orientation;
    PcTransposeMatrix4(mOrientation,mOrientationInv);
    mMassInv=1.0f/mMass;
}

void Moment::ResolveForce(const UVector3& force,const UVector3& arm,
                          const UMath::Matrix4& inertia,UVector3& linearChange,
                          UVector3& angularChange) const
{
    const float inverseMass=mMassInv;
    linearChange.x=static_cast<float>(static_cast<float>(inverseMass)*force.x);
    linearChange.y=static_cast<float>(static_cast<float>(inverseMass)*force.y);
    linearChange.z=static_cast<float>(static_cast<float>(inverseMass)*force.z);
    const float torqueX=static_cast<float>(static_cast<float>(arm.y)*force.z-
                                           static_cast<float>(force.y)*arm.z);
    const float torqueY=static_cast<float>(static_cast<float>(force.x)*arm.z-
                                           static_cast<float>(arm.x)*force.z);
    const float torqueZ=static_cast<float>(static_cast<float>(force.y)*arm.x-
                                           static_cast<float>(arm.y)*force.x);
    const UVector3 torque(torqueX,torqueY,torqueZ);
    angularChange=torque;
    PcRotateVector3ByMatrix4(angularChange,inertia,angularChange);
}

void Moment::GetMomentumArm(const UVector3& bumpPoint,UVector3& arm) const
{
    UVector3 center;
    PcRotateVector3ByMatrix4(mCG,mOrientation,center);
    const long double centerX=static_cast<float>(center.x)+mPosition.x;
    center.y=static_cast<float>(static_cast<float>(center.y)+mPosition.y);
    center.z=static_cast<float>(static_cast<float>(center.z)+mPosition.z);
    arm.x=static_cast<float>(static_cast<float>(bumpPoint.x)-centerX);
    arm.y=static_cast<float>(static_cast<float>(bumpPoint.y)-center.y);
    arm.z=static_cast<float>(static_cast<float>(bumpPoint.z)-center.z);
}

// PC 00486EC0..00486FAE. Parallel-axis terms are formed in body space
// before the original principal-inertia scale and inverse world tensor.
void Moment::GetParallelTensor(const UMath::Vector3& arm,UMath::Matrix4& result) const
{
    Inertia::Tensor inertia(mInertiaP);
    UVector3 Rr;
    PcRotateVector3ByMatrix4(arm,mOrientationInv,Rr);
    const float x2=static_cast<float>(Rr.x)*Rr.x;
    const float y2=static_cast<float>(Rr.y)*Rr.y;
    const float z2=static_cast<float>(Rr.z)*Rr.z;
    const float parallelX=static_cast<float>(z2+y2);
    const float parallelY=static_cast<float>(z2+x2);
    const float parallelZ=x2+y2;
    const float massX=static_cast<float>(static_cast<float>(parallelX)*mMass);
    const float massY=static_cast<float>(static_cast<float>(parallelY)*mMass);
    const float massZ=parallelZ*mMass;
    const float translatedX=static_cast<float>(inertia.x)+massX;
    inertia.y=static_cast<float>(static_cast<float>(inertia.y)+massY);
    inertia.z=static_cast<float>(static_cast<float>(inertia.z)+massZ);
    inertia.x=static_cast<float>(translatedX*mInertialScale.x);
    inertia.y=static_cast<float>(static_cast<float>(inertia.y)*mInertialScale.y);
    inertia.z=static_cast<float>(static_cast<float>(inertia.z)*mInertialScale.z);
    inertia.GetInverseWorldTensor(mOrientation,result);
}

// PC 0048A910..0048AD3E. Iteration zero records the initial force and
// closing velocity; later iterations progressively apply the correction.
bool Moment::React(const Joint& joint,int nSteps)
{
    UVector3 R0;
    GetMomentumArm(joint.fulcrum,R0);
    UMath::Matrix4 I0;
    GetParallelTensor(R0,I0);
    UVector3 w0(mAngularVelocity),v0(mLinearVelocity);
    const float mass=mMass;
    UVector3 dVf0,dWf0;
    int i=0;
    for(;i<nSteps;++i)
    {
        UVector3 Vv0;
        Vv0.x=static_cast<float>(static_cast<long double>(R0.z)*w0.y-
                                 static_cast<long double>(R0.y)*w0.z);
        Vv0.y=static_cast<float>(static_cast<long double>(w0.z)*R0.x-
                                 static_cast<long double>(R0.z)*w0.x);
        Vv0.z=static_cast<float>(static_cast<long double>(R0.y)*w0.x-
                                 static_cast<long double>(w0.y)*R0.x);
        Vv0.x=static_cast<float>(static_cast<long double>(Vv0.x)+v0.x);
        Vv0.y=static_cast<float>(static_cast<long double>(Vv0.y)+v0.y);
        Vv0.z=static_cast<float>(static_cast<long double>(Vv0.z)+v0.z);
        const long double momentumZ=static_cast<long double>(Vv0.z)*mass;
        UVector3 P(static_cast<float>(static_cast<long double>(Vv0.x)*mass),
                   static_cast<float>(static_cast<long double>(Vv0.y)*mass),
                   static_cast<float>(momentumZ));
        const float magnitudeSquared=static_cast<float>(
            (momentumZ*P.z+static_cast<long double>(P.y)*P.y)+
             static_cast<long double>(P.x)*P.x);
        if(rsqrt(magnitudeSquared)==0.0f)
            break;
        UVector3 F(-P.x,-P.y,-P.z);
        if(i==0)
        {
            mForce=F;
            mClosingVelocity.x=-Vv0.x;
            mClosingVelocity.y=-Vv0.y;
            mClosingVelocity.z=-Vv0.z;
        }
        else
        {
            const long double t=static_cast<long double>(i)/nSteps;
            F.x=static_cast<float>(static_cast<long double>(F.x)*t);
            F.y=static_cast<float>(static_cast<long double>(F.y)*t);
            F.z=static_cast<float>(static_cast<long double>(F.z)*t);
            UVector3 dV_impact,dW_impact;
            ResolveForce(F,R0,I0,dV_impact,dW_impact);
            v0.x=static_cast<float>(static_cast<long double>(dV_impact.x)+v0.x);
            v0.y=static_cast<float>(static_cast<long double>(dV_impact.y)+v0.y);
            v0.z=static_cast<float>(static_cast<long double>(dV_impact.z)+v0.z);
            w0.x=static_cast<float>(static_cast<long double>(dW_impact.x)+w0.x);
            w0.y=static_cast<float>(static_cast<long double>(dW_impact.y)+w0.y);
            w0.z=static_cast<float>(static_cast<long double>(dW_impact.z)+w0.z);
            dVf0.x=static_cast<float>(static_cast<long double>(dVf0.x)+dV_impact.x);
            dVf0.y=static_cast<float>(static_cast<long double>(dVf0.y)+dV_impact.y);
            dVf0.z=static_cast<float>(static_cast<long double>(dVf0.z)+dV_impact.z);
            dWf0.x=static_cast<float>(static_cast<long double>(dWf0.x)+dW_impact.x);
            dWf0.y=static_cast<float>(static_cast<long double>(dWf0.y)+dW_impact.y);
            dWf0.z=static_cast<float>(static_cast<long double>(dWf0.z)+dW_impact.z);
        }
    }
    if(i==0)
        return false;
    mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf0.x)+mLinearVelocity.x);
    mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf0.y)+mLinearVelocity.y);
    mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf0.z)+mLinearVelocity.z);
    mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf0.x)+mAngularVelocity.x);
    mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf0.y)+mAngularVelocity.y);
    mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf0.z)+mAngularVelocity.z);
    return true;
}

// PC 0048A000..0048A90A. Both declared-immobile bodies are treated as a
// movable pair by this native solver; no plane/friction response is substituted.
bool Moment::React(Moment& other,const Joint& joint,int nSteps)
{
    Moment& o0=*this;
    Moment& o1=other;
    bool o0_immobile=o0.mImmobile && !o1.mImmobile;
    bool o1_immobile=o1.mImmobile && !o0.mImmobile;
    if(o0_immobile && o1_immobile)
        o0_immobile=o1_immobile=false;
    UVector3 R0,R1;
    UMath::Matrix4 I0,I1;
    o0.GetMomentumArm(joint.fulcrum,R0);
    o0.GetParallelTensor(R0,I0);
    o1.GetMomentumArm(joint.fulcrum,R1);
    o1.GetParallelTensor(R1,I1);
    UVector3 w0(o0.mAngularVelocity),v0(o0.mLinearVelocity);
    UVector3 w1(o1.mAngularVelocity),v1(o1.mLinearVelocity);
    const float mass=o0_immobile?o1.mMass:o1_immobile?o0.mMass:
        static_cast<float>((static_cast<long double>(o0.mMass)*o1.mMass)/
                           (static_cast<long double>(o0.mMass)+o1.mMass));
    UVector3 dVf0,dVf1,dWf0,dWf1;
    int i=0;
    for(;i<nSteps;++i)
    {
        UVector3 Vv0,Vv1;
        Vv0.x=static_cast<float>(static_cast<long double>(R0.z)*w0.y-
                                 static_cast<long double>(R0.y)*w0.z);
        Vv0.y=static_cast<float>(static_cast<long double>(w0.z)*R0.x-
                                 static_cast<long double>(R0.z)*w0.x);
        Vv0.z=static_cast<float>(static_cast<long double>(R0.y)*w0.x-
                                 static_cast<long double>(w0.y)*R0.x);
        const long double velocity0X=static_cast<long double>(Vv0.x)+v0.x;
        const long double velocity0Y=static_cast<long double>(Vv0.y)+v0.y;
        Vv0.z=static_cast<float>(static_cast<long double>(Vv0.z)+v0.z);
        Vv1.x=static_cast<float>(static_cast<long double>(R1.z)*w1.y-
                                 static_cast<long double>(R1.y)*w1.z);
        Vv1.y=static_cast<float>(static_cast<long double>(w1.z)*R1.x-
                                 static_cast<long double>(R1.z)*w1.x);
        Vv1.z=static_cast<float>(static_cast<long double>(R1.y)*w1.x-
                                 static_cast<long double>(w1.y)*R1.x);
        const long double velocity1X=static_cast<long double>(Vv1.x)+v1.x;
        Vv1.y=static_cast<float>(static_cast<long double>(Vv1.y)+v1.y);
        Vv1.z=static_cast<float>(static_cast<long double>(Vv1.z)+v1.z);
        const float relativeX=static_cast<float>(velocity0X-velocity1X);
        const long double relativeY=velocity0Y-Vv1.y;
        const long double relativeZ=static_cast<long double>(Vv0.z)-Vv1.z;
        UVector3 P(static_cast<float>(static_cast<long double>(relativeX)*mass),
                   static_cast<float>(relativeY*mass),
                   static_cast<float>(relativeZ*mass));
        const float magnitudeSquared=static_cast<float>(
            (static_cast<long double>(P.x)*P.x+static_cast<long double>(P.z)*P.z)+
             static_cast<long double>(P.y)*P.y);
        if(rsqrt(magnitudeSquared)==0.0f)
            break;
        UVector3 F(-P.x,-P.y,-P.z);
        if(i==0)
        {
            o0.mForce=F;
            o0.mClosingVelocity.x=relativeX;
            o0.mClosingVelocity.y=static_cast<float>(relativeY);
            o0.mClosingVelocity.z=static_cast<float>(relativeZ);
            o1.mForce.x=-F.x;
            o1.mForce.y=-F.y;
            o1.mForce.z=-F.z;
            o1.mClosingVelocity.x=-relativeX;
            o1.mClosingVelocity.y=-static_cast<float>(relativeY);
            o1.mClosingVelocity.z=-static_cast<float>(relativeZ);
        }
        else
        {
            const long double t=static_cast<long double>(i)/nSteps;
            F.x=static_cast<float>(static_cast<long double>(F.x)*t);
            F.y=static_cast<float>(static_cast<long double>(F.y)*t);
            F.z=static_cast<float>(static_cast<long double>(F.z)*t);
            if(!o0_immobile)
            {
                UVector3 dV_impact,dW_impact;
                o0.ResolveForce(F,R0,I0,dV_impact,dW_impact);
                v0.x=static_cast<float>(static_cast<long double>(dV_impact.x)+v0.x);
                v0.y=static_cast<float>(static_cast<long double>(dV_impact.y)+v0.y);
                v0.z=static_cast<float>(static_cast<long double>(dV_impact.z)+v0.z);
                w0.x=static_cast<float>(static_cast<long double>(dW_impact.x)+w0.x);
                w0.y=static_cast<float>(static_cast<long double>(dW_impact.y)+w0.y);
                w0.z=static_cast<float>(static_cast<long double>(dW_impact.z)+w0.z);
                dVf0.x=static_cast<float>(static_cast<long double>(dVf0.x)+dV_impact.x);
                dVf0.y=static_cast<float>(static_cast<long double>(dVf0.y)+dV_impact.y);
                dVf0.z=static_cast<float>(static_cast<long double>(dVf0.z)+dV_impact.z);
                dWf0.x=static_cast<float>(static_cast<long double>(dWf0.x)+dW_impact.x);
                dWf0.y=static_cast<float>(static_cast<long double>(dWf0.y)+dW_impact.y);
                dWf0.z=static_cast<float>(static_cast<long double>(dWf0.z)+dW_impact.z);
            }
            if(!o1_immobile)
            {
                F.x=-F.x;F.y=-F.y;F.z=-F.z;
                UVector3 dV_impact,dW_impact;
                o1.ResolveForce(F,R1,I1,dV_impact,dW_impact);
                v1.x=static_cast<float>(static_cast<long double>(dV_impact.x)+v1.x);
                v1.y=static_cast<float>(static_cast<long double>(dV_impact.y)+v1.y);
                v1.z=static_cast<float>(static_cast<long double>(dV_impact.z)+v1.z);
                w1.x=static_cast<float>(static_cast<long double>(dW_impact.x)+w1.x);
                w1.y=static_cast<float>(static_cast<long double>(dW_impact.y)+w1.y);
                w1.z=static_cast<float>(static_cast<long double>(dW_impact.z)+w1.z);
                dVf1.x=static_cast<float>(static_cast<long double>(dVf1.x)+dV_impact.x);
                dVf1.y=static_cast<float>(static_cast<long double>(dVf1.y)+dV_impact.y);
                dVf1.z=static_cast<float>(static_cast<long double>(dVf1.z)+dV_impact.z);
                dWf1.x=static_cast<float>(static_cast<long double>(dWf1.x)+dW_impact.x);
                dWf1.y=static_cast<float>(static_cast<long double>(dWf1.y)+dW_impact.y);
                dWf1.z=static_cast<float>(static_cast<long double>(dWf1.z)+dW_impact.z);
            }
        }
    }
    if(i==0)
        return false;
    o0.mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf0.x)+o0.mLinearVelocity.x);
    o0.mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf0.y)+o0.mLinearVelocity.y);
    o0.mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf0.z)+o0.mLinearVelocity.z);
    o0.mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf0.x)+o0.mAngularVelocity.x);
    o0.mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf0.y)+o0.mAngularVelocity.y);
    o0.mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf0.z)+o0.mAngularVelocity.z);
    o1.mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf1.x)+o1.mLinearVelocity.x);
    o1.mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf1.y)+o1.mLinearVelocity.y);
    o1.mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf1.z)+o1.mLinearVelocity.z);
    o1.mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf1.x)+o1.mAngularVelocity.x);
    o1.mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf1.y)+o1.mAngularVelocity.y);
    o1.mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf1.z)+o1.mAngularVelocity.z);
    return true;
}

bool Moment::React(const Plane& plane,int nSteps)
{
    UVector3 R,dVf,dWf;
    UMath::Matrix4 Ic;
    UVector3 normal(plane.normal);
    normal.Normalize();
    const float mass=mMass;
    float Ft=0.0f;
    GetMomentumArm(plane.point,R);
    GetPrincipalTensor(Ic);
    UVector3 w(mAngularVelocity),v(mLinearVelocity);
    int i=0;
    for(;i<nSteps;++i)
    {
        UVector3 dV_impact,dV_friction,dW_impact,dW_friction;
        UVector3 Vv;
        Vv.x=static_cast<float>(static_cast<long double>(R.z)*w.y-
                                static_cast<long double>(R.y)*w.z);
        Vv.y=static_cast<float>(static_cast<long double>(w.z)*R.x-
                                static_cast<long double>(R.z)*w.x);
        Vv.z=static_cast<float>(static_cast<long double>(R.y)*w.x-
                                static_cast<long double>(w.y)*R.x);
        Vv.x=static_cast<float>(static_cast<long double>(Vv.x)+v.x);
        Vv.y=static_cast<float>(static_cast<long double>(Vv.y)+v.y);
        Vv.z=static_cast<float>(static_cast<long double>(Vv.z)+v.z);
        const long double momentumX=static_cast<long double>(Vv.x)*mass;
        const long double momentumY=static_cast<long double>(Vv.y)*mass;
        const long double momentumZ=static_cast<long double>(Vv.z)*mass;
        const UVector3 P(static_cast<float>(momentumX),static_cast<float>(momentumY),
                         static_cast<float>(momentumZ));
        const float normalMomentum=static_cast<float>((normal.z*momentumZ+
                                                       normal.y*momentumY)+
                                                       normal.x*momentumX);
        if(normalMomentum>=0.0f)
            break;
        UVector3 F(static_cast<float>(static_cast<long double>(normal.x)*-normalMomentum),
                   static_cast<float>(static_cast<long double>(normal.y)*-normalMomentum),
                   static_cast<float>(static_cast<long double>(normal.z)*-normalMomentum));
        UVector3 Ff;
        const Friction::State fstate=plane.friction.GetForce(P,normalMomentum,normal,Ff);
        if(i==0)
        {
            const long double closingSpeed=(static_cast<long double>(normal.z)*Vv.z+
                                             static_cast<long double>(normal.y)*Vv.y)+
                                             static_cast<long double>(normal.x)*Vv.x;
            mClosingVelocity.x=static_cast<float>(normal.x*closingSpeed);
            mClosingVelocity.y=static_cast<float>(normal.y*closingSpeed);
            mClosingVelocity.z=static_cast<float>(normal.z*closingSpeed);
            mSlidingVelocity.x=static_cast<float>(static_cast<long double>(Vv.x)-mClosingVelocity.x);
            mSlidingVelocity.y=static_cast<float>(static_cast<long double>(Vv.y)-mClosingVelocity.y);
            mSlidingVelocity.z=static_cast<float>(static_cast<long double>(Vv.z)-mClosingVelocity.z);
            mFriction=Ff;
            mFrictionState=fstate;
        }
        else
        {
            const long double t=static_cast<long double>(i)/nSteps;
            F.x=static_cast<float>(F.x*t);
            F.y=static_cast<float>(F.y*t);
            F.z=static_cast<float>(F.z*t);
            Ff.x=static_cast<float>(Ff.x*t);
            Ff.y=static_cast<float>(Ff.y*t);
            Ff.z=static_cast<float>(Ff.z*t);
            Ft=static_cast<float>(static_cast<long double>(Ft)-t*normalMomentum);
            ResolveForce(F,R,Ic,dV_impact,dW_impact);
            ResolveForce(Ff,R,Ic,dV_friction,dW_friction);

            const long double angularChangeX=static_cast<long double>(dW_friction.x)+dW_impact.x;
            const long double angularChangeY=static_cast<long double>(dW_friction.y)+dW_impact.y;
            const float angularChangeZ=static_cast<float>(static_cast<long double>(dW_friction.z)+dW_impact.z);
            const long double linearChangeX=static_cast<long double>(dV_friction.x)+dV_impact.x;
            const long double linearChangeY=static_cast<long double>(dV_friction.y)+dV_impact.y;
            const float linearChangeZ=static_cast<float>(static_cast<long double>(dV_friction.z)+dV_impact.z);
            v.x=static_cast<float>(linearChangeX+v.x);
            v.y=static_cast<float>(static_cast<long double>(v.y)+linearChangeY);
            v.z=static_cast<float>(static_cast<long double>(linearChangeZ)+v.z);
            w.x=static_cast<float>(angularChangeX+w.x);
            w.y=static_cast<float>(angularChangeY+w.y);
            w.z=static_cast<float>(static_cast<long double>(angularChangeZ)+w.z);

            const float elasticLinearX=static_cast<float>(static_cast<long double>(dV_impact.x)*
                                                         mElasticity+linearChangeX);
            const float elasticLinearY=static_cast<float>(static_cast<long double>(dV_impact.y)*mElasticity);
            const float elasticLinearZ=static_cast<float>(static_cast<long double>(dV_impact.z)*mElasticity);
            dVf.x=static_cast<float>(static_cast<long double>(dVf.x)+elasticLinearX);
            dVf.y=static_cast<float>(static_cast<long double>(dVf.y)+
                                     (static_cast<long double>(elasticLinearY)+linearChangeY));
            dVf.z=static_cast<float>(static_cast<long double>(dVf.z)+
                                     (static_cast<long double>(elasticLinearZ)+linearChangeZ));
            const float elasticAngularX=static_cast<float>(static_cast<long double>(dW_impact.x)*
                                                          mElasticity+angularChangeX);
            const float elasticAngularY=static_cast<float>(static_cast<long double>(dW_impact.y)*mElasticity);
            const float elasticAngularZ=static_cast<float>(static_cast<long double>(dW_impact.z)*mElasticity);
            dWf.x=static_cast<float>(static_cast<long double>(dWf.x)+elasticAngularX);
            dWf.y=static_cast<float>(static_cast<long double>(dWf.y)+
                                     (static_cast<long double>(elasticAngularY)+angularChangeY));
            dWf.z=static_cast<float>(static_cast<long double>(dWf.z)+
                                     (static_cast<long double>(elasticAngularZ)+angularChangeZ));
        }
    }
    if(i==0)
        return false;
    mForce.x=static_cast<float>(static_cast<long double>(normal.x)*Ft);
    mForce.y=static_cast<float>(static_cast<long double>(normal.y)*Ft);
    mForce.z=static_cast<float>(static_cast<long double>(normal.z)*Ft);
    mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf.x)+mLinearVelocity.x);
    mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf.y)+mLinearVelocity.y);
    mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf.z)+mLinearVelocity.z);
    mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf.x)+mAngularVelocity.x);
    mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf.y)+mAngularVelocity.y);
    mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf.z)+mAngularVelocity.z);
    return true;
}

bool Moment::React(Moment& other,const Plane& plane,int nSteps)
{
    Moment* o0=this;
    Moment* o1=&other;
    UVector3 R0,R1;
    UVector3 normal(plane.normal);
    normal.Normalize();
    bool o0_immobile=o0->mImmobile && !o1->mImmobile;
    bool o1_immobile=o1->mImmobile && !o0->mImmobile;
    if(o0_immobile && o1_immobile)
        o0_immobile=o1_immobile=false;
    o0->GetMomentumArm(plane.point,R0);
    UMath::Matrix4 I0c,I1c;
    o0->GetPrincipalTensor(I0c);
    UVector3 Rn0(R0);
    Rn0.Normalize();
    o1->GetMomentumArm(plane.point,R1);
    o1->GetPrincipalTensor(I1c);
    UVector3 Rn1(R1);
    Rn1.Normalize();
    UVector3 w0(o0->mAngularVelocity),v0(o0->mLinearVelocity);
    UVector3 w1(o1->mAngularVelocity),v1(o1->mLinearVelocity);
    float mass;
    if(o0_immobile)
        mass=o1->mMass;
    else if(o1_immobile)
        mass=o0->mMass;
    else
        mass=static_cast<float>((static_cast<long double>(o1->mMass)*o0->mMass)/
                                (static_cast<long double>(o1->mMass)+o0->mMass));
    float Ft=0.0f;
    UVector3 dVf0,dWf0,dVf1,dWf1;
    int i=0;
    for(;i<nSteps;++i)
    {
        UVector3 Vv0,Vv1;
        Vv0.x=static_cast<float>(static_cast<long double>(R0.z)*w0.y-
                                 static_cast<long double>(R0.y)*w0.z);
        Vv0.y=static_cast<float>(static_cast<long double>(w0.z)*R0.x-
                                 static_cast<long double>(R0.z)*w0.x);
        Vv0.z=static_cast<float>(static_cast<long double>(R0.y)*w0.x-
                                 static_cast<long double>(w0.y)*R0.x);
        Vv0.x=static_cast<float>(static_cast<long double>(Vv0.x)+v0.x);
        Vv0.y=static_cast<float>(static_cast<long double>(Vv0.y)+v0.y);
        Vv0.z=static_cast<float>(static_cast<long double>(Vv0.z)+v0.z);
        Vv1.x=static_cast<float>(static_cast<long double>(R1.z)*w1.y-
                                 static_cast<long double>(R1.y)*w1.z);
        Vv1.y=static_cast<float>(static_cast<long double>(w1.z)*R1.x-
                                 static_cast<long double>(R1.z)*w1.x);
        Vv1.z=static_cast<float>(static_cast<long double>(R1.y)*w1.x-
                                 static_cast<long double>(w1.y)*R1.x);
        Vv1.x=static_cast<float>(static_cast<long double>(Vv1.x)+v1.x);
        Vv1.y=static_cast<float>(static_cast<long double>(Vv1.y)+v1.y);
        Vv1.z=static_cast<float>(static_cast<long double>(Vv1.z)+v1.z);
        const long double relativeX=static_cast<long double>(Vv0.x)-Vv1.x;
        const long double relativeY=static_cast<long double>(Vv0.y)-Vv1.y;
        const float relativeZ=static_cast<float>(static_cast<long double>(Vv0.z)-Vv1.z);
        const float momentumX=static_cast<float>(relativeX*mass);
        const long double momentumY=relativeY*mass;
        const long double momentumZ=static_cast<long double>(relativeZ)*mass;
        const UVector3 P(momentumX,static_cast<float>(momentumY),static_cast<float>(momentumZ));
        const float normalMomentum=static_cast<float>((static_cast<long double>(momentumX)*normal.x+
                                                       normal.z*momentumZ)+normal.y*momentumY);
        if(normalMomentum>=0.0f)
            break;
        const float impulse=-normalMomentum;
        UVector3 F(static_cast<float>(static_cast<long double>(normal.x)*impulse),
                   static_cast<float>(static_cast<long double>(normal.y)*impulse),
                   static_cast<float>(static_cast<long double>(normal.z)*impulse));
        UVector3 Ff;
        const Friction::State fstate=plane.friction.GetForce(P,normalMomentum,normal,Ff);
        if(i==0)
        {
            const UVector3 relative(static_cast<float>(relativeX),static_cast<float>(relativeY),relativeZ);
            const long double closing=(static_cast<long double>(relative.z)*normal.z+
                                        static_cast<long double>(relative.y)*normal.y)+
                                        static_cast<long double>(relative.x)*normal.x;
            o0->mClosingVelocity.x=static_cast<float>(normal.x*closing);
            o0->mClosingVelocity.y=static_cast<float>(normal.y*closing);
            o0->mClosingVelocity.z=static_cast<float>(normal.z*closing);
            o0->mSlidingVelocity.x=static_cast<float>(static_cast<long double>(relative.x)-o0->mClosingVelocity.x);
            o0->mSlidingVelocity.y=static_cast<float>(static_cast<long double>(relative.y)-o0->mClosingVelocity.y);
            o0->mSlidingVelocity.z=static_cast<float>(static_cast<long double>(relative.z)-o0->mClosingVelocity.z);
            o0->mFrictionState=fstate;
            o0->mFriction=Ff;
            if(o0->mBrakingForce>0.0f && impulse>o0->mBrakingForce)
            {
                o0->mImmobile=false;
                o0_immobile=false;
                mass=static_cast<float>((static_cast<long double>(o1->mMass)*o0->mMass)/
                                        (static_cast<long double>(o1->mMass)+o0->mMass));
            }
            const long double reverseX=static_cast<long double>(Vv1.x)-Vv0.x;
            const long double reverseY=static_cast<long double>(Vv1.y)-Vv0.y;
            const long double reverseZ=static_cast<long double>(Vv1.z)-Vv0.z;
            const long double reverseClosing=(reverseZ*normal.z+reverseY*normal.y)+
                                               static_cast<long double>(static_cast<float>(reverseX))*normal.x;
            o1->mClosingVelocity.x=static_cast<float>(normal.x*reverseClosing);
            o1->mClosingVelocity.y=static_cast<float>(normal.y*reverseClosing);
            o1->mClosingVelocity.z=static_cast<float>(normal.z*reverseClosing);
            o1->mSlidingVelocity.x=static_cast<float>(static_cast<long double>(static_cast<float>(reverseX))-o1->mClosingVelocity.x);
            o1->mSlidingVelocity.y=static_cast<float>(static_cast<long double>(static_cast<float>(reverseY))-o1->mClosingVelocity.y);
            o1->mSlidingVelocity.z=static_cast<float>(static_cast<long double>(static_cast<float>(reverseZ))-o1->mClosingVelocity.z);
            o1->mFrictionState=fstate;
            o1->mFriction.x=static_cast<float>(static_cast<long double>(Ff.x)*-1.0f);
            o1->mFriction.y=static_cast<float>(static_cast<long double>(Ff.y)*-1.0f);
            o1->mFriction.z=static_cast<float>(static_cast<long double>(Ff.z)*-1.0f);
            if(o1->mBrakingForce>0.0f && impulse>o1->mBrakingForce)
            {
                o1->mImmobile=false;
                o1_immobile=false;
                mass=static_cast<float>((static_cast<long double>(o1->mMass)*o0->mMass)/
                                        (static_cast<long double>(o1->mMass)+o0->mMass));
            }
        }
        else
        {
            const long double t=static_cast<long double>(i)/nSteps;
            F.x=static_cast<float>(F.x*t);F.y=static_cast<float>(F.y*t);F.z=static_cast<float>(F.z*t);
            Ff.x=static_cast<float>(Ff.x*t);Ff.y=static_cast<float>(Ff.y*t);Ff.z=static_cast<float>(Ff.z*t);
            Ft=static_cast<float>(static_cast<long double>(Ft)-t*normalMomentum);
            if(!o0_immobile)
            {
                UVector3 dV_impact,dV_friction,dW_impact,dW_friction;
                o0->ResolveForce(F,R0,I0c,dV_impact,dW_impact);
                o0->ResolveForce(Ff,R0,I0c,dV_friction,dW_friction);
                UVector3 dV0;
                dV0.x=static_cast<float>(static_cast<long double>(dV_friction.x)+dV_impact.x);
                dV0.y=static_cast<float>(static_cast<long double>(dV_friction.y)+dV_impact.y);
                dV0.z=static_cast<float>(static_cast<long double>(dV_friction.z)+dV_impact.z);
                const long double dW0x=static_cast<long double>(dW_friction.x)+dW_impact.x;
                const float dW0y=static_cast<float>(static_cast<long double>(dW_friction.y)+dW_impact.y);
                const float dW0z=static_cast<float>(static_cast<long double>(dW_friction.z)+dW_impact.z);
                if(!o0->mFixedCG)
                {
                    v0.x=static_cast<float>(static_cast<long double>(dV0.x)+v0.x);
                    v0.y=static_cast<float>(static_cast<long double>(dV0.y)+v0.y);
                    v0.z=static_cast<float>(static_cast<long double>(dV0.z)+v0.z);
                    const long double responseX=static_cast<long double>(dV_impact.x)*o0->mElasticity+dV0.x;
                    const float elasticY=static_cast<float>(static_cast<long double>(dV_impact.y)*o0->mElasticity);
                    const float elasticZ=static_cast<float>(static_cast<long double>(dV_impact.z)*o0->mElasticity);
                    const long double responseY=static_cast<long double>(elasticY)+dV0.y;
                    const float responseZ=static_cast<float>(static_cast<long double>(elasticZ)+dV0.z);
                    dVf0.x=static_cast<float>(static_cast<long double>(dVf0.x)+responseX);
                    dVf0.y=static_cast<float>(static_cast<long double>(dVf0.y)+responseY);
                    dVf0.z=static_cast<float>(static_cast<long double>(dVf0.z)+responseZ);
                }
                w0.x=static_cast<float>(static_cast<long double>(w0.x)+dW0x);
                w0.y=static_cast<float>(static_cast<long double>(dW0y)+w0.y);
                w0.z=static_cast<float>(static_cast<long double>(dW0z)+w0.z);
                const long double responseX=static_cast<long double>(dW_impact.x)*o0->mElasticity+dW0x;
                const float elasticY=static_cast<float>(static_cast<long double>(dW_impact.y)*o0->mElasticity);
                const float elasticZ=static_cast<float>(static_cast<long double>(dW_impact.z)*o0->mElasticity);
                const long double responseY=static_cast<long double>(elasticY)+dW0y;
                const float responseZ=static_cast<float>(static_cast<long double>(elasticZ)+dW0z);
                dWf0.x=static_cast<float>(static_cast<long double>(dWf0.x)+responseX);
                dWf0.y=static_cast<float>(static_cast<long double>(dWf0.y)+responseY);
                dWf0.z=static_cast<float>(static_cast<long double>(dWf0.z)+responseZ);
            }
            if(!o1_immobile)
            {
                F.Negate();Ff.Negate();
                UVector3 dV_impact,dV_friction,dW_impact,dW_friction;
                o1->ResolveForce(F,R1,I1c,dV_impact,dW_impact);
                o1->ResolveForce(Ff,R1,I1c,dV_friction,dW_friction);
                UVector3 dV1;
                dV1.x=static_cast<float>(static_cast<long double>(dV_friction.x)+dV_impact.x);
                dV1.y=static_cast<float>(static_cast<long double>(dV_friction.y)+dV_impact.y);
                dV1.z=static_cast<float>(static_cast<long double>(dV_friction.z)+dV_impact.z);
                const long double dW1x=static_cast<long double>(dW_friction.x)+dW_impact.x;
                const float dW1y=static_cast<float>(static_cast<long double>(dW_friction.y)+dW_impact.y);
                const float dW1z=static_cast<float>(static_cast<long double>(dW_friction.z)+dW_impact.z);
                if(!o1->mFixedCG)
                {
                    v1.x=static_cast<float>(static_cast<long double>(dV1.x)+v1.x);
                    v1.y=static_cast<float>(static_cast<long double>(dV1.y)+v1.y);
                    v1.z=static_cast<float>(static_cast<long double>(dV1.z)+v1.z);
                    const long double responseX=static_cast<long double>(dV_impact.x)*o1->mElasticity+dV1.x;
                    const float elasticY=static_cast<float>(static_cast<long double>(dV_impact.y)*o1->mElasticity);
                    const float elasticZ=static_cast<float>(static_cast<long double>(dV_impact.z)*o1->mElasticity);
                    const long double responseY=static_cast<long double>(elasticY)+dV1.y;
                    const float responseZ=static_cast<float>(static_cast<long double>(elasticZ)+dV1.z);
                    dVf1.x=static_cast<float>(static_cast<long double>(dVf1.x)+responseX);
                    dVf1.y=static_cast<float>(static_cast<long double>(dVf1.y)+responseY);
                    dVf1.z=static_cast<float>(static_cast<long double>(dVf1.z)+responseZ);
                }
                w1.x=static_cast<float>(static_cast<long double>(w1.x)+dW1x);
                w1.y=static_cast<float>(static_cast<long double>(dW1y)+w1.y);
                w1.z=static_cast<float>(static_cast<long double>(dW1z)+w1.z);
                const long double responseX=static_cast<long double>(dW_impact.x)*o1->mElasticity+dW1x;
                const float elasticY=static_cast<float>(static_cast<long double>(dW_impact.y)*o1->mElasticity);
                const float elasticZ=static_cast<float>(static_cast<long double>(dW_impact.z)*o1->mElasticity);
                const long double responseY=static_cast<long double>(elasticY)+dW1y;
                const float responseZ=static_cast<float>(static_cast<long double>(elasticZ)+dW1z);
                dWf1.x=static_cast<float>(static_cast<long double>(dWf1.x)+responseX);
                dWf1.y=static_cast<float>(static_cast<long double>(dWf1.y)+responseY);
                dWf1.z=static_cast<float>(static_cast<long double>(dWf1.z)+responseZ);
            }
        }
    }
    if(i==0)
        return false;
    o0->mForce.x=static_cast<float>(static_cast<long double>(normal.x)*Ft);
    o0->mForce.y=static_cast<float>(static_cast<long double>(normal.y)*Ft);
    o0->mForce.z=static_cast<float>(static_cast<long double>(normal.z)*Ft);
    o1->mForce.x=static_cast<float>(static_cast<long double>(normal.x)*-Ft);
    o1->mForce.y=static_cast<float>(static_cast<long double>(normal.y)*-Ft);
    o1->mForce.z=static_cast<float>(static_cast<long double>(normal.z)*-Ft);
    o0->mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf0.x)+o0->mLinearVelocity.x);
    o0->mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf0.y)+o0->mLinearVelocity.y);
    o0->mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf0.z)+o0->mLinearVelocity.z);
    o0->mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf0.x)+o0->mAngularVelocity.x);
    o0->mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf0.y)+o0->mAngularVelocity.y);
    o0->mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf0.z)+o0->mAngularVelocity.z);
    o1->mLinearVelocity.x=static_cast<float>(static_cast<long double>(dVf1.x)+o1->mLinearVelocity.x);
    o1->mLinearVelocity.y=static_cast<float>(static_cast<long double>(dVf1.y)+o1->mLinearVelocity.y);
    o1->mLinearVelocity.z=static_cast<float>(static_cast<long double>(dVf1.z)+o1->mLinearVelocity.z);
    o1->mAngularVelocity.x=static_cast<float>(static_cast<long double>(dWf1.x)+o1->mAngularVelocity.x);
    o1->mAngularVelocity.y=static_cast<float>(static_cast<long double>(dWf1.y)+o1->mAngularVelocity.y);
    o1->mAngularVelocity.z=static_cast<float>(static_cast<long double>(dWf1.z)+o1->mAngularVelocity.z);
    return true;
}

Friction::State Friction::GetForce(const UVector3& p,float impulse,const UVector3& n,UVector3& Ff) const
{
    float fy=-impulse;
    Ff.x=0.0f;Ff.y=0.0f;Ff.z=0.0f;
    if(fy<=0.0f)return None;
    float nx=fy*n.x,ny=fy*n.y,nz=fy*n.z;
    Ff.x=nx+p.x;Ff.y=ny+p.y;Ff.z=nz+p.z;
    float magnitude=rsqrt((Ff.x*Ff.x+Ff.y*Ff.y)+Ff.z*Ff.z);
    if(!(magnitude<=0.0f))
    {
        if(fy*mUs<magnitude)
        {
            float scale=-(fy*mUk/magnitude);
            Ff.x=scale*Ff.x;Ff.y=scale*Ff.y;Ff.z=scale*Ff.z;
            return Dynamic;
        }
        Ff.Negate();
    }
    return Static;
}
void Moment::SetInertia(const UMath::Vector3& inertiaP) { mInertiaP=inertiaP; }
void Moment::SetMass(float mass) { mMass=mass;mMassInv=1.0f/mass; }
void Moment::SetCG(const UMath::Vector3& cg) { mCG=cg; }
}}
