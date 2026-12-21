#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../generated/attribsys/classes/chopperspecs.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../generated/attribsys/classes/rigidbodyspecs.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/IRigidBody.h"
#include <cmath>

struct EngineParams;
class IRigidBody;
class ICollisionBody;
class IDamageable;
// Original CPP-local class, complete native creation and simulation family.
class SimpleChopper : protected VehicleBehavior, protected ISimpleChopper {
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    virtual float GetPower() const;
    virtual float GetRPM() const;
    virtual float GetMaxRPM() const;
    virtual float GetRedline() const;
    virtual float GetMinRPM() const;
    virtual float GetMinGearRPM(int) const;
    virtual void MatchSpeed(float);
    virtual float GetNOSCapacity() const;
    virtual bool IsNOSEngaged() const;
    virtual bool HasNOS() const;
    void OnTaskSimulate(float) ;
    void Reset() ;
    void OnBehaviorChange(const UCrc32&) ;
    void SetDesiredVelocity(const UMath::Vector3&) ;
    void GetDesiredVelocity(UMath::Vector3&) ;
    void MaxDeceleration(bool) ;
    void SetDesiredFacingVector(const UMath::Vector3&) ;
    void GetDesiredFacingVector(UMath::Vector3&) ;
    SimpleChopper(const BehaviorParams&,const EngineParams&);
    ~SimpleChopper() ;
private:
    void SetTorqueToMatchPitchAndRoll(UMath::Vector3&,UMath::Vector3&);
    UMath::Vector3 mLastBodyOffset,mLastAngVelocity,mLastAccelVector;
    UMath::Vector3 mDesiredVelocity,mPreviousVelocity,mDesiredFacingVector;
    BehaviorSpecsPtr<Attrib::Gen::chopperspecs> mChopperSpecs;
    BehaviorSpecsPtr<Attrib::Gen::pvehicle> mVehicleSpecs;
    bool mMaxDecelFlag;
    IRigidBody* mIrigidBody;
    ICollisionBody* mIrbComplex;
    IDamageable* mIdamage;
};


void SimpleChopper::Reset()
{
    
}


float SimpleChopper::GetPower() const
{
    return 1.0f;
}


float SimpleChopper::GetRPM() const
{
    return 1000.0f;
}


float SimpleChopper::GetMaxRPM() const
{
    return 4500.0f;
}


float SimpleChopper::GetRedline() const
{
    return 3500.0f;
}


float SimpleChopper::GetMinRPM() const
{
    return 0.0f;
}


float SimpleChopper::GetMinGearRPM(int gear ) const
{
    return 0.0f;
}


void SimpleChopper::MatchSpeed(float speed )
{
    
}


float SimpleChopper::GetNOSCapacity() const
{
    return 0.0f;
}


bool SimpleChopper::IsNOSEngaged() const
{
    return false;
}


bool SimpleChopper::HasNOS() const
{
    return false;
}


void SimpleChopper::SetDesiredVelocity(const UMath::Vector3& value)
{
    mDesiredVelocity=value;
}


void SimpleChopper::GetDesiredVelocity(UMath::Vector3& value)
{
    value=mDesiredVelocity;
}


void SimpleChopper::MaxDeceleration(bool value)
{
    mMaxDecelFlag=value;
}


void SimpleChopper::SetDesiredFacingVector(const UMath::Vector3& value)
{
    mDesiredFacingVector=value;
}


void SimpleChopper::GetDesiredFacingVector(UMath::Vector3& value)
{
    value=mDesiredFacingVector;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
SimpleChopper::~SimpleChopper()
{}

void SimpleChopper::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mIrigidBody);
        GetOwner()->PcQueryInterface<ICollisionBody>(&mIrbComplex);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_DAMAGE.GetHash32())
    {
        GetOwner()->PcQueryInterface<IDamageable>(&mIdamage);
    }
}

// Original globals0150DB74/80/8C; native initialized data008F8DCC/D0/D4.
float Max_Chopper_Accel=80.0f;
float Min_Chopper_Accel=30.0f;
float Chopper_Ratio=2.0f;

// Native006B41D0..006B4339. ep is not read in this PC constructor.
#pragma optimize("s", on)
#pragma inline_depth(1)
SimpleChopper::SimpleChopper(const BehaviorParams& bp,const EngineParams& ep )
    : VehicleBehavior(bp,0),ISimpleChopper(bp.fowner),
      mChopperSpecs(GetOwner(),0),mVehicleSpecs(GetOwner(),0),
      mIrigidBody(0),mIrbComplex(0),mIdamage(0)
{
    EnableProfile("SimpleChopper");
    mIrigidBody=GetOwner()->PcQueryInterface<IRigidBody>();
    mIrbComplex=GetOwner()->PcQueryInterface<ICollisionBody>();
    mIdamage=GetOwner()->PcQueryInterface<IDamageable>();
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mLastBodyOffset = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mLastAngVelocity = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mLastAccelVector = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mDesiredVelocity = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mPreviousVelocity = value; }
    { const UMath::Vector3 value = {0.0f,0.0f,0.0f}; mDesiredFacingVector = value; }
    // Native construction leaves mMaxDecelFlag untouched.
}
#pragma inline_depth()
#pragma optimize("", on)

void bBreak();
extern "C" float rsqrt(float);

// Native006B6E10..006B6EA6; the original trivial ep copy is dead in the PC.
Behavior* SimpleChopper::Construct(const BehaviorParams& params)
{
    const Sim::Param* p = &params.fparams;
    const UCrc32 type = EngineParams::TypeName();
    if (p->GetName() != UCrc32(0xA6B47FACu))
        p = 0;
    else if (p->GetType() != type) {
        bBreak();
        p = 0;
    }
    const EngineParams ep=*static_cast<const EngineParams*>(p->GetData());
    return new SimpleChopper(params,ep);
}

// Native006A2030..006A2425, including both local/world transforms and the
// zero-torque ResolveTorque call after returning the desired angular velocity.
void SimpleChopper::SetTorqueToMatchPitchAndRoll(UMath::Vector3& localXZAccel,UMath::Vector3& angVelOut)
{
    mIrigidBody->ConvertWorldToLocal(localXZAccel,false);
    mLastAccelVector.x=static_cast<float>((mLastAccelVector.x)*4.0f);
    mLastAccelVector.y=static_cast<float>((mLastAccelVector.y)*4.0f);
    mLastAccelVector.z=static_cast<float>((mLastAccelVector.z)*4.0f);
    localXZAccel.x=static_cast<float>(((mLastAccelVector.x)+localXZAccel.x)*0.2f);
    localXZAccel.y=static_cast<float>(((mLastAccelVector.y)+localXZAccel.y)*0.2f);
    const float filteredForward=((mLastAccelVector.z)+localXZAccel.z)*0.2f;
    localXZAccel.z=static_cast<float>(filteredForward);
    float pitchAng=static_cast<float>(-((9.0f/Max_Chopper_Accel)*filteredForward*mChopperSpecs.PITCH_ANG()));
    if(localXZAccel.y>0.0f && mIrigidBody->GetSpeed()>15.0f && mIrigidBody->GetLinearVelocity().y>0.0f)
        pitchAng=static_cast<float>((localXZAccel.y)*0.035f+pitchAng);
    if(!(pitchAng<0.1f))pitchAng=0.1f;
    else if(pitchAng< -0.1f)pitchAng=-0.1f;

    UMath::Vector3 idealForwardV;
    mIrigidBody->GetForwardVector(idealForwardV);
    const UMath::Vector3 actualF=idealForwardV;
    idealForwardV.y=static_cast<float>(std::sin((pitchAng)*6.2831854820251465f));
    PcNormalizeUMathVector3Threshold(idealForwardV,idealForwardV);
    UMath::Vector3 totalTorque={
        static_cast<float>((actualF.z)*idealForwardV.y-(actualF.y)*idealForwardV.z),
        static_cast<float>((idealForwardV.z)*actualF.x-(idealForwardV.x)*actualF.z),
        static_cast<float>((actualF.y)*idealForwardV.x-(actualF.x)*idealForwardV.y)
    };
    UMath::Vector3 angVel=mIrigidBody->GetAngularVelocity();
    mIrigidBody->ConvertWorldToLocal(angVel,false);
    angVel.y=0.0f;
    angVel.z=0.0f;
    mIrigidBody->ConvertWorldToLocal(totalTorque,false);
    const float pitchVelocity=-(totalTorque.x)*mChopperSpecs.PITCH_ALIGN_SCALE();
    angVel.x=static_cast<float>(pitchVelocity);
    if(!(pitchVelocity<1.0f))angVel.x=1.0f;
    else if(angVel.x< -1.0f)angVel.x=-1.0f;

    const float rollAngle=-((12.0f/Max_Chopper_Accel)*localXZAccel.x*mChopperSpecs.ROLL_ANG());
    float rollAng=static_cast<float>(rollAngle);
    if(!(rollAngle<0.1f))rollAng=0.1f;
    else if(rollAng< -0.1f)rollAng=-0.1f;
    UMath::Vector3 rightVec;
    mIrigidBody->GetRightVector(rightVec);
    UMath::Vector3 idealRightV=rightVec;
    idealRightV.y=static_cast<float>(std::sin((rollAng)*6.2831854820251465f));
    PcNormalizeUMathVector3Threshold(idealRightV,idealRightV);
    { const UMath::Vector3 value = {
        static_cast<float>((rightVec.z)*idealRightV.y-(rightVec.y)*idealRightV.z),
        static_cast<float>((idealRightV.z)*rightVec.x-(rightVec.z)*idealRightV.x),
        static_cast<float>((rightVec.y)*idealRightV.x-(rightVec.x)*idealRightV.y)
    }; totalTorque = value; }
    mIrigidBody->ConvertWorldToLocal(totalTorque,false);
    const float rollVelocity=-(totalTorque.z)*mChopperSpecs.ROLL_ALIGN_SCALE();
    angVel.z=static_cast<float>(rollVelocity);
    if(!(rollVelocity<1.0f))angVel.z=1.0f;
    else if(angVel.z< -1.0f)angVel.z=-1.0f;
    mIrigidBody->ConvertLocalToWorld(angVel,false);
    angVelOut=angVel;
    mIrigidBody->ResolveTorque(UMath::Vector3::kZero);
}

// Native006A2430..006A299F. Body offset, acceleration/gravity and angular
// filtering retain the native call order and explicit float storage boundaries.
void SimpleChopper::OnTaskSimulate(float dT)
{
    mIrigidBody->ModifyXPos(-mLastBodyOffset.x);
    mIrigidBody->ModifyYPos(-mLastBodyOffset.y);
    mIrigidBody->ModifyZPos(-mLastBodyOffset.z);
    UMath::Vector3 v={0.0f,-mIrigidBody->GetDimension().y,0.0f};
    PcRotateVector3ByMatrix4(v,mIrbComplex->GetMatrix4(),mLastBodyOffset);
    mIrigidBody->ModifyXPos(mLastBodyOffset.x);
    mIrigidBody->ModifyYPos(mLastBodyOffset.y);
    mIrigidBody->ModifyZPos(mLastBodyOffset.z);

    const float desiredSpeed=rsqrt(static_cast<float>(((mDesiredVelocity.x)*mDesiredVelocity.x
        +(mDesiredVelocity.y)*mDesiredVelocity.y)+(mDesiredVelocity.z)*mDesiredVelocity.z));
    const float maxSpeed=mChopperSpecs.MAX_SPEED_MPS();
    if(desiredSpeed>maxSpeed)
    {
        const float speedScale=(maxSpeed)/desiredSpeed;
        mDesiredVelocity.x=static_cast<float>(speedScale*mDesiredVelocity.x);
        mDesiredVelocity.y=static_cast<float>(speedScale*mDesiredVelocity.y);
        mDesiredVelocity.z=static_cast<float>(speedScale*mDesiredVelocity.z);
    }
    const float maximumAcceleration=(mIrigidBody->GetSpeed())*0.6f+Min_Chopper_Accel;
    float maxAccel=static_cast<float>(maximumAcceleration);
    if(maximumAcceleration>Max_Chopper_Accel)maxAccel=Max_Chopper_Accel;
    if(mMaxDecelFlag)maxAccel=Max_Chopper_Accel;
    const UMath::Vector3& currentVelocity=mIrigidBody->GetLinearVelocity();
    const UMath::Vector3 deltaVel={
        static_cast<float>((mDesiredVelocity.x)-currentVelocity.x),
        static_cast<float>((mDesiredVelocity.y)-currentVelocity.y),
        static_cast<float>((mDesiredVelocity.z)-currentVelocity.z)
    };
    const float accelerationMagnitude=(rsqrt(static_cast<float>(
        ((deltaVel.y)*deltaVel.y+(deltaVel.z)*deltaVel.z)
        +(deltaVel.x)*deltaVel.x)))*Chopper_Ratio;
    const float fAccel=static_cast<float>(accelerationMagnitude);
    UMath::Vector3 accelVector;
    if(accelerationMagnitude>1.0f && (fAccel>maxAccel || mMaxDecelFlag))
    {
        const float accelerationScale=(maxAccel)/fAccel;
        { const UMath::Vector3 value = {static_cast<float>(deltaVel.x*accelerationScale),
            static_cast<float>(deltaVel.y*accelerationScale),static_cast<float>(deltaVel.z*accelerationScale)}; accelVector = value; }
    }
    else
        { const UMath::Vector3 value = {static_cast<float>((deltaVel.x)*Chopper_Ratio),
            static_cast<float>((deltaVel.y)*Chopper_Ratio),
            static_cast<float>((deltaVel.z)*Chopper_Ratio)}; accelVector = value; }
    const float mass=mIrigidBody->GetMass();
    UMath::Vector3 totalForce={static_cast<float>((accelVector.x)*mass),
        static_cast<float>((accelVector.y)*mass),
        static_cast<float>((accelVector.z)*mass)};
    float gravity;
    {
        const Attrib::Gen::pvehicle vehicle(GetOwner()->GetAttributes());
        const Attrib::Gen::rigidbodyspecs specs(vehicle.rigidbodyspecs(),0,0);
        gravity=specs.GRAVITY();
    }
    const float RotorUp=(mIrigidBody->GetMass())*gravity;
    totalForce.y=static_cast<float>((totalForce.y)-RotorUp);
    mIrigidBody->ResolveForce(totalForce);

    UMath::Vector3 workingAngVel=UMath::Vector3::kZero;
    if(dT>0.005f)
    {
        const UMath::Vector3& velocity=mIrigidBody->GetLinearVelocity();
        UMath::Vector3 calculatedAccel;
        calculatedAccel.x=static_cast<float>((velocity.x)-mPreviousVelocity.x);
        calculatedAccel.y=static_cast<float>((velocity.y)-mPreviousVelocity.y);
        const float deltaZ=(velocity.z)-mPreviousVelocity.z;
        const float inverseTime=1.0f/dT;
        calculatedAccel.x=static_cast<float>(calculatedAccel.x*inverseTime);
        calculatedAccel.y=static_cast<float>(calculatedAccel.y*inverseTime);
        calculatedAccel.z=static_cast<float>(deltaZ*inverseTime);
        SetTorqueToMatchPitchAndRoll(calculatedAccel,workingAngVel);
    }
    UMath::Vector3 idealForwardV=mDesiredFacingVector;
    UMath::Vector3 actualF;
    mIrigidBody->GetForwardVector(actualF);
    actualF.y=0.0f;
    idealForwardV.y=0.0f;
    PcNormalizeUMathVector3Threshold(idealForwardV,idealForwardV);
    const UMath::Vector3 totalTorque={
        static_cast<float>((actualF.z)*idealForwardV.y-(idealForwardV.z)*actualF.y),
        static_cast<float>((idealForwardV.z)*actualF.x-(actualF.z)*idealForwardV.x),
        static_cast<float>((idealForwardV.x)*actualF.y-(actualF.x)*idealForwardV.y)
    };
    UMath::Vector3 angVel=workingAngVel;
    const float yawVelocity=(totalTorque.y)* -8.0f;
    angVel.y=static_cast<float>(yawVelocity);
    if(!(yawVelocity<1.3f))angVel.y=1.3f;
    else if(angVel.y< -1.3f)angVel.y=-1.3f;
    mLastAngVelocity.x=static_cast<float>((mLastAngVelocity.x)*7.0f);
    mLastAngVelocity.y=static_cast<float>((mLastAngVelocity.y)*7.0f);
    mLastAngVelocity.z=static_cast<float>((mLastAngVelocity.z)*7.0f);
    angVel.x=static_cast<float>(((angVel.x)+mLastAngVelocity.x)*0.125f);
    angVel.y=static_cast<float>(((angVel.y)+mLastAngVelocity.y)*0.125f);
    angVel.z=static_cast<float>(((angVel.z)+mLastAngVelocity.z)*0.125f);
    mIrigidBody->SetAngularVelocity(angVel);
    mLastAngVelocity=angVel;
    mPreviousVelocity=mIrigidBody->GetLinearVelocity();
}

// Original0150DBC8; native CRT008887B0 and storage00937870.
Behavior::Prototype __SimpleChopper(UCrc32("SimpleChopper"),&SimpleChopper::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(SimpleChopper)==0xD4,"PC SimpleChopper allocation geometry");
#endif
