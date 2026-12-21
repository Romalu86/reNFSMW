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
namespace Sim { namespace Collision { void RemoveListener(IListener*); } }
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

// Whole native00420040..00420123, own PS2 OnAccident0073A2C4.
// The speed argument is unused by this native version; camera distance uses position.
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

// Complete PC body; the existing name/native association is provisional R25.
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
    mDefaultPursuitLevelAttrib=new Attrib::Gen::pursuitlevels(0xEEC2271Au,0,0);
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

// Complete driving, pursuit and steering chain; all external operands own relocatable symbols.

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
extern "C" float rsqrt(float);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3&,UMath::Vector3&);
float PcNormalizeUMathVector3InPlace(UMath::Vector3&);
float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
float PcMagnitudeUMathVector3(const UMath::Vector3&);
unsigned int stringhash32(const char*);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3&,const UMath::Vector3*);
namespace AISteer {
void Seperation(UMath::Vector3&,IBody*,IBody*,float,float);
void VehicleSeperation(UMath::Vector3&,IVehicle*,const AIAvoidable::Neighbors&,float,float);
void Ram(UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&);
void Separation(UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&,float);
void SetupCapsule(const IBody*,UMath::Vector3&,UMath::Vector3&,float&);
}
float aAIStoppingDist[2]={3.0f,50.0f};
Table aAIStoppingDistTable(aAIStoppingDist,2,0.0f,80.0f);
#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(AIActionTraffic)==184,"Native complete action extent");
#endif
#if defined(_MSC_VER) && defined(_M_IX86)
struct TrafficDrivingBindings {
    static float __fastcall ComputeSpeed(AIActionTraffic* self,void*,float speed,float dT)
    { return self->ComputeSpeed(speed,dT); }
    static void __fastcall UpdateNavPos(AIActionTraffic* self,void*,float distance)
    { self->UpdateNavPos(distance); }
};
static float ClampTrafficMinimum(float,float);
static float (__fastcall *const TrafficComputeSpeed)(AIActionTraffic*,void*,float,float)=TrafficDrivingBindings::ComputeSpeed;
static_assert(sizeof(TrafficComputeSpeed)==4,"Native direct member call ABI");
static void (__fastcall *const TrafficUpdateNavPos)(AIActionTraffic*,void*,float)=TrafficDrivingBindings::UpdateNavPos;
static_assert(sizeof(TrafficUpdateNavPos)==4,"Native direct member call ABI");
static float (Table::*const TrafficReadTable)(float)=&Table::GetValue;
static_assert(sizeof(TrafficReadTable)==4,"Native direct member call ABI");
static int (WRoadNetwork::*const TrafficCountTrafficLanes)(const WRoadSegment&)=&WRoadNetwork::GetSegmentNumTrafficLanes;
static_assert(sizeof(TrafficCountTrafficLanes)==4,"Native direct member call ABI");
static void (WRoadNav::*const TrafficUpdateOccludedRoadPosition)(bool)=&WRoadNav::UpdateOccludedPosition;
static_assert(sizeof(TrafficUpdateOccludedRoadPosition)==4,"Native direct member call ABI");
static float (WRoadNav::*const TrafficReadRoadCurvature)(const UMath::Vector3&,const UMath::Vector3&)=&WRoadNav::CookieTrailCurvature;
static_assert(sizeof(TrafficReadRoadCurvature)==4,"Native direct member call ABI");
static void (WRoadNav::*const TrafficAdvanceRoadPosition)(float,const UMath::Vector3&,float)=&WRoadNav::IncNavPosition;
static_assert(sizeof(TrafficAdvanceRoadPosition)==4,"Native direct member call ABI");
static const unsigned int TrafficDrivingCoefficient1[1]={0x358637BDu};
static const unsigned int TrafficDrivingCoefficient2[1]={0x41A00000u};
static const unsigned int TrafficDrivingCoefficient3[1]={0x3FCCCCCDu};
static const unsigned int TrafficDrivingCoefficient4[1]={0x3F19999Au};
static const unsigned int TrafficDrivingCoefficient5[1]={0x3F000000u};
static const unsigned int TrafficDrivingCoefficient6[1]={0x00000000u};
static const unsigned int TrafficDrivingCoefficient7[1]={0x3F800000u};
static const unsigned int TrafficDrivingCoefficient8[1]={0x41200000u};
static const unsigned int TrafficDrivingCoefficient9[1]={0x411CCCCDu};
static const unsigned int TrafficDrivingCoefficient10[1]={0x3A03126Fu};
static const unsigned int TrafficDrivingCoefficient11[3]={0x00000000u,0x00000000u,0x00000000u};
static const unsigned int TrafficDrivingCoefficient12[1]={0x00000000u};
static const unsigned int TrafficDrivingCoefficient13[1]={0x00000000u};
static const unsigned int TrafficDrivingCoefficient14[16]={0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u,0x00000000u,0x00000000u,0x00000000u,0x00000000u,0x3F800000u};
#endif






void AIActionTraffic::UpdateNavPos(float lookAheadDistance)
{
    WRoadNav* road_nav=GetAI()->GetDriveToNav();
    const bool pulling_over=nPullOverState!=eNO_PULL_OVER;
    if (!pulling_over) {
        if (!road_nav->HitDeadEnd()) {
            const UMath::Vector3 nav_position=road_nav->GetPosition();
            const UMath::Vector3 position=mRigidBody->GetPosition();
            UMath::Vector3 forward;
            PcNormalizeUMathVector3Threshold(road_nav->GetForwardVector(),forward);
            UMath::Vector3 direction={nav_position.x-position.x,nav_position.y-position.y,nav_position.z-position.z};
            const float distance=PcNormalizeUMathVector3InPlace(direction);
            const float distance_ahead=static_cast<float>((((direction.z)*forward.z+
                (direction.x)*forward.x)+(direction.y)*forward.y)*distance);
            UMath::Vector3 target_direction=UMath::Vector3::kZero;
            AITarget* target=GetAI()->GetTarget();
            if (target && target->IsValid()) {
                const UMath::Vector3 target_position=target->GetPosition();
                { const UMath::Vector3 value = {target_position.x-position.x,target_position.y-position.y,target_position.z-position.z}; target_direction = value; }
                PcNormalizeUMathVector3InPlace(target_direction);
            }
            if (distance_ahead<=lookAheadDistance)
                road_nav->IncNavPosition(lookAheadDistance-distance_ahead,target_direction,lookAheadDistance);
        }
        road_nav->UpdateOccludedPosition(true);
    }
    mNavMatrix=UMath::Matrix4::kIdentity;
    UMath::Vector3 forward=road_nav->GetForwardVector();
    if (PcNormalizeUMathVector3InPlace(forward)>0.000001f) {
        mNavMatrix=Util_GenerateMatrix(forward,0);
        const UMath::Vector3 position=pulling_over?road_nav->GetPosition():road_nav->GetOccludedPosition();
        { const UMath::Vector4 value = {position.x,position.y,position.z,1.0f}; mNavMatrix.v3 = value; }
    }
}

#pragma optimize("y", off)
void AIActionTraffic::Update(float dT)
{
    WRoadNav* road_nav=GetAI()->GetDriveToNav();
    IRigidBody* rigid_body=GetOwner()->GetRigidBody();
    const float speed=rigid_body->GetSpeed();
    float speed_factor=speed/25.0f;
    if (speed_factor<0.0f) speed_factor=0.0f;
    if (speed_factor>1.0f) speed_factor=1.0f;
    if (road_nav->IsOccludedByAvoidable()) speed_factor=1.0f;
    const float distance=speed*dT;
    const float look_ahead=static_cast<float>(rigid_body->GetRadius()+
        ((speed_factor)*20.0f+10.0f)+distance);
    switch(nPullOverState) {
    case eNO_PULL_OVER:
        (void)rigid_body->GetPosition();
        break;
    case ePULLING_OVER: {
        UMath::Vector3 forward;
        PcNormalizeUMathVector3Threshold(road_nav->GetForwardVector(),forward);
        const UMath::Vector3 position=rigid_body->GetPosition();
        const UMath::Vector3 nav_position=road_nav->GetPosition();
        UMath::Vector3 direction={position.x-nav_position.x,position.y-nav_position.y,position.z-nav_position.z};
        PcNormalizeUMathVector3InPlace(direction);
        const long double projection=((forward.z)*direction.z+
            (forward.y)*direction.y)+(forward.x)*direction.x;
        if (-(distance)*0.5f>=projection) nPullOverState=ePULLED_OVER;
        break;
    }
    case ePULLED_OVER:
        (void)rigid_body->GetPosition();
        nPullOverState=eNO_PULL_OVER;
        GetAI()->ResetDriveToNav(SELECT_CURRENT_LANE);
        break;
    }
    UpdateNavPos(look_ahead);
    GetAI()->SetAvoidableRadius(look_ahead);
    const float drive_speed=ComputeSpeed(speed,dT);
    if (road_nav->IsValid()) {
        const UMath::Vector3 target={mNavMatrix.v3.x,mNavMatrix.v3.y,mNavMatrix.v3.z};
        GetAI()->SetDriveTarget(target);
        GetAI()->SetDriveSpeed(drive_speed);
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
    const bool cop=GetVehicle()->GetDriverClass()==DRIVER_COP;
    const unsigned int lanes=WRoadNetwork::Get().GetSegmentNumTrafficLanes(*segment);
    const float nominal_speed=lanes>=4?mTargetSpeedHighway:mTargetSpeedDefault;
    float desired_speed=nominal_speed;
    if (!mFixedSpeed) {
        const float curvature=road_nav->CookieTrailCurvature(mRigidBody->GetPosition(),mRigidBody->GetLinearVelocity());
        const long double lateral_acceleration=(cop?1.600000023841858f:0.6000000238418579f)*
            static_cast<long double>(9.800000190734863f);
        const long double minimum_curvature=lateral_acceleration/((nominal_speed)*nominal_speed);
        const float absolute_curvature=std::fabs(curvature);
        const long double effective_curvature=minimum_curvature>absolute_curvature?minimum_curvature:absolute_curvature;
        const long double corner_speed=std::sqrt(lateral_acceleration/effective_curvature);
        if (nominal_speed>corner_speed) desired_speed=static_cast<float>(corner_speed);
        if (road_nav->HasCookieTrail() && road_nav->IsOccludedByAvoidable() && !road_nav->IsOccludedFromBehind()) {
            float mass=mRigidBody->GetMass();
            if (mIsTractor) mass*=2.0f;
            const float diameter=mRigidBody->GetRadius()*2.0f;
            const float distance=PcDistanceUMathVector3(road_nav->GetApexPosition(),mRigidBody->GetPosition());
            const float clearance=distance>diameter?distance-diameter:0.0f;
            const long double mass_factor=(mass)*0.0005000000237487257f;
            const float stopping_distance=aAIStoppingDistTable.GetValue(static_cast<float>((mass_factor>1.0f?mass_factor:1.0f)*current_speed));
            if (!(clearance>stopping_distance)) {
                const float allowed=static_cast<float>((road_nav->GetOccludingTrailSpeed())/
                    stopping_distance*clearance);
                float lower_clamped=allowed;
                if (lower_clamped<0.0f) lower_clamped=0.0f;
                if (lower_clamped<desired_speed) desired_speed=lower_clamped;
            }
        }
    }
    if (!cop) {
        const long double acceleration_limit=(dT)*2.0f+current_speed;
        if (desired_speed>acceleration_limit) desired_speed=static_cast<float>(acceleration_limit);
    }
    return desired_speed;
}

