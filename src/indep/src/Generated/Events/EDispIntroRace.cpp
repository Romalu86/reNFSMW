extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../speech/EAXCharacter.h"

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

// Declaration names: PS2 type record 0x011F9B10.
class EDispIntroRace : public Event
{
public:
    // Original nested type record 0x011F9B04.
    struct StaticData : public Event::StaticData
    {
    };
    EDispIntroRace();
    virtual ~EDispIntroRace();
    virtual const char* GetEventName() const;
};

// PC00621620..00621666.
#pragma optimize("w", on)
EDispIntroRace::~EDispIntroRace()
{
    MiscSpeech::DispIntroRace();
}
#pragma optimize("", on)

// PC 0x00621610; PS2 procedure 0x011F9B40.
EDispIntroRace::EDispIntroRace()
    : Event(16)
{
}

// PC 0x00621670; PS2 procedure 0x011F9CCC.
const char* EDispIntroRace::GetEventName() const
{
    return "EDispIntroRace";
}

// PC 0x00621680; PS2 procedure 0x011F9E58.
void EDispIntroRace_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062BD00; PS2 procedure 0x011F9D44.
void EDispIntroRace_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDispIntroRace) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDispIntroRace();
}

// PC 0x0062BD30; PS2 procedure 0x011F9DBC.
int EDispIntroRace_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EDispIntroRace) + 15U) & ~15U;
        if (memory)
            ::new (memory) EDispIntroRace();
    }
    return 0;
}
