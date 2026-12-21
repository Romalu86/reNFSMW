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

// Declaration names: PS2 type record 0x01234754.
class ETerminateMusic : public Event
{
public:
    // Original nested type record 0x01234748.
    struct StaticData : public Event::StaticData
    {
    };
    ETerminateMusic();
    virtual ~ETerminateMusic();
    virtual const char* GetEventName() const;
};

// PC 00625660; exact port literal and message Part0.
#pragma optimize("w", on)
ETerminateMusic::~ETerminateMusic()
{
    const UCrc32 pc_terminate_music_port("Terminate");
    MNotifyMusicFlow(0).Send(pc_terminate_music_port);
}
#pragma optimize("", on)

// PC 0x00625650; PS2 procedure 0x01234784.
ETerminateMusic::ETerminateMusic()
    : Event(16)
{
}

// PC 0x006256F0; PS2 procedure 0x01234D60.
const char* ETerminateMusic::GetEventName() const
{
    return "ETerminateMusic";
}

// PC 0x00625700; PS2 procedure 0x01234EEC.
void ETerminateMusic_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631EB0; PS2 procedure 0x01234DD8.
void ETerminateMusic_MakeEvent_Callback(const void* staticData )
{
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ETerminateMusic) + 15U) & ~15U;
    if (memory)
        ::new (memory) ETerminateMusic();
}

// PC 0x00631EE0; PS2 procedure 0x01234E50.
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
