#include "EShowResults.hpp"
#include "../../frontend/FEManager.hpp"
#include "../../frontend/database/FEDatabase.hpp"
#include "../../frontend/fenginterfaces/FEngInterface.hpp"
#include "../../frontend/menuscreens/ingame/FEPkg_PostRace.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IAI.h"
#include "../../Sim/Simulation.h"
void GPS_Disengage();
int FEngMapJoyportToJoyParam(int joyport);

#pragma optimize("w", on)
EShowResults::EShowResults(FERESULTTYPE pResultType,bool checkPausePermission)
    : Event(sizeof(EShowResults)),fResultType(pResultType),checkPausePermission_(checkPausePermission)
{
    if(!FEManager::IsOkayToRequestPauseSimulation(0,true,false) && checkPausePermission_)return;
    GPS_Disengage();
    const char* package;
    if(fResultType==FERESULTTYPE_RACE)package="PostRace_Results.fng";
    else if(fResultType==FERESULTTYPE_PURSUIT)package="PostRace_Pursuit.fng";
    else return;
    if(fResultType==FERESULTTYPE_PURSUIT) {
        ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
        if(simable) {
            IVehicle* vehicle;
            simable->PcQueryInterface(&vehicle);
            if(vehicle) {
                IPerpetrator* perpetrator;
                vehicle->PcQueryInterface(&perpetrator);
                IVehicleAI* ai=vehicle->GetAIVehiclePtr();
                if(ai)PostRacePursuitScreen::GetPursuitData().PopulateData(ai->GetPursuit(),perpetrator,-1);
            }
        }
    }
    int control=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    const bool split=(FEDatabase->GetGameMode()&4) && FEDatabase->iNumPlayers==2;
    if(Sim::GetUserMode()==Sim::USER_SPLIT_SCREEN || split)
        control|=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(1));
    if(cFEng::Get()->IsPackageInControl("ControllerUnplugged.fng"))cFEng::Get()->PopErrorPackage();
    cFEng::Get()->QueuePackagePush(package,0,static_cast<unsigned int>(control),false);
}
#pragma optimize("", on)

EShowResults::~EShowResults()
{
}

const char* EShowResults::GetEventName() const
{
    return "EShowResults";
}

void EShowResults_MakeEvent_Callback(const void* staticData)
{
    const EShowResults::StaticData* data=static_cast<const EShowResults::StaticData*>(staticData);
    new (static_cast<int>(sizeof(EShowResults))) EShowResults(data->fResultType,data->fCheckPausePermissionPC);
}
