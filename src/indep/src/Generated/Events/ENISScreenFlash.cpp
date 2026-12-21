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

// Declaration names: PS2 type record 0x012134FC.
class ENISScreenFlash : public Event
{
public:
    // Original nested type record 0x012134F0.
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

// PC 0x00623570; PS2 procedure 0x01213688.
#pragma optimize("w", on)
ENISScreenFlash::~ENISScreenFlash()
{
}
#pragma optimize("", on)

// PC 0x00623580; PS2 procedure 0x01213700.
const char* ENISScreenFlash::GetEventName() const
{
    return "ENISScreenFlash";
}

// PC 0x00623590; PS2 procedure 0x0121388C.
void ENISScreenFlash_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062EAC0; PS2 procedure 0x01213778.
void ENISScreenFlash_MakeEvent_Callback(const void* staticData)
{
    const ENISScreenFlash::StaticData* data = static_cast<const ENISScreenFlash::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ENISScreenFlash))) ENISScreenFlash(data->fLength);
}

// PC 0x0062EB10; PS2 procedure 0x012137F0.
int ENISScreenFlash_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(ENISScreenFlash))) ENISScreenFlash(static_cast<float>(lua_tonumber(L, 1)));
    }
    return 0;
}

// Complete original PC operation 0x623500; typed C++ control/data/lifetime.
ENISScreenFlash::ENISScreenFlash(float pLength)
    : Event(16), fLength(pLength)
{
    if (IVisualTreatment* treatment=IVisualTreatment::Get())
        treatment->TriggerPulse(fLength);
}
