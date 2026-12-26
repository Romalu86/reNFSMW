extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UMath.h"
void NIS_NukeSmackablesWithinRange(const UMath::Vector3& position,float radius);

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

class ENISNukeSmack : public Event
{
public:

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

ENISNukeSmack::ENISNukeSmack(float pPositionX, float pPositionY, float pPositionZ, float pRadius)
    : Event(32),
      fPositionX(pPositionX),
      fPositionY(pPositionY),
      fPositionZ(pPositionZ),
      fRadius(pRadius)
{
}

const char* ENISNukeSmack::GetEventName() const
{
    return "ENISNukeSmack";
}

void ENISNukeSmack_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISNukeSmack_MakeEvent_Callback(const void* staticData)
{
    const ENISNukeSmack::StaticData* data = static_cast<const ENISNukeSmack::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISNukeSmack) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISNukeSmack(data->fPositionX, data->fPositionY, data->fPositionZ, data->fRadius);
}

int ENISNukeSmack_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 4)
    {
        new (gCreationPoint) ENISNukeSmack(static_cast<float>((lua_tonumber(luaState, 1))), static_cast<float>((lua_tonumber(luaState, 2))), static_cast<float>((lua_tonumber(luaState, 3))), static_cast<float>((lua_tonumber(luaState, 4))));
    }
    return 0;
}
