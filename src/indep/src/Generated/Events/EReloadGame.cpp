#include "../../Main/Event.h"
#include <new>
#include "../../misc/GameFlow.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../Gameplay/GManager.h"
#include "../../Gameplay/GRaceDatabase.h"
class GActivity;
void DismissChyron();

// PC name from installed vtable/literal; its source ownership is provisional.
class EReloadGame : public Event
{
public:
    explicit EReloadGame(GActivity* activity);
    virtual ~EReloadGame();
    virtual const char* GetEventName() const;
private:
    GActivity* pcActivity;
};

// Native 006245A0..0062461F.
#pragma optimize("w", on)
EReloadGame::EReloadGame(GActivity* activity)
    : Event(16), pcActivity(activity)
{
    if (TheGameFlowManager.GetState() == GAMEFLOW_STATE_RACING && activity)
    {
        GRaceParameters* race = GRaceDatabase::Get().GetRaceFromActivity(activity);
        if (race)
            GManager::Get().SetPendingWorldReloadRace(race->GetEventHash());
    }
}
#pragma optimize("", on)


EReloadGame::~EReloadGame()
{
    if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_RACING)
    {
        DismissChyron();
        if(cFEng::Get()->IsPackagePushed("FadeScreen.fng"))
            cFEng::Get()->PopNoControlPackage("FadeScreen.fng");
        TheGameFlowManager.PcReloadTrackForEvent();
    }
}


const char* EReloadGame::GetEventName() const
{ return "EReloadGame"; }

#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}

// Whole native callbacks630230/630280/6246B0; preserve native tostring-to-activity conversion.
void EReloadGame_MakeEvent_Callback(const void* staticData)
{
    GActivity* activity=*reinterpret_cast<GActivity* const*>(static_cast<const char*>(staticData)+4);
    new EReloadGame(activity);
}
int EReloadGame_MakeEvent_LuaBinding(lua_State* L)
{
    if(lua_gettop(L)==1)new EReloadGame(reinterpret_cast<GActivity*>(const_cast<char*>(lua_tostring(L,1))));
    return 0;
}
void EReloadGame_ResolveEvent_Callback(void* staticData,const UGroup* context)
{
    ::new(static_cast<char*>(staticData)+4)CARP::TagReference(context);
}
