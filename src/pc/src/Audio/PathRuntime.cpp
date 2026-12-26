#include "../../../indep/src/Identifiers/SoundFlags.hpp"
#include "../../../indep/src/Identifiers/Sound.hpp"
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#include <VC71Round.h>
#include <C99Format.h>
#include <float.h>
#include "PathRuntime.hpp"
#include "SndRuntime.hpp"
#include "SndBank.hpp"
#include "../RealCorePrint.hpp"
#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/file.h"
#include "../../../indep/libs/realcore/6.24.00/include/common/realcore/system.h"
#include <cstdio>
#include <cstdarg>
#include <stdexcept>
#include "../../../indep/libs/allocator/1.5.0/include/allocator/iallocator.h"
#include <new>

#include <cstring>

#include <cmath>

#include <algorithm>

#ifndef NOMINMAX

#define NOMINMAX

#endif

#include <windows.h>
#define PATH_SEMAPHORE_MAX_COUNT     0x3FFFFFFF
#define PATH_NAME_LOWERCASE_BIT_UINT 0x20u
#define PATH_NAME_LOWERCASE_BIT      0x20
#define PATH_FADE_START_MASK         0xFF80u
#define PATH_RANDOM_INITIAL_WORD_0   0xF22D0E56u
#define PATH_RANDOM_INITIAL_WORD_1   0x883126E9u
#define PATH_RANDOM_INITIAL_WORD_2   0xC624DD2Fu
#define PATH_RANDOM_INITIAL_WORD_3   0x0702C49Cu
#define PATH_RANDOM_INITIAL_WORD_4   0x9E353F7Du
#define PATH_RANDOM_INITIAL_WORD_5   0x6FDF3B64u

namespace {

EA::Allocator::IAllocator* pathAllocator;

EA::TagValuePair pathAllocationTags={};

bool pathAllocatorInstalled;

}

void PATH_setallocator(EA::Allocator::IAllocator* allocator,const EA::TagValuePair& tags)

{

    pathAllocator=allocator;pathAllocationTags=tags;pathAllocatorInstalled=true;

}

void* PATHI_memalloc(int bytes)

{

    return pathAllocatorInstalled && pathAllocator ? pathAllocator->Alloc(static_cast<unsigned int>(bytes),pathAllocationTags) : 0;

}

void PATHI_memfree(void* memory)

{

    if (pathAllocatorInstalled && pathAllocator) pathAllocator->Free(memory,0);

}

namespace Path {

void GetNodeMeter(int node,int& bars,int& beats);

IPathTrack::IPathTrack()

    :mHandle(0),mStatusCode(0),mFXSendLevel(0),mDryLevel(127),mVolume(127),mMaxRequests(1),mActiveRequests(0),

     mUpdateStatus(1),mPlayOpts(0),mStatus(),mTrackInfo(0),mMaxSubBanks(0),mSubBanks(0)

{

    mStatus.timeremaining=-1;

}

IPathTrack::~IPathTrack() {}

void IPathTrack::SetTrackInfo(PATHTRACKINFO* info) { mTrackInfo=info; }

int IPathTrack::GetVolume() { return mVolume; }

int IPathTrack::GetDryLevel() { return mDryLevel; }

int IPathTrack::GetFXSendLevel(int bus) { return mFXSendLevel; }

int IPathTrack::GetHandle() { return mHandle; }

void* IPathTrack::GetPlayOpts() { return mPlayOpts; }

void IPathTrack::SetFilePath(char* path) {}

int IPathTrack::GetNumSubBanks() { return mTrackInfo ? mTrackInfo->numsubbanks : 0; }

int IPathTrack::GetMaxSubBanks() { return mMaxSubBanks; }

PATHSUBBANKSTATUS* IPathTrack::GetSubBankPtr(int subbanknum) { return 0; }

PATHSUBBANKSTATUS* IPathTrack::GetAvailSubBankPtr() { return 0; }

int IPathTrack::AddSubBank(int subbanknum,void* pbank) { return -8; }

int IPathTrack::AddSubBankDone(int subbanknum) { return -8; }

int IPathTrack::DetachSubBankHeader(int subbanknum,int status) { return -8; }

int IPathTrack::RemoveSubBank(int subbanknum) { return -8; }

PathTrackSnd::PathTrackSnd():mSndPlayOpts(0),mPitchMult(0),mBuffer(0)

{

    mName[0]=0;mPath[0]=0;

    mSndPlayOpts=static_cast<SNDPLAYOPTS*>(PATHI_memalloc(24));

    if (!mSndPlayOpts) throw std::bad_alloc();

    SNDplaysetdef(mSndPlayOpts);mPlayOpts=mSndPlayOpts;mPitchMult=mSndPlayOpts->pitchmult;mHandle=-1;

}

PathTrackSnd::~PathTrackSnd() { PATHI_memfree(mSndPlayOpts); }

void PathTrackSnd::UpdateStatus() { mUpdateStatus=1; }

int PathTrackSnd::GetPathStatus(PATHSTATUS* status)

{

    if (mUpdateStatus) CheckStatus();

    const unsigned int duration=mStatus.nodeduration;

    unsigned int beatDuration=duration,barDuration=duration;

    int bars=0,beats=0;GetNodeMeter(mStatus.playingnode,bars,beats);

    if (bars)

    {

        mStatus.barduration=duration/static_cast<unsigned int>(bars);barDuration=duration/static_cast<unsigned int>(bars);

        if (beats)

        {

            const unsigned int divisions=static_cast<unsigned int>(bars*beats);

            mStatus.beatduration=duration/divisions;beatDuration=duration/divisions;

        }

    }

    mStatus.playingbeat=mStatus.beatduration ? static_cast<int>((duration-mStatus.timeleftinnode)/mStatus.beatduration)+1 : 0;

    mStatus.timeleftinbar=static_cast<int>(barDuration)>0 ? mStatus.timeleftinnode%barDuration : 0;

    mStatus.timeleftinbeat=static_cast<int>(beatDuration)>0 ? mStatus.timeleftinnode%beatDuration : 0;

    *status=mStatus;return 1;

}

void PathTrackSnd::StreamCache(char* pcache,int cachesize) {}

int PathTrackSnd::ReadyForNewRequest() { if (mUpdateStatus) CheckStatus();return mStatus.readyforrequest; }

int PathTrackSnd::TimeBuffered() { return mStatus.timebuffered; }

int PathTrackSnd::Pause(int paused)

{

    const int original=mPitchMult;

    int resumed=original>0 ? original : mSndPlayOpts->pitchmult;

    int pitch=0;if (!paused) { resumed=original;pitch=resumed; }

    SetPitchMult(pitch);mPitchMult=resumed;return 0;

}

int PathTrackSnd::ModifyHold(int holdtime) { return -1; }

void PathTrackSnd::SetName(const char* name) { std::memcpy(mName,name,16); }

int PathTrackSnd::GetVolume() { return mVolume; }

int PathTrackSnd::SetVolume(int volume)

{

    if (volume<0 || volume>127) return -8;
    const int old=GetVolume();return old!=volume && old>=0 ? 0 : -1;

}

int PathTrackSnd::SetDryLevel(int dryLevel) { return 0; }

int PathTrackSnd::SetFXSendLevel(int bus,int level) { return 0; }

int PathTrackSnd::GetPitchMult() { return mSndPlayOpts->pitchmult; }

int PathTrackSnd::SetPitchMult(int pitch)

{

    if (pitch<0 || pitch>16384) return -8;
    const int old=GetPitchMult();return old!=pitch && old>=0 ? 0 : -1;

}

int PathTrackSnd::GetStretchMult() { return mSndPlayOpts->timemult; }

int PathTrackSnd::SetStretchMult(int stretch)

{

    if (stretch<2048 || stretch>8192) return -8;
    const int old=GetStretchMult();return old!=stretch && old>=0 ? 0 : -1;

}

PathTrackSndStream::PathTrackSndStream(int requests):mRequests(0),mCacheMem(0),mCacheSize(0)

{

    mMaxRequests=std::max(requests,1);

    void* memory=PATHI_memalloc(mMaxRequests*20);

    mRequests=static_cast<PATHQUEUEINFO*>(memory);

    if (!mRequests) mMaxRequests=0;

    for (int i=0;i<mMaxRequests;++i)

    {

        mRequests[i].timeremaining=0;mRequests[i].duration=0;mRequests[i].requesthandle=-1;

    }

}

PathTrackSndStream::~PathTrackSndStream()

{

    if (mHandle>=0)

    {

        SNDSTRM_destroy(mHandle);if (mBuffer) PATHI_memfree(mBuffer);

    }

    PATHI_memfree(mRequests);

}

void* PathTrackSndStream::operator new(unsigned int bytes)

{

    void* memory=PATHI_memalloc(static_cast<int>(bytes));if (!memory) throw std::bad_alloc();return memory;

}

void PathTrackSndStream::operator delete(void* memory) { PATHI_memfree(memory); }

int PathTrackSndStream::AttachStreamInstance(int handle,char* buffer)

{

    if (mHandle>=0) return -188;
    mHandle=handle;mUpdateStatus=1;mBuffer=buffer;return 0;

}

int PathTrackSndStream::DetachStreamInstance(char*& buffer)

{

    if (mHandle<0) return -43;
    const int handle=mHandle;mHandle=-1;buffer=static_cast<char*>(mBuffer);mBuffer=0;return handle;

}

int PathTrackSndStream::SetVolume(int volume)

{

    if (volume<0 || volume>127) return 0;

    const int old=GetVolume();if (old==volume || old<0) return 0;

    SNDSYS_entercritical();const int result=SNDSTRM_setvol(mHandle,static_cast<Snd::Channel>(-1),volume*0.007874015718698502f);SNDSYS_leavecritical();

    mVolume=volume;mSndPlayOpts->vol=static_cast<signed char>(volume);return result;

}

int PathTrackSndStream::SetDryLevel(int level)

{

    SNDSYS_entercritical();const int result=SNDSTRM_drylevel(mHandle,level);SNDSYS_leavecritical();mDryLevel=level;return result;

}

int PathTrackSndStream::SetFXSendLevel(int bus,int level)

{

    SNDSYS_entercritical();const int result=SNDSTRM_fxlevel(mHandle,bus,level);SNDSYS_leavecritical();mFXSendLevel=level;return result;

}

int PathTrackSndStream::SetPitchMult(int pitch)

{

    if (pitch<0 || pitch>16384) return 0;

    const int old=GetPitchMult();if (old==pitch || old<0) return 0;

    SNDSYS_entercritical();const int result=SNDSTRM_pitchmult(mHandle,pitch);SNDSYS_leavecritical();

    mSndPlayOpts->pitchmult=static_cast<unsigned short>(pitch);mPitchMult=pitch;return result;

}

int PathTrackSndStream::SetStretchMult(int stretch)

{

    if (stretch<2048 || stretch>8192) return 0;

    const int old=GetStretchMult();if (old==stretch || old<0) return 0;

    SNDSYS_entercritical();const int result=SNDSTRM_timemult(mHandle,stretch);SNDSYS_leavecritical();mSndPlayOpts->timemult=static_cast<unsigned short>(stretch);return result;

}

int PathTrackSndStream::ModifyHold(int hold) { return SNDSTRM_modifyhold(mRequests[0].requesthandle,hold); }

void PathTrackSndStream::SetFilePath(char* path) { std::memcpy(mPath,path,128); }

void PathTrackSndStream::StreamCache(char* data,int bytes) { mCacheMem=data;mCacheSize=bytes; }

int PathTrackSndStream::TimeRemaining(int request)

{

    if (request<0) return mStatus.timeremaining;

    if (request<mMaxRequests && mRequests[request].requesthandle>=0) return mRequests[request].timeremaining;

    return -8;

}

int PathTrackSndStream::Play(int node,unsigned int sample,int playOptions,int hold,unsigned int duration)

{

    int handle;

    const unsigned int offset=sample<<7;

    if (mCacheMem && static_cast<int>(offset)<mCacheSize) handle=SNDSTRM_queuemem(mHandle,hold,mCacheMem,static_cast<int>(offset));

    else handle=SNDSTRM_queuefile(mHandle,hold,mPath,static_cast<int>(offset));

    if (handle>=0)

    {

        mActiveRequests=mMaxRequests;

        for (int i=mMaxRequests-1;i>0;--i)

        {

            mRequests[i]=mRequests[i-1];if (mRequests[i].requesthandle<0) mActiveRequests=i-1;

        }

        mRequests[0].requesthandle=handle;mRequests[0].duration=static_cast<int>(duration);

        mRequests[0].node=node;mRequests[0].beat=-1;mStatus.readyforrequest=0;

    }

    mUpdateStatus=1;return handle;

}

int PathTrackSndStream::Stop()

{

    SNDSYS_entercritical();const int result=SNDSTRM_purge(mHandle);SNDSYS_leavecritical();

    mStatus.readyforrequest=1;UpdateStatus();return result;

}

}

struct PATHFINDHEADER {

    int id;

    unsigned char majorRev,minorRev,release,prerelease;

    unsigned short saveIncrement,generateID;

    unsigned char projectID,numtracks,numsections,numevents,numrouters,numnamedvars;

    unsigned short numnodes;

    unsigned int nodeoffsets,nodedata,eventoffsets,eventdata,namedvars,noderouters,trackoffsets,trackinfos,sampleoffsets,mapfilelen;

    unsigned int v40reserve[3];

};

struct PATHFADESTATS {

    unsigned int fadestart,fadetime;

    short fadefrom,fadeto,fadenum,unused;

};

struct PATHNODEBEATS { unsigned int forcesynch:1,playbeats:1; };

struct PATHNODEEVENT { unsigned int eventID:24; };

union PATHNODEEXTRA { PATHNODEBEATS beat;PATHNODEEVENT sendevent; };

struct PATHFINDNODE {

    signed int index:16;

    unsigned int trackID:5,sectionID:6;

    signed int repeat:5;

    unsigned int routerID:12,numbranches:5,controller:3,beats:4,bars:8;

    unsigned int partID:16,synchevery:4,synchoffset:4,notes:4,synch:2,unused:2;

    PATHNODEEXTRA extra;

};

struct PATHTRACK {

    unsigned char trackID,control;

    signed char volscale,volume;

    short node,repeatnode;

    unsigned int latency:15;

    signed int repeat:5;

    signed int nodebeat:5;

    unsigned int paused:1,nobranch:1,ramtrack:1,sfxbus:3,mainvoice:1;

    unsigned short sfxlevel,drylevel;

    PATHFADESTATS volumefade,sfxsendfade,drylevelfade,pitchfade,stretchfade;

    PATHFINDNODE* entryinfo;

    unsigned int beattime,bartime,nextbeattime,pauseat,resumeat;

    int newestrequesthandle;

    char musicfilename[128],trackname[32];

    int loadingsubbank,fileop,loadingfile,freeable;

    Path::IPathTrack* trackimp;

    unsigned short maxsubbanks;

    unsigned int subbankaramuse,subbankmramuse;

    PATHTRACKPLAYSTATUS status;

};

struct PATHNAMEDVAR { char name[16];int value; };
struct PATHFINDSAMPLE { unsigned int offset,duration; };
struct PATHEVENT {
    unsigned int queued,expiry,lastact;
    unsigned int eventID:24,numactions:8;
    unsigned int currentaction:8,voices:4;
    signed int priority:4;
    unsigned int bumplower:1,beingFiltered:1;
    signed int project:3,unused:11;
};
struct PATHACTION {
    int track;
    signed int sectionID:8;
    unsigned int type:7,done:1,leftvaluetype:2,rightvaluetype:2,assess:3,comparison:3,indent:3,unused:3;
    unsigned int act;
};

struct PATHNAMEDVAR;

struct PATHFINDSAMPLE;

struct PATHFINDNODE;

struct PATHFINDERSTATE {

    int mastertrack;

    unsigned int masterlatency,mastersection,taskinterval,timerinterval,idflags;

    unsigned char* pmap;

    short* pnodeoffsets;

    PATHFINDNODE* pnodes;

    short* peventoffsets;

    PATHEVENT* pevents;

    PATHNAMEDVAR* pnamedvars;

    int *prouters,*ptrackoffsets;

    PATHTRACKINFO* ptrackinfos;

    PATHFINDSAMPLE* psampleoffsets;

    PATHTRACK* track[24];

    void* pnamfile;

    int namevents,namparts,namdefines,nameventoffset,nampartoffset,namdefineoffset,namend;

    PATHEVENT* eventqueue[16];

    char eventheap[4096];

    int eventindex;

};

namespace {

PATHFINDERSTATE* currentPathProject;

PATHFINDERSTATE* pathProjects[4];

int skippedPathServiceUpdates;

unsigned int pathTimerTime,pathServiceTime;

bool pathInitialized;

unsigned char pathPaused;

signed char pathMasterVolume=100;

void (*pathNodeCallback)(int,int);

void (*pathEventCallback)(void*,PATHEVENTRESULT);

void (*pathBeatCallback)(int,int,int);

class PathSemaphore {

    HANDLE handle;

    volatile LONG count;

public:

    explicit PathSemaphore(int initial):handle(0),count(std::max(initial,0))

    {

        handle=CreateSemaphoreA(0,count,PATH_SEMAPHORE_MAX_COUNT,0);

    }

    ~PathSemaphore() { if (handle) CloseHandle(handle); }

    int Wait(unsigned int deadline)

    {

        DWORD timeout=deadline;

        if (deadline && deadline!=INFINITE)

        {

            const DWORD now=GetTickCount();timeout=deadline>now ? deadline-now : 0;

        }

        const DWORD result=WaitForSingleObject(handle,timeout);

        if (result==WAIT_OBJECT_0)

        {

            InterlockedExchangeAdd(&count,-1L);return InterlockedExchangeAdd(&count,0L);

        }

        return result==WAIT_TIMEOUT ? -2 : -1;

    }

    int Post(int amount)

    {

        if (amount<=0) return InterlockedExchangeAdd(&count,0L);

        InterlockedExchangeAdd(&count,amount);

        const LONG current=InterlockedExchangeAdd(&count,0L);

        if (ReleaseSemaphore(handle,amount,0)) return current;

        InterlockedExchangeAdd(&count,-amount);return -1;

    }

};

PathSemaphore* pathSemaphore;

bool LockPathProject() { return pathInitialized && pathSemaphore && pathSemaphore->Wait(0)==0; }

__declspec(noinline) void UnlockPathProject() { currentPathProject=0;pathSemaphore->Post(1); }

int InitializePathProjects()

{

    if (!pathSemaphore)

    {

        void* memory=PATHI_memalloc(8);

        if (!memory) return -18;

        pathSemaphore=new(memory) PathSemaphore(1);

    }

    const bool previous=pathInitialized;pathInitialized=true;

    if (!LockPathProject()) { pathInitialized=previous;return -18; }

    for (int projectIndex=0;projectIndex<4;++projectIndex) pathProjects[projectIndex]=0;

    pathPaused=0;UnlockPathProject();return 0;

}

__declspec(noinline) unsigned int SelectPathProject(int index,unsigned int flags)

{

    if (index<0 || index>=4) return 0;

    PATHFINDERSTATE* project=pathProjects[index];

    if (!project || !project->pmap) return 0;

    const unsigned int variants=flags&PATH_PROJECT_MASK_ALL_VARIANTS;

    if (variants && !(project->idflags&variants)) return 0;

    if (!(project->idflags&flags&PATH_PROJECT_MASK_ALL_PROJECTS_UINT)) return 0;

    currentPathProject=project;return project->idflags;

}

bool SelectPathProjectFromHandle(unsigned int handle)

{

    for (int i=0;i<4;++i)

    {

        const unsigned int flags=handle&PATH_PROJECT_MASK_ALL_PROJECTS_UINT ? handle : handle|(PATH_PROJECT_MASK_FIRST_PROJECT<<i);

        if (SelectPathProject(i,flags)) return true;

    }

    return false;

}

PATHTRACK* FindPathTrack(unsigned int handle)

{

    for (int projectIndex=0;projectIndex<4;++projectIndex)

    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];

        if (!project || !(project->idflags&handle&PATH_PROJECT_MASK_ALL_VARIANTS) || !(project->idflags&handle&PATH_PROJECT_MASK_ALL_PROJECTS_UINT)) continue;

        for (int i=0;i<24;++i) if (handle&(1u<<i)) return project->track[i];

    }

    return 0;

}

int CountPathTracks(unsigned int projects)

{

    int count=0;

    for (int i=0;i<4;++i)

        if ((projects&(PATH_PROJECT_MASK_FIRST_PROJECT<<i)) && pathProjects[i])

            for (int trackIndex=0;trackIndex<24;++trackIndex) if (pathProjects[i]->track[trackIndex]) ++count;

    return count;

}

int QueuedPathTrackTime(PATHTRACK* track)

{

    unsigned int total=0;

    for (int i=0;;++i)

    {

        const int time=track->trackimp->TimeRemaining(i);

        if (time<0) break;

        total+=static_cast<unsigned int>(time);

    }

    return total<=0x7FFFFFFFu ? static_cast<int>(total) : static_cast<int>(static_cast<__int64>(total)-4294967296i64);

}

PATHTRACKPLAYSTATUS UpdatePathTrackState(PATHTRACK* track)

{

    if (!track) return PATHTRACK_INVALID;

    track->status=PATHTRACK_STOPPED;

    if (track->paused) return track->status=PATHTRACK_PAUSED;

    if (track->node<0) return track->status;

    track->status=PATHTRACK_PLAYING;

    if (track->loadingsubbank<0 && track->trackimp->ReadyForNewRequest() && QueuedPathTrackTime(track)<=static_cast<int>(track->latency))

        track->status=PATHTRACK_READYFORNEXT;

    else if (track->trackimp->TimeBuffered()<track->trackimp->TimeRemaining(-1)) track->status=PATHTRACK_QUEUEING;

    if (track->volumefade.fadeto>=0) track->status=PATHTRACK_FADING;

    return track->status;

}

int ReadPathStreamVolume(int handle)

{

    if (!sndgs.installed) return -10;

    SNDSTREAMCHANNEL* stream=SndRuntime::FindStream(handle);if (!stream) return -8;

    const int voice=SndRuntime::GetVoiceIndex(stream->shandle);

    const float volume=voice>=0 ? sndgs.chan[voice].programmedVol : stream->sourceChannelState[0].vol;

    const float scaled=volume*127.0f;return static_cast<int>(::RoundSampleToLong(scaled));

}

unsigned int ScalePathUnsignedTime(unsigned int value,double factor)

{

    double scaled;std::modf(value*factor,&scaled);

    return static_cast<unsigned int>(std::fmod(std::fmod(scaled,4294967296.0)+4294967296.0,4294967296.0));

}

int ScalePathSignedTime(int value,double factor)

{

    double scaled;std::modf(value*factor,&scaled);

    const unsigned int word=static_cast<unsigned int>(std::fmod(std::fmod(scaled,4294967296.0)+4294967296.0,4294967296.0));

    return word<=0x7FFFFFFFu ? static_cast<int>(word) : static_cast<int>(static_cast<__int64>(word)-4294967296i64);

}

}

namespace Path {

void GetNodeMeter(int node,int& bars,int& beats)

{

    bars=0;beats=0;

    if (!currentPathProject || !currentPathProject->pmap || node<0) return;

    PATHFINDHEADER header;

    std::memcpy(&header,currentPathProject->pmap,sizeof(header));

    if (node>header.numnodes) return;

    unsigned short offset;

    std::memcpy(&offset,currentPathProject->pnodeoffsets+node,sizeof(offset));

    const unsigned char* record=currentPathProject->pmap+offset*4u;

    unsigned int routerAndMeter;

    std::memcpy(&routerAndMeter,record+4,sizeof(routerAndMeter));

    bars=static_cast<int>(routerAndMeter>>24);beats=static_cast<int>((routerAndMeter>>20)&15u);

}

void PathTrackSndStream::CheckStatus()

{

    mStatus=PATHSTATUS();mStatus.playingnode=-1;mStatus.currentnode=-1;mStatus.currentrequest=-1;

    if (mHandle<0) return;

    mUpdateStatus=1;mStatus.readyforrequest=1;

    SNDSYS_entercritical();

    SNDSTREAMSTATUS stream;

    SNDSTRM_status(mHandle,&stream);

    mStatus.timeremaining=0;mStatus.timebuffered=0;

    if (stream.outstandingrequests>=mMaxRequests) mStatus.readyforrequest=0;

    for (int i=0;i<mMaxRequests;++i)

    {

        PATHQUEUEINFO& request=mRequests[i];request.timeremaining=0;

        if (request.requesthandle<0) continue;

        SNDREQUESTSTATUS status;

        SNDSTRM_requeststatus(request.requesthandle,&status);

        if (status.state==1)

        {

            request.timeremaining=request.duration;

            mStatus.timeremaining+=request.duration;mStatus.timebuffered+=status.timebuffered;

            mStatus.readyforrequest=0;

        }

        else if (status.state==0 || status.state==2)

        {

            request.timeremaining=status.timetoend;

            if (!status.currenttime && !status.timetoend) request.timeremaining=request.duration;

            mStatus.timeleftinnode=static_cast<unsigned int>(request.timeremaining);

            mStatus.timeremaining+=request.timeremaining;mStatus.timebuffered+=status.timebuffered;

            if (status.timebuffered<status.timetoend) mStatus.readyforrequest=0;

        }

        else { request.requesthandle=-1;request.node=-1; }

        if (request.node>=0) { mStatus.playingnode=request.node;mStatus.playingbeat=request.beat; }

    }

    mStatus.currentnode=mRequests[0].node;mStatus.currentrequest=mRequests[0].requesthandle;

    mStatus.nodeduration=static_cast<unsigned int>(mRequests[0].duration);

    mVolume=ReadPathStreamVolume(mHandle);mUpdateStatus=0;

    if (skippedPathServiceUpdates>0 && mStatus.timeremaining>0)

    {

        const unsigned int period=currentPathProject ? currentPathProject->timerinterval : 0;

        const int adjustment=static_cast<int>(period*static_cast<unsigned int>(skippedPathServiceUpdates));

        mStatus.timeremaining=std::max(mStatus.timeremaining-adjustment,0);

        mStatus.timebuffered=std::max(mStatus.timebuffered-adjustment,0);

        const int left=static_cast<int>(mStatus.timeleftinnode)-adjustment;

        mStatus.timeleftinnode=left>=0 ? static_cast<unsigned int>(left) : 0;

    }

    SNDSYS_leavecritical();

}

int PathTrackSndStream::GetPathStatus(PATHSTATUS* status)

{

    PathTrackSnd::GetPathStatus(status);

    const int pitch=mSndPlayOpts->pitchmult,stretch=mSndPlayOpts->timemult;

    if (pitch==4096 && stretch==4096) return 1;

    const double factor=(pitch ? 4096.0/pitch : 0.0)*(stretch ? stretch*0.000244140625 : 0.0);

    if (factor==0.0)

    {

        mStatus.nodeduration=mStatus.barduration=mStatus.beatduration=mStatus.timeleftinnode=mStatus.timeleftinbar=mStatus.timeleftinbeat=PATH_TIME_UNAVAILABLE;

        mStatus.timebuffered=mStatus.timeremaining=PATH_TIME_UNAVAILABLE_INT;

    }

    else

    {

        mStatus.nodeduration=ScalePathUnsignedTime(mStatus.nodeduration,factor);

        mStatus.barduration=ScalePathUnsignedTime(mStatus.barduration,factor);

        mStatus.beatduration=ScalePathUnsignedTime(mStatus.beatduration,factor);

        mStatus.timeleftinnode=ScalePathUnsignedTime(mStatus.timeleftinnode,factor);

        mStatus.timeleftinbar=ScalePathUnsignedTime(mStatus.timeleftinbar,factor);

        mStatus.timeleftinbeat=ScalePathUnsignedTime(mStatus.timeleftinbeat,factor);

        mStatus.timebuffered=ScalePathSignedTime(mStatus.timebuffered,factor);

        mStatus.timeremaining=ScalePathSignedTime(mStatus.timeremaining,factor);

    }

    *status=mStatus;return 1;

}

}

int PATH_addmapfile(char* image)

{

    if (!pathInitialized) InitializePathProjects();

    if (!LockPathProject()) return -18;

    PATHFINDHEADER header;std::memcpy(&header,image,sizeof(header));

    int freeSlot=4,variants=0;

    for (int i=0;i<4;++i)

    {

        if (!pathProjects[i]) { if (freeSlot==4) freeSlot=i;continue; }

        PATHFINDHEADER existing;std::memcpy(&existing,pathProjects[i]->pmap,sizeof(existing));

        if (existing.projectID!=header.projectID) continue;

        if (existing.generateID!=header.generateID) { UnlockPathProject();return -1; }

        ++variants;

    }

    int result=-1;

    if (freeSlot<4 && header.id==AUDIO_CHUNK_PATH_PROJECT && header.majorRev==5 && header.minorRev==1 && header.projectID<4)

    {

        void* memory=PATHI_memalloc(4356);

        if (memory)

        {

            PATHFINDERSTATE* project=new(memory) PATHFINDERSTATE();

            pathProjects[freeSlot]=project;project->pmap=reinterpret_cast<unsigned char*>(image);

            project->idflags=(PATH_PROJECT_MASK_PRIMARY_VOICE<<variants)|(PATH_PROJECT_MASK_FIRST_PROJECT<<header.projectID);

            SelectPathProject(freeSlot,project->idflags);

            project->pnodeoffsets=reinterpret_cast<short*>(image+header.nodeoffsets);

            project->pnodes=reinterpret_cast<PATHFINDNODE*>(image+header.nodedata);

            project->peventoffsets=reinterpret_cast<short*>(image+header.eventoffsets);

            project->pevents=reinterpret_cast<PATHEVENT*>(image+header.eventdata);

            project->pnamedvars=reinterpret_cast<PATHNAMEDVAR*>(image+header.namedvars);

            project->prouters=reinterpret_cast<int*>(image+header.noderouters);

            project->ptrackoffsets=reinterpret_cast<int*>(image+header.trackoffsets);

            project->ptrackinfos=reinterpret_cast<PATHTRACKINFO*>(image+header.trackinfos);

            project->psampleoffsets=reinterpret_cast<PATHFINDSAMPLE*>(image+header.sampleoffsets);

            project->taskinterval=50;project->timerinterval=10;result=header.projectID;

        }

    }

    UnlockPathProject();return result;

}

void PATH_callbacks(void (*node)(int,int),void (*event)(void*,PATHEVENTRESULT),void (*beat)(int,int,int))

{

    pathNodeCallback=node;pathEventCallback=event;pathBeatCallback=beat;

}

Path::IPathTrack* PATH_gettrackimp(int handle)

{

    PATHTRACK* track=FindPathTrack(static_cast<unsigned int>(handle));return track ? track->trackimp : 0;

}

PATHTRACKPLAYSTATUS PATH_trackstatus(unsigned int handle) { return UpdatePathTrackState(FindPathTrack(handle)); }

int PATH_status(int handle,PATHSTATUS* status)

{

    if (!LockPathProject()) return -18;

    PATHTRACK* track=FindPathTrack(static_cast<unsigned int>(handle));int result=-8;

    if (track && SelectPathProjectFromHandle(static_cast<unsigned int>(handle)))

        result=track->trackimp ? track->trackimp->GetPathStatus(status) : -39;

    UnlockPathProject();return result;

}

int PATH_control(int handle,unsigned int control)

{

    if (!LockPathProject()) return -18;

    int result=-8;

    if (control<=127)

        for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handle)))

            for (int i=0;i<24;++i) if ((static_cast<unsigned int>(handle)&(1u<<i)) && currentPathProject->track[i])

            { currentPathProject->track[i]->control=static_cast<unsigned char>(control);result=0; }

    UnlockPathProject();return result;

}

int PATH_pause(int handle,unsigned char paused)

{

    if (!LockPathProject()) return -18;

    if (handle==-1) pathPaused=paused;

    int result=-8;

    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handle)))

        for (int i=0;i<24;++i)

        {

            PATHTRACK* track=currentPathProject->track[i];

            if (track && (static_cast<unsigned int>(handle)&(1u<<i)))

            { track->trackimp->Pause(paused);track->paused=paused&1u;result=0; }

        }

    UnlockPathProject();return result;

}

int PATH_stop(int handle)

{

    if (!LockPathProject()) return -18;

    int result=-8;

    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handle)))

        for (int i=0;i<24;++i)

        {

            PATHTRACK* track=currentPathProject->track[i];

            if (track && (static_cast<unsigned int>(handle)&(1u<<i)))

            { track->trackimp->Stop();track->node=-1;track->nodebeat=-1;result=0; }

        }

    UnlockPathProject();return result;

}

int PATH_volume(int handle,signed char volume)

{

    if (!LockPathProject()) return -18;

    volume=std::max(static_cast<signed char>(0),std::min(volume,static_cast<signed char>(100)));

    if (handle==-1) pathMasterVolume=volume;

    int result=-8;

    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handle)))

        for (int i=0;i<24;++i)

        {

            PATHTRACK* track=currentPathProject->track[i];

            if (track && (static_cast<unsigned int>(handle)&(1u<<i)))

            {

                track->volscale=volume;

                if (track->volumefade.fadeto<0) track->trackimp->SetVolume(static_cast<int>(track->volume)*volume/100);

                result=0;

            }

        }

    UnlockPathProject();return result;

}

int PATH_setnamedvalue(int projects,const char* name,int value)

{

    if (!name) return -8;

    char lower[16]={};

    for (int i=0;i<16 && name[i];++i) lower[i]=static_cast<char>(static_cast<unsigned char>(name[i])|PATH_NAME_LOWERCASE_BIT_UINT);

    int result=-8;

    for (int projectIndex=0;projectIndex<4;++projectIndex)

    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];

        if (!project || !project->pmap || !(project->idflags&static_cast<unsigned int>(projects)&PATH_PROJECT_MASK_ALL_PROJECTS_UINT)) continue;

        PATHFINDHEADER header;std::memcpy(&header,project->pmap,sizeof(header));

        unsigned char* variable=reinterpret_cast<unsigned char*>(project->pnamedvars);

        for (unsigned int i=0;i<header.numnamedvars;++i,variable+=20)

            if (variable[0] && std::strncmp(lower,reinterpret_cast<const char*>(variable),16)==0)

            { std::memcpy(variable+16,&value,sizeof(value));result=0; }

    }

    return result;

}

int PATH_destroy(int handle)

{

    if (!pathInitialized) return 0;

    if (!LockPathProject()) return -18;

    int destroyed=0;

    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handle)))

    {

        for (int i=0;i<24;++i)

        {

            PATHTRACK* track=currentPathProject->track[i];

            if (!track || !(static_cast<unsigned int>(handle)&(1u<<i))) continue;

            currentPathProject->track[i]=0;delete track->trackimp;track->trackimp=0;

            track->~PATHTRACK();PATHI_memfree(track);++destroyed;

        }

        if (!CountPathTracks(PATH_PROJECT_MASK_FIRST_PROJECT<<projectIndex))

        {

            currentPathProject->~PATHFINDERSTATE();PATHI_memfree(currentPathProject);pathProjects[projectIndex]=0;

        }

    }

    for (int i=0;i<4;++i) if (pathProjects[i])

        for (int j=i+1;j<4;++j) if (pathProjects[j] && pathProjects[i]->idflags>pathProjects[j]->idflags)

            std::swap(*pathProjects[i],*pathProjects[j]);

    UnlockPathProject();return destroyed;

}

namespace {

typedef void (*PathAbortCallback)(const char*,...);

char pathAbortText[2048],pathDefaultAbortText[2048];

void DefaultPathAbortCallback(const char* format,...)

{

    std::va_list arguments;va_start(arguments,format);

    if (format) { C99Format::VPrint(pathDefaultAbortText,sizeof(pathDefaultAbortText),format,arguments);pathDefaultAbortText[2047]=0; }

    else pathDefaultAbortText[0]=0;

    va_end(arguments);

    struct ChannelPrinter { static void Print(int channel,const char* text,...) {

        std::va_list values;va_start(values,text);PrintFormattedChannel(channel,text,values);va_end(values);

    } };

    ChannelPrinter::Print(2,"ERROR: %s",pathDefaultAbortText);

    if (IsDebuggerPresent()) __debugbreak();else DebugBreak();

}

PathAbortCallback pathAbortCallback=DefaultPathAbortCallback;

void ReportPathAbort(const char* format,...)

{

    std::va_list arguments;va_start(arguments,format);

    if (format) { C99Format::VPrint(pathAbortText,sizeof(pathAbortText),format,arguments);pathAbortText[2047]=0; }

    else pathAbortText[0]=0;

    va_end(arguments);pathAbortCallback("%s",pathAbortText);

}

void ServicePath(unsigned char kind);

void ServicePathSoundTimer()

{

    const int milliseconds=Path::IPathToReal::realimp ? static_cast<int>(Path::IPathToReal::realimp->GetMilliseconds()) : 0;

    pathTimerTime=static_cast<unsigned int>((milliseconds/10)*10);ServicePath(PATH_SERVICE_KEY_TIMER_TICK);

}

void AddPathSoundTimer()

{

    if (!sndgs.installed) return;

    if (sndgs.numserverclients100hz>=6) throw std::length_error("Sound timer callback set is full");

    sndgs.serverclient100hz[sndgs.numserverclients100hz++]=ServicePathSoundTimer;

}

void RemovePathSoundTimer()

{

    if (!sndgs.installed) return;

    SNDSYS_entercritical();

    for (int i=0;i<sndgs.numserverclients100hz;++i) if (sndgs.serverclient100hz[i]==ServicePathSoundTimer)

    {

        --sndgs.numserverclients100hz;

        for (int j=i;j<sndgs.numserverclients100hz;++j) sndgs.serverclient100hz[j]=sndgs.serverclient100hz[j+1];

        break;

    }

    SNDSYS_leavecritical();

}

void CompletePathFileRead(int readResult) {}

int MeasurePathFileAtomic(int priority,void* context)

{

    const char* filename=*static_cast<const char**>(context);

    const int file=FILESYS_opensync(filename,1,priority);if (!file) return 0;

    const int bytes=FILESYS_sizesync(file,priority-1);FILESYS_closesync(file,priority-1);return bytes;

}

}

PathAbortCallback SwapPathAbortCallback(PathAbortCallback callback)

{

    const PathAbortCallback previous=pathAbortCallback;pathAbortCallback=callback;return previous;

}

namespace Path {

#pragma bss_seg(push, ".bss$Z16")
IPathToReal* IPathToReal::realimp;

IPathToSnd* IPathToSnd::sndimp;
#pragma bss_seg(pop)

IPathToReal::IPathToReal():pathabortmsg(0),pathprintf(0),pathlogf(0),synchmode(FILELOAD_SYNC) {}

IPathToReal::~IPathToReal() {}

void IPathToReal::SetAbortMessageFunc(void (*callback)(const char*,...)) { pathabortmsg=callback; }

void IPathToReal::SetDebugPrintFunc(int (*callback)(const char*,...)) { pathprintf=callback; }

void IPathToReal::SetLogPrintFunc(int (*callback)(const char*,...)) { pathlogf=callback; }

void IPathToReal::SetSynchMode(SynchMode mode) { synchmode=mode; }

SynchMode IPathToReal::GetSynchMode() { return synchmode; }

void* PathToReal6::operator new(unsigned int bytes) { void* memory=PATHI_memalloc(bytes);if (!memory) throw std::bad_alloc();return memory; }

void PathToReal6::operator delete(void* memory) { PATHI_memfree(memory); }

PathToReal6::PathToReal6()

{

    pathabortmsg=ReportPathAbort;pathprintf=std::printf;pathlogf=0;

    SYNCTASK_add(TaskService,5,100,0);

}

PathToReal6::~PathToReal6()

{

    pathabortmsg=0;pathprintf=0;pathlogf=0;SYNCTASK_del(TaskService);

}

void PathToReal6::TaskService(void* serviceContext,int serviceEvent) { ServicePath(PATH_SERVICE_KEY_TASK); }

unsigned int PathToReal6::GetMilliseconds()

{

    if (!TimerFrequency) throw std::domain_error("PATH system timer frequency is zero");

    return static_cast<unsigned int>(static_cast<int>(static_cast<double>(TIMER_gettick())/TimerFrequency*1000.0f));

}

int PathToReal6::GetMinStreamBufferSize(int requests) { return STREAM_overhead(requests,0,0)+6144; }

int PathToReal6::FileExists(const char* filename) { return FILESYS_existssync(filename,100) ? 1 : 0; }

int PathToReal6::FileSize(const char* filename)

{

    const char* request=filename;

    return FILESYS_atomic(MeasurePathFileAtomic,FILE_nametodevice(filename),100,&request);

}

char* PathToReal6::LoadFileSync(const char* filename,int bytes)

{

    if (!bytes) bytes=FileSize(filename);

    if (!bytes) return 0;

    char* memory=static_cast<char*>(PATHI_memalloc(bytes));

    if (memory)

    {

        const int file=FILESYS_opensync(filename,1,0);

        FILESYS_readsync(file,0,memory,bytes,0);FILESYS_closesync(file,0);

    }

    return memory;

}

char* PathToReal6::LoadFile(const char* filename,int& request,int bytes)

{

    if (GetSynchMode()==FILELOAD_SYNC) { request=static_cast<int>(PATH_FILE_KEY_SYNCHRONOUS_REQUEST);return LoadFileSync(filename,bytes); }

    if (bytes<=0) bytes=FileSize(filename);

    char* memory=static_cast<char*>(PATHI_memalloc(bytes));

    request=ASYNCFILE_loadat(filename,memory,bytes);ASYNCFILE_setcallback(request,CompletePathFileRead);return memory;

}

int PathToReal6::LoadFileDone(int request,char*& memory)

{

    if (static_cast<unsigned int>(request)==PATH_FILE_KEY_SYNCHRONOUS_REQUEST) return 1;

    const int status=ASYNCFILE_getstatus(request);

    if (status==ASYNCFILE_UNKNOWN) return 1;

    if (status==ASYNCFILE_DONE)

    {

        void* result=memory;ASYNCFILE_release(request,&result,0);memory=static_cast<char*>(result);

    }

    return status==ASYNCFILE_DONE ? 1 : 0;

}

IPathToSnd::~IPathToSnd() {}

PathToSnd::PathToSnd() { AddPathSoundTimer(); }

PathToSnd::~PathToSnd() { RemovePathSoundTimer(); }

void* PathToSnd::operator new(unsigned int bytes) { void* memory=PATHI_memalloc(bytes);if (!memory) throw std::bad_alloc();return memory; }

void PathToSnd::operator delete(void* memory) { PATHI_memfree(memory); }

void PathToSnd::GetDefaultPlayOpts(void* options) { SNDplaysetdef(static_cast<SNDPLAYOPTS*>(options)); }

}

void PATH_vectortoreal6()

{

    delete Path::IPathToReal::realimp;Path::IPathToReal::realimp=0;

    void* memory=PATHI_memalloc(20);

    if (memory) Path::IPathToReal::realimp=::new(memory) Path::PathToReal6;

}

void PATH_vectortosnd()

{

    delete Path::IPathToSnd::sndimp;Path::IPathToSnd::sndimp=0;

    void* memory=PATHI_memalloc(4);

    if (memory) Path::IPathToSnd::sndimp=::new(memory) Path::PathToSnd;

}

namespace {

PATHFINDNODE* GetPathNode(int node)

{

    if (!currentPathProject || !currentPathProject->pmap || node<0) return 0;

    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);

    if (node>header->numnodes) return 0;

    const unsigned short* offsets=reinterpret_cast<const unsigned short*>(currentPathProject->pnodeoffsets);

    return reinterpret_cast<PATHFINDNODE*>(currentPathProject->pmap+offsets[node]*4u);

}

int DescribePathBankPatch(int bank,int patch,SNDSAMPLEFORMAT& format,SNDSAMPLEATTR& attributes,SNDSAMPLEDESC& description)

{

    if (!sndgs.installed) return -10;

    const int valid=SndRuntime::ValidateBank(bank);if (valid<0) return valid;

    BANKHDR* header=sndgs.banklist[bank].phdr;

    const unsigned char* sample=SndRuntime::FindBankPatch(header,static_cast<unsigned int>(patch));

    if (!sample) return -8;

    SNDSYS_entercritical();

    SNDI_patchtohdr(header,reinterpret_cast<TAGGEDPATCH*>(const_cast<unsigned char*>(sample)),&format,&attributes,&description,0);

    for (unsigned int channel=0;channel<format.channels;++channel)

        if (attributes.ptsdata[channel])

        {

            SNDMEMI_free(attributes.ptsdata[channel]);attributes.ptsdata[channel]=0;attributes.tsdatasize[channel]=0;

        }

    SNDSYS_leavecritical();return 0;

}

int ReadPathBankVolume(int handle)

{

    if (!sndgs.installed) return -10;

    const int voice=SndRuntime::GetVoiceIndex(handle);if (voice<0) return -8;

    const float scaled=sndgs.chan[voice].programmedVol*127.0f;

    return static_cast<int>(::RoundSampleToLong(scaled));

}

}

namespace Path {

PathTrackSndBank::PathTrackSndBank(int banks):mPatchNum(-1),mFXBus(0),mRequest()

{

    mRequest.requesthandle=-1;mMaxSubBanks=banks;

    if (banks<0) throw std::invalid_argument("PATH subbank capacity is negative");

    mSubBanks=static_cast<PATHSUBBANKSTATUS*>(PATHI_memalloc(40*banks));

    if (!mSubBanks && banks) throw std::bad_alloc();

    for (int i=0;i<banks;++i) { ::new(mSubBanks+i) PATHSUBBANKSTATUS();mSubBanks[i].subbanknum=-1; }

}

PathTrackSndBank::~PathTrackSndBank()

{

    for (int i=0;i<GetNumSubBanks();++i) RemoveSubBank(i);

    if (mSubBanks) PATHI_memfree(mSubBanks);

}

void* PathTrackSndBank::operator new(unsigned int bytes)

{

    void* memory=PATHI_memalloc(bytes);if (!memory) throw std::bad_alloc();return memory;

}

void PathTrackSndBank::operator delete(void* memory) { PATHI_memfree(memory); }

PATHSUBBANKSTATUS* PathTrackSndBank::GetSubBankPtr(int number)

{

    for (int i=0;i<GetMaxSubBanks();++i) if (mSubBanks[i].subbanknum==number) return mSubBanks+i;

    return 0;

}

PATHSUBBANKSTATUS* PathTrackSndBank::GetAvailSubBankPtr()

{

    for (int i=0;i<GetMaxSubBanks();++i) if (mSubBanks[i].subbanknum<0) return mSubBanks+i;

    return 0;

}

int PathTrackSndBank::AttachSubBank(int number,int handle)

{

    if (GetSubBankPtr(number)) return -188;

    PATHSUBBANKSTATUS* bank=GetAvailSubBankPtr();if (!bank) return -13;

    bank->subbanknum=number;bank->ready=1;bank->bankhandle=handle;bank->external=1;bank->info.priority=100;return 0;

}

int PathTrackSndBank::DetachSubBank(int number)

{

    PATHSUBBANKSTATUS* bank=GetSubBankPtr(number);if (!bank) return -8;

    const int handle=bank->bankhandle;RemoveSubBank(number);return handle;

}

int PathTrackSndBank::AddSubBank(int number,void* file)

{

    PATHSUBBANKSTATUS* bank=GetSubBankPtr(number);

    return bank ? SndRuntime::AddBank(&bank->bankhandle,static_cast<unsigned char*>(file)+256) : -8;

}

int PathTrackSndBank::AddSubBankDone(int number) { return GetSubBankPtr(number) ? 1 : 0; }

int PathTrackSndBank::RemoveSubBank(int number)

{

    PATHSUBBANKSTATUS* bank=GetSubBankPtr(number);int result=0;

    if (bank && bank->bankhandle!=-1)

    {

        if (!bank->external) { result=SNDBANK_remove(bank->bankhandle);PATHI_memfree(bank->filedata); }

        *bank=PATHSUBBANKSTATUS();bank->bankhandle=-1;bank->subbanknum=-1;

    }

    return result;

}

int PathTrackSndBank::DetachSubBankHeader(int number,int type)

{

    PATHSUBBANKSTATUS* bank=GetSubBankPtr(number);

    if (!bank || bank->bankhandle==-1 || type!=7) return -8;

    void* memory=PATHI_memalloc(SndRuntime::BankStorageBytes(bank->bankhandle));if (!memory) return -8;

    SndRuntime::MoveBankStorage(memory,bank->bankhandle);PATHI_memfree(bank->filedata);bank->filedata=memory;return 0;

}

int PathTrackSndBank::TimeRemaining(int request) { return request==0 ? mStatus.timeremaining : -1; }

int PathTrackSndBank::Stop()

{

    SNDSYS_entercritical();const int result=SNDstop(mRequest.requesthandle);SNDSYS_leavecritical();

    mStatus.readyforrequest=1;mRequest.requesthandle=-1;mHandle=-1;UpdateStatus();return result;

}

int PathTrackSndBank::SetVolume(int volume)

{

    int result=0;if (volume<0 || volume>127) return result;

    const int old=GetVolume();if (old==volume || old<0) return result;

    SNDSYS_entercritical();result=SNDvol(mRequest.requesthandle,volume);SNDSYS_leavecritical();

    mVolume=volume;mSndPlayOpts->vol=static_cast<signed char>(volume);return result;

}

int PathTrackSndBank::SetDryLevel(int level)

{

    SNDSYS_entercritical();const int result=SNDCTRL_drylevel(mRequest.requesthandle,level);SNDSYS_leavecritical();

    mDryLevel=level;mSndPlayOpts->drylevel=static_cast<signed char>(level);return result;

}

int PathTrackSndBank::SetFXSendLevel(int bus,int level)

{

    SNDSYS_entercritical();const int result=SNDfxlevel(mRequest.requesthandle,bus,level);SNDSYS_leavecritical();

    mFXSendLevel=level;mFXBus=bus;return result;

}

int PathTrackSndBank::SetPitchMult(int pitch)

{

    if (pitch<0 || pitch>16384) return 0;

    const int old=GetPitchMult();if (old==pitch || old<0) return 0;

    SNDSYS_entercritical();const int result=SNDpitchmult(mRequest.requesthandle,pitch);SNDSYS_leavecritical();

    mPitchMult=pitch;mSndPlayOpts->pitchmult=static_cast<unsigned short>(pitch);return result;

}

int PathTrackSndBank::SetStretchMult(int stretch)

{

    if (stretch<2048 || stretch>8192) return 0;

    const int old=GetStretchMult();if (old==stretch || old<0) return 0;

    SNDSYS_entercritical();const int result=SNDCTRL_timemult(mRequest.requesthandle,stretch);SNDSYS_leavecritical();

    mSndPlayOpts->timemult=static_cast<unsigned short>(stretch);return result;

}

int PathTrackSndBank::Play(int node,unsigned int sample,int beat,int hold,unsigned int duration)

{

    PATHSUBBANKSTATUS* bank=GetSubBankPtr(static_cast<int>((sample>>16)&65535u));

    if (!bank || bank->bankhandle<0) return -1;

    mPatchNum=static_cast<int>(sample&65535u)+beat-1;

    SNDSYS_entercritical();const int bankHandle=bank->bankhandle;

    if (mRequest.requesthandle>=0) SNDstop(mRequest.requesthandle);

    const int handle=SNDBANK_play(bankHandle,mPatchNum,mSndPlayOpts);

    if (handle>=0) SNDfxlevel(handle,mFXBus,mFXSendLevel);

    mHandle=bankHandle;SNDSYS_leavecritical();

    if (handle<0) { mRequest.requesthandle=-1;return handle; }

    mRequest.beat=beat-1;mRequest.requesthandle=handle;mRequest.node=node;mRequest.duration=duration;

    bank->lastplaytime=pathServiceTime;mUpdateStatus=1;return handle;

}

void PathTrackSndBank::CheckStatus()

{

    mStatus=PATHSTATUS();mStatus.playingnode=mStatus.currentnode=mStatus.currentrequest=-1;mStatus.timeremaining=-1;mStatus.readyforrequest=1;

    if (mHandle<0) return;

    mUpdateStatus=1;int result=-8,remaining=0,duration=0,extraBeats=0;

    SNDSYS_entercritical();

    if (mPatchNum>=0 && mRequest.requesthandle>=0)

    {

        SNDSAMPLEFORMAT format;SNDSAMPLEATTR attributes;SNDSAMPLEDESC description;

        result=DescribePathBankPatch(mHandle,mPatchNum,format,attributes,description);

        if (result>=0)

        {

            const int time=SndRuntime::RemainingVoiceTime(mRequest.requesthandle);

            if (time<0) { mHandle=-1;mRequest.requesthandle=-1; }

            else

            {

                remaining=static_cast<int>(static_cast<unsigned int>(time)*10u);

                if (!format.samplerate) { SNDSYS_leavecritical();throw std::domain_error("PATH sample rate is zero"); }

                duration=static_cast<int>(static_cast<double>(description.totalframes)/format.samplerate*1000.0f);

                PATHFINDNODE* node=GetPathNode(mRequest.node);

                if (!node) { SNDSYS_leavecritical();throw std::out_of_range("PATH playing node is absent"); }

                if (node->extra.beat.playbeats)

                {

                    extraBeats=static_cast<int>(node->beats)-mRequest.beat-1;

                    mStatus.nodeduration=node->beats*static_cast<unsigned int>(duration);

                }

                else mStatus.nodeduration=duration;

                const int volume=ReadPathBankVolume(mRequest.requesthandle);if (volume<0) mVolume=volume;

                mStatus.playingnode=mStatus.currentnode=mRequest.node;mStatus.currentrequest=mRequest.requesthandle;

                mRequest.duration=duration;mRequest.timeremaining=remaining;mStatus.timeremaining=remaining;

                mStatus.timeleftinnode=static_cast<unsigned int>(duration)*static_cast<unsigned int>(extraBeats)+remaining;

                mStatus.playingbeat=mRequest.beat;mStatus.timebuffered=duration;

            }

        }

        else

        {

            mRequest.node=mHandle=mRequest.requesthandle=-1;

            mStatus.playingnode=mStatus.currentnode=mRequest.node;mStatus.currentrequest=mRequest.requesthandle;

            mRequest.duration=0;mRequest.timeremaining=0;mStatus.timeremaining=0;mStatus.timeleftinnode=0;

            mStatus.playingbeat=mRequest.beat;mStatus.timebuffered=0;

        }

    }

    mStatusCode=result;mUpdateStatus=0;SNDSYS_leavecritical();

}

int PathToSnd::CreateStreamTrack(IPathTrack** output,int requests,float seconds,int rate)

{

    void* memory=PATHI_memalloc(276);

    PathTrackSndStream* track=memory ? ::new(memory) PathTrackSndStream(requests) : 0;

    if (seconds!=0.0f)

    {

        if (!track) throw std::bad_alloc();

        if (!_finite(seconds)) throw std::invalid_argument("PATH stream buffer duration is not finite");

        if (!rate) rate=48;

        const int packets=1-static_cast<int>(static_cast<double>(seconds)*-15.0f);

        int bytes=static_cast<int>(static_cast<double>(rate)*seconds*1000.0f);

        bytes=std::max(bytes,IPathToReal::realimp->GetMinStreamBufferSize(requests));

        bytes+=SNDSTRM_overhead(requests,packets);

        char* buffer=static_cast<char*>(PATHI_memalloc(bytes));

        const int handle=buffer ? SNDSTRM_create(static_cast<SNDPLAYOPTS*>(track->GetPlayOpts()),requests,packets,buffer,bytes) : -108;

        track->AttachStreamInstance(handle,buffer);

    }

    *output=track;return 0;

}

int PathToSnd::CreateBankTrack(IPathTrack** output,int banks)

{

    void* memory=PATHI_memalloc(292);

    *output=memory ? ::new(memory) PathTrackSndBank(banks) : 0;return 0;

}

}

namespace {
unsigned char pathServiceKind;
unsigned int pathDefaultEffectBus;
int EvaluatePathAction(PATHEVENT* event,PATHACTION* action);
void QueueNextPathNode(int trackIndex);
int ServicePathSubBank(PATHTRACK* track,int number);

PATHACTION* PathEventAction(PATHEVENT* event,unsigned int index)
{
    return reinterpret_cast<PATHACTION*>(reinterpret_cast<unsigned char*>(event)+sizeof(PATHEVENT))+index;
}
unsigned int PathEventBytes(const PATHEVENT* event) { return sizeof(PATHEVENT)+event->numactions*sizeof(PATHACTION); }
PATHTRACKINFO* GetPathTrackInfo(int track)
{
    if (!currentPathProject || track<0) return 0;
    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
    if (track>=header->numtracks) return 0;
    return reinterpret_cast<PATHTRACKINFO*>(currentPathProject->pmap+currentPathProject->ptrackoffsets[track]*4u);
}
int GetPathTrackDataRate(int track)
{
    PATHTRACKINFO* info=GetPathTrackInfo(track);if (!info) return 0;
    PATHFINDSAMPLE* begin=currentPathProject->psampleoffsets+info->startingsample;
    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
    PATHTRACKINFO* next=GetPathTrackInfo(track+1);
    PATHFINDSAMPLE* end=next ? currentPathProject->psampleoffsets+next->startingsample :
        reinterpret_cast<PATHFINDSAMPLE*>(currentPathProject->pmap+header->mapfilelen);
    float maximum=0;
    for (PATHFINDSAMPLE* sample=begin;sample+1<end;++sample)
    {
        if (!sample->duration) throw std::domain_error("PATH sample duration is zero");
        const int bytes=static_cast<int>((sample[1].offset-sample->offset)<<7);
        const float rate=static_cast<float>(static_cast<double>(bytes)/sample->duration);
        if (maximum<rate) maximum=rate;
    }
    return static_cast<int>(static_cast<double>(maximum)+0.5);
}
int AllocatePathTrack(unsigned int handle,const char* filename)
{
    if (!(handle&PATH_PROJECT_MASK_HANDLE_INDEX) || !(handle&PATH_PROJECT_MASK_ALL_PROJECTS_UINT) || !(handle&PATH_PROJECT_MASK_ALL_VARIANTS)) return -8;
    int index=0;while (index<24 && !(handle&(1u<<index))) ++index;
    if (index==24) return -8;
    if (currentPathProject->track[index]) return -13;
    void* memory=PATHI_memalloc(320);if (!memory) return -108;
    PATHTRACK* track=::new(memory) PATHTRACK();
    track->trackID=static_cast<unsigned char>(index);track->volscale=pathMasterVolume;track->volume=127;
    track->node=track->repeatnode=-1;track->repeat=track->nodebeat=-1;
    track->volumefade.fadefrom=track->volumefade.fadeto=track->volumefade.fadenum=-1;
    track->sfxsendfade.fadefrom=track->sfxsendfade.fadeto=track->sfxsendfade.fadenum=-1;
    track->drylevelfade.fadefrom=track->drylevelfade.fadenum=-1;
    track->pitchfade.fadefrom=track->pitchfade.fadenum=-1;
    track->stretchfade.fadefrom=track->stretchfade.fadenum=-1;
    track->newestrequesthandle=track->loadingsubbank=-1;
    track->sfxbus=pathDefaultEffectBus;track->mainvoice=(handle&PATH_PROJECT_MASK_ALL_VARIANTS)==PATH_PROJECT_MASK_PRIMARY_VOICE;
    track->status=PATHTRACK_STOPPED;track->fileop=static_cast<int>(PATH_FILE_KEY_STOPPED_TRACK);
    if (std::strlen(filename)>=sizeof(track->musicfilename))
    { track->~PATHTRACK();PATHI_memfree(track);throw std::length_error("PATH music filename is too long"); }
    std::memcpy(track->musicfilename,filename,std::strlen(filename)+1);
    const char* basename=filename;
    for (const char* c=filename;*c;++c) if (*c=='\\' || *c=='/' || *c==':') basename=c+1;
    int variant=0;while (variant<4 && !(handle&(1u<<(28+variant)))) ++variant;
    C99Format::Print(track->trackname,sizeof(track->trackname),"%x%s",variant+1,basename);
    track->trackname[31]=0;
    bool ended=false;
    for (unsigned int i=1;i<sizeof(track->trackname);++i)
    {
        unsigned char c=static_cast<unsigned char>(track->trackname[i]);
        if (!ended && c)
        {
            c|=PATH_NAME_LOWERCASE_BIT;
            if ((c>='a' && c<='z') || (c>='0' && c<='9')) { track->trackname[i]=static_cast<char>(c);continue; }
        }
        ended=true;if (i<12) track->trackname[i]=' ';else { track->trackname[i]=0;break; }
    }
    track->trackname[11]=0;currentPathProject->track[index]=track;return index;
}
int CreatePathTrack(unsigned int handle,const char* filename)
{
    if (!SelectPathProjectFromHandle(handle)) return -8;
    const int result=AllocatePathTrack(handle,filename);return result<0 ? result : 0;
}
PATHEVENT* FindPathEvent(unsigned int id,unsigned int mask)
{
    if (!currentPathProject || !currentPathProject->pmap) return 0;
    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
    const unsigned short* offsets=reinterpret_cast<const unsigned short*>(currentPathProject->peventoffsets);
    for (int i=header->numevents-1;i>=0;--i)
    {
        PATHEVENT* event=reinterpret_cast<PATHEVENT*>(currentPathProject->pmap+offsets[i]*4u);
        if ((event->eventID&mask)==(id&mask&PATH_EVENT_MASK_EVENT_ID)) return event;
    }
    return 0;
}
bool IsPathEventInPool(const PATHFINDERSTATE* project,const PATHEVENT* event)
{
    const std::uintptr_t value=reinterpret_cast<std::uintptr_t>(event);
    const std::uintptr_t begin=reinterpret_cast<std::uintptr_t>(project->eventheap);
    return value>=begin && value<begin+sizeof(project->eventheap);
}
PATHEVENT* CopyPathEvent(PATHEVENT* source)
{
    char* cursor=currentPathProject->eventheap;
    char* end=cursor+sizeof(currentPathProject->eventheap);
    PATHEVENT* const* events=currentPathProject->eventqueue;
    for (int eventIndex=0;eventIndex<16;++eventIndex)
    {
        PATHEVENT* event=events[eventIndex];
        if (IsPathEventInPool(currentPathProject,event) && reinterpret_cast<std::uintptr_t>(event)>=reinterpret_cast<std::uintptr_t>(cursor))
            cursor+=PathEventBytes(event);
    }
    const unsigned int bytes=PathEventBytes(source);
    if (cursor>end || static_cast<unsigned int>(end-cursor)<=bytes) return 0;
    PATHEVENT* copy=::new(cursor) PATHEVENT(*source);
    std::memcpy(cursor+sizeof(PATHEVENT),PathEventAction(source,0),bytes-sizeof(PATHEVENT));
    copy->project=static_cast<int>(currentPathProject->idflags&7u);return copy;
}
int EnqueuePathEvent(unsigned int flags,PATHEVENT* event)
{
    int depth=0,previousDepth=-1;
    for (unsigned int i=0;i<event->numactions;++i)
    {
        PATHACTION& action=*PathEventAction(event,i);
        if (action.type==1)
        {
            switch (action.assess)
            {
            case 0:case 1:action.indent=depth;++depth;++previousDepth;break;
            case 2:case 3:action.indent=previousDepth;break;
            case 4:--depth;--previousDepth;action.indent=depth;break;
            default:break;
            }
        }
        else action.indent=depth;
    }
    int result=-8;
    for (int projectIndex=0;projectIndex<4;++projectIndex)
    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];
        if (!project || (project->idflags&(flags&PATH_PROJECT_MASK_PROJECT_AND_VARIANT))!=project->idflags) continue;
        if (project->eventindex>=16) return -13;
        event->queued=event->lastact=Path::IPathToReal::realimp->GetMilliseconds();
        project->eventqueue[project->eventindex++]=event;result=0;
    }
    return result;
}
void RemapPathEventReferences(PATHEVENT* oldEvent,PATHEVENT* replacement)
{
    for (int projectIndex=0;projectIndex<4;++projectIndex)
    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];
        if (!project) continue;
        for (int i=0;i<16;++i) if (project->eventqueue[i]==oldEvent) project->eventqueue[i]=replacement;
    }
}
void RemovePathEventReferences(PATHEVENT* removed)
{
    for (int projectIndex=0;projectIndex<4;++projectIndex)
    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];
        if (!project) continue;
        for (int i=0;i<16;++i) if (project->eventqueue[i]==removed)
        {
            project->eventqueue[i]=0;--project->eventindex;
            for (int j=i+1;j<16;++j) project->eventqueue[j-1]=project->eventqueue[j];
            break;
        }
    }
}
void RemovePathEvent(int index,int result)
{
    PATHEVENT* event=currentPathProject->eventqueue[index];
    if (!event) return;
    if (IsPathEventInPool(currentPathProject,event))
    {
        const unsigned int bytes=PathEventBytes(event);
        char* start=reinterpret_cast<char*>(event);
        char* end=currentPathProject->eventheap+sizeof(currentPathProject->eventheap);
        if (bytes>static_cast<unsigned int>(end-start)) throw std::out_of_range("PATH event exceeds pool");
        std::memmove(start,start+bytes,static_cast<std::size_t>(end-start)-bytes);
        for (int i=0;i<16;++i)
        {
            PATHEVENT* old=currentPathProject->eventqueue[i];
            if (IsPathEventInPool(currentPathProject,old) && reinterpret_cast<std::uintptr_t>(old)>reinterpret_cast<std::uintptr_t>(event))
                RemapPathEventReferences(old,reinterpret_cast<PATHEVENT*>(reinterpret_cast<char*>(old)-bytes));
        }
    }
    else if (pathEventCallback && event->project<0) pathEventCallback(event,static_cast<PATHEVENTRESULT>(result));
    RemovePathEventReferences(event);
}
bool PathEventHasPriority(int index)
{
    PATHEVENT* current=currentPathProject->eventqueue[index];
    const int priority=current->priority;
    const int strength=priority>0 ? priority : -priority;
    for (int i=index+1;i<16;++i)
    {
        PATHEVENT* other=currentPathProject->eventqueue[i];if (!other || !other->priority) continue;
        const int otherPriority=other->priority;
        const int otherStrength=otherPriority>=0 ? otherPriority : -otherPriority;
        if (priority>0 && otherStrength<strength+priority%2) { RemovePathEvent(i,2);--i; }
        else if ((otherPriority<0 || otherStrength>strength) && strength<otherStrength+otherStrength%2) return false;
    }
    return true;
}
int ServicePathEvent(int index)
{
    PATHEVENT* event=currentPathProject->eventqueue[index];if (event->lastact>pathServiceTime) return 0;
    int completed=0;
    while (event->currentaction<event->numactions)
    {
        PATHACTION* action=PathEventAction(event,event->currentaction);
        if (!action->done && !EvaluatePathAction(event,action)) break;
        ++completed;++event->currentaction;event->lastact=pathServiceTime;
    }
    return completed;
}
int ServicePathEvents()
{
    int completed=0;
    for (int i=0;i<16;++i)
    {
        if (i>=currentPathProject->eventindex) currentPathProject->eventqueue[i]=0;
        PATHEVENT* event=currentPathProject->eventqueue[i];if (!event) continue;
        int reason=event->currentaction>=event->numactions ? 3 : 0;
        if (event->expiry && event->queued+event->expiry<pathServiceTime) reason=1;
        if (event->priority && !PathEventHasPriority(i)) reason=2;
        if (reason) { RemovePathEvent(i,reason);--i; }
        else completed+=ServicePathEvent(i);
    }
    return completed;
}
namespace PathFadeChannel { enum Type { Volume,Effects,Dry,Pitch,Stretch }; }
PATHFADESTATS& GetPathFade(PATHTRACK& track,PathFadeChannel::Type channel)
{
    switch(channel) {
    case PathFadeChannel::Volume:return track.volumefade;
    case PathFadeChannel::Effects:return track.sfxsendfade;
    case PathFadeChannel::Dry:return track.drylevelfade;
    case PathFadeChannel::Pitch:return track.pitchfade;
    default:return track.stretchfade; }
}
void ApplyPathFadeValue(PATHTRACK& track,PathFadeChannel::Type channel,int value)
{
    switch(channel) {
    case PathFadeChannel::Volume:track.trackimp->SetVolume(value);break;
    case PathFadeChannel::Effects:track.trackimp->SetFXSendLevel(track.sfxbus,value);break;
    case PathFadeChannel::Dry:track.trackimp->SetDryLevel(value);break;
    case PathFadeChannel::Pitch:track.trackimp->SetPitchMult(value);break;
    case PathFadeChannel::Stretch:track.trackimp->SetStretchMult(value);break; }
}
void StartPathFade(PATHTRACK& track,PathFadeChannel::Type channel,int target,unsigned int duration,int shape)
{
    PATHFADESTATS& fade=GetPathFade(track,channel);fade.fadestart=pathServiceTime;fade.fadetime=duration;fade.fadenum=static_cast<short>(shape);
    switch(channel) {
    case PathFadeChannel::Volume:fade.fadefrom=static_cast<short>(track.trackimp->GetVolume());fade.fadeto=static_cast<signed char>(target);track.volume=static_cast<signed char>(target);break;
    case PathFadeChannel::Effects:fade.fadefrom=static_cast<short>(track.trackimp->GetFXSendLevel(0));fade.fadeto=static_cast<signed char>(target);break;
    case PathFadeChannel::Dry:fade.fadefrom=static_cast<short>(track.trackimp->GetDryLevel());fade.fadeto=static_cast<signed char>(target);break;
    case PathFadeChannel::Pitch:fade.fadefrom=static_cast<short>(track.trackimp->GetPitchMult());fade.fadeto=static_cast<short>(std::max(0,std::min(target,16384)));break;
    case PathFadeChannel::Stretch:fade.fadefrom=static_cast<short>(track.trackimp->GetStretchMult());fade.fadeto=static_cast<short>(std::max(2048,std::min(target,8192)));break; }
}
void ServicePathFade(PATHTRACK& track,PathFadeChannel::Type channel)
{
    PATHFADESTATS& fade=GetPathFade(track,channel);
    const short target=fade.fadeto,start=fade.fadefrom;
    const float from=static_cast<float>(start),to=static_cast<float>(target);
    const double delta=static_cast<double>(to)-from;
    const unsigned int packed=(fade.fadetime<<16)|(static_cast<unsigned short>(start)&PATH_FADE_START_MASK)|(static_cast<unsigned short>(fade.fadenum)&127u);
    const unsigned int duration=packed>>16;
    const float progress=static_cast<float>(static_cast<double>(pathServiceTime-fade.fadestart)/duration);
    if (progress>=1.0f)
    {
        if (channel==PathFadeChannel::Volume) { track.volume=static_cast<signed char>(target);ApplyPathFadeValue(track,channel,static_cast<int>(track.volume)*track.volscale/100); }
        else ApplyPathFadeValue(track,channel,target);
        fade.fadefrom=fade.fadeto=fade.fadenum=-1;fade.fadestart=0;return;
    }
    float t=delta>=0.0 ? 1.0f-progress : progress;
    double curve=-1.0;
    switch(packed&127u) {
    case 1:curve=1.0-static_cast<double>(t);break;
    case 2:curve=1.0-static_cast<double>(t)*t;break;
    case 3:curve=(1.0/static_cast<double>(t))*0.03999999910593033f;break;
    default:break; }
    if (!(curve>=0.0 && curve<=1.0)) return;
    const double result=std::min(from,to)+curve*std::fabs(delta);
    const int value=channel==PathFadeChannel::Volume ? static_cast<int>(result*track.volscale*0.009999999776482582f) : static_cast<int>(result);
    ApplyPathFadeValue(track,channel,value);
}
void SelectPathMasterTrack()
{
    currentPathProject->mastertrack=-1;currentPathProject->masterlatency=0;currentPathProject->mastersection=0;
    for (int i=0;i<24;++i)
    {
        PATHTRACK* track=currentPathProject->track[i];
        if (!track || track->paused || track->node<0 || !track->entryinfo || currentPathProject->masterlatency>=track->latency) continue;
        currentPathProject->masterlatency=track->latency;currentPathProject->mastertrack=i;currentPathProject->mastersection=track->entryinfo->sectionID;
    }
}
void UpdatePathTrackStatuses(bool mark)
{
    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,PATH_PROJECT_MASK_ANY_PROJECT))
    {
        PATHTRACK* const* tracks=currentPathProject->track;
        for (int trackIndex=0;trackIndex<24;++trackIndex)
        {
            PATHTRACK* track=tracks[trackIndex];
            if (track && track->trackimp)
            { if (mark) track->trackimp->UpdateStatus();else track->trackimp->CheckStatus(); }
        }
    }
}
void ServicePathProject()
{
    const bool soundTimer=pathServiceKind==PATH_SERVICE_KEY_TIMER_TICK;
    const unsigned int interval=soundTimer ? currentPathProject->timerinterval : currentPathProject->taskinterval;
    if (!soundTimer) ServicePathEvents();
    for (int i=0;i<24;++i)
    {
        PATHTRACK* track=currentPathProject->track[i];if (!track || !track->trackimp) continue;
        const bool playing=track->node>=0 && track->entryinfo;
        if (playing)
        {
            if (track->volumefade.fadenum>=0) ServicePathFade(*track,PathFadeChannel::Volume);
            if (track->sfxsendfade.fadenum>=0) ServicePathFade(*track,PathFadeChannel::Effects);
            if (track->drylevelfade.fadenum>=0) ServicePathFade(*track,PathFadeChannel::Dry);
            if (track->pitchfade.fadenum>=0) ServicePathFade(*track,PathFadeChannel::Pitch);
            if (track->stretchfade.fadenum>=0) ServicePathFade(*track,PathFadeChannel::Stretch);
        }
        if (track->pauseat && track->pauseat<=pathServiceTime+interval/2u) { track->trackimp->Pause(1);track->paused=1;track->pauseat=0; }
        if (track->resumeat && track->resumeat<=pathServiceTime+interval/2u) { track->trackimp->Pause(0);track->paused=0;track->resumeat=0; }
        if (!soundTimer && track->loadingsubbank>=0) ServicePathSubBank(track,track->loadingsubbank);
        if (static_cast<bool>(track->ramtrack)!=soundTimer || !playing || track->paused || track->loadingsubbank>=0 || !track->trackimp->ReadyForNewRequest()) continue;
        const int queued=QueuedPathTrackTime(track);
        if (track->nextbeattime ? track->nextbeattime>pathServiceTime : queued>=static_cast<int>(track->latency)) continue;
        if (!track->volumefade.fadeto && !track->trackimp->GetVolume()) track->volumefade.fadeto=-1;
        QueueNextPathNode(i);
    }
    if (!soundTimer) while (ServicePathEvents()!=0) {}
}
void ServicePath(unsigned char kind)
{
    if (pathPaused || !LockPathProject()) return;
    pathServiceKind=kind;pathServiceTime=Path::IPathToReal::realimp ? Path::IPathToReal::realimp->GetMilliseconds() : 0;
    UpdatePathTrackStatuses(false);
    for (int projectIndex=0;projectIndex<4;++projectIndex)
    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];
        if (!project || !project->pmap || !(project->idflags&PATH_PROJECT_MASK_ALL_VARIANTS) || !(project->idflags&PATH_PROJECT_MASK_ALL_PROJECTS_UINT)) continue;
        currentPathProject=project;SelectPathMasterTrack();ServicePathProject();
    }
    UpdatePathTrackStatuses(true);UnlockPathProject();
}
}
int PATH_event(int handles,unsigned int id)
{
    if (!LockPathProject()) return -18;
    int result=-8;PATHEVENT* queued=0;
    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handles)))
    {
        const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
        if (!(id&(PATH_PROJECT_MASK_FIRST_PROJECT<<header->projectID))) continue;
        PATHEVENT* event=FindPathEvent(id&PATH_EVENT_MASK_EVENT_ID,PATH_EVENT_MASK_EXACT_MATCH);
        if (!event || event->beingFiltered) continue;
        if (!queued) queued=CopyPathEvent(event);
        if (queued) result=EnqueuePathEvent(currentPathProject->idflags,queued);
    }
    UnlockPathProject();return result;
}
int PATH_clearallevents(int handles)
{
    if (!LockPathProject()) return -18;
    int result=-8;
    for (int projectIndex=0;projectIndex<4;++projectIndex) if (SelectPathProject(projectIndex,static_cast<unsigned int>(handles)))
    {
        result=0;
        for (int i=0;i<16;++i) if (currentPathProject->eventqueue[i]) { RemovePathEvent(i,2);--i; }
    }
    UnlockPathProject();return result;
}
int PATH_createstreamtrack(int handle,char* filename,int latency)
{
    if (!LockPathProject()) return -18;
    const int result=CreatePathTrack(static_cast<unsigned int>(handle),filename);
    if (result>=0) { PATHTRACK* track=FindPathTrack(handle);if (track) track->latency=static_cast<unsigned int>(latency)&32767u; }
    UnlockPathProject();return result;
}
Path::IPathTrack* PATH_createstreamimp(int handle,int requests,float seconds)
{
    if (!LockPathProject()) return 0;
    Path::IPathTrack* output=0;
    if (SelectPathProjectFromHandle(handle))
    {
        PATHTRACK* track=FindPathTrack(handle);
        if (track)
        {
            const int result=Path::IPathToSnd::sndimp->CreateStreamTrack(&output,requests,seconds,GetPathTrackDataRate(track->trackID));
            if (output && result>=0)
            {
                track->trackimp=output;output->SetName(track->trackname);output->SetFilePath(track->musicfilename);
                output->SetTrackInfo(GetPathTrackInfo(track->trackID));output->SetVolume(static_cast<int>(track->volume)*track->volscale/100);
            }
        }
    }
    UnlockPathProject();return output;
}
int PATH_shutdown()
{
    if (pathInitialized) PATH_destroy(PATH_PROJECT_MASK_ALL_PROJECTS);
    if (CountPathTracks(PATH_PROJECT_MASK_ALL_PROJECTS)) return pathInitialized ? 0 : 1;
    if (pathInitialized && (!pathSemaphore || pathSemaphore->Wait(0)!=0)) return 0;
    Path::IPathToReal* real=Path::IPathToReal::realimp;Path::IPathToReal::realimp=0;delete real;
    Path::IPathToSnd* sound=Path::IPathToSnd::sndimp;Path::IPathToSnd::sndimp=0;delete sound;
    if (pathInitialized) { currentPathProject=0;pathSemaphore->Post(1); }
    if (pathSemaphore) { pathSemaphore->~PathSemaphore();PATHI_memfree(pathSemaphore); }
    pathSemaphore=0;pathInitialized=false;return 1;
}

namespace {
struct PathBranchRange { signed char first,last;short node; };
struct PathRouterLink { unsigned short target;short source; };
struct PathBeatInfo {
    unsigned int beats:4,notes:4,currentbeat:8,unused:16;
    unsigned int beatduration,barduration,nodeduration,timeleftinbeat,timeleftinbar,timeleftinnode;
};
int ServicePathSubBank(PATHTRACK* track,int number)
{
    if (number<0 || number>=track->trackimp->GetNumSubBanks()) return -8;
    PATHSUBBANKSTATUS* bank=track->trackimp->GetSubBankPtr(number);if (!bank || !bank->filedata) return -8;
    if (track->loadingfile)
    {
        char* memory=static_cast<char*>(bank->filedata);
        const int ready=Path::IPathToReal::realimp->LoadFileDone(track->fileop,memory);bank->filedata=memory;
        if (!ready) return -9999;
        track->fileop=static_cast<int>(PATH_FILE_KEY_STOPPED_TRACK);track->freeable=track->trackimp->AddSubBank(number,bank->filedata);track->loadingfile=0;
    }
    if (track->loadingsubbank>=0)
    {
        if (!track->trackimp->AddSubBankDone(number)) return -9999;
        track->trackimp->DetachSubBankHeader(number,track->freeable);track->freeable=0;track->loadingsubbank=-1;
    }
    bank->subbanknum=number;bank->ready=1;return 0;
}
unsigned int pathRandomState[6]={PATH_RANDOM_INITIAL_WORD_0,PATH_RANDOM_INITIAL_WORD_1,PATH_RANDOM_INITIAL_WORD_2,PATH_RANDOM_INITIAL_WORD_3,PATH_RANDOM_INITIAL_WORD_4,PATH_RANDOM_INITIAL_WORD_5};
unsigned int NextPathRandom()
{
    const unsigned int counter=pathRandomState[5];
    unsigned int sum=pathRandomState[4]+counter;
    unsigned int carry=(sum<counter || sum<pathRandomState[4]) ? 1u : 0u;pathRandomState[4]=sum;
    for (int i=3;i>=0;--i)
    {
        const unsigned int old=pathRandomState[i];sum+=old+carry;carry=sum<old ? 1u : 0u;pathRandomState[i]=sum;
    }
    if (!++pathRandomState[5]) for (int i=4;i>=0;--i) if (++pathRandomState[i]) break;
    return pathRandomState[0];
}
int ClosestPathBranch(int count,int control,const PathBranchRange* branches)
{
    if (count<=0) return -1;
    const PathBranchRange* best=branches;int distance=127;
    for (int i=0;i<count;++i)
    {
        const int current=std::min(std::abs(static_cast<int>(branches[i].first)-control),std::abs(static_cast<int>(branches[i].last)-control));
        if (distance>current) { distance=current;best=branches+i; }
    }
    return static_cast<unsigned short>(best->node);
}
int NextPathBranch(int nodeIndex,int control,bool update)
{
    PATHFINDNODE* node=GetPathNode(nodeIndex);if (!node) return -1;
    PATHTRACK* track=node->trackID<24 ? currentPathProject->track[node->trackID] : 0;
    if (!track) throw std::out_of_range("PATH branch track is absent");
    const PathBranchRange* branches=reinterpret_cast<const PathBranchRange*>(node+1);
    if (track->repeatnode==nodeIndex)
    {
        const int previous=track->repeat;control=previous&127;
        if (node->repeat>0 && update) { track->repeat=previous-1;if (!previous) track->repeatnode=-1; }
    }
    for (unsigned int i=0;i<node->numbranches;++i)
        if (control>=branches[i].first && control<=branches[i].last)
            return branches[i].node>=0 ? branches[i].node : ClosestPathBranch(node->numbranches,control,branches);
    return ClosestPathBranch(node->numbranches,control,branches);
}
int RemapPathRoute(int source,int target)
{
    if (source<0) return target;
    PATHFINDNODE* node=GetPathNode(source);if (!node) throw std::out_of_range("PATH route source is absent");
    if (!node->routerID) return target;
    const int first=currentPathProject->prouters[node->routerID-1];
    const int last=currentPathProject->prouters[node->routerID];
    const PathRouterLink* links=reinterpret_cast<const PathRouterLink*>(currentPathProject->pmap+first*4u);
    for (int i=0;i<last-first;++i) if (links[i].source==target) target=links[i].target;
    return target;
}
int TraversePathNodes(int source,int requested,int control,bool update)
{
    if (requested<0) return -1;
    int current=static_cast<short>(RemapPathRoute(source,requested));
    PATHFINDNODE* node=GetPathNode(current);if (!node) return -1;
    PATHTRACK* track=node->trackID<24 ? currentPathProject->track[node->trackID] : 0;
    if (!track) throw std::out_of_range("PATH node track is absent");
    int selectedControl=control;
    while (node->index<=0)
    {
        if (update)
        {
            if (!node->index)
            {
                track->entryinfo=node;if (node->controller==1) selectedControl=NextPathRandom()&127u;
                if (pathNodeCallback) pathNodeCallback(currentPathProject->idflags,current);
            }
            else if (node->index==-1)
            {
                if (node->repeat && track->repeatnode!=current) { track->repeat=node->repeat;track->repeatnode=static_cast<short>(current); }
            }
            else if (node->index==-2) selectedControl=NextPathRandom()&127u;
            else if (node->index==-3)
            {
                PATHEVENT* event=FindPathEvent(node->extra.sendevent.eventID,PATH_EVENT_MASK_EXACT_MATCH);
                if (event) { event=CopyPathEvent(event);if (event) EnqueuePathEvent(currentPathProject->idflags|PATH_PROJECT_MASK_ALL_VARIANTS,event); }
            }
        }
        current=NextPathBranch(current,selectedControl,update);
        if (current<0) break;
        current=static_cast<short>(RemapPathRoute(source,current));if (current<0) break;
        node=GetPathNode(current);if (!node) return -1;
        selectedControl=control;
    }
    if (current>=0) return static_cast<short>(RemapPathRoute(source,current));
    if (update && source>=0 && pathNodeCallback) pathNodeCallback(currentPathProject->idflags,current);
    return -1;
}
unsigned int GetPathNodeSample(int nodeIndex)
{
    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
    if (nodeIndex<0 || nodeIndex>=header->numnodes) return 0;
    PATHFINDNODE* node=GetPathNode(nodeIndex);
    return node && node->index>0 ? currentPathProject->psampleoffsets[node->index-1].offset : 0;
}
int ReadPathBeatInfo(PATHTRACK* track,PathBeatInfo* info)
{
    if (track->node<0) return -1;
    PATHFINDNODE* node=GetPathNode(track->node);if (!node) throw std::out_of_range("PATH beat node is absent");
    PATHSTATUS status;track->trackimp->GetPathStatus(&status);
    if (info)
    {
        info->beats=node->beats;info->notes=node->notes;info->currentbeat=status.playingbeat;
        info->beatduration=status.beatduration;info->barduration=status.barduration;info->nodeduration=status.nodeduration;
        info->timeleftinbar=status.timeleftinbar;info->timeleftinbeat=status.timeleftinbeat;info->timeleftinnode=status.timeleftinnode;
    }
    return status.playingbeat;
}
int PathBeatWait(int every,int note,int offset,const PathBeatInfo& info)
{
    if (!note) throw std::domain_error("PATH beat note divisor is zero");
    const double units=static_cast<double>(info.notes)/note;
    const float spacing=static_cast<float>(units*every);
    const float duration=static_cast<float>(info.beatduration);
    const int origin=static_cast<int>(offset*units*duration);
    const int elapsed=static_cast<int>(info.barduration-info.timeleftinbar);
    int target=origin;
    if (target<elapsed && target<static_cast<int>(info.barduration))
    {
        const int step=static_cast<int>(duration*static_cast<double>(spacing));
        if (step<=0) throw std::domain_error("PATH beat spacing is not positive");
        do { target+=step; } while (target<=elapsed && target<static_cast<int>(info.barduration));
    }
    if (target>static_cast<int>(info.barduration)) target=static_cast<int>(info.barduration)+origin;
    return target-elapsed;
}
int SynchronizePathNode(int nodeIndex,PATHFINDNODE* entry,const PathBeatInfo& info,unsigned int& deadline)
{
    if (static_cast<short>(entry->partID)<0 || nodeIndex<0) return 1;
    PATHFINDNODE* node=GetPathNode(nodeIndex);if (!node || node->index<=0) throw std::out_of_range("PATH sync sample is absent");
    const PATHFINDSAMPLE& sample=currentPathProject->psampleoffsets[node->index-1];
    double unit=sample.duration;
    if (node->beats) { const unsigned int divisions=node->beats*node->bars;if (!divisions) throw std::domain_error("PATH sync meter is zero");unit/=divisions; }
    if (entry->extra.beat.forcesynch) unit=info.beatduration;
    if (!(unit>0)) throw std::domain_error("PATH sync duration is not positive");
    const int elapsed=static_cast<int>(info.nodeduration-info.timeleftinnode);
    const int remainingUnits=static_cast<int>(info.timeleftinnode/unit);
    const int elapsedUnits=static_cast<int>(elapsed/unit);
    int beat=-1;
    switch(entry->synch)
    {
    case 1:
        deadline=static_cast<unsigned int>(static_cast<int>((elapsedUnits+1)*unit)-elapsed);
        if (!node->beats) throw std::domain_error("PATH sync beat count is zero");
        beat=(elapsedUnits+1)%node->beats+1;break;
    case 2:
    {
        const unsigned int divisor=static_cast<unsigned int>(static_cast<int>(remainingUnits*unit));
        if (!divisor || !node->beats) throw std::domain_error("PATH sync modulo divisor is zero");
        deadline=info.timeleftinnode%divisor;beat=static_cast<int>(node->beats)-remainingUnits%node->beats+1;break;
    }
    case 3:deadline=static_cast<unsigned int>(static_cast<int>((elapsedUnits+1)*unit)-elapsed);beat=1;break;
    default:break;
    }
    if (deadline) deadline+=pathServiceTime;
    return beat;
}
int PlayCurrentPathNode(PATHTRACK* track)
{
    PATHTRACK* master=currentPathProject->mastertrack>=0 ? currentPathProject->track[currentPathProject->mastertrack] : 0;
    if (track->node<0) { track->entryinfo=0;track->node=static_cast<short>(track->nodebeat=-1);track->newestrequesthandle=-1;return 0; }
    PATHFINDNODE* node=GetPathNode(track->node);
    if (!node || node->index<=0) throw std::out_of_range("PATH playable sample is absent");
    PATHFINDNODE* entry=GetPathNode(node->partID);if (!entry) throw std::out_of_range("PATH entry node is absent");
    track->entryinfo=entry;
    unsigned int duration=currentPathProject->psampleoffsets[node->index-1].duration;
    track->bartime=track->beattime=duration;
    if (node->bars) track->bartime/=node->bars;
    const unsigned int divisions=node->beats*node->bars;
    if (node->beats) { if (!divisions) throw std::domain_error("PATH playable meter is zero");track->beattime/=divisions; }
    int playBeat=0;
    if (!track->ramtrack) track->nodebeat=-1;
    else
    {
        const bool anotherMaster=master && master!=track;
        const bool force=entry->extra.beat.forcesynch && anotherMaster;
        const bool playBeats=entry->extra.beat.playbeats!=0;
        PathBeatInfo info={};if (anotherMaster) ReadPathBeatInfo(master,&info);
        if (track->nodebeat<0)
        {
            if (entry->synch && anotherMaster)
            {
                track->nodebeat=SynchronizePathNode(track->node,entry,info,track->nextbeattime);
                track->nextbeattime-=currentPathProject->timerinterval*5u;return 0;
            }
        }
        else if (force && info.barduration>=currentPathProject->timerinterval && info.barduration<info.nodeduration/2u) return -9999;
        if (track->nodebeat<=0) track->nodebeat=1;
        playBeat=track->nodebeat;track->nextbeattime=0;
        if (force && info.nodeduration)
        {
            unsigned int delay=info.barduration;if (delay<currentPathProject->timerinterval) delay+=info.nodeduration;
            track->nextbeattime=pathServiceTime+delay-currentPathProject->timerinterval*5u;
        }
        if (playBeats)
        {
            ++track->nodebeat;if (playBeat>=static_cast<int>(divisions)) track->nodebeat=0;
            if (!divisions) throw std::domain_error("PATH sample division is zero");
            duration/=divisions;
        }
        else track->nodebeat=0;
    }
    const int handle=track->trackimp->Play(track->node,GetPathNodeSample(track->node),playBeat,0,duration);
    track->newestrequesthandle=handle;return handle;
}
void QueueNextPathNode(int trackIndex)
{
    PATHTRACK* track=currentPathProject->track[trackIndex];if (!track || track->node<0) return;
    const PATHTRACK saved=*track;const int oldEventCount=currentPathProject->eventindex;
    PATHFINDNODE* node=GetPathNode(track->node);if (!node) throw std::out_of_range("PATH queued node is absent");
    int next=track->node,beat=track->ramtrack ? 1 : -1;
    if (!(track->nodebeat>0 && node->extra.beat.playbeats && track->nodebeat<=static_cast<int>(node->beats*node->bars)))
    {
        next=NextPathBranch(track->node,track->control,true);
        if (next<0 && pathNodeCallback) pathNodeCallback(currentPathProject->idflags,next);
    }
    if (next>=0) next=TraversePathNodes(track->node,next,track->control,true);
    track->node=static_cast<short>(next);track->nodebeat=next>=0 ? beat : -1;
    const int result=PlayCurrentPathNode(track);
    if (result<0 && result!=-9999) { currentPathProject->eventindex=oldEventCount;*track=saved; }
}
}

namespace {
unsigned int pathConditionTime,pathLoopTime;
void StopPathTrack(PATHTRACK& track) { track.trackimp->Stop();track.node=static_cast<short>(track.nodebeat=-1); }
int RemovePathSubBank(PATHTRACK* track,int number)
{
    if (number<0 || number>=track->trackimp->GetNumSubBanks()) return -8;
    PATHSUBBANKSTATUS* bank=track->trackimp->GetSubBankPtr(number);if (!bank) return -8;
    const PATHSUBBANKSTATUS previous=*bank;
    if (track->node>=0 && static_cast<int>((GetPathNodeSample(track->node)>>16)&65535u)==number) StopPathTrack(*track);
    const int result=track->trackimp->RemoveSubBank(number);
    track->subbankaramuse-=previous.info.aramsize;track->subbankmramuse-=previous.info.mramsize;
    if (track->loadingsubbank==number) track->loadingsubbank=-1;
    return result;
}
int RemoveOldestPathSubBank(PATHTRACK* track)
{
    int oldest=PATH_SUBBANK_AGE_UNSET,selected=-1;
    for (int i=0;i<track->trackimp->GetNumSubBanks();++i)
    {
        PATHSUBBANKSTATUS* bank=track->trackimp->GetSubBankPtr(i);
        if (bank && bank->lastplaytime>=0 && bank->lastplaytime<oldest) { oldest=bank->lastplaytime;selected=i; }
    }
    return selected<0 ? 0 : RemovePathSubBank(track,selected);
}
int BeginPathSubBankLoad(PATHTRACK* track,int number,int bytes)
{
    if (number<0 || number>=track->trackimp->GetNumSubBanks()) return -8;
    if (track->loadingsubbank>=0) return -9999;
    if (track->trackimp->GetSubBankPtr(number)) return -188;
    PATHSUBBANKSTATUS* bank=track->trackimp->GetAvailSubBankPtr();if (!bank) return -13;
    bank->ready=0;bank->subbanknum=number;
    char filename[512]={};
    const int prefix=static_cast<int>(std::strlen(track->musicfilename))-4;
    C99Format::Print(filename,sizeof(filename),"%.*s%d.mus",prefix,track->musicfilename,number);filename[511]=0;
    int operation=static_cast<int>(PATH_FILE_KEY_STOPPED_TRACK);
    bank->filedata=Path::IPathToReal::realimp->LoadFile(filename,operation,bytes);
    if (!bank->filedata) return -39;
    track->loadingsubbank=number;track->loadingfile=1;track->fileop=operation;
    ServicePathSubBank(track,number);return 0;
}
int LoadPathSubBank(PATHTRACK* track,int number)
{
    if (!track->trackimp) return -14;
    if (number<0 || number>=track->trackimp->GetNumSubBanks()) return -8;
    if (track->trackimp->GetSubBankPtr(number)) return -188;
    PATHTRACKINFO* info=GetPathTrackInfo(track->trackID);
    if (!info) throw std::out_of_range("PATH subbank track metadata is absent");
    const PATHSUBBANKINFO& requested=reinterpret_cast<PATHSUBBANKINFO*>(info+1)[number];
    const unsigned int aram=track->subbankaramuse+requested.aramsize,mram=track->subbankmramuse+requested.mramsize;
    const bool full=(info->maxaram && (aram>info->maxaram || mram>info->maxaram)) || !track->trackimp->GetAvailSubBankPtr();
    if (info->purgemode && full)
    {
        if (info->purgemode==2)
        {
            unsigned int priority=PATH_SUBBANK_PRIORITY_UNSET;int time=PATH_SUBBANK_TIME_UNSET,selected=-1;
            for (int i=0;i<track->trackimp->GetNumSubBanks();++i)
            {
                PATHSUBBANKSTATUS* bank=track->trackimp->GetSubBankPtr(i);if (!bank) continue;
                if (bank->info.priority<priority || (bank->info.priority==priority && bank->lastplaytime<time))
                { priority=bank->info.priority;time=bank->lastplaytime;selected=i; }
            }
            if (selected==number) return -13;
            RemovePathSubBank(track,selected);
        }
        else if (info->purgemode==1) RemoveOldestPathSubBank(track);
    }
    const int bytes=static_cast<int>((requested.aramsize+requested.mramsize)<<10);
    const int result=BeginPathSubBankLoad(track,number,bytes);
    if (!result)
    {
        track->subbankaramuse+=requested.aramsize;track->subbankmramuse+=requested.mramsize;
        PATHSUBBANKSTATUS* bank=track->trackimp->GetSubBankPtr(number);if (bank) bank->info=requested;
    }
    return result;
}
PATHSTATUS ReadPathTrackStatus(PATHTRACK& track)
{
    if (!track.trackimp) throw std::logic_error("PATH track implementation is absent");
    PATHSTATUS status;track.trackimp->GetPathStatus(&status);return status;
}
int ReadPathActionValue(int value,unsigned int type,PATHTRACK& track,PATHEVENT& event)
{
    if (type==2)
    {
        const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
        if (value<0 || value>=header->numnamedvars) throw std::out_of_range("PATH named value is absent");
        return currentPathProject->pnamedvars[value].value;
    }
    if (type!=1) return value;
    switch(value)
    {
    case 1:return track.control;
    case 2:return track.node;
    case 3:{ PATHFINDNODE* node=GetPathNode(track.node);return node ? node->partID : -1; }
    case 4:{ PATHFINDNODE* node=GetPathNode(track.node);return node ? node->sectionID : -1; }
    case 5:return event.expiry;
    case 6:return event.priority;
    case 7:return track.sfxbus;
    case 8:return track.drylevel;
    case 9:return track.sfxlevel;
    case 10:return track.mainvoice;
    case 11:return TraversePathNodes(track.node,NextPathBranch(track.node,track.control,false),track.control,false);
    case 12:return track.nobranch;
    case 13:return ReadPathTrackStatus(track).nodeduration;
    case 14:return track.paused;
    case 15:return track.trackimp ? track.trackimp->GetPitchMult() : 1;
    case 16:return ReadPathTrackStatus(track).playingnode;
    case 17:return UpdatePathTrackState(&track);
    case 18:return (NextPathRandom()/23u)&65535u;
    case 19:return Path::IPathToReal::realimp->GetMilliseconds();
    case 20:return ReadPathTrackStatus(track).timeleftinbeat;
    case 21:return ReadPathTrackStatus(track).timeleftinbar;
    case 22:return ReadPathTrackStatus(track).timeleftinnode;
    case 23:return track.volumefade.fadeto<0 ? track.volume : track.trackimp->GetVolume();
    case 24:return track.trackimp ? track.trackimp->GetStretchMult() : 1;
    case 25:return ReadPathTrackStatus(track).barduration;
    case 26:return ReadPathTrackStatus(track).beatduration;
    default:return value;
    }
}
void SetPathMainVoice(PATHTRACK& track,int value)
{
    bool positive=value>0;track.mainvoice=value!=0;
    for (int projectIndex=0;projectIndex<4;++projectIndex)
    {
        PATHFINDERSTATE* project=pathProjects[projectIndex];
        if (!project) continue;
        PATHTRACK* other=project->track[track.trackID];if (!other || other==&track) continue;
        other->mainvoice=!positive;positive=true;
    }
    if (!positive) track.mainvoice=1;
}
void SetPathVolume(PATHTRACK& track,int volume)
{
    track.volume=static_cast<signed char>(volume);track.trackimp->SetVolume(static_cast<int>(track.volume)*track.volscale/100);
    track.volumefade.fadefrom=track.volumefade.fadeto=track.volumefade.fadenum=-1;track.volumefade.fadestart=0;
}
void WritePathActionValue(int variable,unsigned int type,int value,PATHTRACK& track,PATHEVENT& event)
{
    if (type==2)
    {
        const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
        if (variable<0 || variable>=header->numnamedvars) throw std::out_of_range("PATH named target is absent");
        currentPathProject->pnamedvars[variable].value=value;return;
    }
    if (type!=1) return;
    switch(variable)
    {
    case 1:track.control=static_cast<unsigned char>(value);break;
    case 5:event.expiry=static_cast<unsigned int>(value);break;
    case 6:event.priority=std::max(-7,std::min(value,7));break;
    case 7:track.sfxbus=static_cast<unsigned int>(value)&7u;break;
    case 8:value=std::max(0,std::min(value,127));track.drylevel=static_cast<unsigned short>(value);if (track.trackimp) track.trackimp->SetDryLevel(value);break;
    case 9:value=std::max(0,std::min(value,127));if (track.trackimp) track.trackimp->SetFXSendLevel(track.sfxbus,value);track.sfxlevel=static_cast<unsigned short>(value);break;
    case 10:SetPathMainVoice(track,value);break;
    case 12:track.nobranch=value!=0;break;
    case 14:track.paused=value!=0;if (track.trackimp) track.trackimp->Pause(value!=0);break;
    case 15:if (track.trackimp) track.trackimp->SetPitchMult(value);break;
    case 23:SetPathVolume(track,std::max(0,std::min(value,127)));break;
    case 24:if (track.trackimp) track.trackimp->SetStretchMult(value);break;
    default:break;
    }
}
void MarkPathConditionalBranch(PATHEVENT& event,PATHACTION* condition,bool passed)
{
    PATHACTION* end=PathEventAction(&event,event.numactions);
    const unsigned int depth=condition->indent;bool marking=passed;
    for (PATHACTION* next=condition+1;next<end;++next)
    {
        if (next->indent==depth)
        {
            if (next->type==1 && next->assess==4) { next->done=1;break; }
            if (!passed) break;
            marking=false;
        }
        if (!marking) next->done=1;
    }
}
bool RepeatPathConditional(PATHEVENT& event,PATHACTION* end)
{
    PATHACTION* begin=PathEventAction(&event,0);
    PATHACTION* found=0;
    for (PATHACTION* previous=end;previous!=begin;)
    {
        --previous;if (previous->indent==end->indent && previous->type==1) { found=previous;break; }
    }
    if (!found || found->assess) return false;
    event.currentaction=static_cast<unsigned int>(found-begin);
    for (PATHACTION* action=found;action<=end;++action) action->done=0;
    return true;
}
void ResetPathEventFilters()
{
    const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
    for (unsigned int i=0;i<header->numevents;++i)
    {
        PATHEVENT* event=reinterpret_cast<PATHEVENT*>(currentPathProject->pmap+currentPathProject->peventoffsets[i]*4);
        event->beingFiltered=0;
    }
}
int EvaluatePathAction(PATHEVENT* event,PATHACTION* action)
{
    const unsigned int parameters=action->act;
    const int previousEventCount=currentPathProject->eventindex;
    for (int i=0;i<24;++i)
    {
        const unsigned int trackBit=1u<<i;
        if (!(static_cast<unsigned int>(action->track)&trackBit)) continue;
        const unsigned int handle=((static_cast<unsigned int>(action->track)&PATH_PROJECT_MASK_PROJECT_AND_VARIANT)|PATH_PROJECT_MASK_ALL_VARIANTS)&currentPathProject->idflags;
        PATHTRACK* track=FindPathTrack(handle|trackBit);if (!track || !track->trackimp) continue;
        const unsigned int variants=static_cast<unsigned int>(action->track)&PATH_PROJECT_MASK_ALL_VARIANTS;
        if ((variants&PATH_PROJECT_MASK_PRIMARY_VOICE) && !track->mainvoice) continue;
        if ((variants&PATH_PROJECT_MASK_SECONDARY_VOICES) && !(variants&PATH_PROJECT_MASK_PRIMARY_VOICE) && track->mainvoice) continue;
        switch(action->type)
        {
        case 1:
        {
            if (action->assess==3) { action->done=1;return 1; }
            if (action->assess==4)
            {
                action->done=1;
                if (RepeatPathConditional(*event,action))
                {
                    if (event->lastact==pathServiceTime) ++event->lastact;
                    action->done=0;pathLoopTime=pathServiceTime;
                }
                return action->done;
            }
            const int left=ReadPathActionValue(static_cast<short>(parameters),action->leftvaluetype,*track,*event);
            const int right=ReadPathActionValue(static_cast<short>(parameters>>16),action->rightvaluetype,*track,*event);
            if (action->leftvaluetype==1 && static_cast<short>(parameters)==17 && right==4 && UpdatePathTrackState(track)==PATHTRACK_STOPPED) action->done=1;
            switch(action->comparison) {
            case 0:action->done=1;break;case 1:action->done=left==right;break;case 2:action->done=left!=right;break;
            case 3:action->done=left>right;break;case 4:action->done=left<right;break;case 5:action->done=left>=right;break;case 6:action->done=left<=right;break;default:break; }
            if (action->assess) { MarkPathConditionalBranch(*event,action,action->done!=0);action->done=1;return 1; }
            if (!action->done) MarkPathConditionalBranch(*event,action,false);
            action->done=!action->done;pathConditionTime=pathServiceTime;return 1;
        }
        case 2:
        {
            int wait=ReadPathActionValue(static_cast<short>(parameters),action->rightvaluetype,*track,*event);
            const int lowest=static_cast<short>(parameters>>16);if (lowest>0 && lowest<wait) wait=0;
            if (action->rightvaluetype==1 && static_cast<short>(parameters)>=20 && static_cast<short>(parameters)<=22)
            {
                const int old=static_cast<short>(action->act>>16);
                if (!old || old>wait) action->act=(action->act&65535u)|(static_cast<unsigned int>(static_cast<unsigned short>(wait))<<16);
                if (wait>0) wait=static_cast<int>(pathServiceTime+3000u);
            }
            const int elapsed=static_cast<int>(Path::IPathToReal::realimp->GetMilliseconds()-event->lastact);
            if (wait>elapsed) continue;
            action->act&=65535u;action->done=1;break;
        }
        case 3:
        {
            if (!static_cast<short>(parameters))
            {
                track->trackimp->UpdateStatus();PathBeatInfo info={};
                if (ReadPathBeatInfo(track,&info)<0) action->done=1;
                else { const int wait=PathBeatWait((parameters>>16)&15u,1<<((parameters>>20)&15u),(parameters>>24)&15u,info);action->act=(action->act&PATH_ACTION_KEEP_PARAMETERS)|static_cast<unsigned short>(wait); }
            }
            else if (static_cast<short>(parameters)<=static_cast<int>(Path::IPathToReal::realimp->GetMilliseconds()-event->lastact))
            { action->done=1;action->act|=65535u; }
            continue;
        }
        case 4:
        {
            const PATHTRACK saved=*track;
            int target=ReadPathActionValue(static_cast<short>(parameters),action->leftvaluetype,*track,*event);
            const int section=ReadPathActionValue(static_cast<signed char>(parameters>>16),action->rightvaluetype,*track,*event);
            const PATHFINDHEADER* header=reinterpret_cast<const PATHFINDHEADER*>(currentPathProject->pmap);
            if (target<-1 || target>header->numnodes) target=-1;
            PATHFINDNODE* node=0;
            if (target>=0)
            {
                if (section<0) node=GetPathNode(target);
                else
                {
                    int at=0;
                    for (;at<header->numnodes;++at) { node=GetPathNode(at);if (node && node->sectionID==static_cast<unsigned int>(section) && !node->index && !--target) { target=at;break; } }
                    if (at>=header->numnodes) continue;
                }
                if (!node || node->trackID!=track->trackID) continue;
            }
            if (track->nobranch) continue;
            const int source=track->node;
            if (parameters&PATH_PROJECT_MASK_FIRST_PROJECT) StopPathTrack(*track);
            if (track->loadingsubbank<0 && track->trackimp->ReadyForNewRequest())
            {
                track->nodebeat=-1;track->node=static_cast<short>(TraversePathNodes(source,target,track->control,true));
                if (PlayCurrentPathNode(track)>=0) { action->done=1;continue; }
            }
            currentPathProject->eventindex=previousEventCount;*track=saved;continue;
        }
        case 5:case 6:case 7:case 17:case 18:
        {
            const bool wide=action->type>=17;
            const unsigned int duration=static_cast<unsigned int>(ReadPathActionValue(static_cast<int>(parameters>>(wide?18:16)),action->rightvaluetype,*track,*event));
            const int shape=wide ? (static_cast<int>(parameters<<15)>>29) : (static_cast<int>(parameters<<17)>>25);
            const int target=parameters&(wide ? 16383u : 255u);
            PathFadeChannel::Type channel=PathFadeChannel::Volume;
            if (action->type==6) channel=PathFadeChannel::Dry;else if (action->type==7) channel=PathFadeChannel::Effects;
            else if (action->type==17) channel=PathFadeChannel::Pitch;else if (action->type==18) channel=PathFadeChannel::Stretch;
            StartPathFade(*track,channel,target,duration,shape);action->done=1;break;
        }
        case 8:WritePathActionValue((parameters>>16)&255u,action->leftvaluetype,ReadPathActionValue(static_cast<short>(parameters),action->rightvaluetype,*track,*event),*track,*event);action->done=1;continue;
        case 9:
        {
            const unsigned int id=parameters&PATH_EVENT_MASK_EVENT_ID;
            const unsigned int value=ReadPathActionValue(static_cast<int>(id),action->leftvaluetype,*track,*event);
            PATHEVENT* next=FindPathEvent(value,value==id ? PATH_EVENT_MASK_EXACT_MATCH : 65535u);
            if (next) { next=CopyPathEvent(next);if (next) EnqueuePathEvent(currentPathProject->idflags|PATH_PROJECT_MASK_ALL_VARIANTS,next); }
            action->done=1;break;
        }
        case 10:case 11:case 12:
        {
            const unsigned int id=parameters&PATH_EVENT_MASK_EVENT_ID;
            if (!id) ResetPathEventFilters();else { PATHEVENT* filter=FindPathEvent(id,PATH_EVENT_MASK_EXACT_MATCH);if (filter) filter->beingFiltered=(parameters>>24)&1u; }
            action->done=1;break;
        }
        case 13:
        {
            const int id=ReadPathActionValue(static_cast<int>(parameters>>16),action->rightvaluetype,*track,*event),value=ReadPathActionValue(static_cast<short>(parameters),action->leftvaluetype,*track,*event);
            if (pathBeatCallback) pathBeatCallback(handle|trackBit,id,value);
            action->done=1;break;
        }
        case 14:
        {
            const int variable=parameters&255u,left=ReadPathActionValue(variable,action->leftvaluetype,*track,*event),right=ReadPathActionValue(static_cast<short>(parameters>>16),action->rightvaluetype,*track,*event);
            int value=left;
            switch((parameters>>8)&255u) {
            case 1:value=static_cast<int>(static_cast<unsigned int>(left)+static_cast<unsigned int>(right));break;
            case 2:value=static_cast<int>(static_cast<unsigned int>(left)-static_cast<unsigned int>(right));break;
            case 3:value=static_cast<int>(static_cast<unsigned int>(left)*static_cast<unsigned int>(right));break;
            case 4:case 5:
                if (!right || (left==(-2147483647-1) && right==-1)) throw std::domain_error("PATH arithmetic division is undefined");
                value=((parameters>>8)&255u)==4 ? left/right : left%right;break;
            default:break; }
            action->done=1;WritePathActionValue(variable,action->leftvaluetype,value,*track,*event);continue;
        }
        case 15:
        {
            const int delay=ReadPathActionValue(parameters&65535u,action->rightvaluetype,*track,*event);const bool on=(parameters&65536u)!=0;action->done=1;
            if (delay<=0) { track->paused=on;track->trackimp->Pause(on); }
            else if (on) track->pauseat=pathServiceTime+delay;else track->resumeat=pathServiceTime+delay;
            continue;
        }
        case 16:
        {
            const int number=ReadPathActionValue(parameters&255u,action->rightvaluetype,*track,*event);action->done=1;
            if ((parameters>>8)&255u) RemovePathSubBank(track,number);else LoadPathSubBank(track,number);continue;
        }
        default:action->done=1;break;
        }
    }
    return action->done;
}
}

namespace {
void AppendPathEventAction(PATHEVENT* event,const PATHACTION* action)
{
    *PathEventAction(event,event->numactions)=*action;++event->numactions;
}
}
int PATH_loadbank(int handle,int number)
{
    if (!LockPathProject()) return -18;
    int result=-8;
    if (SelectPathProjectFromHandle(handle))
    {
        PATHTRACK* track=FindPathTrack(handle);if (track) result=LoadPathSubBank(track,number);
    }
    UnlockPathProject();return result;
}
