#pragma once
#include "../../Identifiers/SoundFlags.hpp"
class SFXCTL_Pathfinder;
class cPathLine;
#include "../SFXCTL/SFXCTL_Pathfinder5.hpp"
#include "../SFX_base.hpp"
class MControlPathfinder;
class MPerpBusted;
#include "../../misc/Hermes.h"
struct stEATraxParms {
    unsigned int TraxMask, PlayBits, NumEnabledSongs;
    int LastPlaylistSong, PlayTrackIndex, PBMode;
};
enum ePATHFINDER_PROJ { PF_PROJECTRESET=-1,PF_LICENSED_MUSIC=0,PF_INTERACTIVE_MUSIC=1 };
enum eINTERACTIVE_PROJ_ID { PF_INTERACTIVE_00=0,PF_INTERACTIVE_01=1,PF_INTERACTIVE_02=2,PF_INTERACTIVE_03=3 };
enum eEATRAXSTATES { EATRAX_UNINIT=-2,EATRAX_OFF=-1,EATRAX_FE=0,EATRAX_IG=1 };
enum eMUSIC_TYPE { eMUSIC_TYPE_LICENCED=0,eMUSIC_TYPE_INTERACTIVE=1,eMUSIC_TYPE_AMBIENCE=2,eMUSIC_TYPE_SPLASH=3 };
void InitializeEATrax(bool reset);

class SFXObj_Pathfinder : public CARSFX
{
public:
    SFXObj_Pathfinder();

    virtual ~SFXObj_Pathfinder() {}
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    stPFParms m_PFParms[2];
    SFXCTL_Pathfinder* m_pSFXCTL_Pathfinder;
    unsigned int m_Flags;
public:

    void SetNISPlaying(bool playing);
public:

    void SetSplitScreen(bool bIsSplitScreen);
};

class SFXObj_PFEATrax : public SFXObj_Pathfinder
{
public:
    SFXObj_PFEATrax();
    virtual ~SFXObj_PFEATrax();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupLoadData();
public:

    virtual void Stop();
    virtual void StartAmbience(unsigned int PathEvent);
    virtual void StartInteractiveMusic(unsigned int PathEvent);
    virtual void StartLicensedMusic(unsigned int PathEvent);
    eEATRAXSTATES GenEATraxState();
    void Pause();
    void UnPause();
    void MessageInitSongsList(const MControlPathfinder& message);
public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

    static stEATraxParms m_EATrax[2];

public:

    void RestartRace();
public:

    void NotifyChyron();
public:

    void Destroy();
public:

    void SendPathEvent();
public:

    void SwapInteractiveProjects();
    void PcMessageSwapInteractive(const MControlPathfinder& message);
public:

    void MessageSendPathControl(const MControlPathfinder& message);
public:

    void MessagePartUpdate(const MControlPathfinder& message);
public:

    void MessagePerpBusted(const MPerpBusted& message);
public:

    void MessageInteractiveDone(const MControlPathfinder& message);
public:

    void MessageSendPathEvent(const MControlPathfinder& message);
public:

public:

    void GenNextMusicTrackID();
public:

    eMUSIC_TYPE GenMusicType();
    eMUSIC_TYPE GetMusicType();
public:

    void MessageStartPathfinder(const MControlPathfinder& message);
public:

    void ProcessUpdate();
public:

    bool TestToPursuit();
public:

public:

    bool TestToLicensed(bool bstart);
public:

    bool TestToAmbience();
public:

    void UpdateAmbience(float t);
public:

    void UpdateInGame(float t);
    void UpdatePursuitBreaker(float t);
    void UpdateParams(float t) ;
    void InitSFX() ;
public:

    bool m_bSkipUpdate;
    bool mPcClearSkipUpdate;
    bool mPcPathFailed;
    int m_nAmbientZone;
    int m_AmbZoneVol;
    int m_PrevAmbientZone;
    unsigned int m_CurPathEvent;
    unsigned int m_PrevPathEvent;
    unsigned int mPcPendingControlValue;
    unsigned int mPcPreviousControlValue;
    signed char m_CurIntensity;
    signed char m_PrevIntensity;
    ePATHFINDER_PROJ m_ActiveProject;
    ePATHFINDER_PROJ m_PrevActiveProject;
    eINTERACTIVE_PROJ_ID m_InteractiveProj;
    eMUSIC_TYPE m_MusicType;
    eMUSIC_TYPE m_PrevMusicType;
    eEATRAXSTATES m_EATraxState;
    cPathLine* m_FilterFade;
    int m_FilterFreq;
    int m_Volume;
    int m_CurPart;
    Timer m_PartStart;
    Timer mT_ambienceStart;
    Hermes::HHANDLER mMsgControlPF5;
    Hermes::HHANDLER mMsgControlInitSongslist;
    Hermes::HHANDLER mMsgSendPathEvent;
    Hermes::HHANDLER mMsgSendPathControl;
    Hermes::HHANDLER mMsgNotifyPartUpdate;
    Hermes::HHANDLER mMsgPerpBusted;
    Hermes::HHANDLER mMsgInteractiveDone;
    Hermes::HHANDLER mPcSwapHandler;
};

inline SndBase::TypeInfo* SFXObj_PFEATrax::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline void SFXObj_Pathfinder::SetNISPlaying(bool playing)
{
    if (playing) m_Flags |= MUSIC_FLAG_NIS_ISPLAYING;
    else m_Flags &= ~MUSIC_FLAG_NIS_ISPLAYING;
}

inline void SFXObj_Pathfinder::SetSplitScreen(bool bIsSplitScreen)
{
    if (bIsSplitScreen) m_Flags |= 2u;
    else m_Flags &= ~2u;
}

inline eMUSIC_TYPE SFXObj_PFEATrax::GetMusicType()
{
    return GenMusicType();
}
