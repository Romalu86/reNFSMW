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

class EDispIntroRace : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    EDispIntroRace();
    virtual ~EDispIntroRace();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
EDispIntroRace::~EDispIntroRace()
{
    MiscSpeech::DispIntroRace();
}
#pragma optimize("", on)

EDispIntroRace::EDispIntroRace()
    : Event(16)
{
}

const char* EDispIntroRace::GetEventName() const
{
    return "EDispIntroRace";
}

void EDispIntroRace_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EDispIntroRace_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(EDispIntroRace) + 15U) & ~15U;
    if (memory)
        ::new (memory) EDispIntroRace();
}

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
