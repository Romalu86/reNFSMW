extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

// Original declaration record 0x0122D89C.


// PC 0x006252B0; PS2 procedure 0x0122E004.
const char* EShowSMS::GetEventName() const
{
    return "EShowSMS";
}

// PC 0x006252A0; PS2 procedure 0x0122DF8C.
#pragma optimize("w", on)
EShowSMS::~EShowSMS()
{
}
#pragma optimize("", on)

// PC 0x006252C0; PS2 procedure 0x0122E190.
void EShowSMS_ResolveEvent_Callback(void* data , const UGroup* context )
{
}

// PC 0x00631580; PS2 procedure 0x0122E07C.
void EShowSMS_MakeEvent_Callback(const void* staticData)
{
    const EShowSMS::StaticData* data = static_cast<const EShowSMS::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowSMS))) EShowSMS(data->fShowMsg);
}

// PC 0x006315D0; PS2 procedure 0x0122E0F4.
int EShowSMS_MakeEvent_LuaBinding(lua_State* L)
{
    if (lua_gettop(L) == 1)
    {
        new (static_cast<int>(sizeof(EShowSMS))) EShowSMS(static_cast<int>(lua_tonumber(L, 1)));
    }
    return 0;
}

#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include <cstdint>
int FEngMapJoyportToJoyParam(int joyport);
// Exact original declaration; definition already lives in ESndGameState.cpp.
class ESndGameState : public Event
{
public:
    struct StaticData : public Event::StaticData { int fState; bool fTurningOn; };
    ESndGameState(int pState,bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};
// PC00631420..00631549; no PS2-only SetSoundControlState call is transplanted.
EShowSMS::EShowSMS(int pShowMsg) : Event(16),fShowMsg(pShowMsg)
{
    if(!FEManager::IsOkayToRequestPauseSimulation(0,true,false)) return;
    new (gCreationPoint) ESndGameState(8,true);
    int port=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    if(fShowMsg>-1) {
        SMSMessage* msg=FEDatabase->GetCareerSettings()->GetSMSMessage(static_cast<unsigned int>(fShowMsg));
        if(!cFEng::Get()->IsPackagePushed("SMS_Mailboxes.fng"))
            cFEng::Get()->QueuePackagePush("SMS_Mailboxes.fng",static_cast<int>(reinterpret_cast<std::intptr_t>(msg)),static_cast<unsigned int>(port),false);
    } else if(!cFEng::Get()->IsPackagePushed("SMS_Mailboxes.fng")) {
        cFEng::Get()->QueuePackagePush("SMS_Mailboxes.fng",0,static_cast<unsigned int>(port),false);
    }
}
