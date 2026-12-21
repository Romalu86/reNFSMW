#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IAI.h"
#include "../../frontend/menuscreens/ingame/FEPkg_PostRace.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
void GPS_Disengage();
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

// PC 0x00625110; PS2 procedure 0x0122BF64.
#pragma optimize("w", on)
EShowMilestones::~EShowMilestones()
{
}
#pragma optimize("", on)

// PC 0x00625120; PS2 procedure 0x0122BFDC.
const char* EShowMilestones::GetEventName() const
{
    return "EShowMilestones";
}


// PC 0x006420F0; PS2 procedure 0x0122C054.
void EShowMilestones_MakeEvent_Callback(const void* staticData)
{
    const EShowMilestones::StaticData* data = static_cast<const EShowMilestones::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowMilestones))) EShowMilestones(data->fEnterSafehouseOnExit);
}


EShowMilestones::EShowMilestones(int pEnterSafehouseOnExit)
: Event(16),fEnterSafehouseOnExit(pEnterSafehouseOnExit)
{
    GPS_Disengage();
    ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
    if(simable)
    {
        IVehicle* vehicle;
        simable->PcQueryInterface(&vehicle);
        if(vehicle)
        {
            IPerpetrator* perpetrator=vehicle->PcQueryInterface<IPerpetrator>();
            IVehicleAI* ai=vehicle->GetAIVehiclePtr();
            if (ai)
            {
                IPursuit* pursuit = ai->GetPursuit();
                PostRacePursuitScreen::GetPursuitData().PopulateData(pursuit,perpetrator,fEnterSafehouseOnExit);
            }
        }
    }
    cFEng::Get()->QueuePackagePush("PostRace_MilestoneRewards.fng",0,0,false);
}
