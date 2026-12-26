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

#pragma optimize("w", on)
ERaceSheetOn::~ERaceSheetOn()
{
}
#pragma optimize("", on)

const char* ERaceSheetOn::GetEventName() const
{
    return "ERaceSheetOn";
}

void ERaceSheetOn_MakeEvent_Callback(const void* staticData)
{
    const ERaceSheetOn::StaticData* data = static_cast<const ERaceSheetOn::StaticData*>(staticData);
    new (static_cast<int>(sizeof(ERaceSheetOn))) ERaceSheetOn(data->fRivalFlow);
}

#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/menuscreens/ingame/FEPkg_PostRace.hpp"
int FEngMapJoyportToJoyParam(int joyport);
extern int iCurrentViewBin;

ERaceSheetOn::ERaceSheetOn(int pRivalFlow) : Event(16),fRivalFlow(pRivalFlow)
{
    if(fRivalFlow!=2) {
        if(!FEManager::IsOkayToRequestPauseSimulation(0,true,false)) return;
        if(PostRacePursuitScreen::GetPursuitData().mPursuitIsActive) return;
    }
    iCurrentViewBin=FEDatabase->GetCareerSettings()->CurrentBin;
    int port=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    if(fRivalFlow>0)
        cFEng::Get()->QueuePackagePush("InGameRivalChallenge.fng",fRivalFlow,static_cast<unsigned int>(port),false);
    else
        cFEng::Get()->QueuePackagePush("InGameReputationOverview.fng",1,static_cast<unsigned int>(port),false);
}
