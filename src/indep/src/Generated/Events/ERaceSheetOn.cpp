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

// Declaration names: PS2 type record 0x01222610.


// PC 0x00624420; PS2 procedure 0x01222B44.
#pragma optimize("w", on)
ERaceSheetOn::~ERaceSheetOn()
{
}
#pragma optimize("", on)

// PC 0x00624430; PS2 procedure 0x01222BBC.
const char* ERaceSheetOn::GetEventName() const
{
    return "ERaceSheetOn";
}


// PC 0x0062FFE0; PS2 procedure 0x01222C34.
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
// PC00624360..00624413.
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
