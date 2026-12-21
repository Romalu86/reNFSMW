extern "C" {
#include <lua.h>
}
#include <new>
#include "../../Main/Event.h"

extern char* gCreationPoint;
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

// Original declaration record 0x011FF0E4.
class ESndGameState : public Event
{
public:
    // Original nested type record 0x011FF0D8.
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
// PC 0x006253D0; PS2 procedure 0x0122EA00.
#pragma optimize("w", on)
ESndGameState::ESndGameState(int pState, bool pTurningOn)
    : Event(16),
      fState(pState),
      fTurningOn(pTurningOn)
{
}
#pragma optimize("", on)

// PC006253F0..0062540D. Native performs no state-index validation.
ESndGameState::~ESndGameState()
{
    GameFlowSndState[fState]=fTurningOn?0x7FFF:0;
}



// PC 0x00625410; PS2 procedure 0x0122EC04.
const char* ESndGameState::GetEventName() const
{
    return "ESndGameState";
}

// PC 0x00625420; PS2 procedure 0x0122ED90.
void ESndGameState_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631810; PS2 procedure 0x0122EC7C.
void ESndGameState_MakeEvent_Callback(const void* staticData)
{
    const ESndGameState::StaticData* data = static_cast<const ESndGameState::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ESndGameState) + 15U) & ~15U;
    if (memory)
        ::new (memory) ESndGameState(data->fState, data->fTurningOn);
}

// PC 0x00631850; PS2 procedure 0x0122ECF4.
int ESndGameState_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 2)
    {
        new (gCreationPoint) ESndGameState(static_cast<int>(lua_tonumber(L, 1)), (lua_toboolean(L, 2) != 0));
    }
    return 0;
}
