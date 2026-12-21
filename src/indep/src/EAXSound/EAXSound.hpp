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

// Enum names and values are present in the original debug type records.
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
// Complete native168-byte PC object; actual bool storage differs from PS2.
// Existing public access for previously restored fields is retained. Newly
// restored private declarations keep the original access category.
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
    void PlayUISoundFX(eMenuSoundTriggers trigger);
    void UpdateVolumes(AudioSettings* settings, float volume);
    void SetCsisName(const char* name);
    void SetCsisName(SndBase* sound);
    static int GetStateRefCount(int state);
    void SetSndBaseObject(SndBase* sound, eMAINMAPSTATES state, int type, int instance);
    SFX_Base* GetSFXBase_Object(int id);
    static SndBase* GetSndBase_Object(int id);
    static int* GetPointerCallback(int id);
    static void SetSFXOutCallback(int id, int* output);
    static bool SetSFXInputCallback(int id, int* input);
    void ReInitMasterVolumes();
    float Random(float range);
    void PlayEATraxSong(int song);
    void PauseFEMusic(const char* reason);
    void ResumeFEMusic();
    EAXCar* ConnectCarSnd(EAX_CarState* car);
    void StopSND11();
    void StartSND11();
    void EnterPauseMenu(eSNDPAUSE_REASON reason);
    void ExitPauseMenu(eSNDPAUSE_REASON reason);
    static CSTATEMGR_Base* m_pStateMgr[13];
private:
    void DebugAndProfile();
public:
    void StopUISoundFX(eMenuSoundTriggers trigger);
public:
    void PlayFEMusic(int index);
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
    EAXCar* GetPlayerTunerCar(int index);
public:
    EAXCar* GetAITunerCar(int index);
public:
    unsigned int Random(int range);
public:
    void SetSFXBaseObject(SFX_Base* sound, eMAINMAPSTATES state, int type, int instance);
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
    void SetSndGameMode(eSndGameMode mode);
public:
    eSndGameMode GetPrevSndGameMode();
public:
    EAXFrontEnd* GetFrontEnd();
public:
    static CSTATEMGR_Base* GetStateMgr(eMAINMAPSTATES state);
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
    // Original member names and order from the complete PS2 declaration;
    // PC byte accesses and allocation establish the Win32 positions below.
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
    // The two PC-only bool names were already provisional in the journal.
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
static_assert(sizeof(EAXSound) == 0xA8, "Native PC EAXSound allocation");
static_assert(offsetof(EAXSound, m_pEAXSND8Wrapper) == 0x7C, "Native sound wrapper");
static_assert(offsetof(EAXSound, m_pNFSMixMaster) == 0x84, "Native mix master");
static_assert(offsetof(EAXSound, mAttributes) == 0x94, "Native audio attributes");
static_assert(offsetof(EAXSound, mData) == 0xA4, "Native audio event data");
extern EAXSound* g_pEAXSound;
void FESoundControl(bool bOn, const char* name);

extern unsigned int g_ActiveCtlStates;
bool g_EAXIsPaused();


// Original EAXFrontEnd/EAXCommon declarations preserved in an original consumer.
// Their dedicated header is absent from the debug source tree. R26 native
// constructor/allocation witnesses establish EAXFrontEnd size0x100 without
// changing fields; exact spelling/type specificity of +0x28 remains provisional.
// Original overloaded virtual declarations retained.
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
    virtual int Play(eMenuSoundTriggers);
    virtual void Stop(eMenuSoundTriggers);
    virtual int Play(void*);
    virtual void Update(void*);
    virtual void* GetEventPointer(int);
    void AttachSFXOBJ(SFX_Base*, eSFXOBJ_MAIN_TYPES);
    void PlayDriveOnSnd(eMenuSoundTriggers, int, CarType);
    void EndDriveOnSnd(eMenuSoundTriggers, int);
    void DestroyAllDriveOnSnds();
    void UpdateDriveOn();
    void SetFEDrivingCarState(bVector3*, bVector3*, Camera*, int);
    void DestroyDriveOn(DRIVE_ON_STATE, DRIVE_ON_CAR_INDEX);
    void PlayHydraulics(HydraulicState, int);
    void StopHydraulics(int);
    void PlayBounce(int);
    // Native PC fields used by the explicit constructor. Pointer storage +0x28
    // has a provisional PC-only Csis companion type/name. The native
    // InterfaceId and complete create/stop/destroy path bind its 20-byte type.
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
    virtual int Play(eMenuSoundTriggers);
    virtual void Stop(eMenuSoundTriggers);
    virtual int Play(void*);
    virtual void Update(void*);
    virtual void* GetEventPointer(int);
    void AttachSFXOBJ(SFX_Base*, eSFXOBJ_MAIN_TYPES);
    void Reset();
    void MsgPlayMiscSound(const MMiscSound&);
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
    SND_Params(int, int, int, int, int, int);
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

// All six values occupy the complete24-byte record;
// 004F3D6D..004F3D98 preserves these stores before stitch Update.
inline SND_Params::SND_Params(int id, int volume, int pitch, int azimuth, int magnitude, int reverb)
    : ID(id), Vol(volume), Pitch(pitch), Az(azimuth), Mag(magnitude), RVerb(reverb)
{
}

// Original class from raw EAXSound compilation unit. The historical dedicated
// wrapper header is absent from ORIGINAL_TREE; declarations live in this original
// consumer. Backend SDK implementation remains a separately tracked dependency.
class EAXSND8Wrapper : public AudioMemBase
{
public:
    EAXSND8Wrapper();
    ~EAXSND8Wrapper() ;
    bool Initialize();
    void ReInit();
    void Destroy();
    // Actual native004B0A50; original function identity is not established.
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


inline void EAXSound::SetSndGameMode(eSndGameMode mode)
{
    m_prevSndGameMode=m_eSndGameMode;
    m_eSndGameMode=mode;
}


inline eSndGameMode EAXSound::GetPrevSndGameMode()
{
    return m_prevSndGameMode;
}


inline EAXFrontEnd* EAXSound::GetFrontEnd()
{
    return m_pFESnd;
}


inline CSTATEMGR_Base* EAXSound::GetStateMgr(eMAINMAPSTATES state)
{
    return m_pStateMgr[state];
}


inline Attrib::Gen::audiosystem& EAXSound::GetLocalAttr()
{
    return *mLocalAttr;
}

// R25 original int[7] restores complete native EAXCommon member geometry.
static_assert(sizeof(EAXCommon) == 0x30, "PC EAXCommon size");
static_assert(offsetof(EAXCommon, m_pRadar) == 0x24, "PC EAXCommon radar");
static_assert(offsetof(EAXCommon, m_pSFXOBJ_FEHUD) == 0x28, "PC EAXCommon HUD");
static_assert(offsetof(EAXCommon, mMsgMiscSound) == 0x2c, "PC EAXCommon message handler");
