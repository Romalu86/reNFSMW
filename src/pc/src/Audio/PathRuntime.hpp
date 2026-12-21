#pragma once
enum PATHEVENTRESULT;
namespace Path { class IPathTrack; }
// Shared PATH5.01 SDK track interfaces and their PC fields.
enum PATHTRACKPLAYSTATUS { PATHTRACK_INVALID=0,PATHTRACK_STOPPED=1,PATHTRACK_QUEUEING=2,PATHTRACK_PAUSED=3,PATHTRACK_READYFORNEXT=4,PATHTRACK_PLAYING=5,PATHTRACK_FADING=6,PATHTRACK_MAXVALUE=7 };
struct PATHSTATUS {
    int playingnode,playingbar,playingbeat,currentnode,currentrequest,readyforrequest;
    unsigned int nodeduration,barduration,beatduration,timeleftinnode,timeleftinbar,timeleftinbeat;
    int timebuffered,timeremaining;
};


struct PATHTRACKINFO {
    unsigned int startingsample;
    unsigned short numsubbanks,purgemode;
    unsigned int muschecksum,maxaram,maxmram;
};
struct PATHSUBBANKINFO { unsigned int muschecksum,priority,aramsize,mramsize; };
struct PATHSUBBANKSTATUS {
    PATHSUBBANKINFO info;
    int subbanknum,ready,external,bankhandle;
    void* filedata;
    int lastplaytime;
};
struct PATHQUEUEINFO { int duration,requesthandle,timeremaining,node,beat; };
struct SNDPLAYOPTS;
namespace Path {
class IPathTrack {
protected:
    int mHandle,mStatusCode,mFXSendLevel,mDryLevel,mVolume,mMaxRequests,mActiveRequests,mUpdateStatus;
    void* mPlayOpts;
    PATHSTATUS mStatus;
    PATHTRACKINFO* mTrackInfo;
    int mMaxSubBanks;
    PATHSUBBANKSTATUS* mSubBanks;
public:
    IPathTrack();
    virtual ~IPathTrack();
    virtual void SetTrackInfo(PATHTRACKINFO*);
    virtual void UpdateStatus()=0;
    virtual int Stop()=0;
    virtual int Pause(int)=0;
    virtual void CheckStatus()=0;
    virtual int GetPathStatus(PATHSTATUS*)=0;
    virtual int ReadyForNewRequest()=0;
    virtual int TimeRemaining(int)=0;
    virtual int TimeBuffered()=0;
    virtual int Play(int,unsigned int,int,int,unsigned int)=0;
    virtual int GetVolume();
    virtual int SetVolume(int)=0;
    virtual int GetDryLevel();
    virtual int SetDryLevel(int)=0;
    virtual int GetFXSendLevel(int);
    virtual int SetFXSendLevel(int,int)=0;
    virtual int GetPitchMult()=0;
    virtual int SetPitchMult(int)=0;
    virtual int GetStretchMult()=0;
    virtual int SetStretchMult(int)=0;
    virtual int GetHandle();
    virtual void* GetPlayOpts();
    virtual void SetName(const char*)=0;
    virtual void SetFilePath(char*);
    virtual void StreamCache(char*,int)=0;
    virtual int ModifyHold(int)=0;
    virtual int GetNumSubBanks();
    virtual int GetMaxSubBanks();
    virtual PATHSUBBANKSTATUS* GetSubBankPtr(int);
    virtual PATHSUBBANKSTATUS* GetAvailSubBankPtr();
    virtual int AddSubBank(int,void*);
    virtual int AddSubBankDone(int);
    virtual int DetachSubBankHeader(int,int);
    virtual int RemoveSubBank(int);
};
class PathTrackSnd : public IPathTrack {
protected:
    char mName[16],mPath[128];
    SNDPLAYOPTS* mSndPlayOpts;
    int mPitchMult;
    void* mBuffer;
public:
    PathTrackSnd();
    ~PathTrackSnd() ;
    void UpdateStatus() ;
    int GetPathStatus(PATHSTATUS*) ;
    void StreamCache(char*,int) ;
    int ReadyForNewRequest() ;
    int TimeBuffered() ;
    int Pause(int) ;
    int ModifyHold(int) ;
    void SetName(const char*) ;
    int GetVolume() ;
    int SetVolume(int) ;
    int SetDryLevel(int) ;
    int SetFXSendLevel(int,int) ;
    int GetPitchMult() ;
    int SetPitchMult(int) ;
    int GetStretchMult() ;
    int SetStretchMult(int) ;
};
class PathTrackSndStream : public PathTrackSnd {
    PATHQUEUEINFO* mRequests;
    char* mCacheMem;
    int mCacheSize;
public:
    explicit PathTrackSndStream(int);
    ~PathTrackSndStream() ;
    static void* operator new(unsigned int);
    static void operator delete(void*);
    int SetVolume(int) ;
    int SetDryLevel(int) ;
    int SetFXSendLevel(int,int) ;
    int SetPitchMult(int) ;
    int SetStretchMult(int) ;
    int ModifyHold(int) ;
    void SetFilePath(char*) ;
    void CheckStatus() ;
    int GetPathStatus(PATHSTATUS*) ;
    int TimeRemaining(int) ;
    void StreamCache(char*,int) ;
    int Play(int,unsigned int,int,int,unsigned int) ;
    int Stop() ;
    virtual int AttachStreamInstance(int,char*);
    virtual int DetachStreamInstance(char*&);
};
}
#if defined(_M_IX86)
static_assert(sizeof(Path::IPathTrack)==108 && sizeof(Path::PathTrackSnd)==264 && sizeof(Path::PathTrackSndStream)==276,"PATH PC track fields");
static_assert(sizeof(PATHTRACKINFO)==20 && sizeof(PATHSUBBANKSTATUS)==40 && sizeof(PATHQUEUEINFO)==20,"PATH records");
#endif


namespace EA { struct TagValuePair; namespace Allocator { class IAllocator; } }
int PATH_stop(int);
int PATH_clearallevents(int);
int PATH_pause(int,unsigned char);
int PATH_control(int,unsigned int);
int PATH_event(int,unsigned int);
int PATH_volume(int,signed char);
int PATH_setnamedvalue(int,const char*,int);
int PATH_status(int,PATHSTATUS*);
PATHTRACKPLAYSTATUS PATH_trackstatus(unsigned int);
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

namespace Path {
enum SynchMode { FILELOAD_SYNC=0,FILELOAD_ASYNC=1 };
class IPathToReal {
protected:
    void (*pathabortmsg)(const char*,...);
    int (*pathprintf)(const char*,...);
    int (*pathlogf)(const char*,...);
    SynchMode synchmode;
public:
    static IPathToReal* realimp;
    IPathToReal();
    virtual ~IPathToReal();
    virtual void SetAbortMessageFunc(void (*)(const char*,...));
    virtual void SetDebugPrintFunc(int (*)(const char*,...));
    virtual void SetLogPrintFunc(int (*)(const char*,...));
    virtual unsigned int GetMilliseconds()=0;
    virtual int GetMinStreamBufferSize(int)=0;
    virtual char* LoadFile(const char*,int&,int)=0;
    virtual int LoadFileDone(int,char*&)=0;
    virtual char* LoadFileSync(const char*,int)=0;
    virtual int FileExists(const char*)=0;
    virtual int FileSize(const char*)=0;
    virtual void SetSynchMode(SynchMode);
    virtual SynchMode GetSynchMode();
};
class PathToReal6 : public IPathToReal {
public:
    PathToReal6();
    ~PathToReal6() ;
    static void* operator new(unsigned int);
    static void operator delete(void*);
    unsigned int GetMilliseconds() ;
    int GetMinStreamBufferSize(int) ;
    char* LoadFile(const char*,int&,int) ;
    int LoadFileDone(int,char*&) ;
    char* LoadFileSync(const char*,int) ;
    int FileExists(const char*) ;
    int FileSize(const char*) ;
    static void TaskService(void*,int);
};
class IPathToSnd {
public:
    static IPathToSnd* sndimp;
    virtual ~IPathToSnd();
    virtual int CreateStreamTrack(IPathTrack**,int,float,int)=0;
    virtual int CreateBankTrack(IPathTrack**,int)=0;
    virtual void GetDefaultPlayOpts(void*)=0;
};
class PathToSnd : public IPathToSnd {
public:
    PathToSnd();
    ~PathToSnd() ;
    static void* operator new(unsigned int);
    static void operator delete(void*);
    int CreateStreamTrack(IPathTrack**,int,float,int) ;
    int CreateBankTrack(IPathTrack**,int) ;
    void GetDefaultPlayOpts(void*) ;
};
class PathTrackSndBank : public PathTrackSnd {
    int mPatchNum,mFXBus;
    PATHQUEUEINFO mRequest;
public:
    explicit PathTrackSndBank(int);
    ~PathTrackSndBank() ;
    static void* operator new(unsigned int);
    static void operator delete(void*);
    int AttachSubBank(int,int);
    int DetachSubBank(int);
    PATHSUBBANKSTATUS* GetSubBankPtr(int) ;
    PATHSUBBANKSTATUS* GetAvailSubBankPtr() ;
    int AddSubBank(int,void*) ;
    int AddSubBankDone(int) ;
    int RemoveSubBank(int) ;
    int DetachSubBankHeader(int,int) ;
    void CheckStatus() ;
    int TimeRemaining(int) ;
    int Stop() ;
    int Play(int,unsigned int,int,int,unsigned int) ;
    int SetVolume(int) ;
    int SetDryLevel(int) ;
    int SetFXSendLevel(int,int) ;
    int SetPitchMult(int) ;
    int SetStretchMult(int) ;
};
}
#if defined(_M_IX86)
static_assert(sizeof(Path::IPathToReal)==20 && sizeof(Path::PathToReal6)==20 && sizeof(Path::IPathToSnd)==4 && sizeof(Path::PathToSnd)==4,"PATH interface fields");
static_assert(sizeof(Path::PathTrackSndBank)==292,"PATH bank track fields");
#endif

int PATH_loadbank(int,int);
