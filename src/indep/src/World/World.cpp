#include "World.hpp"

// Original009B0858, BSS0; constructor0074D21E installs this and the destructor clears it.
World* pCurrentWorld = 0;
#pragma bss_seg(push, ".bss$W60")
int TweakerPauseWorld;
#pragma bss_seg(pop)
#include "RaceParameters.hpp"
#include "Clans.hpp"
#include "Skids.hpp"
#include "Rain.hpp"
#include "TrackPath.hpp"
#include "../Camera/ICE/ICEManager.hpp"
#include "../camera/CameraMover.hpp"
#include <cstring>
#include "../interfaces/simactivities/INIS.h"
#include "TrackStreamer.hpp"
#include "SpaceNode.hpp"
#include "DebugVehicleSelection.h"
#include "DebugWorld.h"
#include "../Gameplay/GManager.h"
#include "../online/ingame/online.hpp"

extern int RealTimeElapsedQuantized;
extern RaceParameters TheRaceParameters;
void EstablishRemoteCaffeineConnection();
void TrackPathInitRemoteCaffeineConnection();
void InitCarEffects();
void CloseCarEffects();
void InitVisibleZones();
void CloseVisibleZones();
void ResetCameraShakers();

// PC 0074D1F0 | PS2 __5World
World::World()
{
    pCurrentWorld=this;
    WorldRandomSeed=bRandom(0x7fffffff);
    TotalNumCars=0;AICarPos=0;TrafficCarPos=0;ParkedCarPos=0;
    OnlinePauseWorld=0;
    ResetTimeScale();
    PreviousTimeToWaste=0.0f;
    ResetCollisionPredictionID();
    ResetPotentialDriveTargetID();
    std::memset(PlayerPositions,0,sizeof(PlayerPositions));
    std::memset(PlayerDATs,0,sizeof(PlayerDATs));
}
// PC 0074D2C0 | PS2 _$_5World
World::~World()
{
    while(CarList.HeadNode.Next!=&CarList.HeadNode)
    {
        Car* car=static_cast<Car*>(CarList.HeadNode.Next);
        car->Remove();
        delete car;
    }
    pCurrentWorld=0;
}
// PC 00733350 | PS2 SetTimeScale__5WorldffPFi_vi
void World::SetTimeScale(float scale,float duration,void (*callback)(int),int parameter)
{
    fTimeScale=scale;
    fTimeScaleTimer=duration;
    TimeScaleCallback=callback;
    TimeScaleCallbackParam=parameter;
}
// PC 00733380 | PS2 ResetTimeScale__5World
void World::ResetTimeScale()
{
    fTimeScale=1.0f;
    fTimeScaleTimer=0.0f;
    fTimeToRemainPaused=0.0f;
    TimeScaleCallback=0;
    TimeScaleCallbackParam=0;
}
// PC 007333B0 | PS2 SetWorldPaused__5WorldfPFi_vi
void World::SetWorldPaused(float duration,void (*callback)(int),int parameter)
{
    fTimeToRemainPaused=duration;
    TimeScaleCallback=callback;
    TimeScaleCallbackParam=parameter;
}
// PC 00733420 | PS2 UpdateWorldPaused__5World
void World::UpdateWorldPaused()
{
    if(fTimeToRemainPaused>0.0f)
    {
        fTimeToRemainPaused-=RealTimeElapsed;
        if(fTimeToRemainPaused<=0.0f)
        {
            fTimeToRemainPaused=0.0f;
            if(TimeScaleCallback)
            {
                TimeScaleCallback(TimeScaleCallbackParam);
                TimeScaleCallback=0;
                TimeScaleCallbackParam=0;
            }
        }
    }
}
// PC 00733490 | PS2 IsWorldPaused__5World
int World::IsWorldPaused()
{
    return fTimeToRemainPaused>0.0f||TweakerPauseWorld||OnlinePauseWorld;
}
// PC 007334C0 | PS2 GetTimestep__5World
float World::GetTimestep()
{
    float timestep=GetRealTimeElapsedFromQuantized(RealTimeElapsedQuantized);
    if(fTimeScaleTimer>0.0f)
    {
        fTimeScaleTimer-=timestep;
        if(fTimeScaleTimer<=0.0f)
        {
            fTimeScaleTimer=0.0f;
            fTimeScale=1.0f;
            if(TimeScaleCallback)
            {
                TimeScaleCallback(TimeScaleCallbackParam);
                TimeScaleCallback=0;
                TimeScaleCallbackParam=0;
            }
        }
    }
    return timestep*fTimeScale;
}
// PC 007335C0 | PS2 Random__5Worldi
unsigned int World::Random(int range)
{
    return bRandom(range,&WorldRandomSeed);
}
// PC 007335E0 | PS2 Random__5Worldf
float World::Random(float range)
{
    return bRandom(range,&WorldRandomSeed);
}
// PC 00733600 | PS2 ConstantRandom__5WorldiUi
unsigned int World::ConstantRandom(int range,unsigned int seed)
{
    unsigned int new_seed;
    bSetRandomSeed(WorldRandomSeed+static_cast<unsigned int>(WorldLoopCounter)+seed,&new_seed);
    return bRandom(range,&new_seed);
}
// PC 00733640 | PS2 ConstantRandom__5WorldfUi
float World::ConstantRandom(float range,unsigned int seed)
{
    unsigned int new_seed;
    bSetRandomSeed(WorldRandomSeed+static_cast<unsigned int>(WorldLoopCounter)+seed,&new_seed);
    return bRandom(range,&new_seed);
}
// PC 00733680 | PS2 IncrementCollisionPredictionID__5World
void World::IncrementCollisionPredictionID()
{
    ++CollisionPredictionID;
}
// PC 00740490 | PS2 GetCarByDriverNumber__Fi
Car* GetCarByDriverNumber(int unique_driver_number)
{
    for(bNode* node=pCurrentWorld->CarList.HeadNode.Next;node!=&pCurrentWorld->CarList.HeadNode;node=node->Next)
    {
        Car* car=static_cast<Car*>(node);
        if(car->GetDriverNumber()==unique_driver_number)return car;
    }
    return 0;
}

// PC 00733A20 | PS2 World_Init__Fv
static void World_Init()
{
    ResetWorldTime();
    TheICEManager.Resolve();
    EstablishRemoteCaffeineConnection();
    TrackPathInitRemoteCaffeineConnection();
    InitCarEffects();
    InitClans();
    int max_skids=128;
    if(TheRaceParameters.IsDriftRace())max_skids=512;
    InitSkids(max_skids);
    ResetCameraShakers();
    CameraMoverRestartRace();
    InitVisibleZones();
    TheTrackPathManager.ResetZoneVisitInfos();
    SetRainBase();
}

// PC 00733A90 | PS2 World_Shutdown__Fv
static void World_Shutdown()
{
    bVerifyPoolIntegrity(0);
    CloseVisibleZones();
    CloseClans();
    CloseSkids();
    CloseCarEffects();
    ResetWorldTime();
    WorldLoopCounter=100000;
}

#include "../Sim/SimSubSystem.h"
// Original global017C34B0; native initialized storage904FA4 and CRT88B390.
Sim::SubSystem _Physics_System_World("World", &World_Init, &World_Shutdown);


#include "../interfaces/simmodels/IModel.h"
#include "../interfaces/simmodels/ISceneryModel.h"
#include "../interfaces/simables/IExplosion.h"
#include "../interfaces/simables/ISimable.h"
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GManager.h"
void ResetWorldAnimations();
void ResetPropTimers();

// Native0074D320..0074D428. The first two traversals re-read their end after calls;
// the final model traversal captures the end, as the native routine does.
void World_RestoreProps()
{
    for(IModel** m=IModel::GetList().begin();m!=IModel::GetList().end();++m)
    {
        ISceneryModel* model=(*m)->PcQueryInterface<ISceneryModel>();
        if(model) model->RestoreScene();
    }
    for(IExplosion** e=IExplosion::GetList().begin();e!=IExplosion::GetList().end();++e)
    {
        ISimable* explosion=(*e)->PcQueryInterface<ISimable>();
        if(explosion) explosion->Kill();
    }
    if(GRaceStatus::Exists() && GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Racing)
    {
        IModel** const last=IModel::GetList().end();
        for(IModel** m=IModel::GetList().begin();m!=last;++m)
        {
            IModel* const current=*m;
            ISceneryModel* model=current->PcQueryInterface<ISceneryModel>();
            if(model && model->IsExcluded(4)) current->ReleaseModel();
        }
    }
    GManager::Get().PcShowPursuitBreakerIcons(-1);
    ResetWorldAnimations();
    ResetPropTimers();
}

// Original global017BC6A0, PS2 symbol00643C80, native00903290. The full
// World_Service source correspondence establishes both zero stores.
float UglyTimestepHack = 0.0f;

// PC0075AAD0..0075AB73. Original PS2 World_Service00422C90..00422D14.
// The two existing Debug Service methods are emitted inline in the PC body.
void World_Service()
{
    UglyTimestepHack = 0.0f;
    if (INIS::Get())
        INIS::Get()->ServiceLoads();
    UglyTimestepHack = 0.0f;
    ServiceSpaceNodes();
    TheTrackStreamer.ServiceGameState();
    if (GManager::Exists())
        GManager::Get().NotifyWorldService();
    DebugVehicleSelection::Get().Service();
    DebugWorld::Get().Service();
}

// PC00740420..0074043F; original own World.cpp procedure017BDF00.
Car* World::GetCarByNumber(int driver_number)
{
    for (Car* car=CarList.GetHead();car!=CarList.EndOfList();car=car->GetNext())
        if (car->GetDriverNumber()==driver_number)
            return car;
    return 0;
}

#include "../animation/AnimPlayer.hpp"
#include "../Gameplay/GRaceDatabase.h"
#include "TrackInfo.hpp"
#include "Track.hpp"
#include <cmath>
#if !defined(__MINGW32__)
extern "C" int _stricmp(const char*,const char*);
#endif
extern "C" void MATRIX4_multyrot(const UMath::Matrix4*,float,UMath::Matrix4*);
extern int SkipFE;
extern UMath::Vector3 worldStartPositionOverride;

// Complete PC00733400/00733410: the PC routines forward to the animation
// player. They do not write the legacy World OnlinePauseWorld member.
void World::BeginOnlinePause() { TheAnimPlayer.BeginOnlinePause(); }
void World::EndOnlinePause() { TheAnimPlayer.EndOnlinePause(); }

// Complete PC00733710..00733A15; original own World.cpp scope017C1B9C.
#pragma inline_depth(0)
void World_DEBUGStartLocation(UMath::Vector3& startLoc,UMath::Vector3& initialVec)
{
    const char* regionName=TrackInfo::LoadedTrackInfo->RegionName;
    float rotInitialVec=0.0f;
    if (_stricmp(regionName,"L2RA")==0) {
        startLoc.z=1767.0f;
        rotInitialVec=0.15f;
        startLoc.x=-2510.0f;
        startLoc.y=151.0f;
    } else if (_stricmp(regionName,"L2RB")==0) {
        startLoc.x=0.0f; startLoc.y=21.0f; startLoc.z=0.0f;
    } else if (_stricmp(regionName,"L2RC")==0) {
        startLoc.x=0.0f; startLoc.y=21.0f; startLoc.z=0.0f;
    } else if (_stricmp(regionName,"L2RD")==0) {
        startLoc.x=16.0f; startLoc.y=457.0f; startLoc.z=43.0f;
        rotInitialVec=0.63f;
    } else if (_stricmp(regionName,"L2RE")==0) {
        startLoc.x=16.0f; startLoc.y=457.0f; startLoc.z=43.0f;
    } else if (_stricmp(regionName,"L2RG")==0) {
        startLoc.x=2036.0f; startLoc.y=70.0f; startLoc.z=-2010.0f;
    } else if (_stricmp(regionName,"L4RA")==0) {
        startLoc.x=30.0f; startLoc.y=20.0f; startLoc.z=40.0f;
    } else if (_stricmp(regionName,"L5RD")==0) {
        startLoc.x=-20.0f; startLoc.y=2.0f; startLoc.z=100.0f;
    } else if (_stricmp(regionName,"L2RX")==0) {
        startLoc.z=1773.0f;
        rotInitialVec=0.63f;
        startLoc.x=-2510.0f;
        startLoc.y=151.0f;
    }
    initialVec.x=0.0f; initialVec.y=0.0f; initialVec.z=1.0f;
    if (rotInitialVec!=0.0f) {
        UMath::Matrix4 rotMat=UMath::Matrix4::kIdentity;
        MATRIX4_multyrot(&rotMat,rotInitialVec,&rotMat);
        PcRotateVector3ByMatrix4(initialVec,rotMat,initialVec);
    }
    GRaceCustom* quickRace=GRaceDatabase::Get().GetStartupRace();
    if (quickRace) {
        quickRace->GetStartPosition(startLoc);
        quickRace->GetStartDirection(initialVec);
    } else if (GManager::Exists()) {
        GManager::Get().GetRespawnLocation(startLoc,initialVec);
    }
    if (SkipFE) {
        TrackPositionMarker* marker=GetTrackPositionMarker("SkipFEStartPosition",0);
        if (marker) {
            const float x=marker->Position.x;
            const float z=marker->Position.z;
            const float y=marker->Position.y;
            startLoc.x=-y; startLoc.y=z; startLoc.z=x;
            const float sine=bSin(marker->Angle);
            const float cosine=bCos(marker->Angle);
            initialVec.x=-sine; initialVec.y=0.0f; initialVec.z=cosine;
        }
        const float z=worldStartPositionOverride.z;
        const float y=worldStartPositionOverride.y;
        const float x=worldStartPositionOverride.x;
        const float length=std::sqrt((z*z+y*y)+x*x);
        if (length!=0.0f) {
            const float overrideZ=worldStartPositionOverride.z;
            const float overrideX=worldStartPositionOverride.x;
            const float overrideY=worldStartPositionOverride.y;
            startLoc.x=-overrideY;
            startLoc.y=overrideZ;
            startLoc.z=overrideX;
        }
    }
}
#pragma inline_depth()

#include "OnlineManager.hpp"

// Complete PC007404B0..0074064B. Both first-player distances are evaluated
// even when fewer players are present. The six-player branch and ordered
// comparisons retain the original NaN and tie selection.
float World::GetDistanceToClosestPlayer(const bVector2* point)
{
    const float dx0=static_cast<float>(point->x)-PlayerPositions[0].x;
    const bool online=TheOnlineManager.IsOnlineRace();
    const float dy0=static_cast<float>(point->y)-PlayerPositions[0].y;
    const float d0=static_cast<float>(std::sqrt(dy0*dy0+dx0*dx0));
    const float dx1=static_cast<float>(point->x)-PlayerPositions[1].x;
    const float dy1=static_cast<float>(point->y)-PlayerPositions[1].y;
    const float d1=static_cast<float>(std::sqrt(dy1*dy1+dx1*dx1));
    if ((!online && !Online::IsInitialized()) || AICarPos<=2)
        return d0<d1 ? d0:d1;
    const int num_players=AICarPos;
    const float dx2=static_cast<float>(point->x)-PlayerPositions[2].x;
    const float dy2=static_cast<float>(point->y)-PlayerPositions[2].y;
    const float d2=static_cast<float>(std::sqrt(dy2*dy2+dx2*dx2));
    const float dx3=static_cast<float>(point->x)-PlayerPositions[3].x;
    const float dy3=static_cast<float>(point->y)-PlayerPositions[3].y;
    const float d3=static_cast<float>(std::sqrt(dy3*dy3+dx3*dx3));
    float result;
    if (num_players<5) result=d2<d3 ? d2:d3;
    else {
        const float dx4=static_cast<float>(point->x)-PlayerPositions[4].x;
        const float dy4=static_cast<float>(point->y)-PlayerPositions[4].y;
        const float d4=std::sqrt(dy4*dy4+dx4*dx4);
        const float dx5=static_cast<float>(point->x)-PlayerPositions[5].x;
        const float dy5=static_cast<float>(point->y)-PlayerPositions[5].y;
        const float d5=static_cast<float>(std::sqrt(dy5*dy5+dx5*dx5));
        result=d4<d5 ? d4:d5;
        if (d3<result) result=d3;
        if (d2<result) result=d2;
    }
    if (d1<result) result=d1;
    if (d0<result) result=d0;
    return static_cast<float>(result);
}

// Complete PC00740650..00740782. Each distance is the real native
// PcDistanceVector3 boundary; no replacement normalization or norm is used.
float World::GetDistanceToClosestPlayer(const bVector3* point)
{
    const float d0=PcDistanceVector3(point,&PlayerPositions[0]);
    const float d1=PcDistanceVector3(point,&PlayerPositions[1]);
    if ((!TheOnlineManager.IsOnlineRace() && !Online::IsInitialized()) || AICarPos<=2)
        return d0<d1 ? d0:d1;
    const float d2=PcDistanceVector3(point,&PlayerPositions[2]);
    const float d3=PcDistanceVector3(point,&PlayerPositions[3]);
    float result;
    if (AICarPos<5) result=d2<d3 ? d2:d3;
    else {
        const float d4=PcDistanceVector3(point,&PlayerPositions[4]);
        const float d5=PcDistanceVector3(point,&PlayerPositions[5]);
        result=d4<d5 ? d4:d5;
        if (d3<result) result=d3;
        if (d2<result) result=d2;
    }
    if (d1<result) result=d1;
    if (d0<result) result=d0;
    return result;
}
