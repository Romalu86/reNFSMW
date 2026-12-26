#include "../../Identifiers/Attributes.hpp"
#include "../../Physics/Behavior.h"
#include "../../Sim/Simulation.h"
namespace VehicleClass { extern const UCrc32 TRACTOR,TRAILER; }
#include "../AIAction.h"
#include "../AITarget.h"
#include "../../Debug/Debugable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../misc/Hermes.h"
#include "../../generated/attribsys/classes/pursuitlevels.h"
namespace Sim { namespace Collision { void RemoveListener(IListener* listener); } }
class IArticulatedVehicle; class IEngine; class ICheater;
class MSetTrafficSpeed; class MJackKnife;
namespace Attrib { namespace Gen { class pursuitlevels; } }

class AIActionTraffic : public AIAction, public Debugable, public Sim::Collision::IListener {
    friend struct TrafficDrivingBindings;
  public:
    enum eAccident {
        ACCIDENT_NONE = 0,
        ACCIDENT_INPROGRESS = 1,
        ACCIDENT_OVER = 2,
    };
    enum PullOverState {
        eNO_PULL_OVER = 0,
        ePULLING_OVER = 1,
        ePULLED_OVER = 2,
    };

    AIActionTraffic(AIActionParams *params, float score);
    ~AIActionTraffic();

    static AIAction *Construct(AIActionParams *params);

    bool CanBeAttempted(float dT);
    void BeginAction(float dT);
    bool IsFinished();
    void FinishAction(float dT);
    void Update(float dT);
    void OnBehaviorChange(const UCrc32 &mechanic);

    void OnCollision(const Sim::Collision::Info &cinfo);

    virtual void OnDebugDraw();

  private:
    void OnAccident(HSIMABLE hobject, const UMath::Vector3 &speed, const UMath::Vector3 &position);
    float ComputeSpeed(float current_speed, float dT);
    void UpdateNavPos(float lookAheadDistance);
    void MessageSetSpeed(const MSetTrafficSpeed &message);
    bool ShouldPullOver(const UMath::Vector3 &my_position, WRoadNav *road_nav);

    bool mStopSign;
    bool mClearIntersection;
    bool mFixedSpeed;
    float mTargetSpeedDefault;
    float mTargetSpeedHighway;
    bool mIsTractor;
    IRigidBody *mRigidBody;
    IInput *mInput;
    Hermes::HHANDLER mSetSpeedHandler;
    Attrib::Gen::pursuitlevels *mDefaultPursuitLevelAttrib;
    UMath::Matrix4 mNavMatrix;
    eAccident mAccident;
    float mAccidentTimer;
    PullOverState nPullOverState;
};

void AIActionTraffic::FinishAction(float dT )
{

}

void AIActionTraffic::OnDebugDraw()
{

}

AIAction* AIActionTraffic::Construct(AIActionParams* params)
{
    return new AIActionTraffic(params, 0.1f);
}

AIAction::Prototype _AIActionTraffic(UCrc32("AIActionTraffic"), AIActionTraffic::Construct);

bool AIActionTraffic::IsFinished()
{
    if (GetAI() && GetAI()->GetPursuit() && GetAI()->GetPursuit()->IsPerpInSight())
        return true;
    return false;
}

#include "../../Generated/Messages/MSetTrafficSpeed.h"

void AIActionTraffic::MessageSetSpeed(const MSetTrafficSpeed& message)
{
    if (GetVehicle() && message.GetID() == GetVehicle()->GetSimable()->GetWorldID()) {
        mTargetSpeedDefault = static_cast<float>(static_cast<float>(message.GetSpeedDefault()) * 0.447030007839202880859375f);
        mTargetSpeedHighway = static_cast<float>(static_cast<float>(message.GetSpeedHighway()) * 0.447030007839202880859375f);
        mFixedSpeed = message.GetFixSpeed() != 0;
    }
}

AIActionTraffic::~AIActionTraffic()
{
    Sim::Collision::RemoveListener(this);
    if(mSetSpeedHandler) {
        Hermes::Handler::Destroy(mSetSpeedHandler);
        mSetSpeedHandler=0;
    }
    delete mDefaultPursuitLevelAttrib;
}

void AIActionTraffic::OnAccident(HSIMABLE hobject,const UMath::Vector3& speed ,
    const UMath::Vector3& position)
{
    if(hobject==GetOwner()->GetInstanceHandle()) return;
    if(Sim::DistanceToCamera(position)>80.0f) return;
    if(!hobject) return;
    ISimable* object=ISimable::FindInstance(hobject);
    if(!object) return;
    IVehicle* vehicle;
    object->PcQueryInterface(&vehicle);
    if(!vehicle) return;
    if(vehicle->GetAbsoluteSpeed()<2.235150098800659f && mAccident==ACCIDENT_OVER) return;
    const int driver=static_cast<int>(vehicle->GetDriverClass());
    if(driver!=0 && (driver<=1 || driver>3)) return;
    if(mIsTractor) {
        mAccident=ACCIDENT_OVER;
        mAccidentTimer=0.0f;
    } else {
        mAccident=ACCIDENT_INPROGRESS;
        mAccidentTimer=3.0f;
    }
}

#include "../../Sim/SimTypes.h"

void AIActionTraffic::OnCollision(const Sim::Collision::Info& cinfo)
{
    if(GetVehicle()->GetDriverClass()==DRIVER_COP) return;
    if(cinfo.type==Sim::Collision::Info::OBJECT)
    {
        OnAccident(cinfo.objA,cinfo.closingVel,cinfo.position);
        OnAccident(cinfo.objB,cinfo.closingVel,cinfo.position);
    }
}

#include "../../world/WRoadNetwork.h"

void AIActionTraffic::BeginAction(float dT )
{
    GetAI()->GetDriveToNav()->SetNavType(WRoadNav::kTypeTraffic);
    GetAI()->GetDriveToNav()->SetLaneType(WRoadNav::kLaneTraffic);
    GetAI()->ResetDriveToNav(SELECT_VALID_LANE);
    mAccident=ACCIDENT_NONE;
    mAccidentTimer=0.0f;
    UpdateNavPos(30.0f);
    if(!(GetAI()->GetLastSpawnTime()<=0.0f)&&GetAI()&&GetAI()->GetPursuit()
        &&!GetAI()->GetPursuit()->IsPerpInSight())
    {
        Attrib::Gen::pursuitlevels* attrib=mDefaultPursuitLevelAttrib;
        mTargetSpeedDefault=attrib->SearchModeCityMPH()*0.4470300078392029f;
        mTargetSpeedHighway=attrib->SearchModeHwyMPH()*0.4470300078392029f;
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IRigidBody.h"
void AIActionTraffic::OnBehaviorChange(const UCrc32& mechanic)
{
    const unsigned int key=mechanic.GetValue();
    if(key==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
    {
        GetOwner()->PcQueryInterface<IRigidBody>(&mRigidBody);
    }
    else if(key==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mInput);
    }
}

#include "../../Sim/Simulation.h"

AIActionTraffic::AIActionTraffic(AIActionParams* params,float score)
    : AIAction(params,score),mStopSign(false),mClearIntersection(false),mFixedSpeed(false),
      mNavMatrix(UMath::Matrix4::kIdentity),mAccident(ACCIDENT_NONE),mAccidentTimer(0.0f)
{
    mIsTractor=GetVehicle()->GetVehicleClass().GetValue()==VehicleClass::TRACTOR.GetValue();
    Sim::Collision::AddListener(this,GetOwner(),"AIActionTraffic");
    mRigidBody=params->mOwner->GetRigidBody();
    mInput=params->mOwner->PcQueryInterface<IInput>();
    mTargetSpeedDefault=15.646050453186035f;
    mTargetSpeedHighway=24.586650848388672f;
    const unsigned int worldID=GetVehicle()->GetSimable()->GetWorldID();
    mSetSpeedHandler=Hermes::Handler::PcCreateMember<MSetTrafficSpeed>(
        this,&AIActionTraffic::MessageSetSpeed,UCrc32("AIAction"),worldID);
    mDefaultPursuitLevelAttrib=new Attrib::Gen::pursuitlevels(ATTR_COLLECTION_DEFAULT_COLLECTION,0,0);
    nPullOverState=eNO_PULL_OVER;
}

bool AIActionTraffic::CanBeAttempted(float dT )
{
    if(!mRigidBody||!GetAI()||!GetVehicle()||!mInput) return false;
    if(GetAI()->GetPursuit()) return !GetAI()->GetPursuit()->IsPerpInSight();
    WRoadNav test_nav;
    UMath::Vector3 forwardVector;
    mRigidBody->GetForwardVector(forwardVector);
    test_nav.SetNavType(WRoadNav::kTypeTraffic);
    test_nav.SetLaneType(WRoadNav::kLaneTraffic);
    test_nav.InitAtPoint(mRigidBody->GetPosition(),forwardVector,true,1.0f);
    return test_nav.IsValid();
}

#include "../../world/WRoadNetwork.h"
#include "../../world/WCollisionMgr.h"
#include "../../world/WWorldMath.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../Generated/attribsys/classes/pursuitlevels.h"
#include "../AIAction.h"
#include "../../Main/Event.h"
#include <new>
#include "../../interfaces/simentities/IPlayer.h"
#include "../AIAvoidable.h"
#include "../../Misc/Table.hpp"
#include "../../../bware/inc/bMath.hpp"
extern "C" float rsqrt(float x);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source,UMath::Vector3& destination);
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
float PcDistanceUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second);
float PcMagnitudeUMathVector3(const UMath::Vector3& vector);
unsigned int stringhash32(const char* k);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3& vec,const UMath::Vector3* InUp);
namespace AISteer {
void Seperation(UMath::Vector3& separation,IBody* my_body,IBody* target_body,float absolute,float relative);
void VehicleSeperation(UMath::Vector3& separation,IVehicle* myvehicle,const AIAvoidable::Neighbors& avoidList,float absolute,float relative);
void Ram(UMath::Vector3& result,const UMath::Vector3& myPos,float mySpeed,const UMath::Vector3& targetPos,const UMath::Vector3& targetVelocity);
void Separation(UMath::Vector3& result,const UMath::Vector3& myHead,const UMath::Vector3& myTail,float myRadius,const UMath::Vector3& otherHead,const UMath::Vector3& otherTail,float otherRadius);
void SetupCapsule(const IBody* body,UMath::Vector3& head,UMath::Vector3& tail,float& radius);
}
float aAIStoppingDist[2]={3.0f,50.0f};
Table aAIStoppingDistTable(aAIStoppingDist,2,0.0f,80.0f);

#if defined(_MSC_VER) && defined(_M_IX86)
struct TrafficDrivingBindings {
    static float __fastcall ComputeSpeed(AIActionTraffic* self,void* unusedContext,float speed,float dT)
    { return self->ComputeSpeed(speed,dT); }
    static void __fastcall UpdateNavPos(AIActionTraffic* self,void* unusedContext,float distance)
    { self->UpdateNavPos(distance); }
};
static float ClampTrafficMinimum(float value,float minimum);
static float (__fastcall *const TrafficComputeSpeed)(AIActionTraffic*,void*,float,float)=TrafficDrivingBindings::ComputeSpeed;

static void (__fastcall *const TrafficUpdateNavPos)(AIActionTraffic*,void*,float)=TrafficDrivingBindings::UpdateNavPos;

static float (Table::*const TrafficReadTable)(float)=&Table::GetValue;

static int (WRoadNetwork::*const TrafficCountTrafficLanes)(const WRoadSegment&)=&WRoadNetwork::GetSegmentNumTrafficLanes;

static void (WRoadNav::*const TrafficUpdateOccludedRoadPosition)(bool)=&WRoadNav::UpdateOccludedPosition;

static float (WRoadNav::*const TrafficReadRoadCurvature)(const UMath::Vector3&,const UMath::Vector3&)=&WRoadNav::CookieTrailCurvature;

static void (WRoadNav::*const TrafficAdvanceRoadPosition)(float,const UMath::Vector3&,float)=&WRoadNav::IncNavPosition;

static const unsigned int TrafficNavDirectionEpsilonBits[1]={0x358637BDu};
static const unsigned int TrafficLookAheadSpeedScaleBits[1]={0x41A00000u};
static const unsigned int TrafficCopCorneringLimitInGBits[1]={0x3FCCCCCDu};
static const unsigned int TrafficCivilianCorneringLimitInGBits[1]={0x3F19999Au};
static const unsigned int TrafficPullOverDistanceScaleBits[1]={0x3F000000u};
static const unsigned int TrafficDrivingZeroBits[1]={0x00000000u};
static const unsigned int TrafficDrivingUnitBits[1]={0x3F800000u};
static const unsigned int TrafficBaseLookAheadDistanceBits[1]={0x41200000u};
static const unsigned int TrafficGravityAccelerationBits[1]={0x411CCCCDu};
static const unsigned int TrafficStoppingMassScaleBits[1]={0x3A03126Fu};
static const unsigned int TrafficTargetDirectionZeroVectorBits[3]={0x00000000u,0x00000000u,0x00000000u};
static const unsigned int TrafficTargetDirectionZeroYBits[1]={0x00000000u};
static const unsigned int TrafficTargetDirectionZeroZBits[1]={0x00000000u};
static const unsigned int TrafficNavIdentityMatrixBits[16]={0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u};
#endif

void AIActionTraffic::UpdateNavPos(float lookAheadDistance)
{
    WRoadNav* nav_point=GetAI()->GetDriveToNav();
    const bool pull_over=nPullOverState!=eNO_PULL_OVER;
    if (!pull_over) {
        if (!nav_point->HitDeadEnd()) {
            const UMath::Vector3 navPos=nav_point->GetPosition();
            const UMath::Vector3 carPosition=mRigidBody->GetPosition();
            UMath::Vector3 navForwardVector;
            PcNormalizeUMathVector3Threshold(nav_point->GetForwardVector(),navForwardVector);
            UMath::Vector3 carToNav={navPos.x-carPosition.x,navPos.y-carPosition.y,navPos.z-carPosition.z};
            const float distance=PcNormalizeUMathVector3InPlace(carToNav);
            const float distance_ahead=static_cast<float>((((carToNav.z)*navForwardVector.z+
                (carToNav.x)*navForwardVector.x)+(carToNav.y)*navForwardVector.y)*distance);
            UMath::Vector3 targetVec=UMath::Vector3::kZero;
            AITarget* aitarget=GetAI()->GetTarget();
            if (aitarget && aitarget->IsValid()) {
                const UMath::Vector3 targetPos=aitarget->GetPosition();
                { const UMath::Vector3 targetDisplacement = {targetPos.x-carPosition.x,targetPos.y-carPosition.y,targetPos.z-carPosition.z}; targetVec = targetDisplacement; }
                PcNormalizeUMathVector3InPlace(targetVec);
            }
            if (distance_ahead<=lookAheadDistance)
                nav_point->IncNavPosition(lookAheadDistance-distance_ahead,targetVec,lookAheadDistance);
        }
        nav_point->UpdateOccludedPosition(true);
    }
    mNavMatrix=UMath::Matrix4::kIdentity;
    UMath::Vector3 nav_direction=nav_point->GetForwardVector();
    if (PcNormalizeUMathVector3InPlace(nav_direction)>0.000001f) {
        mNavMatrix=Util_GenerateMatrix(nav_direction,0);
        const UMath::Vector3 position=pull_over?nav_point->GetPosition():nav_point->GetOccludedPosition();
        { const UMath::Vector4 navTranslation = {position.x,position.y,position.z,1.0f}; mNavMatrix.v3 = navTranslation; }
    }
}

#pragma optimize("y", off)
void AIActionTraffic::Update(float dT)
{
    WRoadNav* road_nav=GetAI()->GetDriveToNav();
    IRigidBody* rigid_body=GetOwner()->GetRigidBody();
    const float current_speed=rigid_body->GetSpeed();
    float speed_factor=current_speed/25.0f;
    if (speed_factor<0.0f) speed_factor=0.0f;
    if (speed_factor>1.0f) speed_factor=1.0f;
    if (road_nav->IsOccludedByAvoidable()) speed_factor=1.0f;
    const float distance=current_speed*dT;
    const float lookAheadDistance=static_cast<float>(rigid_body->GetRadius()+
        ((speed_factor)*20.0f+10.0f)+distance);
    switch(nPullOverState) {
    case eNO_PULL_OVER:
        (void)rigid_body->GetPosition();
        break;
    case ePULLING_OVER: {
        UMath::Vector3 nav_forward;
        PcNormalizeUMathVector3Threshold(road_nav->GetForwardVector(),nav_forward);
        const UMath::Vector3 position=rigid_body->GetPosition();
        const UMath::Vector3 nav_position=road_nav->GetPosition();
        UMath::Vector3 nav_to_car={position.x-nav_position.x,position.y-nav_position.y,position.z-nav_position.z};
        PcNormalizeUMathVector3InPlace(nav_to_car);
        const long double projection=((nav_forward.z)*nav_to_car.z+
            (nav_forward.y)*nav_to_car.y)+(nav_forward.x)*nav_to_car.x;
        if (-(distance)*0.5f>=projection) nPullOverState=ePULLED_OVER;
        break;
    }
    case ePULLED_OVER:
        (void)rigid_body->GetPosition();
        nPullOverState=eNO_PULL_OVER;
        GetAI()->ResetDriveToNav(SELECT_CURRENT_LANE);
        break;
    }
    UpdateNavPos(lookAheadDistance);
    GetAI()->SetAvoidableRadius(lookAheadDistance);
    const float desired_speed=ComputeSpeed(current_speed,dT);
    if (road_nav->IsValid()) {
        const UMath::Vector3 target={mNavMatrix.v3.x,mNavMatrix.v3.y,mNavMatrix.v3.z};
        GetAI()->SetDriveTarget(target);
        GetAI()->SetDriveSpeed(desired_speed);
    } else GetAI()->SetDriveSpeed(0.0f);
    if (mAccident==ACCIDENT_INPROGRESS) {
        mAccidentTimer-=1.0f;
        if (mAccidentTimer<=0.0f) { mAccident=ACCIDENT_OVER;mAccidentTimer=0.0f; }
        if (mInput) {
            mInput->SetControlGas(0.0f);
            mInput->SetControlBrake(0.0f);
            mInput->SetControlHandBrake(0.0f);
            if (!mIsTractor) mInput->SetControlSteering(1.0f);
        }
    } else if (mAccident==ACCIDENT_OVER) {
        if (mInput) {
            mInput->SetControlGas(0.0f);
            mInput->SetControlBrake(1.0f);
            if (!mIsTractor) mInput->SetControlSteering(1.0f);
        }
    } else GetAI()->DoDriving(3);
}
#pragma optimize("", on)

#include <cmath>

float AIActionTraffic::ComputeSpeed(float current_speed,float dT)
{
    WRoadNav* road_nav=GetAI()->GetDriveToNav();
    if (road_nav->HitDeadEnd()) return 0.0f;
    road_nav=GetAI()->GetDriveToNav();
    const WRoadSegment* segment=road_nav->GetSegment();
    const bool is_cop=GetVehicle()->GetDriverClass()==DRIVER_COP;
    const unsigned int lanes=WRoadNetwork::Get().GetSegmentNumTrafficLanes(*segment);
    const float nominal_speed=lanes>=4?mTargetSpeedHighway:mTargetSpeedDefault;
    float desired_speed=nominal_speed;
    if (!mFixedSpeed) {
        const float curvature=road_nav->CookieTrailCurvature(mRigidBody->GetPosition(),mRigidBody->GetLinearVelocity());
        const long double lateral_acceleration=(is_cop?1.600000023841858f:0.6000000238418579f)*
            static_cast<long double>(9.800000190734863f);
        const long double minimum_curvature=lateral_acceleration/((nominal_speed)*nominal_speed);
        const float absolute_curvature=std::fabs(curvature);
        const long double effective_curvature=minimum_curvature>absolute_curvature?minimum_curvature:absolute_curvature;
        const long double corner_speed=std::sqrt(lateral_acceleration/effective_curvature);
        if (nominal_speed>corner_speed) desired_speed=static_cast<float>(corner_speed);
        if (road_nav->HasCookieTrail() && road_nav->IsOccludedByAvoidable() && !road_nav->IsOccludedFromBehind()) {
            float mass=mRigidBody->GetMass();
            if (mIsTractor) mass*=2.0f;
            const float my_length=mRigidBody->GetRadius()*2.0f;
            const float distance=PcDistanceUMathVector3(road_nav->GetApexPosition(),mRigidBody->GetPosition());
            const float clearance=distance>my_length?distance-my_length:0.0f;
            const long double mass_factor=(mass)*0.0005000000237487257f;
            const float stopping_distance=aAIStoppingDistTable.GetValue(static_cast<float>((mass_factor>1.0f?mass_factor:1.0f)*current_speed));
            if (!(clearance>stopping_distance)) {
                const float speedFromClearance=static_cast<float>((road_nav->GetOccludingTrailSpeed())/
                    stopping_distance*clearance);
                float nonnegativeSpeed=speedFromClearance;
                if (nonnegativeSpeed<0.0f) nonnegativeSpeed=0.0f;
                if (nonnegativeSpeed<desired_speed) desired_speed=nonnegativeSpeed;
            }
        }
    }
    if (!is_cop) {
        const long double acceleration_limit=(dT)*2.0f+current_speed;
        if (desired_speed>acceleration_limit) desired_speed=static_cast<float>(acceleration_limit);
    }
    return desired_speed;
}
