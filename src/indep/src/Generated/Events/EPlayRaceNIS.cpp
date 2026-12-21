#include "../../Main/Event.h"
#include "EPlayRaceNIS.h"
#include "../../interfaces/simactivities/INIS.h"
#include "../../interfaces/simactivities/IActivity.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../Sim/Simtypes.h"
#include "../../sim/simulation.h"
#include "../../Gameplay/GRaceStatus.h"
#include "../../Gameplay/GMarker.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../ai/AITarget.h"
#include "../../Camera/ICE/ICEManager.hpp"
#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UVector.h"
#include "../../../bware/inc/bware.hpp"
extern bool gGameBreakerCamera;
namespace VehicleClass { extern const UCrc32 CAR; }
float VU0_Atan2(float,float);
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

class WTrigger;
struct HSIMABLE__;
struct HMODEL__;
class GRuntimeInstance;
class IPlayer;
class GRacerInfo;
class GMarker;
class GMilestone;
namespace CARP { struct Trigger; struct CollisionObject; }
namespace Physics { struct Tunings; }
namespace UTL { namespace COM { class IUnknown; } }

#include "EPlayRaceNIS.h"

#pragma optimize("w", on)
EPlayRaceNIS::~EPlayRaceNIS()
{
}
#pragma optimize("", on)

const char* EPlayRaceNIS::GetEventName() const
{
    return "EPlayRaceNIS";
}

void EPlayRaceNIS_MakeEvent_Callback(const void* staticData)
{
    const EPlayRaceNIS::StaticData* data = static_cast<const EPlayRaceNIS::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EPlayRaceNIS))) EPlayRaceNIS(data->fStartMarker, data->fSceneName, data->fSceneType, data->fPlayerIdx, data->fCameraTrack, data->fPreMovie, data->fPostMovie);
}

int EPlayRaceNIS_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 7)
    {
        new (static_cast<int>(sizeof(EPlayRaceNIS))) EPlayRaceNIS(reinterpret_cast<GMarker*>(const_cast<char*>(lua_tostring(L, 1))), lua_tostring(L, 2), lua_tostring(L, 3), static_cast<int>(lua_tonumber(L, 4)), static_cast<int>(lua_tonumber(L, 5)), lua_tostring(L, 6), lua_tostring(L, 7));
    }
    return 0;
}

void EPlayRaceNIS_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EPlayRaceNIS::StaticData* data = static_cast<EPlayRaceNIS::StaticData*>(staticData);
    new (&data->fStartMarker) CARP::TagReference(context);
    new (&data->fSceneName) CARP::TagReference(context);
    new (&data->fSceneType) CARP::TagReference(context);
    new (&data->fPreMovie) CARP::TagReference(context);
    new (&data->fPostMovie) CARP::TagReference(context);
}

// Original live sequence timestamp/byte operands. Private spellings and exact
// historical definition placement remain unproved; image initial bytes are zero.
#pragma bss_seg(push, ".bss$01O$T")
float NisMomentStartTime;
#pragma bss_seg(pop)
unsigned char NisSequencePlaybackGate;



#pragma optimize("s", on)
EPlayRaceNIS::EPlayRaceNIS(GMarker* pStartMarker, const char* pSceneName, const char* pSceneType, int pPlayerIdx, int pCameraTrack, const char* pPreMovie, const char* pPostMovie)
    : Event(48), fStartMarker(pStartMarker), fSceneName(EventManager::EmbedField(this,pSceneName)), fSceneType(EventManager::EmbedField(this,pSceneType)), fPlayerIdx(pPlayerIdx), fCameraTrack(pCameraTrack), fPreMovie(EventManager::EmbedField(this,pPreMovie)), fPostMovie(EventManager::EmbedField(this,pPostMovie))
{
    if (!fSceneName || bStrLen(fSceneName)==0 || INIS::Get()) return;
    CAnimChooser::eType type=CAnimChooser::Intro;
    if (bStrICmp("Outro",fSceneType)==0) type=CAnimChooser::Ending;
    else if (bStrICmp("Arrest",fSceneType)==0) type=CAnimChooser::Arrest;
    else if (bStrICmp("Moment",fSceneType)==0)
    {
        if (!NisSequencePlaybackGate)
        {
            if (!FEDatabase->GetGameplaySettings()->JumpCam || FEDatabase->IsSplitScreenMode() || gGameBreakerCamera) return;
            GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
            if (parameters && !parameters->GetIsPursuitRace()) return;
            if (Sim::GetTime()-NisMomentStartTime>2.0f) return;
            IVehicle* playerVehicle=IVehicle::First(VEHICLE_PLAYERS);
            if (!playerVehicle) return;
            if (IVehicleAI* ai=playerVehicle->GetAIVehiclePtr())
                if (IPursuit* pursuit=ai->GetPursuit())
                    if (pursuit->IsPerpBusted()) return;
            ISimable* player=playerVehicle->GetSimable();
            if (!player) return;
            bool nearCop=false;
            for (IVehicle** current=IVehicle::GetList(VEHICLE_AICOPS).begin();current!=IVehicle::GetList(VEHICLE_AICOPS).end();++current)
            {
                IVehicle* cop=*current;
                if (!cop || !cop->IsActive() || cop->GetVehicleClass()!=VehicleClass::CAR) continue;
                IVehicleAI* ai=cop->PcQueryInterface<IVehicleAI>();
                if (!ai) continue;
                AITarget* target=ai->GetTarget();
                if (!target || !target->IsValid() || !target->GetSimable()) continue;
                if (target->GetSimable()->GetWorldID()!=player->GetWorldID()) continue;
                const UMath::Vector3 playerPosition=player->GetPosition();
                const UMath::Vector3 copPosition=cop->GetPosition();
                const UMath::Vector3 delta={playerPosition.x-copPosition.x,playerPosition.y-copPosition.y,playerPosition.z-copPosition.z};
                const float distance=rsqrt(delta.x*delta.x+delta.z*delta.z);
                float threshold=80.0f;
                if (IRigidBody* body=player->GetRigidBody())
                {
                    UMath::Vector3 forward,direction;
                    body->GetForwardVector(forward);
                    PcNormalizeUMathVector3Threshold(delta,direction);
                    const float dot=(direction.z*forward.z+direction.y*forward.y)+direction.x*forward.x;
                    threshold=(dot+1.0f)*30.0f+20.0f;
                }
                if (distance<threshold) { nearCop=true;break; }
            }
            if (!nearCop) return;
        }
        type=CAnimChooser::Moment;
    }
    else if (bStrICmp("Intro",fSceneType)!=0 && fSceneType) return;
    TheICEManager.SetGenericCameraToPlay("","");
    Sim::IActivity* activity=Sim::IActivity::CreateInstance(UCrc32("NISActivity"),Sim::Param());
    if (!activity) return;
    INIS* nis=activity->PcQueryInterface<INIS>();
    if (!nis) return;
    if (type!=CAnimChooser::Moment)
    {
        int cars=IVehicle::Count(VEHICLE_RACERS);
        if (cars>8) cars=8;
        IVehicle* vehicle=IVehicle::First(VEHICLE_RACERS);
        for (int index=0;index<cars;++index)
        {
            char carName[16];
            bSPrintf(carName,"car%d",index+1);
            nis->AddCar(UCrc32(carName),vehicle);
            vehicle=vehicle->Next(VEHICLE_RACERS);
        }
    }
    UMath::Vector3 position=UMath::Vector3::kZero;
    UMath::Vector3 direction={0.0f,0.0f,1.0f};
    if (fStartMarker)
    {
        position=fStartMarker->GetPosition();
        direction=fStartMarker->GetDirection();
    }
    else if (IVehicle* vehicle=IVehicle::First(VEHICLE_PLAYERS))
        if (ISimable* simable=vehicle->GetSimable())
        {
            UMath::Matrix4 transform;
            simable->GetTransform(transform);
            { const UMath::Vector3 value = {transform.v3.x,transform.v3.y,transform.v3.z}; position = value; }
            { const UMath::Vector3 value = {transform.v0.x,transform.v0.y,transform.v0.z}; direction = value; }
        }
    const float heading=1.0f-VU0_Atan2(direction.x,direction.z);
    nis->SetPreMovie(fPreMovie);
    nis->SetPostMovie(fPostMovie);
    nis->StartLocation(position,heading);
    nis->Load(type,fSceneName,fCameraTrack,true);
    if (IPlayer* player=IPlayer::First(PLAYER_LOCAL))
        if (player->InGameBreaker()) player->ToggleGameBreaker();
}
#pragma optimize("", on)
