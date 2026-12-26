#include "../../Identifiers/Gameplay.hpp"
extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

class ESndGameState : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};

extern int GameFlowSndState[15];

#pragma optimize("w", on)
ESndGameState::ESndGameState(int pState, bool pTurningOn)
    : Event(16),
      fState(pState),
      fTurningOn(pTurningOn)
{
}
#pragma optimize("", on)

ESndGameState::~ESndGameState()
{
    GameFlowSndState[fState]=fTurningOn?GAME_SOUND_STATE_FULL_LEVEL:0;
}

const char* ESndGameState::GetEventName() const
{
    return "ESndGameState";
}

void ESndGameState_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ESndGameState_MakeEvent_Callback(const void* staticData)
{
    const ESndGameState::StaticData* data = static_cast<const ESndGameState::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESndGameState) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESndGameState(data->fState, data->fTurningOn);
}

int ESndGameState_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 2)
    {
        new (gCreationPoint) ESndGameState(static_cast<int>(lua_tonumber(luaState, 1)), (lua_toboolean(luaState, 2) != 0));
    }
    return 0;
}
