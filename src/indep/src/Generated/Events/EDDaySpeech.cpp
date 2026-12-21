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

// Declaration names: PS2 type record 0x011F76EC.
class EDDaySpeech : public Event
{
public:
    // Original nested type record 0x011F76E0.
    struct StaticData : public Event::StaticData
    {
    };
    EDDaySpeech();
    virtual ~EDDaySpeech();
    virtual const char* GetEventName() const;
};

// PC00621340..00621386.
#pragma optimize("w", on)
EDDaySpeech::~EDDaySpeech()
{
    MiscSpeech::D_Day();
}
#pragma optimize("", on)

// PC 0x00621330; PS2 procedure 0x011F771C.
EDDaySpeech::EDDaySpeech()
    : Event(16)
{
}

// PC 0x00621390; PS2 procedure 0x011F78A8.
const char* EDDaySpeech::GetEventName() const
{
    return "EDDaySpeech";
}

// PC 0x006213A0; PS2 procedure 0x011F7A34.
void EDDaySpeech_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x0062B6B0; PS2 procedure 0x011F7920.
void EDDaySpeech_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDDaySpeech) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDDaySpeech();
}

// PC 0x0062B6E0; PS2 procedure 0x011F7998.
int EDDaySpeech_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(EDDaySpeech) + 15U) & ~15U;
        if (memory)
            ::new (memory) EDDaySpeech();
    }
    return 0;
}
