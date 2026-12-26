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

class EDDaySpeech : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EDDaySpeech();
    virtual ~EDDaySpeech();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EDDaySpeech::~EDDaySpeech()
{
    MiscSpeech::D_Day();
}
#pragma optimize("", on)

EDDaySpeech::EDDaySpeech()
    : Event(16)
{
}

const char* EDDaySpeech::GetEventName() const
{
    return "EDDaySpeech";
}

void EDDaySpeech_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDDaySpeech_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDDaySpeech) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDDaySpeech();
}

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
