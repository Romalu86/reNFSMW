extern "C" {
#include <lua.h>
}
#include "../../Main/EventDynamicData.h"
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../generated/messages/MBreakerStopCops.h"
#include "../../Gameplay/GManager.h"
#include "../../../libs/support/utility/UMath.h"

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

class EBreakerStopCops : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fEventRadius;
        float fDuration;
    };
    EBreakerStopCops(float pEventRadius, float pDuration, UMath::Vector4 pPosition);
    virtual ~EBreakerStopCops();
    virtual const char* GetEventName() const;
private:
    float fEventRadius;
    float fDuration;
    UMath::Vector4 fPosition;
};

#pragma optimize("w", on)
EBreakerStopCops::~EBreakerStopCops()
{
    UMath::Vector3 event_position = reinterpret_cast<const UMath::Vector3&>(fPosition);
    const UCrc32 pc_breaker_port("AICopManager");
    MBreakerStopCops(event_position,fDuration,fEventRadius).Post(pc_breaker_port);
    GManager::Get().HidePursuitBreakerIcon(event_position,20.0f);
}
#pragma optimize("", on)

EBreakerStopCops::EBreakerStopCops(float pEventRadius, float pDuration, UMath::Vector4 pPosition)
    : Event(32),
      fEventRadius(pEventRadius),
      fDuration(pDuration),
      fPosition(pPosition)
{
}

const char* EBreakerStopCops::GetEventName() const
{
    return "EBreakerStopCops";
}

void EBreakerStopCops_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EBreakerStopCops_MakeEvent_Callback(const void* staticData)
{
    const EBreakerStopCops::StaticData* data = static_cast<const EBreakerStopCops::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EBreakerStopCops) + 15U) & ~15U;
    if (memory)
        ::new (memory) EBreakerStopCops(data->fEventRadius, data->fDuration, gEventDynamicData.fPosition);
}

int EBreakerStopCops_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) EBreakerStopCops(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), gEventDynamicData.fPosition);
    }
    return 0;
}
