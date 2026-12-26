#pragma once
enum PATHEVENTRESULT;
namespace Path { class IPathTrack; }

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
    virtual void SetTrackInfo(PATHTRACKINFO* info);
    virtual void UpdateStatus()=0;
    virtual int Stop()=0;
    virtual int Pause(int paused)=0;
    virtual void CheckStatus()=0;
    virtual int GetPathStatus(PATHSTATUS* status)=0;
    virtual int ReadyForNewRequest()=0;
    virtual int TimeRemaining(int request)=0;
    virtual int TimeBuffered()=0;
    virtual int Play(int node,unsigned int sample,int playOptions,int hold,unsigned int duration)=0;
    virtual int GetVolume();
    virtual int SetVolume(int volume)=0;
    virtual int GetDryLevel();
    virtual int SetDryLevel(int dryLevel)=0;
    virtual int GetFXSendLevel(int bus);
    virtual int SetFXSendLevel(int bus,int level)=0;
    virtual int GetPitchMult()=0;
    virtual int SetPitchMult(int pitchMult)=0;
    virtual int GetStretchMult()=0;
    virtual int SetStretchMult(int stretchMult)=0;
    virtual int GetHandle();
    virtual void* GetPlayOpts();
    virtual void SetName(const char* name)=0;
    virtual void SetFilePath(char* path);
    virtual void StreamCache(char* pcache,int cachesize)=0;
    virtual int ModifyHold(int holdtime)=0;
    virtual int GetNumSubBanks();
    virtual int GetMaxSubBanks();
    virtual PATHSUBBANKSTATUS* GetSubBankPtr(int subbanknum);
    virtual PATHSUBBANKSTATUS* GetAvailSubBankPtr();
    virtual int AddSubBank(int subbanknum,void* pbank);
    virtual int AddSubBankDone(int subbanknum);
    virtual int DetachSubBankHeader(int subbanknum,int status);
    virtual int RemoveSubBank(int subbanknum);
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
    int GetPathStatus(PATHSTATUS* status) ;
    void StreamCache(char* pcache,int cachesize) ;
    int ReadyForNewRequest() ;
    int TimeBuffered() ;
    int Pause(int paused) ;
    int ModifyHold(int holdtime) ;
    void SetName(const char* name) ;
    int GetVolume() ;
    int SetVolume(int volume) ;
    int SetDryLevel(int dryLevel) ;
    int SetFXSendLevel(int bus,int level) ;
    int GetPitchMult() ;
    int SetPitchMult(int pitch) ;
    int GetStretchMult() ;
    int SetStretchMult(int stretch) ;
};
class PathTrackSndStream : public PathTrackSnd {
    PATHQUEUEINFO* mRequests;
    char* mCacheMem;
    int mCacheSize;
public:
    explicit PathTrackSndStream(int requests);
    ~PathTrackSndStream() ;
    static void* operator new(unsigned int bytes);
    static void operator delete(void* memory);
    int SetVolume(int volume) ;
    int SetDryLevel(int level) ;
    int SetFXSendLevel(int bus,int level) ;
    int SetPitchMult(int pitch) ;
    int SetStretchMult(int stretch) ;
    int ModifyHold(int hold) ;
    void SetFilePath(char* path) ;
    void CheckStatus() ;
    int GetPathStatus(PATHSTATUS* status) ;
    int TimeRemaining(int request) ;
    void StreamCache(char* data,int bytes) ;
    int Play(int node,unsigned int sample,int playOptions,int hold,unsigned int duration) ;
    int Stop() ;
    virtual int AttachStreamInstance(int handle,char* buffer);
    virtual int DetachStreamInstance(char*& buffer);
};
}

namespace EA { struct TagValuePair; namespace Allocator { class IAllocator; } }
int PATH_stop(int handle);
int PATH_clearallevents(int handles);
int PATH_pause(int handle,unsigned char paused);
int PATH_control(int handle,unsigned int control);
int PATH_event(int handles,unsigned int id);
int PATH_volume(int handle,signed char volume);
int PATH_setnamedvalue(int projects,const char* name,int value);
int PATH_status(int handle,PATHSTATUS* status);
PATHTRACKPLAYSTATUS PATH_trackstatus(unsigned int handle);
void PATH_setallocator(EA::Allocator::IAllocator* allocator,const EA::TagValuePair& tags);
void PATH_vectortoreal6();
void PATH_vectortosnd();
void PATH_callbacks(void (*node)(int,int),void (*event)(void*,PATHEVENTRESULT),void (*beat)(int,int,int));
Path::IPathTrack* PATH_gettrackimp(int handle);
int PATH_destroy(int handle);
int PATH_shutdown();
int PATH_addmapfile(char* image);
int PATH_createstreamtrack(int handle,char* filename,int latency);
Path::IPathTrack* PATH_createstreamimp(int handle,int requests,float seconds);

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
    virtual void SetAbortMessageFunc(void (*callback)(const char*,...));
    virtual void SetDebugPrintFunc(int (*callback)(const char*,...));
    virtual void SetLogPrintFunc(int (*callback)(const char*,...));
    virtual unsigned int GetMilliseconds()=0;
    virtual int GetMinStreamBufferSize(int requests)=0;
    virtual char* LoadFile(const char* filepath,int& fileop,int filesize)=0;
    virtual int LoadFileDone(int fileop,char*& filedata)=0;
    virtual char* LoadFileSync(const char* filepath,int filesize)=0;
    virtual int FileExists(const char* filename)=0;
    virtual int FileSize(const char* filename)=0;
    virtual void SetSynchMode(SynchMode mode);
    virtual SynchMode GetSynchMode();
};
class PathToReal6 : public IPathToReal {
public:
    PathToReal6();
    ~PathToReal6() ;
    static void* operator new(unsigned int bytes);
    static void operator delete(void* memory);
    unsigned int GetMilliseconds() ;
    int GetMinStreamBufferSize(int requests) ;
    char* LoadFile(const char* filename,int& request,int bytes) ;
    int LoadFileDone(int request,char*& memory) ;
    char* LoadFileSync(const char* filename,int bytes) ;
    int FileExists(const char* filename) ;
    int FileSize(const char* filename) ;
    static void TaskService(void* serviceContext,int serviceEvent);
};
class IPathToSnd {
public:
    static IPathToSnd* sndimp;
    virtual ~IPathToSnd();
    virtual int CreateStreamTrack(IPathTrack** ppPathTrack,int maxRequests,float bufferTime,int byteRate)=0;
    virtual int CreateBankTrack(IPathTrack** ppPathTrack,int maxsubbanks)=0;
    virtual void GetDefaultPlayOpts(void* playopts)=0;
};
class PathToSnd : public IPathToSnd {
public:
    PathToSnd();
    ~PathToSnd() ;
    static void* operator new(unsigned int bytes);
    static void operator delete(void* memory);
    int CreateStreamTrack(IPathTrack** output,int requests,float seconds,int rate) ;
    int CreateBankTrack(IPathTrack** output,int banks) ;
    void GetDefaultPlayOpts(void* options) ;
};
class PathTrackSndBank : public PathTrackSnd {
    int mPatchNum,mFXBus;
    PATHQUEUEINFO mRequest;
public:
    explicit PathTrackSndBank(int banks);
    ~PathTrackSndBank() ;
    static void* operator new(unsigned int bytes);
    static void operator delete(void* memory);
    int AttachSubBank(int number,int handle);
    int DetachSubBank(int number);
    PATHSUBBANKSTATUS* GetSubBankPtr(int number) ;
    PATHSUBBANKSTATUS* GetAvailSubBankPtr() ;
    int AddSubBank(int number,void* file) ;
    int AddSubBankDone(int number) ;
    int RemoveSubBank(int number) ;
    int DetachSubBankHeader(int number,int type) ;
    void CheckStatus() ;
    int TimeRemaining(int request) ;
    int Stop() ;
    int Play(int node,unsigned int sample,int beat,int hold,unsigned int duration) ;
    int SetVolume(int volume) ;
    int SetDryLevel(int level) ;
    int SetFXSendLevel(int bus,int level) ;
    int SetPitchMult(int pitch) ;
    int SetStretchMult(int stretch) ;
};
}

int PATH_loadbank(int handle,int number);
