extern "C" {
#include <lua.h>
}
#include <new>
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

// Declaration names: PS2 type record 0x01213100.
class ENISRoadNoise : public Event
{
public:
    // Original nested type record 0x012130F4.
    struct StaticData : public Event::StaticData
    {
        int fDisableRoadNoise;
    };
    ENISRoadNoise(int pDisableRoadNoise);
    virtual ~ENISRoadNoise();
    virtual const char* GetEventName() const;
private:
    int fDisableRoadNoise;
};

// PC 0x006234D0; PS2 procedure 0x01213274.
#pragma optimize("w", on)
ENISRoadNoise::~ENISRoadNoise()
{
}
#pragma optimize("", on)

// PC 0x006234E0; PS2 procedure 0x012132EC.
const char* ENISRoadNoise::GetEventName() const
{
    return "ENISRoadNoise";
}

// PC 0x006234F0; PS2 procedure 0x01213478.
void ENISRoadNoise_ResolveEvent_Callback(void* data , const UGroup* context )
{
}
extern int Tweak_DisableRoadNoise; // original global record 0x018382C4; PC 0x009B09B0
// A04 additional original constructor
// PC 0x006234B0; PS2 procedure 0x01213130.
ENISRoadNoise::ENISRoadNoise(int pDisableRoadNoise)
    : Event(16),
      fDisableRoadNoise(pDisableRoadNoise)
{
    Tweak_DisableRoadNoise = pDisableRoadNoise;
}

// PC 0x0062E9F0; PS2 procedure 0x01213364.
void ENISRoadNoise_MakeEvent_Callback(const void* staticData)
{
    const ENISRoadNoise::StaticData* data = static_cast<const ENISRoadNoise::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ENISRoadNoise) + 15U) & ~15U;
    if (memory)
        ::new (memory) ENISRoadNoise(data->fDisableRoadNoise);
}

// PC 0x0062EA30; PS2 procedure 0x012133DC.
int ENISRoadNoise_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (gCreationPoint) ENISRoadNoise(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}
