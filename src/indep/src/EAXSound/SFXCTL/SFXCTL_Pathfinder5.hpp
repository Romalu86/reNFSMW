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
    void AttachController(SFXCTL* psfxctl) ;
    void UpdateMixerOutputs() ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

    static int m_curinteractive;
public:

    static void EventReleaseCallback(void* eventID, PATHEVENTRESULT result);
public:

    static stPFParms* m_pPFParms[4];
    int InitPFParms(stPFParms* pstparms,int pathid,int trackid);
public:

    void UpdateParams(float t);
public:

    static int CrossMapNodeParam(int pid, int np);
public:

    static void SongProgressCallback(int projID, int nodeparm);
public:

    static void EventActionCallback(int trackhandle, int cbID, int parm);
public:

    void InitSFX();
public:

    void CreateTrack(int index);
public:

    int GetHandle(int index);
public:

    void AttachStreamInstance(stPFParms* pstPFParms);
public:

    void DetachStreamInstance(stPFParms* pstPFParms);
public:

    void DestroyTrack(stPFParms* pstPFParms);
public:

    Path::IPathTrack* m_PFStrmImp[4];
    int m_numprojects;
    int m_projrefcnt;
public:

    static void SetCurInteractive(int interactive);
};

inline SndBase::TypeInfo* SFXCTL_Pathfinder::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline void SFXCTL_Pathfinder::SetCurInteractive(int interactive)
{
    m_curinteractive = interactive;
}
