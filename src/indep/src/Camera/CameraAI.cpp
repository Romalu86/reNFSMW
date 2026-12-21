#include "../../libs/support/utility/UMath.h"
#include "../generated/messages/MGamePlayMoment.h"
#include "../generated/messages/MMiscSound.h"
#include "../misc/GameFlow.hpp"
#include "../frontend/FEManager.hpp"
#include "../../tools/attribsys/runtime/attribhash.h"
#include "../EAXSound/SndCamera.hpp"
#include "../interfaces/simables/ISimable.h"
#include "../interfaces/simentities/IPlayer.h"
#include "CameraAI.hpp"
#include "../Sim/Simulation.h"
#include "../Sim/SimSubSystem.h"

// Original global raw00932E40, native storage008EE018.
Sim::SubSystem _Physics_System_CameraAI("CameraAI",CameraAI::Init,CameraAI::Shutdown);

// Original variable00926FA8; native pointer storage00911050.
CameraAI::Avoidables* TheAvoidables = 0;

// Native00485B00..00485B75; original Init__8CameraAIv.
void CameraAI::Init()
{
    TheAvoidables = new Avoidables;
}

// Native00486060..0048612F; destruction traverses a copy of the Director list.
void CameraAI::Shutdown()
{
    delete TheAvoidables;
    TheAvoidables = 0;
    Director::List dlist(Director::GetList());
    for (Director** iter = dlist.begin(); iter != dlist.end(); ++iter)
        delete *iter;
}

// Native00486130..00486180; one occurrence is retained for each body.
void CameraAI::AddAvoidable(IBody* body)
{
    Avoidables::iterator iter = std::find(TheAvoidables->begin(), TheAvoidables->end(), body);
    if (iter == TheAvoidables->end())
        TheAvoidables->push_back(body);
}

// Native00480F90..00480FDD; remove only the first matching list node.
void CameraAI::RemoveAvoidable(IBody* body)
{
    Avoidables::iterator iter = std::find(TheAvoidables->begin(), TheAvoidables->end(), body);
    if (iter != TheAvoidables->end())
        TheAvoidables->erase(iter);
}

// PC 00480D20 | PS2 __Q28CameraAI8Director8EVIEW_ID
CameraAI::Director::Director(EVIEW_ID viewID)
: mViewID(viewID),mDesiredMode("CDActionDrive"),mAction(0),
    mInputQ(0,0x98c7a2f5,"CameraAI",false),mPrepareToEnableIce(false),
    mPursuitStartTime(0.0f),mJumpTime(0.0f),mIsCinematicMomement(false),mCinematicSlowdownSeconds(0.0f)
{
}

// PC 00480DD0 | PS2 _$_Q28CameraAI8Director
CameraAI::Director::~Director()
{ ReleaseAction(); }

// PC 00469E10 | PS2 ReleaseAction__Q28CameraAI8Director
void CameraAI::Director::ReleaseAction()
{ if (mAction) { delete mAction; mAction=0; } }

// PC 0047CBE0 | PS2 Reset__Q28CameraAI8Director
void CameraAI::Director::Reset()
{
    mJumpTime=0.0f;
    mPursuitStartTime=0.0f;
    mIsCinematicMomement=false;
    mCinematicSlowdownSeconds=0.0f;
    SetAction(Attrib::StringKey("CDActionDrive"));
    if (mAction) mAction->Reset();
}

// PC 00469FC0 | PS2 GetMover__Q28CameraAI8Director
CameraMover* CameraAI::Director::GetMover()
{ return mAction?mAction->GetMover():0; }

// PC 00479D80 | PS2 TotaledStart__Q28CameraAI8Director
void CameraAI::Director::TotaledStart()
{ mDesiredMode=Attrib::StringKey("CDActionTrackCar"); mJumpTime=2.0f; SetAction(mDesiredMode); }

// PC 00469E80 | PS2 JumpStart__Q28CameraAI8Directorf
void CameraAI::Director::JumpStart(float time)
{ mJumpTime=time*1.3333333730697632f; }

// PC 00469EA0 | PS2 EndJumping__Q28CameraAI8Director
void CameraAI::Director::EndJumping()
{ if (mJumpTime<1.0f) mJumpTime=-1.0f; }

// PC 00469FA0 | PS2 EndPursuitStart__Q28CameraAI8Director
void CameraAI::Director::EndPursuitStart()
{ if (mPursuitStartTime<2.0f) mPursuitStartTime=-1.0f; }

// PC 0047CC50 | PS2 Reset__8CameraAIv
void CameraAI::Reset()
{
    for (Director** director=Director::GetList().begin();director!=Director::GetList().end();++director)
        (*director)->Reset();
}

// PC 00479EB0 | PS2 SetAction__8CameraAI8EVIEW_IDPCc
void CameraAI::SetAction(EVIEW_ID viewID,const char* desiredMode)
{
    for (Director** director=Director::GetList().begin();director!=Director::GetList().end();++director)
        if ((*director)->GetViewID()==viewID) (*director)->SetAction(Attrib::StringKey(desiredMode));
}

// PC 00471B20 | PS2 GetMover__8CameraAI8EVIEW_ID
CameraMover* CameraAI::GetMover(EVIEW_ID viewID)
{
    for (Director** director=Director::GetList().begin();director!=Director::GetList().end();++director)
        if ((*director)->GetViewID()==viewID) return (*director)->GetMover();
    return 0;
}

// PC 00471B60 | PS2 StartCinematicSlowdown__8CameraAI8EVIEW_IDf
// Definition compiled in pc/src/CameraAliasDefinitions.cpp with its isolated alias mode.


// PC 00471A00 | PS2 FindPlayer__F8EVIEW_ID
static IPlayer* FindPlayer(EVIEW_ID id)
{
    for (IPlayer** iter=IPlayer::GetList(PLAYER_LOCAL).begin(); iter!=IPlayer::GetList(PLAYER_LOCAL).end(); ++iter) {
        IPlayer* ip = *iter;
        if (ip->GetRenderPort() == id) return ip;
    }
    return 0;
}

// PC 00471A70 | PS2 FindDirector__FUi
CameraAI::Director* FindDirector(unsigned int worldid)
{
    for (CameraAI::Director** director=CameraAI::Director::GetList().begin();director!=CameraAI::Director::GetList().end();++director) {
        IPlayer* player=FindPlayer((*director)->GetViewID());
        if (player) {
            ISimable* simable=player->GetSimable();
            if (simable && simable->GetWorldID()==worldid) return *director;
        }
    }
    return 0;
}

// Original overload; complete native inline body at00480E99..00480EC2.
static CameraAI::Director* FindDirector(EVIEW_ID id)
{
    for (CameraAI::Director** iter=CameraAI::Director::GetList().begin();
         iter!=CameraAI::Director::GetList().end();++iter)
    {
        CameraAI::Director* cd=*iter;
        if (cd->GetViewID()==id) return cd;
    }
    return 0;
}

// PC00480E40; this build checks exactly the two player views.
void CameraAI::Update(float dT)
{
    for (unsigned int player=0;player<2;++player)
    {
        EVIEW_ID viewID=static_cast<EVIEW_ID>(player+1);
        IPlayer* iplayer=FindPlayer(viewID);
        Director* cd=FindDirector(viewID);
        if (cd)
        {
            if (!iplayer) delete cd;
        }
        else if (iplayer) new Director(viewID);
    }
    for (Director** iter=Director::GetList().begin();
         iter!=Director::GetList().end();++iter)
        (*iter)->Update(dT);
}

// PC 00471C90 | PS2 MaybeKillPursuitCam__8CameraAIUi
void CameraAI::MaybeKillPursuitCam(unsigned int id)
{ Director* director=FindDirector(id); if (director) director->EndPursuitStart(); }

// PC 004722E0 | PS2 MaybeKillJumpCam__8CameraAIUi
void CameraAI::MaybeKillJumpCam(unsigned int id)
{ Director* director=FindDirector(id); if (director) director->EndJumping(); }

void CameraAI::Director::PursuitStart()
{
    if(mPursuitStartTime<=0.0f) {
        const UCrc32 moment_port("MomentStrm");
        MGamePlayMoment(UMath::Vector4::kZero,UMath::Vector4::kZero,UMath::Vector4::kZero,0,0x88BFF834u).Send(moment_port);
        const UCrc32 sound_port("Snd");
        MMiscSound(1).Send(sound_port);
        mPursuitStartTime=2.5f;
        mCinematicSlowdownSeconds=0.5f;
    }
}

void CameraAI::Director::Update(float dT)
{
    if(!TheGameFlowManager.IsPaused() && mJumpTime>0.0f)
        mJumpTime=static_cast<float>(static_cast<long double>(mJumpTime)-dT);
    FEManager::Get();
    if(!FEManager::ShouldPauseSimulation(true) && mPursuitStartTime>0.0f)
        mPursuitStartTime=static_cast<float>(static_cast<long double>(mPursuitStartTime)-dT);
    SelectAction();
    if(mAction) {
        const Attrib::StringKey drive_mode("CDActionDrive");
        if(mAction->GetName().mHash64==drive_mode.mHash64)
            mAction->SetSpecial(mCinematicSlowdownSeconds);
    }
    if(mAction) mAction->Update(dT);
}

void CameraAI::Director::SetAction(Attrib::StringKey desiredMode)
{
    Attrib::StringKey& mode = mDesiredMode;
    mode.mString = desiredMode.mString;
    mode.mHash64 = desiredMode.mHash64;
    mode.mHash32 = desiredMode.mHash32;
    if(mAction) {
        Attrib::StringKey next_mode=mAction->GetNext();
        if(next_mode.IsNotEmpty()) {
            mDesiredMode.mString = next_mode.mString;
            mDesiredMode.mHash64 = next_mode.mHash64;
            mDesiredMode.mHash32 = next_mode.mHash32;
        }
    }
    if(mAction && mAction->GetName()==mDesiredMode) return;
    if(mDesiredMode.IsEmpty()) return;
    Action* action=Action::CreateInstance(UCrc32(mDesiredMode.GetHash32()),this);
    if(action) {
        ReleaseAction();
        mAction=action;
        const Attrib::StringKey* current = &mDesiredMode;
        SetNewSndCamAction(current, mViewID);
    }
}

void CameraAI::MaybeDoTotaledCam(IPlayer* player)
{
    if (Sim::GetUserMode()!=Sim::USER_SINGLE) return;
    for (Director** director=Director::GetList().begin();director!=Director::GetList().end();++director)
        if ((*director)->GetViewID()==player->GetRenderPort()) (*director)->TotaledStart();
}

#include "ICE/ICEManager.hpp"
#include "../animation/AnimScene.hpp"
#include "../Interfaces/simactivities/INIS.h"
#include "../frontend/Database/FEDatabase.hpp"
#include "../world/OnlineManager.hpp"
#include "../Generated/Messages/MICECameraFinished.h"
extern bool gGameBreakerCamera;

static bool IsJumpCameraEnabled()
{
    if (FEDatabase->IsSplitScreenMode()) return false;
    if (FEDatabase->IsLANMode()) return false;
    if (FEDatabase->IsOnlineMode() && !TheOnlineManager.GetLocalRacer()->IsFinishedRacing())
        return false;
    return FEDatabase->GetOptionsSettings()->TheGameplaySettings.JumpCam;
}

void CameraAI::Director::SelectAction()
{
    if (!TheICEManager.IsEditorOn())
    {
        if (mJumpTime<0.0f)
        {
            mJumpTime=0.0f;
            mDesiredMode=Attrib::StringKey("CDActionDrive");
            mIsCinematicMomement=true;
        }
        if (mPursuitStartTime<0.0f)
        {
            mPursuitStartTime=0.0f;
            mDesiredMode=Attrib::StringKey("CDActionDrive");
            mIsCinematicMomement=true;
        }
        if (mPursuitStartTime>0.0f && mPursuitStartTime<2.0f)
            mDesiredMode=Attrib::StringKey("CDActionTrackCop");

        if (!gGameBreakerCamera)
        {
            eView* view=eGetView(mViewID,false);
            CameraMover* mover=view?view->GetCameraMover():0;
            if (mover && mover->IsDriveCamera())
            {
                CameraAnchor* anchor=mover->GetAnchor();
                if (anchor && IsJumpCameraEnabled() &&
                    (anchor->GetVelocityMagnitude()>20.0f ||
                     (anchor->GetVelocityMagnitude()>10.0f && anchor->IsTouchingGround())) &&
                    anchor->IsCloseToRoadBlock())
                {
                    mDesiredMode=Attrib::StringKey("CDActionTrackCar");
                    mJumpTime=2.0f;
                    MGamePlayMoment(UMath::Vector4::kZero,UMath::Vector4::kZero,UMath::Vector4::kZero,0,0x2D8ACB81u)
                        .Send(UCrc32("MomentStrm"));
                }
            }
        }
        bool sceneControlsCamera=false;
        INIS* activity=INIS::Get();
        if (activity && activity->IsPlaying())
        {
            ICEScene* scene=activity->GetScene();
            if (scene)
            {
                sceneControlsCamera=scene->IsControllingCamera();
                mIsCinematicMomement=activity->IsWorldMomement();
            }
        }
        if (sceneControlsCamera || TheICEManager.IsGenericCameraPlaying())
        {
            mDesiredMode=Attrib::StringKey("CDActionIce");
            mJumpTime=0.0f;
            mPursuitStartTime=0.0f;
        }
        else if (mAction && mAction->GetName().mHash64==Attrib::StringKey("CDActionIce").mHash64)
        {
            TheICEManager.SetUseRealTime(false);
            mDesiredMode=Attrib::StringKey("CDActionDrive");
            if (INIS* current=INIS::Get()) current->FireEventTag("ICEEnd");
            MICECameraFinished().Post(UCrc32(0x20D60DBFu));
        }
    }
    if (mAction)
    {
        const Attrib::StringKey next=mAction->GetNext();
        if (next.mString && next.mString[0]) mDesiredMode=next;
    }
    if (mAction && mAction->GetName().mHash64==mDesiredMode.mHash64) return;
    if (!mDesiredMode.mString || !mDesiredMode.mString[0]) return;
    Action* replacement=Action::CreateInstance(UCrc32(mDesiredMode.GetHash32()),this);
    if (replacement)
    {
        mIsCinematicMomement=false;
        mCinematicSlowdownSeconds=0.0f;
        ReleaseAction();
        mAction=replacement;
        SetNewSndCamAction(mDesiredMode,mViewID);
    }
}

#include "../Interfaces/simables/IRigidBody.h"
#include "../Interfaces/simables/ICollisionBody.h"
#include "../Interfaces/simables/ISuspension.h"
#include "../Generated/AttribSys/Classes/pvehicle.h"
#include "../Generated/AttribSys/Classes/chassis.h"
#include "../Physics/PhysicsInfo.hpp"
#include "../World/TrackPath.hpp"
#include "../speech/SoundAI.h"

static float AverageAir(ISimable* isimable,float fSeconds,float* pHighest,float* pLongest)
{
    ISimable* simable=isimable;
    const IRigidBody* body=simable->GetRigidBody();
    if (!body) return 0.0f;
    ICollisionBody* collision=isimable->PcQueryInterface<ICollisionBody>();
    if (!collision) return 0.0f;
    const float speed=body->GetSpeed();
    if (speed<10.0f) return 0.0f;
    const int steps=static_cast<int>(static_cast<long long>(static_cast<float>(speed)*
        fSeconds*0.3333333432674408f));
    if (steps<1) return 0.0f;
    ISuspension* suspension=isimable->PcQueryInterface<ISuspension>();
    if (!suspension) return 0.0f;
    IVehicle* vehicle=isimable->PcQueryInterface<IVehicle>();
    if (!vehicle) return 0.0f;

    UMath::Vector3 wheelPosition=UMath::Vector3::kZero;
    for (unsigned int wheel=0;wheel<suspension->GetNumWheels();++wheel)
    {
        const UMath::Vector3 position=suspension->GetWheelPos(wheel);
        const float radius=-suspension->GetWheelRadius(wheel);
        const UMath::Vector3& up=collision->GetUpVector();
        wheelPosition.x+=(position.x+radius*up.x)*0.25f;
        wheelPosition.y+=(position.y+radius*up.y)*0.25f;
        wheelPosition.z+=(position.z+radius*up.z)*0.25f;
    }
    UMath::Vector4 normal=collision->GetGroundNormal();
    WWorldPos worldPosition=simable->GetWPos();
    worldPosition.SetTolerance(4.0f);
    float air=wheelPosition.y-worldPosition.HeightAtPoint(wheelPosition);
    if (air<0.0f) air=0.0f;
    float totalAir=air;
    float maximumAir=air;
    const float stepSeconds=fSeconds/steps;
    float airborneSeconds=air>0.0f?stepSeconds:0.0f;
    const float timeOffset=air>0.0f?-stepSeconds:0.0f;

    Attrib::Gen::pvehicle attributes(vehicle->GetVehicleAttributes());
    Attrib::Gen::chassis chassis(attributes.chassis(0),0,0);
    const float downforce=-Physics::Info::AerodynamicDownforce(chassis,speed);
    const UMath::Vector3 acceleration={0.0f,downforce/body->GetMass()+collision->GetGravity(),0.0f};
    const UMath::Vector3 velocity=body->GetLinearVelocity();
    const UMath::Vector3 ahead={wheelPosition.x+velocity.x*0.5f,
        wheelPosition.y+velocity.y*0.5f,wheelPosition.z+velocity.z*0.5f};
    const UMath::Vector4 segment[2]={{wheelPosition.x,wheelPosition.y,wheelPosition.z,1.0f},
        {ahead.x,ahead.y,ahead.z,1.0f}};
    WCollisionMgr::WorldCollisionInfo collisionInfo;
    WCollisionMgr manager(0,3);
    manager.CheckHitWorld(segment,collisionInfo,2);
    if (collisionInfo.HitSomething()) return 0.0f;

    int samples=1;
    for (;samples<steps;++samples)
    {
        airborneSeconds=samples*stepSeconds-timeOffset;
        const float halfTime=airborneSeconds*0.5f;
        const UMath::Vector3 predicted={
            wheelPosition.x+(velocity.x+acceleration.x*halfTime)*airborneSeconds,
            wheelPosition.y+(velocity.y+acceleration.y*halfTime)*airborneSeconds,
            wheelPosition.z+(velocity.z+acceleration.z*halfTime)*airborneSeconds};
        if (!worldPosition.Update(predicted,normal,true,0,true) ||
            !worldPosition.OnValidFace() || normal.y<0.5f) continue;
        const volatile float sampledAir=predicted.y-worldPosition.HeightAtPoint(predicted);
        air=sampledAir;
        if (!(air>0.0f)) break;
        totalAir+=air;
        maximumAir=maximumAir>air?maximumAir:air;
    }
    if (pHighest) *pHighest=maximumAir;
    if (pLongest) *pLongest=airborneSeconds;
    return totalAir/samples;
}

#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GRaceDatabase.h"

void CameraAI::MaybeDoPursuitCam(IVehicle* vehicle)
{
    if (TheICEManager.IsEditorOn() || !IsJumpCameraEnabled() || INIS::Get()) return;
    GRaceParameters* race = GRaceStatus::Get().GetRaceParameters();
    if (race && (race->GetIsPursuitRace() || GRaceStatus::Get().GetRaceTimeElapsed() < 1.0f)) return;
    if (vehicle->GetDriverStyle() == STYLE_DRAG) return;
    ISimable* simable = vehicle->GetSimable();
    if (!simable) return;
    Director* director = FindDirector(simable->GetWorldID());
    if (director && !gGameBreakerCamera) director->PursuitStart();
}

void CameraAI::MaybeDoJumpCam(ISimable* isimable)
{
    if (TheICEManager.IsEditorOn() || !IsJumpCameraEnabled() || INIS::Get()) return;
    IVehicle* vehicle=isimable->PcQueryInterface<IVehicle>();
    if (vehicle && vehicle->GetDriverStyle()==STYLE_DRAG) return;
    Director* director=FindDirector(isimable->GetWorldID());
    if (!director || director->IsJumping() || gGameBreakerCamera) return;
    UMath::Vector3 velocity;
    isimable->GetLinearVelocity(velocity);
    const float speed=PcMagnitudeUMathVector3(velocity);
    if (speed<10.0f) return;
    const UMath::Vector3& position=isimable->GetPosition();
    const bVector2 trackPosition(position.z, -position.x);
    const bool jumpZone=TheTrackPathManager.FindZone(&trackPosition,TRACK_PATH_ZONE_JUMP_CAM,0)!=0;
    float highestAir=0.0f,duration=0.0f;
    const float avg=AverageAir(isimable,3.0f,&highestAir,&duration);
    if (!(avg<20.100000381469727f && highestAir<20.100000381469727f &&
          duration<3.0999999046325684f && avg>1.0f)) return;
    static const float minimumHeight[2]={2.5f,1.7999999523162842f};
    static const float minimumDistance[2]={25.0f,15.0f};
    if (highestAir>minimumHeight[jumpZone] && duration*speed>minimumDistance[jumpZone])
    {
        SetAction(director->GetViewID(),"CDActionTrackCar");
        float seconds=duration*2.0f;
        if (seconds<1.0f) seconds=1.0f;
        else if (seconds>4.0f) seconds=4.0f;
        director->JumpStart(seconds);
        MGamePlayMoment(UMath::Vector4::kZero,UMath::Vector4::kZero,UMath::Vector4::kZero,0,0xA3447E3Fu)
            .Send(UCrc32("MomentStrm"));
    }
    SoundAI* sound=SoundAI::Get();
    if (sound && sound->GetObserver()) sound->GetObserver()->ReportAirborneMotion(highestAir,duration);
}

// Uncalled typed emission adapter keeps the original inline method provider.
// This helper has zero source/F restoration credit and creates no storage.
namespace VC71AliasEmission {
typedef void (CameraAI::Director::*SlowdownMethod)(float);
SlowdownMethod EmitDirectorSetCinematicSlowdown()
{
    return &CameraAI::Director::SetCinematicSlowdown;
}
}
