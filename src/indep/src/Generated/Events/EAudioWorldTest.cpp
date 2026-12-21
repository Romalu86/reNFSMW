#include <new>
#include "../../Main/Event.h"
#include "../../EAXSound/SndCamera.hpp"
#include "../../world/WCollisionMgr.h"
#include "../../misc/gameflow.hpp"
#include "../Messages/MAudioReflection.h"
#include <cmath>
extern int IsSoundEnabled;
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

// Original class declaration shared through Main/Event.h.

#pragma optimize("w", on)
EAudioWorldTest::EAudioWorldTest()
    : Event(16)
{
}
#pragma optimize("", on)

const char* EAudioWorldTest::GetEventName() const
{
    return "EAudioWorldTest";
}

void EAudioWorldTest_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EAudioWorldTest) + 15U) & ~15U;
    if (memory)
        ::new (memory) EAudioWorldTest();
}



EAudioWorldTest::~EAudioWorldTest()
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_RACING || !IsSoundEnabled) return;
    for (int player=0;player<SndCamera::NumPlayers;++player)
    {
        WCollisionMgr::WorldCollisionInfo collision;
        const bVector3& carPosition=*SndCamera::GetV3WorldCarPos(player);
        const bVector3& carDirection=*SndCamera::GetNormCarDir3(player);
        float distance=std::fabs(SndCamera::GetWorldCarVel(player))*0.4f;
        if (distance>20.0f) distance=20.0f;
        else if (distance<4.0f) continue;
        const UMath::Vector4 direction={-carDirection.y,carDirection.z,carDirection.x,0.0f};
        const UMath::Vector4 line[2]={
            {-carPosition.y,carPosition.z,carPosition.x,1.0f},
            {-carPosition.y+direction.x*distance,carPosition.z+direction.y*distance,carPosition.x+direction.z*distance,1.0f}};
        WCollisionMgr manager(0,3);
        if (manager.CheckHitWorld(line,collision,2))
        {
            const float dot=(collision.fNormal.w*direction.w+collision.fNormal.y*direction.y)
                +collision.fNormal.z*direction.z+collision.fNormal.x*direction.x;
            if (!(std::fabs(dot)<0.2f)) MAudioReflection(player,collision.fDist,false).Send(UCrc32("FRONT_BARRIER"));
        }
    }
}
