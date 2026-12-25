#include "../../../libs/support/utility/UCrc.h"
#include "../../generated/messages/MNotifyMusicFlow.h"
#include "../../Generated/Messages/MControlPathfinder.h"
#include "../EAXAemsManager.h"
#include "../Stream/SpeechModule.hpp"
extern EAXS_StreamManager* gpEAXS_StrmMgr;
#include "../PF_iallocatorimpl.h"
#include "SFXCTL_Pathfinder5.hpp"
#include "../carsfx/SFXObj_Pathfinder.hpp"

// PC TypeInfo 0x8ee7d8; all four original fields traced.
SndBase::TypeInfo SFXCTL_Pathfinder::s_TypeInfo = {static_cast<int>(0x1010000u), const_cast<char*>("SFXCTL_Pathfinder"), &SFXCTL::s_TypeInfo, &SFXCTL_Pathfinder::CreateObject};


SndBase::TypeInfo* SFXCTL_Pathfinder::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Pathfinder::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_Pathfinder::GetController(int index )
{
    return -1;
}


void SFXCTL_Pathfinder::AttachController(SFXCTL* control )
{

}


void SFXCTL_Pathfinder::UpdateMixerOutputs()
{

}

SFXCTL_Pathfinder* g_pSFXCTL_Pathfinder;


void SFXCTL_Pathfinder::SetupSFX(CSTATE_Base* state )
{
    g_pSFXCTL_Pathfinder = this;
}

int SFXCTL_Pathfinder::m_curinteractive;


SFXCTL_Pathfinder::SFXCTL_Pathfinder()
{
    m_UGL=static_cast<eAemsUpgradeLevel>(0);
    m_projrefcnt=0;
    g_pSFXCTL_Pathfinder=0;
    for (int index=0; index<4; ++index) {
        if (m_PFStrmImp[index]) m_PFStrmImp[index]=0;
    }
}


void SFXCTL_Pathfinder::EventReleaseCallback(void* track , PATHEVENTRESULT result )
{

}

#pragma bss_seg(".bss$039")
stPFParms* SFXCTL_Pathfinder::m_pPFParms[4];
#pragma bss_seg(MW_ZERO_SECTION)


void SFXCTL_Pathfinder::UpdateParams(float t )
{
    for (int n=0; n<4; ++n) {
        if (!m_pPFParms[n]) continue;
        if (m_pPFParms[n]->procflags&1)
            PATH_status(m_pPFParms[n]->PATH_TRACK,&m_pPFParms[n]->pathstatus);
        if (m_pPFParms[n]->procflags&2)
            m_pPFParms[n]->track_status=PATH_trackstatus(m_pPFParms[n]->PATH_TRACK);
    }
}

// Named original PATH dependency boundaries; no SDK replacement bodies.
extern int IsAudioStreamingEnabled;
extern SFXCTL_Pathfinder* g_pSFXCTL_Pathfinder;
#pragma bss_seg(push, ".bss$683")
PF_Allocator gPF_MemoryAllocator;
#pragma bss_seg(pop)
void PATH_setallocator(EA::Allocator::IAllocator*,const EA::TagValuePair&);
void PATH_vectortoreal6();
void PATH_vectortosnd();
void PATH_callbacks(void (*)(int,int),void (*)(void*,PATHEVENTRESULT),void (*)(int,int,int));
Path::IPathTrack* PATH_gettrackimp(int);
int PATH_destroy(int);
int PATH_shutdown();
int PATH_addmapfile(char*);
int PATH_createstreamtrack(int,char*,int);
Path::IPathTrack* PATH_createstreamimp(int,int,float);
int PFXMAP[4][21][2]={
    {{409, 0}, {106, 1}, {306, 2}, {213, 3}, {0, 4}, {393, 5}, {383, 6}, {399, 7}, {412, 8}, {29620881, 9}, {29416559, 10}, {32055855, 11}, {22121493, 12}, {28546617, 13}, {31621454, 14}, {21784694, 15}, {29704135, 16}, {24015490, 17}, {26261212, 18}, {19064921, 19}, {19642952, 20}},
    {{737, 0}, {535, 1}, {663, 2}, {613, 3}, {427, 4}, {717, 5}, {705, 6}, {727, 7}, {740, 8}, {29620881, 9}, {29416559, 10}, {32055855, 11}, {22121493, 12}, {28546617, 13}, {31621454, 14}, {21784694, 15}, {29704135, 16}, {24015490, 17}, {26261212, 18}, {19064921, 19}, {19642952, 20}},
    {{1110, 0}, {828, 1}, {991, 2}, {889, 3}, {755, 4}, {1090, 5}, {1078, 6}, {1100, 7}, {1113, 8}, {29620881, 9}, {29416559, 10}, {32055855, 11}, {22121493, 12}, {28546617, 13}, {31621454, 14}, {21784694, 15}, {29704135, 16}, {24015490, 17}, {26261212, 18}, {19064921, 19}, {19642952, 20}},
    {{1469, 0}, {1193, 1}, {1399, 2}, {1293, 3}, {1127, 4}, {1449, 5}, {1439, 6}, {1459, 7}, {1472, 8}, {29620881, 9}, {29416559, 10}, {32055855, 11}, {22121493, 12}, {28546617, 13}, {31621454, 14}, {21784694, 15}, {29704135, 16}, {24015490, 17}, {26261212, 18}, {19064921, 19}, {19642952, 20}},
};


int SFXCTL_Pathfinder::CrossMapNodeParam(int pid , int np)
{
    int nproj;
    switch (m_curinteractive) { case 1:nproj=1;break;case 2:nproj=2;break;case 3:nproj=3;break;default:nproj=0;break; }
    for (int n=0;n<21;++n) if (PFXMAP[nproj][n][0]==np) return n;
    return -1;
}


#pragma optimize("s", on)
#pragma inline_depth(0)
void SFXCTL_Pathfinder::SongProgressCallback(int projID, int nodeparm)
{
    int nevt=CrossMapNodeParam(projID,nodeparm);
    if (nevt!=-1) {
        unsigned int port=stringhash32("PartUpdate");
        MNotifyMusicFlow(nevt).Send(port);
    }
    unsigned int port=stringhash32("PartUpdate");
    MControlPathfinder(false,0,0,static_cast<unsigned int>(nevt)).Send(port);
    if (m_pPFParms[0] && projID == m_pPFParms[0]->PATH_VOICE &&
        (m_pPFParms[0]->procflags & 4)) m_pPFParms[0]->curnodeparm = nodeparm;
    if (m_pPFParms[1] && projID == m_pPFParms[1]->PATH_VOICE &&
        (m_pPFParms[1]->procflags & 4)) m_pPFParms[1]->curnodeparm = nodeparm;
    if (m_pPFParms[2] && projID == m_pPFParms[2]->PATH_VOICE &&
        (m_pPFParms[2]->procflags & 4)) m_pPFParms[2]->curnodeparm = nodeparm;
    if (m_pPFParms[3] && projID == m_pPFParms[3]->PATH_VOICE &&
        (m_pPFParms[3]->procflags & 4)) m_pPFParms[3]->curnodeparm = nodeparm;
}
#pragma inline_depth()
#pragma optimize("", on)


void SFXCTL_Pathfinder::InitSFX()
{
    EA::TagValuePair tags={0,{0},0};
    PATH_setallocator(&gPF_MemoryAllocator,tags);
    PATH_vectortoreal6();
    PATH_vectortosnd();
    PATH_callbacks(SongProgressCallback,EventReleaseCallback,EventActionCallback);
}


int SFXCTL_Pathfinder::GetHandle(int index)
{
    if (m_PFStrmImp[index]) return m_PFStrmImp[index]->GetHandle();
    return -1;
}


void SFXCTL_Pathfinder::DetachStreamInstance(stPFParms* params)
{
    Path::IPathTrack* trackimp=PATH_gettrackimp(m_pPFParms[params->projnum]->PATH_TRACK);
    char* pbuff=gpEAXS_StrmMgr->GetStreamChannel(1)->GetBuffer();
    static_cast<Path::PathTrackSndStream*>(trackimp)->DetachStreamInstance(pbuff);
    params->bAttached=false;
}


void SFXCTL_Pathfinder::AttachStreamInstance(stPFParms* params)
{
    Path::IPathTrack* trackimp=PATH_gettrackimp(m_pPFParms[params->projnum]->PATH_TRACK);
    if (trackimp) {
        char* pbuff=gpEAXS_StrmMgr->GetStreamChannel(1)->GetBuffer();
        int mystreamhandle=gpEAXS_StrmMgr->GetStreamChannel(1)->GetStrmHandle();
        static_cast<Path::PathTrackSndStream*>(trackimp)->AttachStreamInstance(mystreamhandle,pbuff);
    }
    params->bAttached=true;
    PATH_clearallevents(0x0f000000);
}


void SFXCTL_Pathfinder::DestroyTrack(stPFParms* params)
{
    if (params->bAttached) {
        if (m_pPFParms[params->projnum]) {
            PATH_stop(params->PATH_TRACK);
            DetachStreamInstance(params);
            PATH_destroy(params->PATH_TRACK);
            m_pPFParms[params->projnum]=0;
            --m_projrefcnt;
        }
    } else if (m_pPFParms[params->projnum]) {
        PATH_destroy(params->PATH_TRACK);
        m_pPFParms[params->projnum]=0;
        --m_projrefcnt;
    }
    bool bshutdown=true;
    for (int n=0;n<4;++n) if (m_pPFParms[n]) bshutdown=false;
    if (bshutdown==true) {
        SNDSYS_entercritical();
        PATH_shutdown();
        SNDSYS_leavecritical();
        for (int i=0;i<4;++i) if (m_PFStrmImp[i]) m_PFStrmImp[i]=0;
    }
    if (m_projrefcnt<0) m_projrefcnt=0;
}


SFXCTL_Pathfinder::~SFXCTL_Pathfinder()
{
    for (int n=0;n<4;++n) {
        if (m_pPFParms[n]) {
            DestroyTrack(m_pPFParms[n]);
            m_pPFParms[n]=0;
            for (int i=0;i<4;++i) if (m_PFStrmImp[i]) m_PFStrmImp[i]=0;
        }
    }
}


void SFXCTL_Pathfinder::CreateTrack(int index)
{
    if (!m_pPFParms[index]->bdataloaded) return;
    char musname[64];
    bStrCat(musname,g_DataPaths[7],m_pPFParms[index]->musfile);
    int result=PATH_createstreamtrack(m_pPFParms[index]->PATH_TRACK,musname,2500);
    if (result<0) return;
    m_PFStrmImp[index]=PATH_createstreamimp(m_pPFParms[index]->PATH_TRACK,3,0.0f);
    if (index==0) AttachStreamInstance(m_pPFParms[0]);
}


int SFXCTL_Pathfinder::InitPFParms(stPFParms* params, int pathid, int trackid)
{
    if (!IsAudioStreamingEnabled) return 0;
    m_pPFParms[m_projrefcnt]=params;
    m_pPFParms[m_projrefcnt]->projnum=m_projrefcnt;
    unsigned int project=0x01000000u<<(static_cast<unsigned int>(pathid)&31);
    m_pPFParms[m_projrefcnt]->PATH_PROJECT=static_cast<int>(project);
    unsigned int voice=project|0x10000000u;
    m_pPFParms[m_projrefcnt]->PATH_VOICE=static_cast<int>(voice);
    m_pPFParms[m_projrefcnt]->PATH_TRACK=static_cast<int>(voice|(1u<<(static_cast<unsigned int>(trackid)&31)));
    int error=PATH_addmapfile(m_pPFParms[m_projrefcnt]->pmapfile);
    if (error>=0) {
        m_pPFParms[m_projrefcnt]->bdataloaded=true;
        g_pSFXCTL_Pathfinder->CreateTrack(m_projrefcnt);
    }
    int inst=m_projrefcnt;
    m_projrefcnt=inst+1;
    return inst;
}


SndBase* SFXCTL_Pathfinder::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Pathfinder;
}

// Existing R25 native PATH boundary and distinct PC project selector.

// Native 009121E8: shared with CrossMapNodeParam and SFXObj_PFEATrax.

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma optimize("y", off)
void SFXCTL_Pathfinder::EventActionCallback(int trackhandle , int cbID, int parm)
{
    switch (cbID) {
    case 0: {
        const int nativeProject = m_curinteractive;
        PATH_setnamedvalue(m_pPFParms[0]->PATH_TRACK, "PursuitID", nativeProject);
        break;
    }
    case 2: {
        const UCrc32 nativeControlPort("InteractiveDone");
        MControlPathfinder(false, 0, 0, 0).Send(nativeControlPort);
        const UCrc32 nativeMusicPort("InteractiveDone");
        MNotifyMusicFlow(0).Send(nativeMusicPort);
        break;
    }
    case 3:
        if (parm == 0) {
            const UCrc32 nativePort("Event");
            MControlPathfinder(false, 19, 0, 0).Send(nativePort);
        } else if (parm == 1) {
            const UCrc32 nativePort("Event");
            MControlPathfinder(false, 20, 0, 0).Send(nativePort);
        }
        break;
    default:
        break;
    }
}
#pragma optimize("", on)
