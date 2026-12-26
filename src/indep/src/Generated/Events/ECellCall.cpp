#include <new>
#include "../../Main/Event.h"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../eaxsound/Stream/SpeechManager.hpp"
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
enum eLanguages;
eLanguages GetCurrentLanguage();
int FEngMapJoyportToJoyParam(int joyport);
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

extern char* gCreationPoint;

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

class ECellCall : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fID;
    };
    ECellCall(int pID);
    virtual ~ECellCall();
    virtual const char* GetEventName() const;
private:
    int fID;
};

#pragma optimize("w", on)
ECellCall::ECellCall(int pID)
    : Event(16),
      fID(pID)
{
}
#pragma optimize("", on)

const char* ECellCall::GetEventName() const
{
    return "ECellCall";
}

void ECellCall_ResolveEvent_Callback(void* staticData , const UGroup* context )
{
}

void ECellCall_MakeEvent_Callback(const void* staticData)
{
    const ECellCall::StaticData* data = static_cast<const ECellCall::StaticData*>(staticData);
    void* memory = gCreationPoint;
    gCreationPoint += (sizeof(ECellCall) + 15U) & ~15U;
    if (memory)
        ::new (memory) ECellCall(data->fID);
}

int ECellCall_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (gCreationPoint) ECellCall(static_cast<int>(lua_tonumber(luaState, 1)));
    }
    return 0;
}

ECellCall::~ECellCall()
{
    const int language=static_cast<int>(GetCurrentLanguage());
    if (language!=5 && language!=7 && language!=13 && language!=12 && language!=6)
    {
        MiscSpeech::SMSCellCall(fID);
        Speech::Manager::Deduce();
    }
    else if (FEManager::IsOkayToRequestPauseSimulation(0,true,false))
    {
        if (SMSMessage* message=FEDatabase->GetCareerSettings()->GetSMSMessage(fID)) message->Flags=2;
        new ESndGameState(8,true);
        const unsigned int control=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
        SMSMessage* message=fID>-1?FEDatabase->GetCareerSettings()->GetSMSMessage(fID):0;
        if (!cFEng::Get()->IsPackagePushed("SMS_Mailboxes.fng"))
            cFEng::Get()->QueuePackagePush("SMS_Mailboxes.fng",reinterpret_cast<int>(message),control,false);
    }
}
