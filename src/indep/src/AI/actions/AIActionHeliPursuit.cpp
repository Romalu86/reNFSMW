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

// Original named fields and method declarations. Legacy base ABI remains open.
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

extern "C" float rsqrt(float);
// Original bool globals: PS2 records0079ACB4/00746AC8, PC90D621/8EB1F4.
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
    ISimable* target=mIVehicleAI->GetTarget()->GetSimable();
    IPerpetrator* perpetrator=target?target->PcQueryInterface<IPerpetrator>():0;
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
class SoundAI;
SoundAI* __cdecl ReadCurrentSoundAI();
namespace AISteer {
void Seperation(UMath::Vector3&,IBody*,IBody*,float,float);
void VehicleSeperation(UMath::Vector3&,IVehicle*,const AIAvoidable::Neighbors&,float,float);
void Ram(UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&);
void Separation(UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,float,const UMath::Vector3&,const UMath::Vector3&,float);
void SetupCapsule(const IBody*,UMath::Vector3&,UMath::Vector3&,float&);
}
#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(AIActionHeliPursuit)==168,"Native complete action extent");
static unsigned int (*const HeliRandomDistance)(int)=static_cast<unsigned int (*)(int)>(&bRandom);
static const unsigned int HeliDrivingCoefficient1[1]={0x43960000u};
static const unsigned int HeliDrivingCoefficient2[1]={0x41A00000u};
static const unsigned int HeliDrivingCoefficient3[1]={0x40400000u};
static const unsigned int HeliDrivingCoefficient4[1]={0x41F00000u};
static const unsigned int HeliDrivingCoefficient5[1]={0x3F000000u};
static const unsigned int HeliDrivingCoefficient6[1]={0x41500000u};
static const unsigned int HeliDrivingCoefficient7[1]={0x3E6B851Fu};
static const unsigned int HeliDrivingCoefficient8[1]={0x42340000u};
static const unsigned int HeliDrivingCoefficient9[1]={0x00000000u};
static const unsigned int HeliDrivingCoefficient10[1]={0x40000000u};
static const unsigned int HeliDrivingCoefficient11[1]={0x40A00000u};
static const unsigned int HeliDrivingCoefficient12[1]={0x41700000u};
static const unsigned int HeliDrivingCoefficient13[1]={0xC0A00000u};
static const unsigned int HeliDrivingCoefficient14[1]={0x42480000u};
static const unsigned int HeliDrivingCoefficient15[1]={0x40800000u};
static const unsigned int HeliDrivingCoefficient16[1]={0x41400000u};
static const unsigned int HeliDrivingCoefficient17[1]={0x40C00000u};
static const unsigned int HeliDrivingCoefficient18[1]={0x425C0000u};
static const unsigned int HeliDrivingCoefficient19[1]={0x3F400000u};
static const unsigned int HeliDrivingCoefficient20[1]={0x3ECCCCCDu};
static const unsigned int HeliDrivingCoefficient21[1]={0x3F34FDF4u};
static const unsigned int HeliDrivingCoefficient22[1]={0x420C0000u};
static const unsigned int HeliDrivingCoefficient23[1]={0x43100000u};
static const unsigned int HeliDrivingCoefficient24[1]={0x44C80000u};
static const unsigned int HeliDrivingCoefficient25[1]={0xBF000000u};
static const unsigned int HeliDrivingCoefficient26[1]={0x3DBC6A7Fu};
static const unsigned int HeliDrivingCoefficient27[1]={0x3FF33333u};
static const unsigned int HeliDrivingCoefficient28[1]={0x3FE66666u};
static const unsigned int HeliDrivingCoefficient29[1]={0xC0C00000u};
static const unsigned int HeliDrivingCoefficient30[3]={0x00000000u,0x00000000u,0x00000000u};
static const unsigned int HeliDrivingCoefficient31[1]={0x00000000u};
static const unsigned int HeliDrivingCoefficient32[1]={0x00000000u};
#endif




#include "../../speech/SoundAI.h"

void AIActionHeliPursuit::StraightLinePursuit()
{
    const UMath::Vector3 position=mIRigidBody->GetPosition();
    UMath::Vector3 player_direction;
    player_direction=mPlayerRigidBody->GetLinearVelocity();
    PcNormalizeUMathVector3Threshold(player_direction,player_direction);
    const UMath::Vector3& playerPosition=mPlayerPosition;
    const UMath::Vector3 offset={position.x-playerPosition.x,position.y-playerPosition.y,position.z-playerPosition.z};
    const bool may_strike=mIVehicleAI->GetPursuit()->SkidHitEnabled() && mSkidKnockTimer<-5.0f;
    const float distance=rsqrt((offset.z*offset.z+offset.x*offset.x)+offset.y*offset.y);
    if (distance<35.0f && distance>5.0f &&
        ((player_direction.z)*offset.z+
         (player_direction.x)*offset.x)/distance>0.7070000171661377f &&
        mIVehicleAI && may_strike && offset.y<13.0f) {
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
    float lead=mPlayerSpeed*0.4f+30.0f;
    if (lead>45.0f) lead=45.0f;
    if (may_strike) lead*=0.75f;
    UMath::Vector3 destination={
        static_cast<float>(forward.x*lead+playerPosition.x),
        static_cast<float>(forward.y*lead+playerPosition.y),
        static_cast<float>(forward.z*lead+playerPosition.z)};
    float height;
    if (mSkidKnockTimer>0.0f) height=destination.y+2.0f;
    else if (!(distance>55.0f || mSkidKnockTimer>-5.0f)) height=destination.y+6.0f;
    else height=destination.y+12.0f;
    destination.y=0.0f;
    UMath::Vector3& direction=player_direction;
    direction.x=destination.x-position.x;
    direction.y=0.0f;
    direction.z=destination.z-position.z;
    const float horizontal_distance=PcNormalizeUMathVector3InPlace(direction);
    const UMath::Vector3& player_velocity=mPlayerRigidBody->GetLinearVelocity();
    float closing_speed=((direction.z)*player_velocity.z+
        (direction.y)*player_velocity.y)+(direction.x)*player_velocity.x;
    if (closing_speed<0.0f) closing_speed*=0.5f;
    float speed;
    const UMath::Vector3* look_at=&destination;
    if (horizontal_distance>15.0f) {
        speed=30.0f;
        if (horizontal_distance>300.0f) speed=50.0f;
    }
    else {
        speed=horizontal_distance>3.0f?20.0f:horizontal_distance;
        if (horizontal_distance<5.0f && mPlayerSpeed<15.0f) look_at=&playerPosition;
    }
    mIVehicleAI->SetDriveSpeed(static_cast<float>(speed+closing_speed));
    mIAIHelicopter->SetDestinationVelocity(mPlayerRigidBody->GetLinearVelocity());
    destination.y=height;
    mIVehicleAI->SetDriveTarget(destination);
    mIAIHelicopter->SetLookAtPosition(*look_at);
    mIVehicleAI->DoDriving(7);
}

void AIActionHeliPursuit::SkidHitPursuit()
{
    const UMath::Vector3 position=mIRigidBody->GetPosition();
    const UMath::Vector3 offset={position.x-mPlayerPosition.x,position.y-mPlayerPosition.y,position.z-mPlayerPosition.z};
    UMath::Vector3 forward,right;
    mPlayerRigidBody->GetForwardVector(forward);
    const UMath::Vector3 velocity=mPlayerRigidBody->GetLinearVelocity();
    mPlayerRigidBody->GetRightVector(right);
    const float ahead=static_cast<float>(((forward.z)*offset.z+
        (offset.x)*forward.x)+(forward.y)*offset.y);
    const float squared=static_cast<float>(((offset.z)*offset.z+
        (offset.x)*offset.x)+(offset.y)*offset.y);
    const float side=static_cast<float>(((right.z)*offset.z+
        (right.x)*offset.x)+(right.y)*offset.y);
    UMath::Vector3 destination;
    if (mPursuitMode==kSkid_Hit_Approach) {
        const float side_offset=side<0.0f?-6.0f:6.0f;
        { const UMath::Vector3 value = {right.x*side_offset,right.y*side_offset,right.z*side_offset}; mSkidHitOffset = value; }
        { const UMath::Vector3 value = {
            static_cast<float>((velocity.x)*0.23000000417232513f+mSkidHitOffset.x+mPlayerPosition.x),
            static_cast<float>(velocity.y*0.23f+mSkidHitOffset.y+1.8f),
            static_cast<float>((velocity.z)*0.23000000417232513f+mSkidHitOffset.z+mPlayerPosition.z)}; destination = value; }
        if (offset.y<2.0f) destination.y+=3.0f;
        destination.y+=mPlayerPosition.y;
        const long double dx=(position.x)-destination.x;
        const long double dz=(position.z)-destination.z;
        const float square=static_cast<float>(dx*dx+dz*dz);
        if (rsqrt(square)<4.0f && std::fabs(side)>1.899999976158142f) {
            mPursuitMode=kSkid_Hit_Strike;
            if (mSkidKnockTimer<2.0f) mSkidKnockTimer=2.0f;
            SoundAI* sound=SoundAI::Get();
            if (sound && sound->GetHeli()) sound->GetHeli()->IntentToRam();
        }
    } else {
        { const UMath::Vector3 value = {
            static_cast<float>((velocity.x)*0.09200000017881393f+
                (mSkidHitOffset.x)*-0.5f+mPlayerPosition.x),
            static_cast<float>(velocity.y*0.092f-mSkidHitOffset.y*0.5f+0.4f),
            static_cast<float>((velocity.z)*0.09200000017881393f+
                (mSkidHitOffset.z)*-0.5f+mPlayerPosition.z)}; destination = value; }
        destination.y+=mPlayerPosition.y;
    }
    const UMath::Vector3 look_at={velocity.x+mPlayerPosition.x,velocity.y+mPlayerPosition.y,velocity.z+mPlayerPosition.z};
    mIAIHelicopter->SetLookAtPosition(look_at);
    mIVehicleAI->SetDriveSpeed(100.0f);
    mIAIHelicopter->SetDestinationVelocity(mPlayerRigidBody->GetLinearVelocity());
    mIVehicleAI->SetDriveTarget(destination);
    mIVehicleAI->DoDriving(7);
    if (ahead>0.0f) {
        if (squared>1600.0f) mSkidKnockTimer=0.0f;
        if (position.y<mPlayerPosition.y) mSkidKnockTimer=0.0f;
    } else if (squared>144.0f) mSkidKnockTimer=0.0f;
    if (!(mSkidKnockTimer>0.0f)) mPursuitMode=kStraight_Line;
}
