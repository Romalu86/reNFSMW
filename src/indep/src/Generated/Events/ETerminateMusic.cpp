extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../generated/messages/MNotifyMusicFlow.h"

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

class ETerminateMusic : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
    };
    ETerminateMusic();
    virtual ~ETerminateMusic();
    virtual const char* GetEventName() const;
};

#pragma optimize("w", on)
ETerminateMusic::~ETerminateMusic()
{
    const UCrc32 pc_terminate_music_port("Terminate");
    MNotifyMusicFlow(0).Send(pc_terminate_music_port);
}
#pragma optimize("", on)

ETerminateMusic::ETerminateMusic()
    : Event(16)
{
}

const char* ETerminateMusic::GetEventName() const
{
    return "ETerminateMusic";
}

void ETerminateMusic_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ETerminateMusic_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETerminateMusic) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETerminateMusic();
}

int ETerminateMusic_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 0)
    {
        void* memory = gCreationPoint;
        gCreationPoint += (sizeof(ETerminateMusic) + 15U) & ~15U;
        if (memory)
            ::new (memory) ETerminateMusic();
    }
    return 0;
}
