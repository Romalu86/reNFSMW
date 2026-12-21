#pragma once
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


// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXObj_Pathfinder : public CARSFX
{
public:
    SFXObj_Pathfinder();
    // PC 004F7810 performs the ordinary CARSFX base destruction only.
    virtual ~SFXObj_Pathfinder() {}
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Complete original/native storage, including previously registered PC-only fields.
    stPFParms m_PFParms[2];
    SFXCTL_Pathfinder* m_pSFXCTL_Pathfinder;
    unsigned int m_Flags;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetNISPlaying(bool playing);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetSplitScreen(bool split);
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
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void Stop();
    virtual void StartAmbience(unsigned int PathEvent);
    virtual void StartInteractiveMusic(unsigned int PathEvent);
    virtual void StartLicensedMusic(unsigned int PathEvent);
    eEATRAXSTATES GenEATraxState();
    void Pause();
    void UnPause();
    void MessageInitSongsList(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // Original named fields: native PC +0x154/+0x158; derived ABI remains partial.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // Provisional original spelling: native byte+0x119.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    static stEATraxParms m_EATrax[2];
    // Provisional variable spellings; native byte11A and Handler188, explicit partial ABI.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void RestartRace();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void NotifyChyron();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SendPathEvent();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SwapInteractiveProjects();
    void PcMessageSwapInteractive(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessageSendPathControl(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessagePartUpdate(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessagePerpBusted(const MPerpBusted& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessageInteractiveDone(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessageSendPathEvent(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void GenNextMusicTrackID();
public:
    // Original named declaration subset; complete derived ABI remains open.
    eMUSIC_TYPE GenMusicType();
    eMUSIC_TYPE GetMusicType();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void MessageStartPathfinder(const MControlPathfinder& message);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool TestToPursuit();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool TestToLicensed(bool bstart);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool TestToAmbience();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateAmbience(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateInGame(float t);
    void UpdatePursuitBreaker(float t);
    void UpdateParams(float t) ;
    void InitSFX() ;
public:
    // R25 complete PC order: original fields and two journaled PC-only scalar slots.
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

static_assert(sizeof(SFXObj_Pathfinder) == 0x118, "PC SFXObj_Pathfinder size");
static_assert(__alignof(SFXObj_Pathfinder) == 4, "PC SFXObj_Pathfinder alignment");
static_assert(offsetof(SFXObj_Pathfinder, m_PFParms) == 0x28, "PC SFXObj_Pathfinder m_PFParms offset");
static_assert(offsetof(SFXObj_Pathfinder, m_pSFXCTL_Pathfinder) == 0x110, "PC SFXObj_Pathfinder m_pSFXCTL_Pathfinder offset");
static_assert(offsetof(SFXObj_Pathfinder, m_Flags) == 0x114, "PC SFXObj_Pathfinder m_Flags offset");

static_assert(sizeof(stPFParms) == 0x74, "PC value member stPFParms size");

static_assert(sizeof(PATHSTATUS) == 0x38, "PC value member PATHSTATUS size");


inline void SFXObj_Pathfinder::SetNISPlaying(bool playing)
{
    if (playing) m_Flags |= 0x200u;
    else m_Flags &= ~0x200u;
}


inline void SFXObj_Pathfinder::SetSplitScreen(bool split)
{
    if (split) m_Flags |= 2u;
    else m_Flags &= ~2u;
}

// PC 004F0FC8; R24 independent native audit in evidence.
inline eMUSIC_TYPE SFXObj_PFEATrax::GetMusicType()
{
    return GenMusicType();
}

// R25 native TypeInfo factory allocates0x18C; constructor and consumers prove fields.
static_assert(sizeof(SFXObj_PFEATrax) == 0x18c, "PC SFXObj_PFEATrax size");
static_assert(offsetof(SFXObj_PFEATrax, m_bSkipUpdate) == 0x118, "PC music skip flag");
static_assert(offsetof(SFXObj_PFEATrax, m_CurPathEvent) == 0x128, "PC current path event");
static_assert(offsetof(SFXObj_PFEATrax, m_ActiveProject) == 0x13c, "PC active music project");
static_assert(offsetof(SFXObj_PFEATrax, m_InteractiveProj) == 0x144, "PC interactive project");
static_assert(offsetof(SFXObj_PFEATrax, m_FilterFade) == 0x154, "PC music filter");
static_assert(offsetof(SFXObj_PFEATrax, mMsgControlPF5) == 0x16c, "PC first music handler");
static_assert(offsetof(SFXObj_PFEATrax, mPcSwapHandler) == 0x188, "PC swap handler");
