extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"
#include "../../../libs/support/utility/UCrc.h"
class IPlayer;
namespace CARP { struct EventList; }

const char* EShowSMS::GetEventName() const
{
    return "EShowSMS";
}

#pragma optimize("w", on)
EShowSMS::~EShowSMS()
{
}
#pragma optimize("", on)

void EShowSMS_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void EShowSMS_MakeEvent_Callback(const void* staticData)
{
    const EShowSMS::StaticData* data = static_cast<const EShowSMS::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowSMS))) EShowSMS(data->fShowMsg);
}

int EShowSMS_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EShowSMS))) EShowSMS(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include <cstdint>
int FEngMapJoyportToJoyParam(int joyport);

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
