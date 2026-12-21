#include "../SFX_Common.hpp"
#include "../carsfx/CARSFX_Engine.hpp"
#include "../carsfx/CARSFX_Skids.hpp"
#include "../carsfx/CARSFX_Turbo.hpp"
#include "../carsfx/CARSFX_SparkChatter.hpp"
#include "../carsfx/CARSFX_Shifting.hpp"
#include "../carsfx/CARSFX_Nitrous.hpp"
#include "../../generated/attribsys/classes/audiosystem.h"
#include "../EAXCarState.hpp"
#include "../eaxcar.hpp"
#include "../EAXSound.hpp"
#include "../ug/SndDataParams.hpp"


void CARSFX_Nitrous::SetupLoadData()
{
    int index=(m_UGL==static_cast<eAemsUpgradeLevel>(2) || m_UGL==static_cast<eAemsUpgradeLevel>(3)) ? 1 : 0;
    LoadAsset(g_pEAXSound->GetAttributes().AEMS_NOSBanks(index),SNDPATH_NOS,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
}


void CARSFX_Shift::SetupLoadData()
{
    Attrib::Gen::shiftpattern& shift=EAXCar::g_ShiftInfo ? *EAXCar::g_ShiftInfo : m_pEAXCar->GetShiftInfo();
    LoadAsset(shift.BankName(),SNDPATH_SHIFT,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
    if (m_pEAXCar->GetEngineAttributes().Num_SweetBank()>0) {
        for (unsigned int index=0; index<m_pEAXCar->GetEngineAttributes().Num_SweetBank(); ++index)
            LoadAsset(m_pEAXCar->GetEngineAttributes().SweetBank(index),SNDPATH_ENGINE,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
    }
}


void CARSFX_SparkChatter::SetupLoadData()
{
    LoadAsset(m_pEAXCar->GetEngineAttributes().SweetBank(0),SNDPATH_ENGINE,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
}


void CARSFX_Turbo::SetupLoadData()
{
    Attrib::Gen::turbosfx& turbo=EAXCar::g_TurboInfo ? *EAXCar::g_TurboInfo : m_pEAXCar->GetTurboInfo();
    LoadAsset(turbo.BankName(),SNDPATH_TURBO,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
}


void CARSFX_Skids::SetupLoadData()
{
    int index=static_cast<int>(m_UGL);
    if (index<=0) index=0;
    else if (index>1) index=1;
    LoadAsset(g_pEAXSound->GetAttributes().AEMS_SkidBanks(index),SNDPATH_SKIDS,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
}


void CARSFX_AEMSEngine::SetupLoadData()
{
    const char* filename=m_pEAXCar->GetEngineAttributes().BankName_auxRAM(0).GetString();
    if (!filename || !*filename) return;
    SPU_or_EE=0;
    Sound::Context context=GetPhysCar()->GetContext();
    eBANK_SLOT_TYPE slot=eBANK_SLOT_NONE;
    if (context==static_cast<Sound::Context>(1) || context==static_cast<Sound::Context>(2)) slot=eBANK_SLOT_AI_AEMS_ENGINE;
    SPU_or_EE=1;
    LoadAsset(m_pEAXCar->GetEngineAttributes().BankName_mainRAM(),SNDPATH_ENGINE,SDT_AEMS_ASYNCSPUMEM,slot,true);
}


#pragma inline_depth(0)
void CARSFX_SingleGinsuEng::SetupLoadData()
{
    Sound::Context context=GetPhysCar()->GetContext();
    if (context==static_cast<Sound::Context>(1) || context==static_cast<Sound::Context>(2)) {
        SPU_or_EE=1;
        LoadAsset(m_pEAXCar->GetEngineAttributes().BankName_mainRAM(),SNDPATH_ENGINE,SDT_AEMS_AUDIOMEM,eBANK_SLOT_AI_AEMS_ENGINE,true);
        LoadAsset(m_pEAXCar->GetEngineAttributes().Filename_GinsuAccel(),SNDPATH_ENGINE,SDT_GENERIC_DATA,eBANK_SLOT_AI_GINA_ENGINE,true);
    } else {
        LoadAsset(m_pEAXCar->GetEngineAttributes().BankName_mainRAM(),SNDPATH_ENGINE,SDT_AEMS_AUDIOMEM,eBANK_SLOT_NONE,true);
        SPU_or_EE=1;
        LoadAsset(m_pEAXCar->GetEngineAttributes().Filename_GinsuAccel(),SNDPATH_ENGINE,SDT_GENERIC_DATA,eBANK_SLOT_NONE,true);
    }
}
#pragma inline_depth()


void CARSFX_DualGinsuEng::SetupLoadData()
{
    SPU_or_EE=1;
    LoadAsset(m_pEAXCar->GetEngineAttributes().BankName_mainRAM(),SNDPATH_ENGINE,SDT_AEMS_AUDIOMEM,eBANK_SLOT_NONE,true);
    LoadAsset(m_pEAXCar->GetEngineAttributes().Filename_GinsuAccel(),SNDPATH_ENGINE,SDT_GENERIC_DATA,eBANK_SLOT_NONE,true);
    LoadAsset(m_pEAXCar->GetEngineAttributes().Filename_GinsuDecel(),SNDPATH_ENGINE,SDT_GENERIC_DATA,eBANK_SLOT_NONE,true);
}


void SFX_Common::SetupLoadData()
{
    LoadAsset(g_pEAXSound->GetAttributes().AEMS_FEBanks(1),SNDPATH_GLOBAL,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
    if (g_pEAXSound->GetSndGameMode()==static_cast<eSndGameMode>(1))
        LoadAsset(g_pEAXSound->GetAttributes().AEMS_FEBanks(0),SNDPATH_FE,SDT_AEMS_ASYNCSPUMEM,eBANK_SLOT_NONE,true);
}
