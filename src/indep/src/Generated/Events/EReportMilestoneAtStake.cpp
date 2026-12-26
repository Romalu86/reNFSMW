#include "../../Identifiers/Events.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/IFengHud.h"
#include "../../Gameplay/GMilestone.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/menuscreens/ingame/FEPkg_PostRace.hpp"
#include "../../../bware/inc/bware.hpp"
char* GetTranslatedString(int label_hash);
#include <new>
#include "../../../libs/support/miscellaneous/CARP.h"
extern "C" {
#include <lua.h>
}
#include "../../Main/Event.h"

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

class EReportMilestoneAtStake : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        GMilestone* fMilestonePtr;
    };
    EReportMilestoneAtStake(GMilestone* pMilestonePtr);
    virtual ~EReportMilestoneAtStake();
    virtual const char* GetEventName() const;
private:
    GMilestone* fMilestonePtr;
};

#pragma optimize("w", on)
EReportMilestoneAtStake::~EReportMilestoneAtStake()
{
}
#pragma optimize("", on)

const char* EReportMilestoneAtStake::GetEventName() const
{
    return "EReportMilestoneAtStake";
}

void EReportMilestoneAtStake_MakeEvent_Callback(const void* staticData)
{
    const EReportMilestoneAtStake::StaticData* data = static_cast<const EReportMilestoneAtStake::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EReportMilestoneAtStake))) EReportMilestoneAtStake(data->fMilestonePtr);
}

int EReportMilestoneAtStake_MakeEvent_LuaBinding(lua_State* luaState)
{
    if (lua_gettop(luaState) == 1)
    {
        new (static_cast<int>(sizeof(EReportMilestoneAtStake))) EReportMilestoneAtStake(reinterpret_cast<GMilestone*>(const_cast<char*>(lua_tostring(luaState, 1))));
    }
    return 0;
}

void EReportMilestoneAtStake_ResolveEvent_Callback(void* staticData, const UGroup* context)
{
    EReportMilestoneAtStake::StaticData* data = static_cast<EReportMilestoneAtStake::StaticData*>(staticData);
    new (&data->fMilestonePtr) CARP::TagReference(context);
}

EReportMilestoneAtStake::EReportMilestoneAtStake(GMilestone* pMilestonePtr)
    : Event(16), fMilestonePtr(pMilestonePtr)
{
    IHud* hud = IPlayer::First(PLAYER_LOCAL)->GetHud();
    if (hud)
    {
        IGenericMessage* message;
        if (hud->PcQueryInterface(&message))
        {
            char description[64];
            bSNPrintf(description, 64, "%s\n%s", GetTranslatedString(GAME_EVENT_TEXT_KEY_MILESTONE_AT_STAKE),
                GetTranslatedString(FEDatabase->GetMilestoneHeaderHash(fMilestonePtr->GetLocalizationTag())));
            message->RequestGenericMessage(description,false,FE_KEY_ZOOM_IN,0,0,GenericMessage_Priority_2);
        }
    }
    PostRacePursuitScreen::GetPursuitData().AddMilestone(fMilestonePtr);
}
