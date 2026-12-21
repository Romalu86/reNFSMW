#include "AudioStateManagerTypes.hpp"
#include "../../../Gameplay/GRaceDatabase.h"
#include "../../../Gameplay/GRaceStatus.h"
#include "../../../frontend/database/FEDatabase.hpp"
#include "../../EAXAemsManager.h"
#include "../../../interfaces/simables/IVehicle.h"
#include "STATEMGR_CarState.hpp"
// Exact original type from FDR10. Its separate header path has not been
// established in the original source tree; declarations are retained here.
// The shared declaration is in AudioStateManagerTypes.hpp.
#pragma bss_seg(".bss$572")
bool CSTATEMGR_AICar::bUsingGinsu;
#pragma bss_seg(MW_ZERO_SECTION)


CSTATEMGR_AICar::CSTATEMGR_AICar()
{
    m_CarContext=static_cast<Sound::Context>(1);
    m_fConnectDistance=135.0f;
}


CSTATEMGR_AICar::~CSTATEMGR_AICar()
{
    // Original empty destructor body; original CarState/Base cleanup is implicit.
}


void CSTATEMGR_AICar::UpdateParams(float t)
{
    CSTATEMGR_CarState::UpdateParams(t);
}


#pragma optimize("y", off)
void CSTATEMGR_AICar::EnterWorld(eSndGameMode esgm)
{
    int numopponents=IVehicle::Count(VEHICLE_AIRACERS)+IVehicle::Count(VEHICLE_REMOTE);
    if (numopponents>=4) numopponents=4;
    int SFXIDs=bUsingGinsu?0x92:0x91;
    for (int n=0;n<numopponents;++n) {
        CSTATE_Base* NewAICar=CreateState(0,SFXIDs);
        NewAICar->Setup(SFXIDs);
        NewAICar->ForceCreateSFXCtrls(0xC0);
    }
    CSTATEMGR_Base::EnterWorld(esgm);
}
#pragma optimize("", on)


void CSTATEMGR_AICar::QueueSlots()
{
    bUsingGinsu=false;
    bool NoCops=FEDatabase->IsQuickRaceMode();
    GRaceParameters* race;
    if (GRaceStatus::Exists()) race=GRaceStatus::Get().GetRaceParameters();
    else race=GRaceDatabase::Get().GetStartupRace();
    if (!race) {
        EAXAemsManager::QueueSlots(eBANK_SLOT_AI_AEMS_ENGINE,4);
        return;
    }
    int engineslotsneeded=(!NoCops)+IVehicle::Count(VEHICLE_REMOTE)+IVehicle::Count(VEHICLE_AIRACERS);
    if (engineslotsneeded>4) engineslotsneeded=4;
    else if (engineslotsneeded<=2) {
        EAXAemsManager::QueueSlots(eBANK_SLOT_AI_GINA_ENGINE,1);
        bUsingGinsu=true;
    }
    EAXAemsManager::QueueSlots(eBANK_SLOT_AI_AEMS_ENGINE,engineslotsneeded);
}
