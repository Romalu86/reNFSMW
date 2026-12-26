#include "../../world/visualtreatment.h"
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

class ENISScreenFlash : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        float fLength;
    };
    ENISScreenFlash(float pLength);
    virtual ~ENISScreenFlash();
    virtual const char* GetEventName() const;
private:
    float fLength;
};

#pragma optimize("w", on)
ENISScreenFlash::~ENISScreenFlash()
{
}
#pragma optimize("", on)

const char* ENISScreenFlash::GetEventName() const
{
    return "ENISScreenFlash";
}

void ENISScreenFlash_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ENISScreenFlash_MakeEvent_Callback(const void* staticData)
{
    const ENISScreenFlash::StaticData* data = static_cast<const ENISScreenFlash::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISScreenFlash))) ENISScreenFlash(data->fLength);
}

int ENISScreenFlash_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(ENISScreenFlash))) ENISScreenFlash(static_cast<float>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

ENISScreenFlash::ENISScreenFlash(float pLength)
    : Event(16), fLength(pLength)
{
    if (IVisualTreatment* treatment=IVisualTreatment::Get())
        treatment->TriggerPulse(fLength);
}
