#include "SoundConn.h"
#include <new>
#include <algorithm>
#include <cstring>
#include "../Gameplay/GRaceStatus.h"
#include "../Gameplay/GRaceDatabase.h"
#include "States/Managers/STATEMGR_CarState.hpp"
#include "States/Managers/AudioStateManagerTypes.hpp"
#include "States/Managers/STATEMGR_PlayerCar.hpp"
#include "States/Managers/STATEMGR_CopCar.hpp"
#include "States/Managers/STATEMGR_DriveBy.hpp"
#include "STICH_Playback.h"
#include "../EAXSound/SndCamera.hpp"
#include "States/STATE_Helicopter.hpp"
#include "../Sim/Simulation.h"
#include "../misc/QueuedFile.hpp"
#include "../misc/bFile.hpp"
#include "Dynamic_Mixer/NFSMixMaster.hpp"
#include "SFXCTL/SFXCTL_NISReving.hpp"
#include "../generated/attribsys/classes/audiosystem.h"
#include "../speech/SpeechCache.h"
#include "carsfx/SFXObj_Pathfinder.hpp"
#include "Stream/SpeechManager.hpp"
#include "../Sim/SimTypes.h"
#include "EAXCarState.hpp"
#include "carsfx/SFXObj_NISStream.hpp"
// Original PC audio switches008F86FC/008F8700/008F8704 are initialized to1.
#pragma data_seg(".data$086")
int IsAudioStreamingEnabled = 1;
#pragma data_seg()
#pragma data_seg(".data$D07")
int IsSpeechEnabled = 1;
#pragma data_seg()
#pragma data_seg(".data$088")
int IsNISAudioEnabled = 1;
#pragma data_seg()
#include "EAXAemsManager.h"
#include "../frontend/database/FEDatabase.hpp"
#include "../Generated/Messages/MControlPathfinder.h"
#include "eaxcar.hpp"
// PC 008F86F8: original audio enable switch, initialized to one.
#pragma data_seg(".data$085")
int IsSoundEnabled = 1;
#pragma data_seg()
#include "EAXSound.hpp"
#include "SndBase.hpp"
#include "SFX_base.hpp"
#include "States/Managers/STATEMGR_Base.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bware.hpp"

// PC008EE560 initially points to008967D4, the original "CSISSOUND" string.
#pragma data_seg(push, ".data$453")
const char* g_pcsCSISAllocString = "CSISSOUND";
#pragma data_seg(pop)
// PC 00911FE0: observed static storage and original initial bytes 00000000.
#pragma bss_seg(".bss$095")
unsigned int SoundRandomSeed;
#pragma bss_seg(MW_ZERO_SECTION)
// PC00911E9C, BSS32; PS2 raw G5368 resolves to ar1;0;31;2.
char csCSISdebug[32] = {};
extern int g_DMIX_DummyInputBlock[16];
#pragma bss_seg(push, ".bss$677")
CSTATEMGR_Base* EAXSound::m_pStateMgr[13];
#pragma bss_seg(pop)

// PC 00911FA8; original raw global g_pEAXSound.
EAXSound* g_pEAXSound;
void* NullPointer=0;


eSndAudioMode EAXSound::GetDefaultPlatformAudioMode()
{
    return AUDIO_MODE_STEREO;
}

// PC 00911FE8; raw global 00A9FD00.
#pragma bss_seg(push, ".bss$678")
unsigned int g_ActiveCtlStates;
#pragma bss_seg(pop)
unsigned int g_PrevActiveCtlStates;
unsigned int g_ActiveSFXStates;
unsigned int g_PrevActiveSFXStates;
bool RUN_SOUND_STATE = true;
unsigned int g_CtlStateActions[18] = {
    0xffffffffu, 63u, 0u, 28u, 190u, 188u, 1145u, 289u, 512u,
    51u, 2104u, 127u, 1u, 127u, 56u, 4096u, 0xffffffffu, 0xffffffffu
};



bool g_EAXIsPaused()
{
    if ((g_ActiveCtlStates & 0x3b) != 0 || (g_ActiveCtlStates & 0x34800) != 0) return true;
    return false;
}


void EAXSound::SetCsisName(const char* name)
{
    g_pcsCSISAllocString = name;
}


void EAXSound::SetCsisName(SndBase* sound)
{
    bSPrintf(csCSISdebug, " %s, 0x%x ", sound->GetTypeName(), sound->GetUniqueID());
    g_pcsCSISAllocString = csCSISdebug;
}


int EAXSound::GetStateRefCount(int state)
{
    CSTATEMGR_Base* manager = m_pStateMgr[state];
    return manager ? manager->GetStateObjCount() : 0;
}


void EAXSound::SetSndBaseObject(SndBase* sound , eMAINMAPSTATES state , int type , int instance )
{

}


SFX_Base* EAXSound::GetSFXBase_Object(int nID)
{
    SFX_Base* ReturnObj = 0;
    const unsigned int nState = (static_cast<unsigned int>(nID) >> 16) & 255;
    if (m_pStateMgr[nState]) {
        const int nInstanceID = (nID >> 11) & 31;
        if (!m_pStateMgr[nState]->GetStateObj(nInstanceID)) return 0;
        if ((static_cast<unsigned int>(nID) & 0xE0000000U) == 0x40000000U) {
            const int SFXID_Number = (nID >> 4) & 127;
            ReturnObj = static_cast<SFX_Base*>(m_pStateMgr[nState]->GetStateObj(nInstanceID)->GetSFXObject(SFXID_Number));
        }
    }
    return ReturnObj;
}


SndBase* EAXSound::GetSndBase_Object(int id)
{
    unsigned int state = (static_cast<unsigned int>(id) >> 16) & 255;
    if (!m_pStateMgr[state]) return 0;
    int instance = (id >> 11) & 31;
    int sfx = (id >> 4) & 127;
    if (!m_pStateMgr[state]->GetStateObj(instance)) return 0;
    SndBase* sound = 0;
    unsigned int group = static_cast<unsigned int>(id) & 0xE0000000U;
    if (group == 0x40000000U)
        sound = m_pStateMgr[state]->GetStateObj(instance)->GetSFXObject(sfx);
    if (group == 0x60000000U)
        sound = m_pStateMgr[state]->GetStateObj(instance)->GetSFXCTLObject(sfx);
    return sound ? sound : 0;
}


int* EAXSound::GetPointerCallback(int id)
{
    SndBase* sound = GetSndBase_Object(id);
    return sound ? sound->GetOutputBlockPtr() : g_DMIX_DummyInputBlock;
}


void EAXSound::SetSFXOutCallback(int id, int* output)
{
    SndBase* sound = GetSndBase_Object(id);
    if (sound) sound->SetOutputsPtr(output);
    for(int i=0; i<15; ++i) output[i]=0;
}


bool EAXSound::SetSFXInputCallback(int id, int* input)
{
    SndBase* sound = GetSndBase_Object(id);
    if (sound) {
        sound->SetInputsPtr(input);
        CSTATE_Base* state = sound->GetStateBase();
        if (state) return state->IsAttached();
    }
    return false;
}


float EAXSound::Random(float range)
{
    return bRandom(range, &SoundRandomSeed);
}


void EAXSound::ReInitMasterVolumes()
{

}


void EAXSound::PlayEATraxSong(int song )
{

}


void EAXSound::PauseFEMusic(const char* reason )
{

}


void EAXSound::ResumeFEMusic()
{

}


void EAXSound::DebugAndProfile()
{

}


EAXCar* EAXSound::ConnectCarSnd(EAX_CarState* car )
{
    return 0;
}


void EAXSound::StopSND11()
{

}


void EAXSound::StartSND11()
{

}


void EAXSound::EnterPauseMenu(eSNDPAUSE_REASON reason )
{

}


void EAXSound::ExitPauseMenu(eSNDPAUSE_REASON reason )
{

}


void EAXSound::PlayUISoundFX(eMenuSoundTriggers trigger)
{
    if (!IsSoundEnabled) return;
    if (static_cast<int>(trigger) < 23)
    {
        if (m_pCmnSnd) m_pCmnSnd->Play(trigger);
    }
    else if (static_cast<int>(trigger) < 160)
    {
        if (m_pFESnd) m_pFESnd->Play(static_cast<eMenuSoundTriggers>(static_cast<int>(trigger) - 23));
    }
}


void EAXSound::StopUISoundFX(eMenuSoundTriggers trigger)
{
    if (!IsSoundEnabled) return;
    if (static_cast<int>(trigger) < 23)
    {
        if (m_pCmnSnd) m_pCmnSnd->Stop(trigger);
    }
    else
    {
        if (m_pFESnd) m_pFESnd->Stop(static_cast<eMenuSoundTriggers>(static_cast<int>(trigger) - 23));
    }
}


Sound::stSongInfo* EAXSound::GetNewSongInfo()
{
    Sound::stSongInfo* result = 0;
    if (m_pNewSongInfoSt) {
        result = m_pNewSongInfoSt;
        m_pNewSongInfoSt = 0;
    }
    return result;
}


EAXCar* EAXSound::GetPlayerTunerCar(int index)
{
    CSTATEMGR_Base* manager = m_pStateMgr[eMM_PLAYERCAR];
    if (manager) return static_cast<EAXCar*>(manager->GetStateObj(index));
    return 0;
}


EAXCar* EAXSound::GetAITunerCar(int index)
{
    CSTATEMGR_Base* manager = m_pStateMgr[eMM_AIRACECAR];
    if (manager) return static_cast<EAXCar*>(manager->GetStateObj(index));
    return 0;
}


#pragma optimize("s", on)
void EAXSound::PlayFEMusic(int index )
{
    UCrc32 target("Pathfinder5");
    MControlPathfinder(true, 0, 0, 0).Send(target);
}
#pragma optimize("", on)


unsigned int EAXSound::Random(int range)
{
    return bRandom(range, &SoundRandomSeed);
}

// Original global declaration and native initialized data; zero function credits.
#pragma data_seg(push, ".data$454")
float g_fMasterSFXVolume = 1.0f;
#pragma data_seg(pop)

// Original global declaration and native initialized data; zero function credits.
#pragma data_seg(push, ".data$455")
int g_iMasterSFXVolume = 32767;
#pragma data_seg(pop)

// Original global declaration and native initialized data; zero function credits.
#pragma data_seg(push, ".data$456")
float g_SliderValue = -1.0f;
#pragma data_seg(pop)


void EAXSound::UpdateVolumes(AudioSettings* settings, float volume)
{
    m_pCurAudioSettings = settings;
    ReInitMasterVolumes();
    g_fMasterSFXVolume = settings->AmbientVol;
    g_iMasterSFXVolume = static_cast<int>(g_fMasterSFXVolume * 32767.0f);
    g_SliderValue = volume;
}


bool EAXSound::AreResourceLoadsPending()
{
    if (gAEMSMgr.m_pCurLoadSDLP != 0 ||
        gAEMSMgr.mPcPendingAsyncResolveCount != 0 ||
        gAEMSMgr.m_IsWaitingForFileCB ||
        gAEMSMgr.m_nCurLoadedBankIndex < gAEMSMgr.m_nEndOfList - 1) return true;
    return false;
}


void EAXSound::QueueNISStream(unsigned int animation, int collection, void (*callback)(unsigned int, int))
{
    if (IsSoundEnabled && IsAudioStreamingEnabled) {
        SFXObj_NISStream* stream=static_cast<SFXObj_NISStream*>(GetSFXBase_Object(0x40000050));
        stream->QueueNISStream(animation, collection, callback, false);
    }
}


void EAXSound::AttachPlayerCars()
{
    int attached=0;
    for (int index=0; index<EAX_CarState::Count(); ++index) {
        EAX_CarState* car=EAX_CarState::GetList()[index];
        if (car->GetContext() != Sound::CONTEXT_PLAYER) continue;
        ++attached;
        CSTATE_Base* state=m_pStateMgr[eMM_PLAYERCAR]->GetFreeState(car);
        if (!state) continue;
        state->Attach(EAX_CarState::GetList()[index]);
        if (Sim::GetUserMode() == static_cast<Sim::eUserMode>(1) && attached==2) break;
        if (Sim::GetUserMode() != static_cast<Sim::eUserMode>(1) && attached==1) break;
    }
}

#pragma bss_seg(push, ".bss$679")
bool bIsMapInQueuedFileLoad;
#pragma bss_seg(pop)


void EAXSound::MixMapReadyCallback()
{
    bIsMapInQueuedFileLoad=false;
    for (int index=0; index<13; ++index) {
        CSTATEMGR_Base* manager=m_pStateMgr[index];
        if (manager) manager->SafeConnectOrphanObjects();
    }
    g_pEAXSound->AttachPlayerCars();
}


#pragma optimize("s", on)
#pragma auto_inline(off)
void EAXSound::SetSFXBaseObject(SFX_Base* sound, eMAINMAPSTATES state, int type, int instance )
{
    if (state == eMM_MAIN) {
        switch (type) {
        case 1:
            Speech::Manager::AttachSFXOBJ(COPSPEECH_MODULE, sound, SFXOBJ_SPEECH);
            break;
        case 5:
        case 6:
            Speech::Manager::AttachSFXOBJ(NISSFX_MODULE, sound, static_cast<eSFXOBJ_MAIN_TYPES>(type));
            break;
        case 7:
            if (m_pFESnd) m_pFESnd->m_pSFXOBJ_FEHUD = sound;
            if (m_pCmnSnd) m_pCmnSnd->m_pSFXOBJ_FEHUD = sound;
            break;
        default:
            break;
        }
    } else if (state == static_cast<eMAINMAPSTATES>(7)) {
        Speech::Manager::AttachSFXOBJ(NISSFX_MODULE, sound, static_cast<eSFXOBJ_MAIN_TYPES>(type));
    }
}
#pragma auto_inline(on)
#pragma optimize("", on)


void EAXSound::START_321Countdown()
{
    if (IsSoundEnabled && IsAudioStreamingEnabled) {
        SFXObj_Pathfinder* pathfinder=static_cast<SFXObj_Pathfinder*>(GetSFXBase_Object(0x40010010));
        if (pathfinder) pathfinder->m_Flags |= 1u;
        SFXObj_NISStream* stream=static_cast<SFXObj_NISStream*>(GetSFXBase_Object(0x40000050));
        if (stream) stream->StartNIS();
    }
}


eSndAudioMode EAXSound::SetAudioRenderMode(eSndAudioMode mode)
{
    EAXSND8Wrapper* wrapper = m_pEAXSND8Wrapper;
    if (!IsSoundEnabled) {
        IsNISAudioEnabled = 0;
        IsSpeechEnabled = 0;
        IsAudioStreamingEnabled = 0;
        return mode;
    }
    wrapper->m_eCurrentAudioMode = mode;
    wrapper->SetSnd8RenderMode(mode);
    return wrapper->m_eCurrentAudioMode;
}


eSndAudioMode EAXSound::SetAudioModeFromMemoryCard(eSndAudioMode mode)
{
    EAXSND8Wrapper* wrapper = m_pEAXSND8Wrapper;
    if (!IsSoundEnabled) {
        IsNISAudioEnabled = 0;
        IsSpeechEnabled = 0;
        IsAudioStreamingEnabled = 0;
        return mode;
    }
    wrapper->m_eCurrentAudioMode = mode;
    return mode;
}


void EAXSound::RestoreDriver()
{
    if (m_pEAXSND8Wrapper) Snd::System::Restore();
}


EAXSound::EAXSound()
{
    mAttributes=0;
    mLocalAttr=0;
    m_pEAXSND8Wrapper=0;
    m_bAudioIsPaused=false;
    mPcUiPauseOverride=false;
    m_eSndGameMode=SND_MODE_NONE;
    m_prevSndGameMode=SND_MODE_NONE;
    m_pStreamManager=0;
    m_nStereoUpgradeLevel=0;
    m_bIsPaused=false;
    m_pCurAudioSettings=0;
    m_nSpeechLoadBankIndex=0;
    m_pcsCsisName=const_cast<char*>("SOUND");
    m_ePlayerMixMode=static_cast<e3DPlayerMix>(0);
    m_pNewSongInfoSt=0;
    bPlayCarSounds=true;
    EngineLoadingBlocked=false;
    FrameCnt=0;
    m_bIsSpecialUGMovie=false;
    m_pCmnSnd=0;
    m_pFESnd=0;
    m_pSTICH_Playback=0;
    m_pNFSLiveLink=0;
    m_pNFSMixMaster=0;
    bPlayCameraSnapShot=false;
    mmsgMRestartRace=0;
    mPcPauseMenuFlag=false;
    mEventID=0;
    mData.fEventID=0xF2D10992u;
}


EAXSound::~EAXSound()
{
    gSpeechCache.Dump();
    if (mAttributes) { delete mAttributes; mAttributes=0; }
    if (mLocalAttr) { delete mLocalAttr; mLocalAttr=0; }
    if (m_pCmnSnd) { delete m_pCmnSnd; m_pCmnSnd=0; }
    if (m_pFESnd) { delete m_pFESnd; m_pFESnd=0; }
    if (m_pEAXSND8Wrapper) { delete m_pEAXSND8Wrapper; m_pEAXSND8Wrapper=0; }
    delete g_pNISRevMgr;
}

bool EAXSound::m_bAreInGameBanksLoaded;


void EAXSound::CloseSound()
{
    m_bAreInGameBanksLoaded=false;
    for (int index=0; index<13; ++index) {
        CSTATEMGR_Base* manager=m_pStateMgr[index];
        if (manager) manager->ExitWorld();
    }
    while (gAEMSMgr.AreResourceLoadsPending()) {
        g_pEAXSound->Update(0.1f);
        ServiceQueuedFiles();
    }
    if (m_pNFSMixMaster) m_pNFSMixMaster->DestroyMainMainMap();
    if (g_pNISRevMgr) g_pNISRevMgr->CloseNIS();
    bSyncTaskRun();
}


float EAXSound::GetCurMusicVolume()
{
    if (m_eSndGameMode==SND_FRONTEND) return m_pCurAudioSettings->FEMusicVol*m_pCurAudioSettings->MasterVol;
    return m_pCurAudioSettings->IGMusicVol*m_pCurAudioSettings->MasterVol;
}


int EAXSound::GetMasterVolume(eMasterMixChannel channel)
{
    if (!m_pCurAudioSettings) return 0;
    switch (channel) {
    case eMASTER_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->MasterVol)*32767.0f);
    case eSPEECH_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->SpeechVol)*m_pCurAudioSettings->MasterVol*m_pCurAudioSettings->MasterVol*32767.0f);
    case eMUSIC_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->IGMusicVol)*m_pCurAudioSettings->MasterVol*m_pCurAudioSettings->MasterVol*32767.0f);
    case eFEMUSIC_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->FEMusicVol)*m_pCurAudioSettings->MasterVol*m_pCurAudioSettings->MasterVol*32767.0f);
    case eSFX_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->SoundEffectsVol)*m_pCurAudioSettings->MasterVol*m_pCurAudioSettings->MasterVol*32767.0f);
    case eENGINE_VOL:
    case eTIRE_VOL: return static_cast<int>(static_cast<float>(m_pCurAudioSettings->CarVol)*m_pCurAudioSettings->MasterVol*m_pCurAudioSettings->MasterVol*32767.0f);
    default: return 32767;
    }
}


void SoundPause(bool pause , eSNDPAUSE_REASON reason )
{

}


void LoadAemsFrontEnd(void (*callback)(int), int parameter)
{
    if (IsSoundEnabled == 1) g_pEAXSound->LoadFrontEndSoundBanks(callback, parameter);
    else callback(parameter);
}


void UnloadAemsInGame()
{
    if (IsSoundEnabled == 1) g_pEAXSound->UnLoadInGameSoundBanks();
}

// PC 004AE8D0; R24 independent native audit in evidence.
void g_AdjustVolPause(int& Volume)
{
    if (g_pEAXSound->m_bIsPaused) Volume=0;
}

// PC 004B8D50; R24 independent native audit in evidence.
bool EAXSound::IsNISStreamQueued()
{
    if (!IsSoundEnabled || !IsAudioStreamingEnabled) return true;
    GetSFXBase_Object(0x40000050);
    return SFXObj_NISStream::m_bNISAudioStreamReady;
}

// PC 004B8D80; R24 independent native audit in evidence.
void EAXSound::PlayNIS()
{
    if (!IsSoundEnabled || !IsAudioStreamingEnabled) return;
    static_cast<SFXObj_NISStream*>(GetSFXBase_Object(0x40000050))->StartNIS();
}

// PC 004AF0A0; R24 independent native audit in evidence.
CSTATE_Helicopter* EAXSound::SpawnHelicopter(EAX_HeliState* pHeli)
{
    if (!IsSoundEnabled) return 0;
    CSTATE_Base* newheli=m_pStateMgr[eMM_HELICOPTER]->GetFreeState(pHeli);
    if (newheli) {
        newheli->Attach(pHeli);
        return static_cast<CSTATE_Helicopter*>(newheli);
    }
    return 0;
}

// PC 004AF0E0; R24 independent native audit in evidence.
void EAXSound::DestroyEAXHeli(EAX_HeliState* pHeli)
{
    if (!IsSoundEnabled) return;
    CSTATE_Base* newheli=m_pStateMgr[eMM_HELICOPTER]->GetStateObj(pHeli);
    if (newheli) newheli->Detach();
}

// PC 004D0A40; R24 independent native audit in evidence.
void CloseSound()
{
    if (IsSoundEnabled) g_pEAXSound->CloseSound();
}

// PC 004D1CC0; R24 independent native audit in evidence.
void InitializeSoundLoad()
{
    g_pEAXSound->InitializeSoundBootLoad();
}

// PC 004D19F0; R24 independent native audit in evidence.
void UnloadAemsFrontEnd()
{
    if (IsSoundEnabled==1) g_pEAXSound->UnloadFrontEndSoundBanks();
}

// PC 004D1A10; R24 independent native audit in evidence.
void LoadAemsInGame(void (*callback)(int), int callback_param)
{
    if (IsSoundEnabled==1) g_pEAXSound->LoadInGameSoundBanks(callback,callback_param);
    else callback(callback_param);
}

// PC 004CEFB0; R24 independent native audit in evidence.
void g_LoadSndAsset(Attrib::StringKey filename, eSNDDATAPATH path, eSNDDATATYPE datatype)
{
    stSndAssetQueue requeststruct;
    requeststruct.Asset.FileName=filename;
    requeststruct.Asset.DataPath=path;
    requeststruct.Asset.eDataType=datatype;
    gAEMSMgr.QueueFileLoad(requeststruct,eBANK_SLOT_NONE);
}

// Original array, defined by SFXObj_Reverb.cpp; PC008EFCC0 has12 filenames.
extern char* csfxedit[12];

// PC 004CF010..004CF507. Every bank request remains in native order, with
// a fresh global attribute lookup before each request.
void LoadCommonIngameFiles()
{
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_FEBanks(1), SNDPATH_GLOBAL, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_EnvBanks(), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(5), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(4), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(3), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(1), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_RNBanks(), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(Attrib::StringKey("SIREN_MB.abk"), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_StitchBanks(0), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_StitchBanks(2), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_StitchBanks(1), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(2), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_WNBanks(0), SNDPATH_INGAME, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(6), SNDPATH_ENGINE, SDT_AEMS_ASYNCSPUMEM);
    g_LoadSndAsset(g_pEAXSound->GetAttributes().AEMS_MiscBanks(7), SNDPATH_ENGINE, SDT_AEMS_ASYNCSPUMEM);
    for (int index = 0; index < 12; ++index) {
        Attrib::StringKey filename(csfxedit[index]);
        stSndAssetQueue request;
        request.Asset.FileName = filename;
        request.Asset.DataPath = SNDPATH_FXEDIT;
        request.Asset.eDataType = SDT_GENERIC_DATA;
        gAEMSMgr.QueueFileLoad(request, eBANK_SLOT_NONE);
    }
}

// PC 004B9030; R24 independent native audit in evidence.
void EAXSound::CommitAssets()
{
    CSTATEMGR_CarState::ResolveCarBanks();
    for (CarSoundConn** iter = CarSoundConn::GetList().begin();
         iter!=CarSoundConn::GetList().end(); ++iter) {
        CarSoundConn* pconn=*iter;
        if (!pconn->mConnected) pconn->mConnected=true;
    }
}

// Original free registration functions; already implemented in Registration.cpp.
void RegisterStates();
void RegisterSFX();

// PC 004D1B30; R24 independent native audit in evidence.
void EAXSound::InitializeSoundBootLoad()
{
    if (!IsSoundEnabled) return;
    mAttributes=new Attrib::Gen::audiosystem(0x7E4B0ED2u,0,0);
    RefreshLocalAttr();
    gAEMSMgr.Init();
    gSpeechCache.Init(0x50000);
    CSTATEMGR_Base::ClearClassLists();
    RegisterStates();
    RegisterSFX();
}

// Original enum identity; raw FDR21/01362FF8. Native globals below use
// temporary R24 names until their candidate original spellings are bound.
enum eLanguages;
eLanguages GetCurrentLanguage();
extern int SkipFE;
// PC 009260A8: observed static storage and original initial bytes 00000000.
eLanguages gPcAudioLocaleOverrideLanguage = static_cast<eLanguages>(0);

// PC 004AED40; R24 independent native audit in evidence.
void EAXSound::RefreshLocalAttr()
{
    if (mLocalAttr) {
        delete mLocalAttr;
        mLocalAttr=0;
    }
    switch (static_cast<int>(SkipFE ? gPcAudioLocaleOverrideLanguage : GetCurrentLanguage())) {
    case static_cast<eLanguages>(1):
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(1).GetCollectionWithDefault(),0,0);
        break;
    case static_cast<eLanguages>(2):
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(2).GetCollectionWithDefault(),0,0);
        break;
    case static_cast<eLanguages>(3):
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(3).GetCollectionWithDefault(),0,0);
        break;
    case static_cast<eLanguages>(4):
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(4).GetCollectionWithDefault(),0,0);
        break;
    case static_cast<eLanguages>(10):
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(5).GetCollectionWithDefault(),0,0);
        break;
    default:
        mLocalAttr=new Attrib::Gen::audiosystem(mAttributes->Locales(0).GetCollectionWithDefault(),0,0);
        break;
    }
}

// PC 004AF110; R24 independent native audit in evidence.
void EAXSound::DestroyEAXCar(EAX_CarState* pCar)
{
    if (!IsSoundEnabled) return;
    CSTATE_Base* attachedcar=0;
    switch (pCar->GetContext()) {
    case Sound::CONTEXT_PLAYER:
        if (m_pStateMgr[2]) attachedcar=m_pStateMgr[2]->GetStateObj(pCar);
        break;
    case Sound::CONTEXT_AIRACER:
        if (m_pStateMgr[3]) attachedcar=m_pStateMgr[3]->GetStateObj(pCar);
        break;
    case Sound::CONTEXT_COP:
        if (m_pStateMgr[4]) attachedcar=m_pStateMgr[4]->GetStateObj(pCar);
        break;
    case Sound::CONTEXT_TRAFFIC:
        if (m_pStateMgr[5]) attachedcar=m_pStateMgr[5]->GetStateObj(pCar);
        break;
    default:
        if (m_pStateMgr[12]) attachedcar=m_pStateMgr[12]->GetStateObj(pCar);
        break;
    }
    if (attachedcar) attachedcar->Detach();
    CSTATEMGR_CarState::DestroyCar(pCar);
}

// PC 004B9080; R24 independent native audit in evidence.
void SetSoundControlState(bool bON, eSNDCTLSTATE esndstate, char* Reason )
{
    if (!RUN_SOUND_STATE) return;
    EAXSound* nativeSound = g_pEAXSound;
    if (!nativeSound || !IsSoundEnabled) return;
    if (nativeSound->mPcPauseMenuFlag && !bON && esndstate != SNDSTATE_ERROR &&
        static_cast<int>(esndstate) < 6 && static_cast<int>(esndstate) > 10) return;
    unsigned int nativeControlStates = g_ActiveCtlStates;
    unsigned int nativeBit = 1u << (static_cast<unsigned int>(esndstate) & 31u);
    int state = static_cast<int>(nativeControlStates & nativeBit);
    if (state && bON) return;
    if (!state && !bON) return;
    g_PrevActiveCtlStates = nativeControlStates;
    g_PrevActiveSFXStates = g_ActiveSFXStates;
    if (bON) nativeControlStates |= nativeBit;
    else nativeControlStates &= ~nativeBit;
    g_ActiveCtlStates = nativeControlStates;
    g_ActiveSFXStates = 0;
    unsigned int nativeActiveSFX = 0;
    for (int n = 0; n < 18; ++n) {
        if (nativeControlStates & (1u << n)) nativeActiveSFX |= g_CtlStateActions[n];
    }
    g_ActiveSFXStates = nativeActiveSFX;
    for (int n = 0; n < 13; ++n) {
        if (n) nativeSound = g_pEAXSound;
        nativeBit = 1u << n;
        if (((nativeActiveSFX ^ g_PrevActiveSFXStates) & nativeBit) == 0) continue;
        EAXS_StreamManager* nativeStreamManager = nativeSound->GetStreamManager();
        if (!nativeStreamManager || n > 2) continue;
        EAXS_StreamChannel* nativeChannel = nativeStreamManager->GetStreamChannel(n == 0 ? 1 : (n == 1 ? 0 : 2));
        if (!nativeChannel) continue;
        if (nativeActiveSFX & nativeBit) nativeChannel->Pause();
        else nativeChannel->Resume();
        nativeActiveSFX = g_ActiveSFXStates;
    }
}

#include "../../tools/attribsys/runtime/attribhash.h"

// PC 004C2340..004C36FA; original FDR9 own EAXSound.cpp procedure.
#pragma inline_depth(1)
void FESoundControl(bool bOn, const char* name)
{
    if (!g_pEAXSound)
        return;
    const unsigned int key = Attrib::StringHash32(name);
    const Attrib::StringKey packages[] = {
        Attrib::StringKey("Pause_Main.fng"),
        Attrib::StringKey("Pause_Options.fng"),
        Attrib::StringKey("Pause_Controller.fng"),
        Attrib::StringKey("InGamePhotoMaster.fng"),
        Attrib::StringKey("EA_Trax.fng"),
        Attrib::StringKey("FadeScreen.fng"),
        Attrib::StringKey("SMS_Message.fng"),
        Attrib::StringKey("BUSTED_OVERLAY.fng"),
        Attrib::StringKey("SixDaysLater.fng"),
        Attrib::StringKey("InGame_MC_Main_GC.fng"),
        Attrib::StringKey("InGameAnyMovie.fng"),
        Attrib::StringKey("Pause_Performance_Tuning.fng"),
        Attrib::StringKey("InGame_MC_Main.fng"),
        Attrib::StringKey("InGameDialog.fng"),
        Attrib::StringKey("WS_InGameAnyMovie.fng"),
        Attrib::StringKey("InGameAnyMovie.fng"),
        Attrib::StringKey("InGameAnyTutorial.fng"),
        Attrib::StringKey("FEAnyMovie.fng"),
        Attrib::StringKey("WS_FEAnyMovie.fng"),
        Attrib::StringKey("FEAnyTutorial.fng"),
        Attrib::StringKey("InGameAnyTutorial.fng"),
        Attrib::StringKey("LS_EALogo.fng"),
        Attrib::StringKey("LS_EA_hidef.fng"),
        Attrib::StringKey("LS_PSA.fng"),
        Attrib::StringKey("MW_LS_IntroFMV.fng"),
        Attrib::StringKey("MW_LS_AttractFMV.fng"),
        Attrib::StringKey("WS_LS_EALogo.fng"),
        Attrib::StringKey("WS_LS_EA_hidef.fng"),
        Attrib::StringKey("WS_LS_PSA.fng"),
        Attrib::StringKey("WS_LS_IntroFMV.fng"),
        Attrib::StringKey("WS_MW_LS_AttractFMV.fng"),
        Attrib::StringKey("PostRace_MilestoneRewards.fng"),
        Attrib::StringKey("PostRace_Pursuit.fng"),
        Attrib::StringKey("Game_StartRace"),
        Attrib::StringKey("InGameMilestones.fng"),
        Attrib::StringKey("InGameBounty.fng"),
        Attrib::StringKey("InGameRaceSheet.fng"),
        Attrib::StringKey("Pause_PC_Controller.fng"),
        Attrib::StringKey("Pause_PCDisplayOptions.fng")
    };
    bStringHash(name);
    int index = -1;
    for (int i = 0; i < 39; ++i)
    {
        if (key == packages[i].GetHash32())
        {
            index = i;
            break;
        }
    }
    EAXSound* sound = g_pEAXSound;
    if (sound->GetSndGameMode() == SND_FRONTEND)
    {
        if (index == 10 || index >= 14)
            SetSoundControlState(bOn, SNDSTATE_FMV, const_cast<char*>(name));
        return;
    }
    switch (index)
    {
    case 0:
    case 1:
    case 2:
    case 11:
    case 37:
    case 38:
        sound->mPcPauseMenuFlag = bOn;
        SetSoundControlState(bOn, SNDSTATE_PAUSE, const_cast<char*>(name));
        return;
    case 3:
        SetSoundControlState(bOn, SNDSTATE_PAUSE, const_cast<char*>(name));
        return;
    case 4:
    case 5:
    case 6:
    case 7:
    case 13:
        return;
    case 8:
        SetSoundControlState(bOn, SNDSTATE_PAUSE, const_cast<char*>(name));
        SetSoundControlState(bOn, SNDSTATE_OFF, const_cast<char*>(name));
        return;
    case 9:
    case 12:
        if (!sound->mPcPauseMenuFlag)
            SetSoundControlState(bOn, SNDSTATE_PAUSE, const_cast<char*>(name));
        return;
    case 16:
    case 20:
        SetSoundControlState(bOn, SNDSTATE_FMV, const_cast<char*>(name));
        SetSoundControlState(bOn, SNDSTATE_MINILOAD, const_cast<char*>(name));
        return;
    case 10:
    case 14:
    case 15:
    case 17:
    case 18:
    case 19:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        if (bOn)
            SetSoundControlState(true, SNDSTATE_FMV, const_cast<char*>(name));
        else
        {
            SetSoundControlState(false, SNDSTATE_FMV, const_cast<char*>(name));
            SetSoundControlState(true, SNDSTATE_MINILOAD, const_cast<char*>(name));
        }
        return;
    case 31:
    case 32:
        SetSoundControlState(bOn, SNDSTATE_FE_SMS_MESSAGE, const_cast<char*>(name));
        return;
    case 33:
        SetSoundControlState(bOn, SNDSTATE_MINILOAD, const_cast<char*>(name));
        return;
    case 34:
    case 35:
    case 36:
        if (Speech::Manager::GetSpeechModule(1))
            Speech::Manager::GetSpeechModule(1)->PurgeSpeech();
        SetSoundControlState(bOn, SNDSTATE_FE_UPSCREEN, const_cast<char*>(name));
        return;
    default:
        SetSoundControlState(bOn, SNDSTATE_FE_UPSCREEN, const_cast<char*>(name));
        return;
    }
}
#pragma inline_depth()

// Original FDR9 A9FBC8/A9FBD4, native zero-initialized bytes911FE4/911FE5.
bool gb_DORESTART_RACE;
bool gb_Is321;

// PC 004C1C60; R24 independent native audit in evidence.
void EAXSound::NISFinished()
{
    if (!IsSoundEnabled || !IsAudioStreamingEnabled) return;
    static_cast<SFXObj_NISStream*>(GetSFXBase_Object(0x40000050))->NISActivityDone();
    SetSoundControlState(false, SNDSTATE_NIS_STORY, 0);
    SetSoundControlState(false, SNDSTATE_NIS_INTRO, 0);
    SetSoundControlState(false, SNDSTATE_NIS_BLK, 0);
    SetSoundControlState(false, SNDSTATE_NIS_ARREST, 0);
}

// PC 004C2170; R24 independent native audit in evidence.
void EAXSound::ReStartRace(bool bIs321)
{
    if (!IsSoundEnabled) return;
    SetSoundControlState(true, SNDSTATE_MINILOAD, 0);
    for (int s = 0; s < 4; ++s) {
        if (m_pStreamManager->GetStreamChannel(s)) {
            m_pStreamManager->GetStreamChannel(s)->Stop();
            m_pStreamManager->GetStreamChannel(s)->PurgeStream();
            m_pStreamManager->GetStreamChannel(s)->Resume();
        }
    }
    if (m_pCmnSnd) {
        delete m_pCmnSnd;
        m_pCmnSnd = 0;
    }
    for (int n = 0; n < 13; ++n) {
        if (n == 1) m_pStateMgr[n]->DisconnectMixMap();
        else if (m_pStateMgr[n]) m_pStateMgr[n]->ExitWorld();
    }
    gb_DORESTART_RACE = true;
    gb_Is321 = bIs321;
}

extern unsigned int g_laststartanimid;
extern bool g_bWasLastNISaStart;

// PC 004B8C80; R24 independent native audit in evidence.
void EAXSound::QueueNISButtonThrough(unsigned int anim_id, int camera_track_number)
{
    if (!IsSoundEnabled || !IsAudioStreamingEnabled) return;
    SFXObj_NISStream* pnis = static_cast<SFXObj_NISStream*>(GetSFXBase_Object(0x40000050));
    if (camera_track_number == -1) {
        if (g_laststartanimid != 0x0D0E5A9Du && g_laststartanimid != 0xCBFF6594u)
            pnis->QueueNISStream(g_laststartanimid, -1, true, false);
    } else if (g_bWasLastNISaStart) pnis->QueueNISStream(anim_id, camera_track_number, true, false);
    else pnis->StopStream();
    Speech::Manager::ClearPlayback();
    Speech::Module* cop_speech = Speech::Manager::GetSpeechModule(1);
    if (cop_speech) cop_speech->ReleaseResource();
}

// Original raw globals A9FA3C/AA4668/AA4674, native zero-fill.
bool gbHasStartNewGamePlayBeenProcessed = false;
bool bHasStartNewGameOccured = false;
// bIsMapInQueuedFileLoad is already defined above with static zero-initialization.

// PC 004D0D70; R24 independent native audit in evidence.
void EAXSound::StartNewGamePlay()
{
    if (!IsSoundEnabled) return;
    SetSoundControlState(true, static_cast<eSNDCTLSTATE>(12), 0);
    if (bHasStartNewGameOccured) {
        if (m_pCmnSnd) {
            delete m_pCmnSnd;
            m_pCmnSnd = 0;
        }
        for (int nativeStreamIndex = 0; nativeStreamIndex < 4; ++nativeStreamIndex) {
            if (m_pStreamManager->GetStreamChannel(nativeStreamIndex) && nativeStreamIndex != 1) {
                m_pStreamManager->GetStreamChannel(nativeStreamIndex)->Stop();
                m_pStreamManager->GetStreamChannel(nativeStreamIndex)->PurgeStream();
            }
        }
        for (int n = 0; n < 13; ++n) {
            if (n != 1) {
                if (m_pStateMgr[n]) m_pStateMgr[n]->ExitWorld();
            } else m_pStateMgr[n]->DisconnectMixMap();
        }
        if (m_pNFSMixMaster->IsMixMapReady()) m_pNFSMixMaster->DestroyMainMainMap();
        gAEMSMgr.DestroySlots(false);
    }
    if (m_ePlayerMixMode != static_cast<e3DPlayerMix>(1)) EAXAemsManager::QueueSlots(eBANK_SLOT_PATHFINDER, 1);
    CSTATEMGR_AICar::QueueSlots();
    gAEMSMgr.InitializeSlots(!bHasStartNewGameOccured);
    const bool nativeMapInQueuedLoad = bIsMapInQueuedFileLoad;
    bHasStartNewGameOccured = true;
    EAXCar::g_TurboInfo = 0;
    EAXCar::g_ShiftInfo = 0;
    if (!nativeMapInQueuedLoad) {
        bIsMapInQueuedFileLoad = true;
        GRaceParameters* race;
        if (GRaceStatus::Exists()) race = GRaceStatus::Get().GetRaceParameters();
        else race = GRaceDatabase::Get().GetStartupRace();
        if (race) {
            GRace::Type rt = race->GetRaceType();
            if (static_cast<int>(rt) == 2) {
                SetSndGameMode(static_cast<eSndGameMode>(2));
                if (static_cast<int>(Sim::GetUserMode()) == 1) m_pNFSMixMaster->CreateMainMainMap(eRACE_TWODRG);
                else m_pNFSMixMaster->CreateMainMainMap(eRACE_DRAG);
            } else {
                SFXObj_PFEATrax* ppf = static_cast<SFXObj_PFEATrax*>(GetSFXBase_Object(0x40010010));
                if (ppf) ppf->RestartRace();
                if (static_cast<int>(rt) == 8) SetSndGameMode(static_cast<eSndGameMode>(6));
                else SetSndGameMode(static_cast<eSndGameMode>(5));
                if (static_cast<int>(Sim::GetUserMode()) == 1) m_pNFSMixMaster->CreateMainMainMap(eRACE_TWOCIRC);
                else m_pNFSMixMaster->CreateMainMainMap(eRACE_CIRCUIT);
            }
        } else {
            SetSndGameMode(static_cast<eSndGameMode>(7));
            if (static_cast<int>(Sim::GetUserMode()) == 1) m_pNFSMixMaster->CreateMainMainMap(eRACE_TWOCIRC);
            else m_pNFSMixMaster->CreateMainMainMap(eRACE_CIRCUIT);
        }
    }
    InitializeInGame();
    m_pNFSMixMaster->InitMixMap(0);
    SFXObj_Pathfinder* ppf = static_cast<SFXObj_Pathfinder*>(GetSFXBase_Object(0x40010010));
    if (ppf) ppf->SetSplitScreen(m_ePlayerMixMode == static_cast<e3DPlayerMix>(1));
    gbHasStartNewGamePlayBeenProcessed = true;
}

// R26 exact dependencies and journaled native globals; spelling is provisional.
#include "../Main/Scheduler.h"
#include <new>
extern int PcFileOpenFailureResult(int);
// Actual zero-fill byte00911FF8; the existing temporary spelling is retained.
bool gPcIncludeMusicOnEnterWorld;
// Original FDR9 00A9FA48; PC00911FA0, initially zero.
int gnHasStartLoadFEBeenProcessed;
// PC00911FA4 is zero-fill; original individual spelling remains unproved.
int gPcSoundBankInFlight;


void EAXSound::InitializeInGame()
{
    if (!IsSoundEnabled)
        return;
    PcFileOpenFailureResult(0);
    void* memory = ::operator new(sizeof(EAXCommon), __FILE__, __LINE__);
    EAXCommon* common = 0;
    if (memory) {
        try {
            common = ::new (memory) EAXCommon;
        } catch (...) {
            ::operator delete(memory, __FILE__, __LINE__);
            throw;
        }
    }
    m_pCmnSnd = common;
    common->Initialize();
    SoundRandomSeed = bRandom(-1);
    const int excludedManager = gPcIncludeMusicOnEnterWorld ? -1 : 1;
    gPcIncludeMusicOnEnterWorld = false;
    for (int index = 0; index < 13; ++index) {
        if (index != excludedManager && m_pStateMgr[index])
            m_pStateMgr[index]->EnterWorld(m_eSndGameMode);
    }
    mEventID = Scheduler::Get().fSchedule_OncePerGameLoop->AddTask(
        static_cast<int>(0xF2D10992u), &mData, 6, true, 0, 0);
}


#pragma optimize("s", on)
void EAXSound::LoadFrontEndSoundBanks(void (*callback)(int), int parameter)
{
    if (!IsSoundEnabled)
        return;
    if (IsSpeechEnabled)
        gSpeechCache.NativeValidationHook();
    gPcSoundBankInFlight = 0;
    bSyncTaskRun();
    gnHasStartLoadFEBeenProcessed = 2;
    g_pEAXSound->m_prevSndGameMode = g_pEAXSound->m_eSndGameMode;
    g_pEAXSound->m_eSndGameMode = static_cast<eSndGameMode>(1);
    gAEMSMgr.ResetBankLoadParams();
    static_assert(sizeof(EAXS_StreamManager) == 0x24, "PC stream-manager allocation");
    void* memory = AudioMemBase::operator new(sizeof(EAXS_StreamManager), "EAXS_StreamManager");
    EAXS_StreamManager* streams = memory ? ::new (memory) EAXS_StreamManager : 0;
    m_pStreamManager = streams;
    streams->InitializeStreams(static_cast<eGAMEMODE>(2));
    if (!(g_ActiveCtlStates & 0x20000u)) {
        g_ActiveCtlStates = 0;
        g_ActiveSFXStates = 0;
        g_PrevActiveCtlStates = 0;
        g_PrevActiveSFXStates = 0;
    }
    InitializeFrontEnd();
    m_pCmnSnd->Initialize();
    m_pFESnd->Initialize();
    m_pNFSMixMaster->CreateMainMainMap(static_cast<eRACETYPE>(0));
    m_pNFSMixMaster->InitMixMap(0);
    gAEMSMgr.m_ExternalLoadCallback = callback;
    gAEMSMgr.m_ExternalLoadCallbackParam = parameter;
    bSyncTaskRun();
    if (IsSpeechEnabled)
        gSpeechCache.NativeValidationHook();
}
#pragma optimize("", on)


void EAXSound::InitializeFrontEnd()
{
    PcFileOpenFailureResult(0);
    if (!IsSoundEnabled)
        return;
    static_assert(sizeof(Attrib::Gen::audiosystem) == 0x14, "Native audio attribute object");
    if (!mAttributes) {
        void* memory = Attrib::Gen::audiosystem::operator new(sizeof(Attrib::Gen::audiosystem));
        Attrib::Gen::audiosystem* attributes = 0;
        if (memory) {
            try {
                attributes = ::new (memory) Attrib::Gen::audiosystem(0x7E4B0ED2u, 0, 0);
            } catch (...) {
                Attrib::Gen::audiosystem::operator delete(memory, sizeof(Attrib::Gen::audiosystem));
                throw;
            }
        }
        mAttributes = attributes;
    }
    if (!mLocalAttr) {
        void* memory = Attrib::Gen::audiosystem::operator new(sizeof(Attrib::Gen::audiosystem));
        Attrib::Gen::audiosystem* attributes = 0;
        if (memory) {
            try {
                const Attrib::Collection* collection = mAttributes->Locales(0).GetCollectionWithDefault();
                attributes = ::new (memory) Attrib::Gen::audiosystem(collection, 0, 0);
            } catch (...) {
                Attrib::Gen::audiosystem::operator delete(memory, sizeof(Attrib::Gen::audiosystem));
                throw;
            }
        }
        mLocalAttr = attributes;
    }
    void* memory = ::operator new(sizeof(EAXCommon), "AUD:EAXCommon", 0);
    EAXCommon* common = 0;
    if (memory) {
        try {
            common = ::new (memory) EAXCommon;
        } catch (...) {
            ::operator delete(memory, "AUD:EAXCommon", 0);
            throw;
        }
    }
    m_pCmnSnd = common;
    static_assert(sizeof(EAXFrontEnd) == 0x100, "Native frontend sound allocation");
    memory = ::operator new(sizeof(EAXFrontEnd), "AUD:EAXFrontEnd", 0);
    EAXFrontEnd* frontend = 0;
    if (memory) {
        try {
            frontend = ::new (memory) EAXFrontEnd;
        } catch (...) {
            ::operator delete(memory, "AUD:EAXFrontEnd", 0);
            throw;
        }
    }
    m_pFESnd = frontend;
    RefreshLocalAttr();
    Speech::Manager::Init(SPEECH_FRONTEND_MODE);
    SoundRandomSeed = bRandom(-1);
    m_pCurAudioSettings = FEDatabase->GetAudioSettings();
    EAXAemsManager::QueueSlots(eBANK_SLOT_PATHFINDER, 1);
    gAEMSMgr.InitializeSlots(true);
    if (m_pStateMgr[0])
        m_pStateMgr[0]->EnterWorld(m_eSndGameMode);
    if (m_pStateMgr[1])
        m_pStateMgr[1]->EnterWorld(m_eSndGameMode);
}


// Original NFSLiveLink declaration: FDR9 A9F748; public named fields.
// This consumer needs no allocation or complete-object ABI claim.
class NFSLiveLink
{
public:
    int* CurOutputPtr;
    bool bMonitorChannel;
    int ChunkSize;
    bool bFirstRun;
    int InstID;
    int ChannelID;
    int InputID[32];
};
// Actual PC BSS pointer array00914260..00914290, spelling provisional.
void* gPcInGameSoundScratchBlocks[12]={};

void EAXSound::UnloadFrontEndSoundBanks()
{
    if(!IsSoundEnabled) return;
    if(IsSpeechEnabled) gSpeechCache.NativeValidationHook();
    gPcSoundBankInFlight=0;
    while(gAEMSMgr.AreResourceLoadsPending())
    {
        g_pEAXSound->Update(0.1f);
        ServiceQueuedFiles();
    }
    Speech::Manager::Destroy();
    for(int index=0;index<13;++index)
        if(m_pStateMgr[index]) m_pStateMgr[index]->ExitWorld();
    if(m_pStreamManager) delete m_pStreamManager;
    m_pStreamManager=0;
    if(m_pNFSMixMaster) m_pNFSMixMaster->DestroyMainMainMap();
    if(m_pNFSLiveLink) m_pNFSLiveLink->bMonitorChannel=false;
    if(m_pFESnd) { delete m_pFESnd; m_pFESnd=0; }
    if(m_pCmnSnd) { delete m_pCmnSnd; m_pCmnSnd=0; }
    while(gAEMSMgr.m_nEndOfList) gAEMSMgr.UnloadSndData(0);
    gAEMSMgr.DestroySlots(true);
    gAEMSMgr.ResetBankLoadParams();
    bSyncTaskRun();
    if(IsSpeechEnabled) gSpeechCache.NativeValidationHook();
}

void EAXSound::UnLoadInGameSoundBanks()
{
    if(!IsSoundEnabled) return;
    IsSpeechEnabled=1;
    gPcSoundBankInFlight=0;
    while(gAEMSMgr.AreResourceLoadsPending())
    {
        g_pEAXSound->Update(0.1f);
        ServiceQueuedFiles();
    }
    m_bAreInGameBanksLoaded=false;
    if(mmsgMRestartRace)
    {
        Hermes::Handler::Destroy(mmsgMRestartRace);
        mmsgMRestartRace=0;
    }
    if(IsSpeechEnabled) gSpeechCache.NativeValidationHook();
    Speech::Manager::Destroy();
    bSyncTaskRun();
    if(m_pNFSMixMaster) m_pNFSMixMaster->DestroyMainMainMap();
    if(m_pStateMgr[0]) m_pStateMgr[0]->ExitWorld();
    if(m_pStreamManager) delete m_pStreamManager;
    m_pStreamManager=0;
    for(int index=0;index<12;++index)
    {
        if(gPcInGameSoundScratchBlocks[index]) bFree(gPcInGameSoundScratchBlocks[index]);
        gPcInGameSoundScratchBlocks[index]=0;
    }
    if(m_pCmnSnd) { delete m_pCmnSnd; m_pCmnSnd=0; }
    while(gAEMSMgr.m_nEndOfList) gAEMSMgr.UnloadSndData(0);
    gAEMSMgr.DestroySlots(true);
    gAEMSMgr.ResetBankLoadParams();
    bSyncTaskRun();
}

// PC 004D1630..004D17D4. The native zeroing deliberately covers all48
// complete bank records after the existing reset calls.
#pragma inline_depth(0)
void EAXSound::LoadInGameSoundBanks(void (*callback)(int), int callback_param)
{
    if (!IsSoundEnabled)
        return;
    if (IsSpeechEnabled)
        gSpeechCache.NativeValidationHook();
    gPcSoundBankInFlight = 0;
    gPcIncludeMusicOnEnterWorld = true;
    static_assert(sizeof(EAXS_StreamManager) == 0x24, "Native stream-manager allocation");
    void* streamStorage = AudioMemBase::operator new(sizeof(EAXS_StreamManager), "EAXS_StreamManager");
    m_pStreamManager = streamStorage ? ::new (streamStorage) EAXS_StreamManager : 0;
    if (FEDatabase->IsSplitScreenMode()) {
        m_pStreamManager->InitializeStreams(static_cast<eGAMEMODE>(3));
        m_ePlayerMixMode = static_cast<e3DPlayerMix>(1);
    } else {
        m_pStreamManager->InitializeStreams(static_cast<eGAMEMODE>(0));
        m_ePlayerMixMode = static_cast<e3DPlayerMix>(0);
    }
    m_bAreInGameBanksLoaded = true;
    bHasStartNewGameOccured = false;
    m_pCurAudioSettings = FEDatabase->GetAudioSettings();
    m_pEAXSND8Wrapper->ReInit();
    g_pEAXSound->SetSndGameMode(SND_STREETRACE);
    gAEMSMgr.ResetBankLoadParams();
    CSTATEMGR_CarState::ResetCarBanks();
    static_assert(sizeof(g_SndAssetList) == 0x1380, "Native complete bank-record array");
    std::memset(g_SndAssetList, 0, sizeof(g_SndAssetList));
    AttachPlayerCars();
    if (m_ePlayerMixMode == static_cast<e3DPlayerMix>(1)) {
        IsSpeechEnabled = 0;
        Speech::Manager::Init(SPEECH_SPLITSCREEN_MODE);
    } else {
        IsSpeechEnabled = 1;
        Speech::Manager::Init(SPEECH_GAME_MODE);
    }
    LoadCommonIngameFiles();
    if (!(g_ActiveCtlStates & 0x20000u)) {
        g_ActiveCtlStates = 0;
        g_ActiveSFXStates = 0;
        g_PrevActiveCtlStates = 0;
        g_PrevActiveSFXStates = 0;
    }
    gAEMSMgr.m_ExternalLoadCallback = callback;
    gAEMSMgr.m_ExternalLoadCallbackParam = callback_param;
    if (IsSpeechEnabled)
        gSpeechCache.NativeValidationHook();
}
#pragma inline_depth()

// PC 004CBCD0..004CC39F. Allocation labels also survive in the native
// exception cleanup records, including labels optimized out of normal calls.
void EAXSound::InitializeDriver()
{
    if (!IsSoundEnabled) return;

    void* wrapperStorage = AudioMemBase::operator new(sizeof(EAXSND8Wrapper), "EAXSND8Wrapper");
    m_pEAXSND8Wrapper = wrapperStorage ? ::new (wrapperStorage) EAXSND8Wrapper : 0;
    if (!m_pEAXSND8Wrapper->Initialize()) {
        IsSoundEnabled = 0;
        return;
    }

    gAEMSMgr.InitSPUram();
    void* mixMasterStorage = AudioMemBase::operator new(sizeof(NFSMixMaster), "NFSMixMaster");
    NFSMixMaster* mixMaster = 0;
    if (mixMasterStorage) {
        try { mixMaster = ::new (mixMasterStorage) NFSMixMaster; }
        catch (...) {
            AudioMemBase::operator delete(mixMasterStorage, "NFSMixMaster");
            throw;
        }
    }
    m_pNFSMixMaster = mixMaster;

    void* playbackStorage = AudioMemBase::operator new(sizeof(cSTICH_PlayBack), "STICH_PlayBack");
    cSTICH_PlayBack* playback = 0;
    if (playbackStorage) {
        try { playback = ::new (playbackStorage) cSTICH_PlayBack; }
        catch (...) {
            AudioMemBase::operator delete(playbackStorage, "STICH_PlayBack");
            throw;
        }
    }
    m_pSTICH_Playback = playback;

    void* revManagerStorage = AudioMemBase::operator new(sizeof(NIS_RevManager), "NISRevMan");
    if (revManagerStorage) ::new (revManagerStorage) NIS_RevManager;
    for (int state = 0; state < 13; ++state) m_pStateMgr[state] = 0;

    void* mainStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Main), "SND: CSTATEMGR_MAIN");
    CSTATEMGR_Main* main = 0;
    if (mainStorage) {
        try { main = ::new (mainStorage) CSTATEMGR_Main; }
        catch (...) {
            AudioMemBase::operator delete(mainStorage, "SND: CSTATEMGR_MAIN");
            throw;
        }
    }
    m_pStateMgr[0] = main;
    m_pStateMgr[0]->Initialize(static_cast<eMAINMAPSTATES>(0));

    void* musicStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Music), "SND: CSTATEMGR_Music");
    CSTATEMGR_Music* music = 0;
    if (musicStorage) {
        try { music = ::new (musicStorage) CSTATEMGR_Music; }
        catch (...) {
            AudioMemBase::operator delete(musicStorage, "SND: CSTATEMGR_Music");
            throw;
        }
    }
    m_pStateMgr[1] = music;
    m_pStateMgr[1]->Initialize(static_cast<eMAINMAPSTATES>(1));

    void* playerCarStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_PlayerCar), "SND: CSTATEMGR_PlyrCar");
    CSTATEMGR_PlayerCar* playerCar = 0;
    if (playerCarStorage) {
        try { playerCar = ::new (playerCarStorage) CSTATEMGR_PlayerCar; }
        catch (...) {
            AudioMemBase::operator delete(playerCarStorage, "SND: CSTATEMGR_PlyrCar");
            throw;
        }
    }
    m_pStateMgr[2] = playerCar;
    m_pStateMgr[2]->Initialize(static_cast<eMAINMAPSTATES>(2));

    void* aICarStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_AICar), "SND: CSTATEMGR_AICar");
    CSTATEMGR_AICar* aICar = 0;
    if (aICarStorage) {
        try { aICar = ::new (aICarStorage) CSTATEMGR_AICar; }
        catch (...) {
            AudioMemBase::operator delete(aICarStorage, "SND: CSTATEMGR_AICar");
            throw;
        }
    }
    m_pStateMgr[3] = aICar;
    m_pStateMgr[3]->Initialize(static_cast<eMAINMAPSTATES>(3));

    void* copCarStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_CopCar), "SND: CSTATEMGR_CarState");
    CSTATEMGR_CopCar* copCar = 0;
    if (copCarStorage) {
        try { copCar = ::new (copCarStorage) CSTATEMGR_CopCar; }
        catch (...) {
            AudioMemBase::operator delete(copCarStorage, "SND: CSTATEMGR_CarState");
            throw;
        }
    }
    m_pStateMgr[4] = copCar;
    m_pStateMgr[4]->Initialize(static_cast<eMAINMAPSTATES>(4));

    void* trafficCarStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_TrafficCar), "SND: CSTATEMGR_TrafficCar");
    CSTATEMGR_TrafficCar* trafficCar = 0;
    if (trafficCarStorage) {
        try { trafficCar = ::new (trafficCarStorage) CSTATEMGR_TrafficCar; }
        catch (...) {
            AudioMemBase::operator delete(trafficCarStorage, "SND: CSTATEMGR_TrafficCar");
            throw;
        }
    }
    m_pStateMgr[5] = trafficCar;
    m_pStateMgr[5]->Initialize(static_cast<eMAINMAPSTATES>(5));

    void* enviroStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Enviro), "SND: CSTATEMGR_ENVIRO");
    CSTATEMGR_Enviro* enviro = 0;
    if (enviroStorage) {
        try { enviro = ::new (enviroStorage) CSTATEMGR_Enviro; }
        catch (...) {
            AudioMemBase::operator delete(enviroStorage, "SND: CSTATEMGR_ENVIRO");
            throw;
        }
    }
    m_pStateMgr[6] = enviro;
    m_pStateMgr[6]->Initialize(static_cast<eMAINMAPSTATES>(6));

    void* collisionStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Collision), "SND: CSTATEMGR_Collision");
    CSTATEMGR_Collision* collision = 0;
    if (collisionStorage) {
        try { collision = ::new (collisionStorage) CSTATEMGR_Collision; }
        catch (...) {
            AudioMemBase::operator delete(collisionStorage, "SND: CSTATEMGR_Collision");
            throw;
        }
    }
    m_pStateMgr[7] = collision;
    m_pStateMgr[7]->Initialize(static_cast<eMAINMAPSTATES>(7));

    void* driveByStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_DriveBy), "SND: CSTATEMGR_DriveBy");
    CSTATEMGR_DriveBy* driveBy = 0;
    if (driveByStorage) {
        try { driveBy = ::new (driveByStorage) CSTATEMGR_DriveBy; }
        catch (...) {
            AudioMemBase::operator delete(driveByStorage, "SND: CSTATEMGR_DriveBy");
            throw;
        }
    }
    m_pStateMgr[8] = driveBy;
    m_pStateMgr[8]->Initialize(static_cast<eMAINMAPSTATES>(8));

    void* helicopterStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Helicopter), "SND: CSTATEMGR_Helicopter");
    CSTATEMGR_Helicopter* helicopter = 0;
    if (helicopterStorage) {
        try { helicopter = ::new (helicopterStorage) CSTATEMGR_Helicopter; }
        catch (...) {
            AudioMemBase::operator delete(helicopterStorage, "SND: CSTATEMGR_Helicopter");
            throw;
        }
    }
    m_pStateMgr[11] = helicopter;
    m_pStateMgr[11]->Initialize(static_cast<eMAINMAPSTATES>(11));

    void* truckStorage = AudioMemBase::operator new(sizeof(CSTATEMGR_Truck), "SND: CSTATEMGR_Truck");
    CSTATEMGR_Truck* truck = 0;
    if (truckStorage) {
        try { truck = ::new (truckStorage) CSTATEMGR_Truck; }
        catch (...) {
            AudioMemBase::operator delete(truckStorage, "SND: CSTATEMGR_Truck");
            throw;
        }
    }
    m_pStateMgr[12] = truck;
    m_pStateMgr[12]->Initialize(static_cast<eMAINMAPSTATES>(12));

    NFSMixMaster::AssignSFXCallbacks(&EAXSound::GetPointerCallback,
        &EAXSound::SetSFXOutCallback, &EAXSound::SetSFXInputCallback,
        &EAXSound::GetStateRefCount, &EAXSound::MixMapReadyCallback);
}

// PC 004CC3A0..004CC467; the native caller initializes the pool even when
// sound is disabled and still invokes InitializeDriver after a null allocation.
#pragma inline_depth(0)
void InitializeSoundDriver()
{
    const int poolSize = IsSoundEnabled ? 0x567000 : 0x4000;
    gAudioMemoryManager.InitMemoryPool(0, poolSize);
    void* soundStorage = AudioMemBase::operator new(sizeof(EAXSound), 0);
    g_pEAXSound = soundStorage ? ::new (soundStorage) EAXSound : 0;
    g_pEAXSound->InitializeDriver();
}
#pragma inline_depth()

// Original FDR9 globals00AA6FCC..00AA702C. All native storage is zero-fill.
int DisableSoundUpdate;
bool bStreamBlockState;
bool bAudioInterrupt;
bool bStreamReadTiming;
unsigned int uStreamBlockTicks;
unsigned int uStreamReadTicks;
unsigned int uAudioInterruptTicks;
extern bool gbWorldDataBlocksAudioRead;
extern bool gbAudioInterruptsWorldDataRead;
extern bool bReadCallbackToggle;
extern int GameFlowSndState[15];
extern "C" void SNDSYS_service();

// PC004D0610..004D0996. The native x87 test rejects ordered negative
// time steps; zero and unordered values continue through the update.
#pragma inline_depth(0)
void EAXSound::Update(float t)
{
    if (!IsSoundEnabled || t < 0.0f) return;
    if (gnHasStartLoadFEBeenProcessed) {
        gnHasStartLoadFEBeenProcessed = static_cast<int>(
            static_cast<unsigned int>(gnHasStartLoadFEBeenProcessed) - 1u);
        if (gnHasStartLoadFEBeenProcessed < 0) gnHasStartLoadFEBeenProcessed = 0;
        return;
    }
    if (gbHasStartNewGamePlayBeenProcessed) {
        gbHasStartNewGamePlayBeenProcessed = false;
        return;
    }
    if (DisableSoundUpdate) return;

    if (!bReadCallbackToggle) {
        if (!bStreamReadTiming) {
            bStreamReadTiming = true;
            bGetTickerDifference(uStreamReadTicks, bGetTicker());
            uStreamReadTicks = bGetTicker();
        }
    } else if (bStreamReadTiming == true) {
        bGetTickerDifference(uStreamReadTicks, bGetTicker());
        const unsigned int ret = bGetTicker();
        bStreamReadTiming = false;
        uStreamReadTicks = ret;
    }
    if (gbWorldDataBlocksAudioRead == true) {
        if (!bStreamBlockState) {
            bStreamBlockState = true;
            uStreamBlockTicks = bGetTicker();
        }
    } else if (bStreamBlockState == true) {
        bGetTickerDifference(uStreamBlockTicks, bGetTicker());
        bStreamBlockState = false;
    }
    if (gbAudioInterruptsWorldDataRead == true) {
        if (!bAudioInterrupt) uAudioInterruptTicks = bGetTicker();
        bAudioInterrupt = true;
    } else {
        if (bAudioInterrupt == true) bGetTickerDifference(uAudioInterruptTicks);
        bAudioInterrupt = false;
    }

    if (gb_DORESTART_RACE) {
        if (mEventID) Scheduler::Get().fSchedule_OncePerGameLoop->RemoveTask(mEventID);
        EAXCar::g_TurboInfo = 0;
        EAXCar::g_ShiftInfo = 0;
        m_pNFSMixMaster->DestroyMap();
        InitializeInGame();
        m_pNFSMixMaster->InitMixMap(0);
        if (Speech::Manager::GetSpeechModule(1))
            Speech::Manager::GetSpeechModule(1)->PurgeSpeech();
        SFXObj_PFEATrax* ppf = static_cast<SFXObj_PFEATrax*>(GetSFXBase_Object(0x40010010));
        if (ppf) {
            ppf->RestartRace();
            if (m_ePlayerMixMode == static_cast<e3DPlayerMix>(1)) ppf->m_Flags |= 2u;
            else ppf->m_Flags &= ~2u;
        }
        std::memset(GameFlowSndState, 0, sizeof(GameFlowSndState));
        gb_DORESTART_RACE = false;
        SetSoundControlState(false, SNDSTATE_PAUSE, const_cast<char*>("PauseMenu"));
        return;
    }
    if (gb_Is321) {
        if (g_pNISRevMgr) g_pNISRevMgr->Start321Reving();
        gb_Is321 = false;
    }
    if (GameFlowSndState[13]) Speech::Manager::Deduce();
    gAEMSMgr.Update();
    SndCamera::UpdateCameras();
    if (g_pNISRevMgr) g_pNISRevMgr->Update(t);
    if (m_pNFSMixMaster->m_bMapReady == true) {
        if (m_pSTICH_Playback) m_pSTICH_Playback->Update(t);
        Speech::Manager::Update(t);
        if (m_pFESnd) m_pFESnd->Update(0);
        SndBase::m_fDeltaTime = t;
        SndBase::m_fRunningTime += t;
        for (int n = 0; n < 13; ++n) {
            if (m_pStateMgr[n]) {
                const float frameTime = g_EAXIsPaused() ? 0.0f : t;
                m_pStateMgr[n]->UpdateParams(frameTime);
            }
        }
        if (m_pNFSMixMaster)
            m_pNFSMixMaster->ProcessMixMap(t, SndCamera::GetCurCamState(0));
        for (int n = 0; n < 13; ++n)
            if (m_pStateMgr[n]) m_pStateMgr[n]->ProcessUpdate();
        if (m_pCmnSnd) m_pCmnSnd->Update(0);
    }
    m_prevSndGameMode = m_eSndGameMode;
    if (!gAEMSMgr.m_pCurLoadSDLP && !gAEMSMgr.mPcPendingAsyncResolveCount &&
        !gAEMSMgr.m_IsWaitingForFileCB &&
        gAEMSMgr.m_nCurLoadedBankIndex >= gAEMSMgr.m_nEndOfList - 1)
        std::for_each(CarSoundConn::GetList().begin(), CarSoundConn::GetList().end(),
            &CarSoundConn::SetAssetsLoaded);
    SNDSYS_service();
}
#pragma inline_depth()

// PC00913C48 BSS; original global FDR9 record00AA90E4.
int nengineupgradelevel = 0;

#include "CsisRuntime.hpp"
namespace Csis {
#pragma bss_seg(push, ".bss$999")
ClassHandle gSIRENHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$998")
ClassHandle gPcSIREN_BEDHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$997")
FunctionHandle gPcSputter_MessageHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$996")
ClassHandle gCARHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$995")
ClassHandle gCAR_SWTNHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$994")
ClassHandle gCAR_WHINEHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$993")
ClassHandle gCAR_TRANNYHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$992")
ClassHandle gCAR_SputterHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$991")
ClassHandle gCAR_SputOutputHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$990")
ClassHandle gFX_ROADNOISEHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$989")
ClassHandle gFX_ROADNOISE_TRANSHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$988")
ClassHandle gENV_STATICHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$987")
ClassHandle gPcFX_MAIN_MEMHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$986")
ClassHandle gFX_WINDHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$985")
ClassHandle gFX_WIND_WeatherHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$984")
ClassHandle gFX_TRAFFICHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$983")
ClassHandle gFX_TRUCK_FXHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$982")
ClassHandle gPlayCommonSampleHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$981")
ClassHandle gPlayFrontEndSampleHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$980")
ClassHandle gPcPlayFrontEndSampleRsHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$979")
ClassHandle gPcFEDriveOnHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$978")
ClassHandle gFX_NITROUSHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$977")
ClassHandle gFX_PURGEHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$976")
ClassHandle gFX_SHIFTING_01Handle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$975")
ClassHandle gPcFX_SPARKCHATTERHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$974")
ClassHandle gFX_SKIDHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$973")
ClassHandle gPcFX_HydraulicHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$972")
ClassHandle gFX_HelicopterHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$971")
ClassHandle gPcFX_Hydr_BounceHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$970")
ClassHandle gFX_WeatherHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$969")
ClassHandle gFX_CameraHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$968")
ClassHandle gFX_UVESHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$967")
ClassHandle gFX_RadarHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$966")
ClassHandle gFX_ScrapeHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$965")
ClassHandle gAEMS_StichCollisionHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$964")
ClassHandle gAEMS_StichWooshHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$963")
ClassHandle gAEMS_StichStaticHandle;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$962")
ClassHandle gFX_TURBO_01Handle;
#pragma bss_seg(pop)
}
