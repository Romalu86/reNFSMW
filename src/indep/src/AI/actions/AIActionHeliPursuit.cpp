#include "../../interfaces/simentities/IPlayer.h"
#include "../AIAction.h"
#include "../../Sim/Simulation.h"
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
class IArticulatedVehicle; class IEngine; class ICheater;
class MSetTrafficSpeed; class MJackKnife;
namespace Attrib { namespace Gen { class pursuitlevels; } }

class AIActionHeliPursuit : public AIAction, public Debugable, public Sim::Collision::IListener {
  public:
    enum kPursuitMode {
        kStraight_Line = 0,
        kSearch_Pattern = 1,
        kSkid_Hit_Approach = 2,
        kSkid_Hit_Strike = 3,
    };

    AIActionHeliPursuit(AIActionParams *params, float score);

    ~AIActionHeliPursuit() ;

    static AIAction *Construct(AIActionParams *params);

    bool CanBeAttempted(float dT) ;
    bool IsFinished();
    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);

    void OnBehaviorChange(const UCrc32 &mechanic) ;

    virtual void OnDebugDraw();

    void OnCollision(const Sim::Collision::Info &cinfo);

  protected:
    bool ShouldRestartWhenFinished() ;

  private:
    float UpdateNavPos(float lookAheadDistance);
    void StraightLinePursuit();
    void SkidHitPursuit();
    void FollowRoadPursuit();
    void SearchForPerp();
    void SetNextPerpSearchDest();
    void StartPathToPlayerCar();

    WRoadNav *GetPursuitNav() ;

    IVehicleAI *mIVehicleAI;
    IVehicle *mIVehicle;
    IRigidBody *mIRigidBody;
    IAIHelicopter *mIAIHelicopter;
    IPursuitAI *mIPursuitAI;
    float mPursuitTime;
    float mSkidKnockTimer;
    float mPathTime;
    bool mBuildingPath;
    float mSearchPatternAngle;
    UMath::Vector3 mSearchDestPoint;
    IRigidBody *mPlayerRigidBody;
    UMath::Vector3 mPlayerPosition;
    UMath::Vector3 mSkidHitOffset;
    int mCollisionAbort;
    float mPlayerSpeed;
    kPursuitMode mPursuitMode;
};

AIActionHeliPursuit::~AIActionHeliPursuit()
{
    Sim::Collision::RemoveListener(this);
}

bool AIActionHeliPursuit::CanBeAttempted(float dT )
{
    return true;
}

void AIActionHeliPursuit::OnBehaviorChange(const UCrc32& mechanic )
{

}

bool AIActionHeliPursuit::ShouldRestartWhenFinished()
{
    return true;
}

void AIActionHeliPursuit::OnDebugDraw()
{

}

AIAction* AIActionHeliPursuit::Construct(AIActionParams* params)
{
    return new AIActionHeliPursuit(params, 0.0f);
}

AIAction::Prototype _AIActionHeliPursuit(UCrc32("AIActionHeliPursuit"), AIActionHeliPursuit::Construct);

bool AIActionHeliPursuit::IsFinished()
{
    if (mPursuitTime > 10.0f) return true;
    return false;
}

void AIActionHeliPursuit::FinishAction(float dT )
{
    mPursuitTime = 0.0f;
    mSkidKnockTimer = 0.0f;
}

void AIActionHeliPursuit::BeginAction(float dT )
{
    StartPathToPlayerCar();
}

void AIActionHeliPursuit::StartPathToPlayerCar()
{
    IRigidBody* playerRigidBody = IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
    UMath::Vector3 seekPosition = playerRigidBody->GetPosition();
    mIAIHelicopter->StartPathToPoint(seekPosition);
    mPathTime = mPursuitTime;
    mBuildingPath = true;
}

#include "../../Sim/SimTypes.h"
#include "../../interfaces/simables/ISimable.h"

extern "C" float rsqrt(float x);

extern bool bIgnoreHeliSheet;
bool NeverIgnoreHeliSheet=true;

void AIActionHeliPursuit::OnCollision(const Sim::Collision::Info& cinfo)
{
    if(!(mSkidKnockTimer>0.0f)) return;
    if(cinfo.type==Sim::Collision::Info::GROUND)
        mCollisionAbort=static_cast<int>(static_cast<unsigned int>(mCollisionAbort)+2u);
    else if(cinfo.type==Sim::Collision::Info::OBJECT)
    {
        ISimable* obja=ISimable::FindInstance(cinfo.objA);
        if(obja&&obja->IsPlayer())
            mCollisionAbort=static_cast<int>(static_cast<unsigned int>(mCollisionAbort)+5u);
        else
        {
            ISimable* objb=ISimable::FindInstance(cinfo.objB);
            if(objb&&objb->IsPlayer())
                mCollisionAbort=static_cast<int>(static_cast<unsigned int>(mCollisionAbort)+5u);
        }
    }
    if(mCollisionAbort>20) mSkidKnockTimer=0.0f;
}

void AIActionHeliPursuit::SearchForPerp()
{
    UMath::Vector3 position=mIRigidBody->GetPosition();
    const long double dz=static_cast<float>(position.z)-mSearchDestPoint.z;
    const long double dx=static_cast<float>(position.x)-mSearchDestPoint.x;
    const float distanceSquared=static_cast<float>(dx*dx+dz*dz);
    if(rsqrt(distanceSquared)<30.0f) SetNextPerpSearchDest();
    mIVehicleAI->SetDriveSpeed(70.0f);
    UMath::Vector3 velocity=mIRigidBody->GetLinearVelocity();
    mIAIHelicopter->SetDestinationVelocity(velocity);
    mIVehicleAI->SetDriveTarget(mSearchDestPoint);
    mIAIHelicopter->SetLookAtPosition(mSearchDestPoint);
    mIVehicleAI->DoDriving(7);
}

void AIActionHeliPursuit::Update(float dT)
{
    mPursuitTime=dT+mPursuitTime;
    mSkidKnockTimer=mSkidKnockTimer-dT;
    if(mCollisionAbort)
        mCollisionAbort=static_cast<int>(static_cast<unsigned int>(mCollisionAbort)-1u);
    mPlayerRigidBody=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
    mPlayerPosition=mPlayerRigidBody->GetPosition();
    mPlayerSpeed=mPlayerRigidBody->GetSpeed();
    IPursuit* pursuit=mIVehicleAI->GetPursuit();
    if(pursuit&&!pursuit->IsPerpInSight())
    {
        if(mPursuitMode!=kSearch_Pattern)
        {
            SetNextPerpSearchDest();
            mPursuitMode=kSearch_Pattern;
        }
    }
    else if(mPursuitMode==kSearch_Pattern) mPursuitMode=kStraight_Line;
    bIgnoreHeliSheet=false;
    switch(mPursuitMode)
    {
    case kStraight_Line: StraightLinePursuit(); break;
    case kSearch_Pattern: SearchForPerp(); break;
    case kSkid_Hit_Approach:
    case kSkid_Hit_Strike:
        if(!NeverIgnoreHeliSheet) bIgnoreHeliSheet=true;
        SkidHitPursuit();
        break;
    default: break;
    }
}

#include "../../interfaces/simables/ISimable.h"
#include "../../Sim/Simulation.h"

AIActionHeliPursuit::AIActionHeliPursuit(AIActionParams* params,float score)
    : AIAction(params,score),mPursuitTime(0.0f),mSkidKnockTimer(0.0f),mPathTime(0.0f),
      mBuildingPath(false),mSearchPatternAngle(0.0f),mSearchDestPoint(UMath::Vector3::kZero),
      mCollisionAbort(0),mPlayerSpeed(0.0f),mPursuitMode(kStraight_Line)
{
    params->mOwner->PcQueryInterface<IVehicleAI>(&mIVehicleAI);
    params->mOwner->PcQueryInterface<IPursuitAI>(&mIPursuitAI);
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<IAIHelicopter>(&mIAIHelicopter);
    mIRigidBody=params->mOwner->GetRigidBody();
    Sim::Collision::AddListener(this,mIRigidBody,"AIActionHeliPursuit");
}

#include "../../Sim/Simulation.h"
#include "../../Math/SimRandom.h"
#include "../../generated/attribsys/classes/pursuitlevels.h"
#include <cmath>

void AIActionHeliPursuit::SetNextPerpSearchDest()
{
    IPursuit* pursuit=mIVehicleAI->GetPursuit();
    if(!pursuit) return;
    const UMath::Vector3& lastKnown=pursuit->GetLastKnownLocation();
    ISimable* simable=mIVehicleAI->GetTarget()->GetSimable();
    IPerpetrator* perpetrator=simable?simable->PcQueryInterface<IPerpetrator>():0;
    Attrib::Gen::pursuitlevels* attrib=perpetrator->GetPursuitLevelAttrib();
    if(!attrib) return;
    const float radius=attrib->SearchModeRoadblockRadius();
    const float magnitude=Sim::GetRandom()._SimRandom_FloatRange(radius*0.699999988079071f)+
        radius*0.20000000298023224f;
    const long double next=static_cast<long double>(mSearchPatternAngle)+0.125f;
    mSearchPatternAngle=static_cast<float>(next);
    if(next>=1.0f) mSearchPatternAngle=static_cast<float>(next-1.0f);
    const long double angle=static_cast<long double>(mSearchPatternAngle)*6.2831854820251465f;
    const long double cosine=std::cos(angle);
    const long double sine=std::sin(angle);
    mSearchDestPoint.y=0.0f;
    mSearchDestPoint.x=static_cast<float>(cosine*magnitude-sine*0.0f);
    mSearchDestPoint.z=static_cast<float>(cosine*0.0f+sine*magnitude);
    mSearchDestPoint.x=lastKnown.x+mSearchDestPoint.x;
    mSearchDestPoint.y=mSearchDestPoint.y+lastKnown.y;
    mSearchDestPoint.z=mSearchDestPoint.z+lastKnown.z;
    mIAIHelicopter->FilterHeliAltitude(mSearchDestPoint);
    mSearchDestPoint.y+=5.0f;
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
class SoundAI;
SoundAI* __cdecl ReadCurrentSoundAI();
namespace AISteer {
void Seperation(UMath::Vector3& separation,IBody* my_body,IBody* target_body,float absolute,float relative);
void VehicleSeperation(UMath::Vector3& separation,IVehicle* myvehicle,const AIAvoidable::Neighbors& avoidList,float absolute,float relative);
void Ram(UMath::Vector3& result,const UMath::Vector3& myPos,float mySpeed,const UMath::Vector3& targetPos,const UMath::Vector3& targetVelocity);
void Separation(UMath::Vector3& result,const UMath::Vector3& myHead,const UMath::Vector3& myTail,float myRadius,const UMath::Vector3& otherHead,const UMath::Vector3& otherTail,float otherRadius);
void SetupCapsule(const IBody* body,UMath::Vector3& head,UMath::Vector3& tail,float& radius);
}
#if defined(_MSC_VER) && defined(_M_IX86)

static unsigned int (*const HeliRandomDistance)(int)=static_cast<unsigned int (*)(int)>(&bRandom);
static const unsigned int HeliCatchUpDistanceBits[1]={0x43960000u};
static const unsigned int HeliApproachSpeedBits[1]={0x41A00000u};
static const unsigned int HeliNearDistanceAndApproachLiftBits[1]={0x40400000u};
static const unsigned int HeliBaseLeadAndCruiseSpeedBits[1]={0x41F00000u};
static const unsigned int HeliNegativeClosingSpeedScaleBits[1]={0x3F000000u};
static const unsigned int HeliSkidEntryHeightLimitBits[1]={0x41500000u};
static const unsigned int HeliSkidApproachLeadTimeBits[1]={0x3E6B851Fu};
static const unsigned int HeliMaxLeadDistanceBits[1]={0x42340000u};
static const unsigned int HeliPursuitZeroBits[1]={0x00000000u};
static const unsigned int HeliSkidHeightAndTimeThresholdBits[1]={0x40000000u};
static const unsigned int HeliSkidEntryMinDistanceAndLookAtRangeBits[1]={0x40A00000u};
static const unsigned int HeliApproachRangeAndLookAtSpeedBits[1]={0x41700000u};
static const unsigned int HeliSkidCooldownTimerThresholdBits[1]={0xC0A00000u};
static const unsigned int HeliCatchUpSpeedBits[1]={0x42480000u};
static const unsigned int HeliSkidStrikeTriggerDistanceBits[1]={0x40800000u};
static const unsigned int HeliHighChaseHeightBits[1]={0x41400000u};
static const unsigned int HeliLowChaseHeightAndRightOffsetBits[1]={0x40C00000u};
static const unsigned int HeliLowChaseDistanceLimitBits[1]={0x425C0000u};
static const unsigned int HeliSkidLeadScaleBits[1]={0x3F400000u};
static const unsigned int HeliLeadTimeAndStrikeHeightBits[1]={0x3ECCCCCDu};
static const unsigned int HeliSkidEntryMinDirectionDotBits[1]={0x3F34FDF4u};
static const unsigned int HeliSkidEntryMaxDistanceBits[1]={0x420C0000u};
static const unsigned int HeliSkidRearAbortDistanceSquaredBits[1]={0x43100000u};
static const unsigned int HeliSkidFrontAbortDistanceSquaredBits[1]={0x44C80000u};
static const unsigned int HeliSkidStrikeOffsetScaleBits[1]={0xBF000000u};
static const unsigned int HeliSkidStrikeLeadTimeBits[1]={0x3DBC6A7Fu};
static const unsigned int HeliSkidStrikeMinLateralOffsetBits[1]={0x3FF33333u};
static const unsigned int HeliSkidApproachHeightBits[1]={0x3FE66666u};
static const unsigned int HeliSkidApproachLeftOffsetBits[1]={0xC0C00000u};
static const unsigned int HeliSkidOffsetZeroVectorBits[3]={0x00000000u,0x00000000u,0x00000000u};
static const unsigned int HeliSkidOffsetZeroYBits[1]={0x00000000u};
static const unsigned int HeliSkidOffsetZeroZBits[1]={0x00000000u};
#endif

#include "../../speech/SoundAI.h"

void AIActionHeliPursuit::StraightLinePursuit()
{
    const UMath::Vector3 myPosition=mIRigidBody->GetPosition();
    UMath::Vector3 perpUnitVel;
    perpUnitVel=mPlayerRigidBody->GetLinearVelocity();
    PcNormalizeUMathVector3Threshold(perpUnitVel,perpUnitVel);
    const UMath::Vector3& playerPosition=mPlayerPosition;
    const UMath::Vector3 perp2Me={myPosition.x-playerPosition.x,myPosition.y-playerPosition.y,myPosition.z-playerPosition.z};
    const bool skidHitEnabled=mIVehicleAI->GetPursuit()->SkidHitEnabled() && mSkidKnockTimer<-5.0f;
    const float distance=rsqrt((perp2Me.z*perp2Me.z+perp2Me.x*perp2Me.x)+perp2Me.y*perp2Me.y);
    if (distance<35.0f && distance>5.0f &&
        ((perpUnitVel.z)*perp2Me.z+
         (perpUnitVel.x)*perp2Me.x)/distance>0.7070000171661377f &&
        mIVehicleAI && skidHitEnabled && perp2Me.y<13.0f) {
        mSkidKnockTimer=8.0f;
        mPursuitMode=kSkid_Hit_Approach;
        mSkidHitOffset=UMath::Vector3::kZero;
        SoundAI* sound=SoundAI::Get();
        if (sound && sound->GetHeli()) {
            const int strategy=bRandom(2)?2:4;
            sound->GetHeli()->SelfStrategy(strategy);
        }
    }
    UMath::Vector3 forward;
    mPlayerRigidBody->GetForwardVector(forward);
    PcNormalizeUMathVector3Threshold(forward,forward);
    float leadDist=mPlayerSpeed*0.4f+30.0f;
    if (leadDist>45.0f) leadDist=45.0f;
    if (skidHitEnabled) leadDist*=0.75f;
    UMath::Vector3 seekPosition={
        static_cast<float>(forward.x*leadDist+playerPosition.x),
        static_cast<float>(forward.y*leadDist+playerPosition.y),
        static_cast<float>(forward.z*leadDist+playerPosition.z)};
    float chaseHeight;
    if (mSkidKnockTimer>0.0f) chaseHeight=seekPosition.y+2.0f;
    else if (!(distance>55.0f || mSkidKnockTimer>-5.0f)) chaseHeight=seekPosition.y+6.0f;
    else chaseHeight=seekPosition.y+12.0f;
    seekPosition.y=0.0f;
    UMath::Vector3& direction=perpUnitVel;
    direction.x=seekPosition.x-myPosition.x;
    direction.y=0.0f;
    direction.z=seekPosition.z-myPosition.z;
    const float horizontal_distance=PcNormalizeUMathVector3InPlace(direction);
    const UMath::Vector3& player_velocity=mPlayerRigidBody->GetLinearVelocity();
    float closing_speed=((direction.z)*player_velocity.z+
        (direction.y)*player_velocity.y)+(direction.x)*player_velocity.x;
    if (closing_speed<0.0f) closing_speed*=0.5f;
    float desiredClosingSpeed;
    const UMath::Vector3* lookAtPosition=&seekPosition;
    if (horizontal_distance>15.0f) {
        desiredClosingSpeed=30.0f;
        if (horizontal_distance>300.0f) desiredClosingSpeed=50.0f;
    }
    else {
        desiredClosingSpeed=horizontal_distance>3.0f?20.0f:horizontal_distance;
        if (horizontal_distance<5.0f && mPlayerSpeed<15.0f) lookAtPosition=&playerPosition;
    }
    mIVehicleAI->SetDriveSpeed(static_cast<float>(desiredClosingSpeed+closing_speed));
    mIAIHelicopter->SetDestinationVelocity(mPlayerRigidBody->GetLinearVelocity());
    seekPosition.y=chaseHeight;
    mIVehicleAI->SetDriveTarget(seekPosition);
    mIAIHelicopter->SetLookAtPosition(*lookAtPosition);
    mIVehicleAI->DoDriving(7);
}

void AIActionHeliPursuit::SkidHitPursuit()
{
    const UMath::Vector3 myPosition=mIRigidBody->GetPosition();
    const UMath::Vector3 perp2Me={myPosition.x-mPlayerPosition.x,myPosition.y-mPlayerPosition.y,myPosition.z-mPlayerPosition.z};
    UMath::Vector3 perpForward,perpRightVec;
    mPlayerRigidBody->GetForwardVector(perpForward);
    const UMath::Vector3 perpLinVel=mPlayerRigidBody->GetLinearVelocity();
    mPlayerRigidBody->GetRightVector(perpRightVec);
    const float forwardOffset=static_cast<float>(((perpForward.z)*perp2Me.z+
        (perp2Me.x)*perpForward.x)+(perpForward.y)*perp2Me.y);
    const float playerDistanceSquared=static_cast<float>(((perp2Me.z)*perp2Me.z+
        (perp2Me.x)*perp2Me.x)+(perp2Me.y)*perp2Me.y);
    const float lateralOffset=static_cast<float>(((perpRightVec.z)*perp2Me.z+
        (perpRightVec.x)*perp2Me.x)+(perpRightVec.y)*perp2Me.y);
    UMath::Vector3 seekPosition;
    if (mPursuitMode==kSkid_Hit_Approach) {
        const float side_offset=lateralOffset<0.0f?-6.0f:6.0f;
        { const UMath::Vector3 approachOffset = {perpRightVec.x*side_offset,perpRightVec.y*side_offset,perpRightVec.z*side_offset}; mSkidHitOffset = approachOffset; }
        { const UMath::Vector3 approachPosition = {
            static_cast<float>((perpLinVel.x)*0.23000000417232513f+mSkidHitOffset.x+mPlayerPosition.x),
            static_cast<float>(perpLinVel.y*0.23f+mSkidHitOffset.y+1.8f),
            static_cast<float>((perpLinVel.z)*0.23000000417232513f+mSkidHitOffset.z+mPlayerPosition.z)}; seekPosition = approachPosition; }
        if (perp2Me.y<2.0f) seekPosition.y+=3.0f;
        seekPosition.y+=mPlayerPosition.y;
        const long double dx=(myPosition.x)-seekPosition.x;
        const long double dz=(myPosition.z)-seekPosition.z;
        const float approachDistanceSquared=static_cast<float>(dx*dx+dz*dz);
        if (rsqrt(approachDistanceSquared)<4.0f && std::fabs(lateralOffset)>1.899999976158142f) {
            mPursuitMode=kSkid_Hit_Strike;
            if (mSkidKnockTimer<2.0f) mSkidKnockTimer=2.0f;
            SoundAI* sound=SoundAI::Get();
            if (sound && sound->GetHeli()) sound->GetHeli()->IntentToRam();
        }
    } else {
        { const UMath::Vector3 strikePosition = {
            static_cast<float>((perpLinVel.x)*0.09200000017881393f+
                (mSkidHitOffset.x)*-0.5f+mPlayerPosition.x),
            static_cast<float>(perpLinVel.y*0.092f-mSkidHitOffset.y*0.5f+0.4f),
            static_cast<float>((perpLinVel.z)*0.09200000017881393f+
                (mSkidHitOffset.z)*-0.5f+mPlayerPosition.z)}; seekPosition = strikePosition; }
        seekPosition.y+=mPlayerPosition.y;
    }
    const UMath::Vector3 lookPosition={perpLinVel.x+mPlayerPosition.x,perpLinVel.y+mPlayerPosition.y,perpLinVel.z+mPlayerPosition.z};
    mIAIHelicopter->SetLookAtPosition(lookPosition);
    mIVehicleAI->SetDriveSpeed(100.0f);
    mIAIHelicopter->SetDestinationVelocity(mPlayerRigidBody->GetLinearVelocity());
    mIVehicleAI->SetDriveTarget(seekPosition);
    mIVehicleAI->DoDriving(7);
    if (forwardOffset>0.0f) {
        if (playerDistanceSquared>1600.0f) mSkidKnockTimer=0.0f;
        if (myPosition.y<mPlayerPosition.y) mSkidKnockTimer=0.0f;
    } else if (playerDistanceSquared>144.0f) mSkidKnockTimer=0.0f;
    if (!(mSkidKnockTimer>0.0f)) mPursuitMode=kStraight_Line;
}
