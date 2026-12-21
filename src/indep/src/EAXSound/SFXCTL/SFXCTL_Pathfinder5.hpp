#pragma once
#include "../../../../pc/src/Audio/PathRuntime.hpp"
#include "../sfxctl/SFXCTL.hpp"

struct stPFParms {
    int projnum;
    bool bAttached,bdataloaded;
    unsigned int procflags;
    int queue_next;
    char *mapfile,*musfile,*ramfile,*pmapfile;
    int PATH_PROJECT,PATH_TRACK,PATH_VOICE,PATH_TRACKID,PATH_TRACK_BYTESPERSEC,curnodeparm,track_status;
    PATHSTATUS pathstatus;
};
int PATH_status(int track,PATHSTATUS* status);
PATHTRACKPLAYSTATUS PATH_trackstatus(unsigned int track);
int PATH_stop(int tracks);
int PATH_clearallevents(int projects);
int PATH_pause(int tracks,unsigned char pause);


// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_Pathfinder : public SFXCTL
{
public:
    SFXCTL_Pathfinder();
    virtual ~SFXCTL_Pathfinder();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void AttachController(SFXCTL* control) ;
    void UpdateMixerOutputs() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    static int m_curinteractive;
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void EventReleaseCallback(void* track, PATHEVENTRESULT result);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static stPFParms* m_pPFParms[4];
    int InitPFParms(stPFParms* params,int pathid,int trackid);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static int CrossMapNodeParam(int pid, int np);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void SongProgressCallback(int projID, int nodeparm);
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void EventActionCallback(int trackhandle, int cbID, int parm);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void CreateTrack(int index);
public:
    // Original named declaration subset; complete derived ABI remains open.
    int GetHandle(int index);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachStreamInstance(stPFParms* params);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void DetachStreamInstance(stPFParms* params);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void DestroyTrack(stPFParms* params);
public:
    // Complete original instance storage in audited PC order.
    Path::IPathTrack* m_PFStrmImp[4];
    int m_numprojects;
    int m_projrefcnt;
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void SetCurInteractive(int interactive);
};


inline SndBase::TypeInfo* SFXCTL_Pathfinder::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_Pathfinder) == 0x40, "PC SFXCTL_Pathfinder size");
static_assert(__alignof(SFXCTL_Pathfinder) == 4, "PC SFXCTL_Pathfinder alignment");
static_assert(offsetof(SFXCTL_Pathfinder, m_PFStrmImp) == 0x28, "PC SFXCTL_Pathfinder m_PFStrmImp offset");
static_assert(offsetof(SFXCTL_Pathfinder, m_numprojects) == 0x38, "PC SFXCTL_Pathfinder m_numprojects offset");
static_assert(offsetof(SFXCTL_Pathfinder, m_projrefcnt) == 0x3c, "PC SFXCTL_Pathfinder m_projrefcnt offset");


inline void SFXCTL_Pathfinder::SetCurInteractive(int interactive)
{
    m_curinteractive = interactive;
}
