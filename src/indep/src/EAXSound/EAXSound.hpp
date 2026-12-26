#pragma once
#include "EAXSndUtil.h"
#include "EAXSoundTypes.h"
#include "../misc/Hermes.h"
class NFSLiveLink;
#include "../Main/Event.h"
namespace Attrib { namespace Gen { class audiosystem; } }
namespace Sound { struct stSongInfo; }
enum e3DPlayerMix;
class cSTICH_PlayBack;
class EAXS_StreamManager;
class NFSMixMaster;
enum eSndGameMode
{
    SND_MODE_NONE=0, SND_FRONTEND=1, SND_DRAGRACE=2, SND_DRIFTRACE=3,
    SND_SMOKESHOW=4, SND_STREETRACE=5, SND_CHALLENGERACE=6, SND_FREEROAM=7,
    SND_CARSHOW=8, SND_LOADING_SCREEN=9, SND_PURSUITBREAKER=10
};
#include "AudioMemBase.hpp"
#include "States/STATE_Base.hpp"

enum eSndAudioMode
{
    AUDIO_MODE_MONO = 0, AUDIO_MODE_STEREO = 1, AUDIO_MODE_PROLOGIC = 2,
    AUDIO_MODE_MIN = 0, AUDIO_MODE_MAX = 2
};
enum eMenuSoundTriggers;
class AudioSettings;
class EAXSND8Wrapper;
class EAXFrontEnd;
class EAXCommon;
class CSTATEMGR_Base;
class SndBase;
class SFX_Base;
class EAXCar;
class EAX_HeliState;
class CSTATE_Helicopter;
class EAX_CarState;
enum eSNDPAUSE_REASON {
    ePAUSE_ERROR=-1, eSNDPAUSE_PAUSEMENU=0, eSNDPAUSE_SIMSTATE_IDLE=1,
    eSNDPAUSE_SIMSTATE_INIT=2, eSNDPAUSE_SIMSTATE_ACTIVE=3,
    eSNDPAUSE_MEMCARD=4, eSNDPAUSE_ONLINE=5, eSNDPAUSE_MOVIE=6,
    eSNDPAUSE_STARTNEWGAME=7, eSNDPAUSE_QUITTOFE=8, eSNDPAUSE_NISON=9,
    eSNDPAUSE_PHOTOFINISH=10, eSNDPAUSE_SMS_MESSAGE=11
};
enum eSNDCTLSTATE {
    SNDSTATE_OFF=0, SNDSTATE_PAUSE=1, SNDSTATE_INGAME=2, SNDSTATE_FE=3,
    SNDSTATE_FE_UPSCREEN=4, SNDSTATE_FE_SMS_MESSAGE=5, SNDSTATE_NIS_STORY=6,
    SNDSTATE_NIS_INTRO=7, SNDSTATE_NIS_321=8, SNDSTATE_NIS_BLK=9,
    SNDSTATE_NIS_ARREST=10, SNDSTATE_FMV=11, SNDSTATE_MINILOAD=12,
    SNDSTATE_FADEOUT=13, SNDSTATE_ERROR=14, MAX_SNDCTL_STATES=15
};
void SetSoundControlState(bool bON, eSNDCTLSTATE esndstate, char* Reason);

enum eEAXGameState;
enum eAemsStreamBanks;
class EAXSound : public AudioMemBase
{
public:
    bool IsNISStreamQueued();
    void PlayNIS();
    void NISFinished();
    void ReStartRace(bool bIs321);
    void QueueNISButtonThrough(unsigned int anim_id, int camera_track_number);
    void StartNewGamePlay();
    void InitializeInGame();
    void InitializeFrontEnd();
    void CommitAssets();
    CSTATE_Helicopter* SpawnHelicopter(EAX_HeliState* pHeli);
    void DestroyEAXHeli(EAX_HeliState* pHeli);
    void InitializeDriver();
    void InitializeSoundBootLoad();
    void RefreshLocalAttr();
    void DestroyEAXCar(EAX_CarState* pCar);
    void UnloadFrontEndSoundBanks();
    void LoadInGameSoundBanks(void (*callback)(int), int callback_param);
    eSndAudioMode GetDefaultPlatformAudioMode();
    AudioSettings* GetCurAudioSettings();
    void PlayUISoundFX(eMenuSoundTriggers etriggertype);
    void UpdateVolumes(AudioSettings* paudiosettings, float NewValue);
    void SetCsisName(const char* name);
    void SetCsisName(SndBase* sound);
    static int GetStateRefCount(int nstate);
    void SetSndBaseObject(SndBase* psb, eMAINMAPSTATES estate, int ntype, int instance);
    SFX_Base* GetSFXBase_Object(int nID);
    static SndBase* GetSndBase_Object(int nID);
    static int* GetPointerCallback(int nid);
    static void SetSFXOutCallback(int id, int* output);
    static bool SetSFXInputCallback(int id, int* input);
    void ReInitMasterVolumes();
    float Random(float range);
    void PlayEATraxSong(int nindex);
    void PauseFEMusic(const char* reason);
    void ResumeFEMusic();
    EAXCar* ConnectCarSnd(EAX_CarState* pcar);
    void StopSND11();
    void StartSND11();
    void EnterPauseMenu(eSNDPAUSE_REASON pause_reason);
    void ExitPauseMenu(eSNDPAUSE_REASON pause_reason);
    static CSTATEMGR_Base* m_pStateMgr[13];
private:
    void DebugAndProfile();
public:
    void StopUISoundFX(eMenuSoundTriggers etriggertype);
public:
    void PlayFEMusic(int nIndex);
public:
    eSndGameMode GetSndGameMode();
public:
    e3DPlayerMix GetPlayerMixMode();
public:
    EAXS_StreamManager* GetStreamManager();
public:
    cSTICH_PlayBack* GetStichPlayer();
public:
    Attrib::Gen::audiosystem& GetAttributes();
public:
    NFSMixMaster* GetMixMaster();
public:
    Sound::stSongInfo* GetNewSongInfo();
public:
    EAXCar* GetPlayerTunerCar(int nindex);
public:
    EAXCar* GetAITunerCar(int nindex);
public:
    unsigned int Random(int range);
public:
    void SetSFXBaseObject(SFX_Base* psb, eMAINMAPSTATES estate, int ntype, int instance);
public:
    bool AreResourceLoadsPending();
public:
    void QueueNISStream(unsigned int animation, int collection, void (*callback)(unsigned int, int));
public:
    void AttachPlayerCars();
public:
    static void MixMapReadyCallback();
public:
    void START_321Countdown();
public:
    eSndAudioMode SetAudioRenderMode(eSndAudioMode mode);
public:
    eSndAudioMode SetAudioModeFromMemoryCard(eSndAudioMode mode);
public:
    void RestoreDriver();
public:
    EAXSound();
    ~EAXSound() ;
public:
    static bool m_bAreInGameBanksLoaded;
public:
    void Update(float t);
public:
    void CloseSound();
public:
    void SetSndGameMode(eSndGameMode eGameMode);
public:
    eSndGameMode GetPrevSndGameMode();
public:
    EAXFrontEnd* GetFrontEnd();
public:
    static CSTATEMGR_Base* GetStateMgr(eMAINMAPSTATES estate);
public:
    float GetCurMusicVolume();
public:
    int GetMasterVolume(eMasterMixChannel channel);
public:
    void LoadFrontEndSoundBanks(void (*callback)(int), int parameter);
public:
    void UnLoadInGameSoundBanks();
public:
    Attrib::Gen::audiosystem& GetLocalAttr();
public:

    int ncompiletest;
    int m_nCopAIStateParam;
    bool bPlayCameraSnapShot;
    bool bPlayCarSounds;
    bool m_bIsSpecialUGMovie;
    bool EngineLoadingBlocked;
    bool m_bIsPaused;
    bool m_bLostFocus;
    float t_Paused;
    float t_CurTime;
    int FrameCnt;
    int m_nDebugStreamState;
    AudioSettings* m_pCurAudioSettings;

    bool mPcPauseMenuFlag;
private:
    void* m_pMemoryPoolMem;
    int m_memoryPoolSize;
    int m_numMemoryAllocations;
    eSNDPAUSE_REASON m_LastPauseReason;
    int m_transStartTime;
    int m_startingLoopVolume;
public:
    bool m_bAudioIsPaused;
    bool mPcUiPauseOverride;
    char* m_pcsCsisName;
    Sound::stSongInfo* m_pNewSongInfoSt;
private:
    eEAXGameState m_streamManagerState;
    char* m_pEAX_SysHeap;
public:
    EAXFrontEnd* m_pFESnd;
    EAXCommon* m_pCmnSnd;
    NFSLiveLink* m_pNFSLiveLink;
    e3DPlayerMix m_ePlayerMixMode;
    int m_nStereoUpgradeLevel;
private:
    int m_nGameMode;
public:
    eSndGameMode m_eSndGameMode;
    eSndGameMode m_prevSndGameMode;
private:
    int m_nNumCarsInGame;
public:
    EAXSND8Wrapper* m_pEAXSND8Wrapper;
    EAXS_StreamManager* m_pStreamManager;
    NFSMixMaster* m_pNFSMixMaster;
    cSTICH_PlayBack* m_pSTICH_Playback;
private:
    eAemsStreamBanks m_eSpeechLoadBank;
public:
    int m_nSpeechLoadBankIndex;
    Attrib::Gen::audiosystem* mAttributes;
    Attrib::Gen::audiosystem* mLocalAttr;
    Hermes::HHANDLER mmsgMRestartRace;
    int mEventID;
    EAudioWorldTest::StaticData mData;
};

extern EAXSound* g_pEAXSound;
void FESoundControl(bool bOn, const char* name);

extern unsigned int g_ActiveCtlStates;
bool g_EAXIsPaused();

#include "Stream/SpeechModule.hpp"
enum CarType;
enum DRIVE_ON_STATE { DRIVE_ON_NONE=-1, DRIVE_ON_IDLEING=0, DRIVE_ON_ENTERING=1, DRIVE_ON_LEAVING=2, NUM_DRIVE_ON_STATES=3 };
enum DRIVE_ON_CAR_INDEX;
enum HydraulicState;
class Camera;
struct bVector3;
namespace Csis { class FX_Hydr_Bounce; class FEDriveOn; class FX_Radar; class FX_Hydraulic; class PlayCommonSample; class PlayFrontEndSample; class PcPlayFrontEndSampleRs; }
class MMiscSound;
class EAXFrontEnd
{
public:
    EAXFrontEnd();
    virtual ~EAXFrontEnd();
    virtual void Initialize();
    virtual int Play(eMenuSoundTriggers trigger);
    virtual void Stop(eMenuSoundTriggers etrigger);
    virtual int Play(void* pEvent);
    virtual void Update(void* peventst);
    virtual void* GetEventPointer(int neventindex);
    void AttachSFXOBJ(SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype);
    void PlayDriveOnSnd(eMenuSoundTriggers etrigger, int view_id, CarType eCarType);
    void EndDriveOnSnd(eMenuSoundTriggers etrigger, int view_id);
    void DestroyAllDriveOnSnds();
    void UpdateDriveOn();
    void SetFEDrivingCarState(bVector3* car_position, bVector3* car_velocity, Camera* camera, int view_id);
    void DestroyDriveOn(DRIVE_ON_STATE SndIndex, DRIVE_ON_CAR_INDEX CarIndex);
    void PlayHydraulics(HydraulicState eType, int iWheel);
    void StopHydraulics(int iWheel);
    void PlayBounce(int iWheel);

    Csis::FX_Hydraulic* m_hydraulicsControls[4];
    Csis::FX_Hydr_Bounce* m_hydraulicsBounce[4];
    Csis::PlayFrontEndSample* m_pPlayFrontEndSampleHandle;
    Csis::PcPlayFrontEndSampleRs* mPcAdditionalSampleHandle;
    Csis::FEDriveOn* m_pDriveOnOffSampleHandle[2][3];
    cInterpLine DriveOnFadeOut[2][3];
    bool IsEnding[2][3];
    DRIVE_ON_STATE DriveONCarState[2];
    SFX_Base* m_pSFXOBJ_FEHUD;
};
class EAXCommon
{
public:
    EAXCommon();
    virtual ~EAXCommon();
    virtual void Initialize();
    virtual int Play(eMenuSoundTriggers trigger);
    virtual void Stop(eMenuSoundTriggers etrigger);
    virtual int Play(void* pEvent);
    virtual void Update(void* peventst);
    virtual void* GetEventPointer(int neventindex);
    void AttachSFXOBJ(SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype);
    void Reset();
    void MsgPlayMiscSound(const MMiscSound& message);
    int m_nAemsPlayHandle[7];
    Csis::PlayCommonSample* m_pPlayCommonSampleHandle;
    Csis::FX_Radar* m_pRadar;
    SFX_Base* m_pSFXOBJ_FEHUD;
    Hermes::HHANDLER mMsgMiscSound;
};

inline AudioSettings* EAXSound::GetCurAudioSettings()
{
    return m_pCurAudioSettings;
}

inline eSndGameMode EAXSound::GetSndGameMode()
{
    return m_eSndGameMode;
}

inline e3DPlayerMix EAXSound::GetPlayerMixMode()
{
    return m_ePlayerMixMode;
}

inline EAXS_StreamManager* EAXSound::GetStreamManager()
{
    return m_pStreamManager;
}

inline cSTICH_PlayBack* EAXSound::GetStichPlayer()
{
    return m_pSTICH_Playback;
}

inline Attrib::Gen::audiosystem& EAXSound::GetAttributes()
{
    return *mAttributes;
}

inline NFSMixMaster* EAXSound::GetMixMaster()
{
    return m_pNFSMixMaster;
}

struct SND_Params {
    int ID, Vol, Pitch, Az, Mag, RVerb;
    SND_Params();
    SND_Params(int id, int volume, int pitch, int azimuth, int magnitude, int reverb);
};

inline SND_Params::SND_Params()
{
    Vol=32767;
    Pitch=4096;
    ID=0;
    Az=0;
    Mag=0;
    RVerb=0;
}

inline SND_Params::SND_Params(int id, int volume, int pitch, int azimuth, int magnitude, int reverb)
    : ID(id), Vol(volume), Pitch(pitch), Az(azimuth), Mag(magnitude), RVerb(reverb)
{
}

class EAXSND8Wrapper : public AudioMemBase
{
public:
    EAXSND8Wrapper();
    ~EAXSND8Wrapper() ;
    bool Initialize();
    void ReInit();
    void Destroy();

    void PcDestroyBackendBuffers();
    void RestoreSoundDriver();
    bool HasAudioModeChanged();
    eSndAudioMode GetDefaultPlatformAudioMode();
    eSndAudioMode SetAudioRenderMode(eSndAudioMode mode);
    eSndAudioMode SetAudioModeFromMemoryCard(eSndAudioMode mode);
    eSndAudioMode SetSnd8RenderMode(eSndAudioMode mode);
    char* m_pSoundHeap;
    char* m_pStreamBuff;
    int m_nHeapSize;
    int m_nStreamSize;
    eSndAudioMode m_eCurrentAudioMode;
    eSndAudioMode m_eLastAudioMode;
};

inline void EAXSound::SetSndGameMode(eSndGameMode eGameMode)
{
    m_prevSndGameMode=m_eSndGameMode;
    m_eSndGameMode=eGameMode;
}

inline eSndGameMode EAXSound::GetPrevSndGameMode()
{
    return m_prevSndGameMode;
}

inline EAXFrontEnd* EAXSound::GetFrontEnd()
{
    return m_pFESnd;
}

inline CSTATEMGR_Base* EAXSound::GetStateMgr(eMAINMAPSTATES estate)
{
    return m_pStateMgr[estate];
}

inline Attrib::Gen::audiosystem& EAXSound::GetLocalAttr()
{
    return *mLocalAttr;
}
