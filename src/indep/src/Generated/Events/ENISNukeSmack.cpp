extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UMath.h"
void NIS_NukeSmackablesWithinRange(const UMath::Vector3&,float);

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

// Declaration names: PS2 type record 0x01210EA4.
class ENISNukeSmack : public Event
{
public:
    // Original nested type record 0x01210E98.
    struct StaticData : public Event::StaticData
    {
        float fPositionX;
        float fPositionY;
        float fPositionZ;
        float fRadius;
    };
    ENISNukeSmack(float pPositionX, float pPositionY, float pPositionZ, float pRadius);
    virtual ~ENISNukeSmack();
    virtual const char* GetEventName() const;
private:
    float fPositionX;
    float fPositionY;
    float fPositionZ;
    float fRadius;
};

// PC 00622FD0; complete event caller, original named NIS boundary.
#pragma optimize("w", on)
ENISNukeSmack::~ENISNukeSmack()
{
    UMath::Vector3 position;
    position.x=-fPositionY;
    position.y=fPositionZ;
    position.z=fPositionX;
    NIS_NukeSmackablesWithinRange(position,fRadius);
}
#pragma optimize("", on)

// PC 0x00622FA0; PS2 procedure 0x01210ED4.
ENISNukeSmack::ENISNukeSmack(float pPositionX, float pPositionY, float pPositionZ, float pRadius)
    : Event(32),
      fPositionX(pPositionX),
      fPositionY(pPositionY),
      fPositionZ(pPositionZ),
      fRadius(pRadius)
{
}

// PC 0x00623040; PS2 procedure 0x012110CC.
const char* ENISNukeSmack::GetEventName() const
{
    return "ENISNukeSmack";
}

// PC 0x00623050; PS2 procedure 0x01211264.
void ENISNukeSmack_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062E3F0; PS2 procedure 0x01211144.
void ENISNukeSmack_MakeEvent_Callback(const void* staticData)
{
    const ENISNukeSmack::StaticData* data = static_cast<const ENISNukeSmack::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISNukeSmack) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISNukeSmack(data->fPositionX, data->fPositionY, data->fPositionZ, data->fRadius);
}

// PC 0x0062E430; PS2 procedure 0x012111BC.
int ENISNukeSmack_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (gCreationPoint) ENISNukeSmack(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))));
    }
    return 0;
}
