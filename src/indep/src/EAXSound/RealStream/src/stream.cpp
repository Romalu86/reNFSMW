#include "../../../Identifiers/AudioValues.hpp"
#include "../../../Identifiers/MediaLimits.hpp"
#include "../../../Identifiers/SoundFlags.hpp"
#include "../../../Identifiers/Sound.hpp"
#include "../../../../bware/inc/bware.hpp"
#include "FixedText.h"
#include "../../../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include <cstdint>
#include <cstring>
#include "stream.hpp"

typedef int FILEOP;
enum STREAM_TAP { STREAM_NULLTAP=-1,STREAM_ABORTTAP=-2 };
enum STREAM_PRIORITY { STREAM_PRIORITYLOW=150,STREAM_PRIORITYHIGH=50 };
enum READTYPE { FILEREAD=0,MEMREAD=1 };
struct STREAMHEADERtag;
typedef struct TAPSTRUCTtag {
    STREAMHEADERtag* stream;
    int tapnum,gettable;
    char* getptr;
} TAPSTRUCT;
typedef struct REQUESTSTRUCTtag {
    STREAMREQUESTID id;
    STREAMREQUESTSTATE state;
    REQUESTSTRUCTtag *prev,*next;
    READTYPE type;
    char fname[260];
    char* address;
    int parm,endchunkid;
    char* datastart;
} REQUESTSTRUCT;
typedef struct FILTERSTRUCTtag { int mask,value,tapnum; } FILTERSTRUCT;
typedef struct STREAMHEADERtag {
    int id;
    MUTEX mutex;
    REQUESTSTRUCT* request;
    int requests;
    FILTERSTRUCT* filter;
    int filters;
    TAPSTRUCT* tap;
    int taps;
    char *actualbufferstart,*bufferstart,*bufferend;
    STREAMSTATE state;
    int prioritylow,priorityhigh,greedylevel,greedystate,bufferusage;
    char *datastart,*datatail,*dataend;
    REQUESTSTRUCT *firstreq,*curreq,*lastreq,*freereq;
    char fname[260];
    int fhandle,foffset;
    FILEOP fop;
    int readsize,readblocksize;
} STREAMHEADER;
long long FILESYS_completeop64(FILEOP operation);
int FILESYS_completeop(FILEOP operation);
FILEOP FILESYS_open(const char* name,unsigned int flags,int priority,void* userdata);
FILEOP FILESYS_close(int filehandle,int priority,void* userdata);
FILEOP FILESYS_read(int filehandle,int offset,void* buffer,int bytes,int priority,void* userdata);
bool FILESYS_closesync(int filehandle,int priority);
void FILESYS_callbackop(FILEOP operation,void (*callback)(int,int,void*));
void FILESYS_priorityop(FILEOP operation,int priority);
void MEM_clear(void* destination,int size);
void MEM_copy(void* destination,const void* source,int size);

bool gbWorldDataBlocksAudioRead,gbAudioInterruptsWorldDataRead,bReadCallbackToggle;
unsigned int utickreadcallback,uTicksSinceLastAudioReadBailed;
static int requestidcounter=0;
static void startnextrequest(STREAMHEADER* strm,int priority);
static void restartstream(STREAMHEADER* strm,int priority);
static void readcallback(int asyncHandle,int resultCode,void* userdata);
void STREAM_kill(STREAMHANDLE handle);
void STREAM_cancelrequest(STREAMHANDLE handle,STREAMREQUESTID requestid);
void STREAM_setgreedystate(STREAMHANDLE handle,int greedystate);
STREAMCHUNKHDR* STREAM_get(STREAMHANDLE handle);
void STREAM_release(STREAMHANDLE handle,STREAMCHUNKHDR* chunk);
bool IsWorldDataStreaming(unsigned int strmhandle);

static int validatehandle(STREAMHANDLE handle,STREAMHEADER** strmptr,TAPSTRUCT** tapptr)
{
    if (!handle) return 1;
    STREAMHEADER* strm=*reinterpret_cast<STREAMHEADER**>(static_cast<std::uintptr_t>(static_cast<unsigned int>(handle)));
    if (strm->id!=AUDIO_CHUNK_STREAM_SIGNATURE) return 1;
    *tapptr=reinterpret_cast<TAPSTRUCT*>(static_cast<std::uintptr_t>(static_cast<unsigned int>(handle)));
    *strmptr=strm;
    return 0;
}

static int inbetween(char* startptr,char* endptr,char* ptr)
{
    if (startptr<=endptr) return ptr>=startptr && ptr<endptr;
    return ptr>=startptr || ptr<endptr;
}

static void decbufferusage(STREAMHEADER* strm,int amount)
{
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    int oldbufferusage=strm->bufferusage;
    int bufferusage=oldbufferusage-amount;
    strm->bufferusage=bufferusage;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    int greedylevel=strm->greedylevel;
    if (oldbufferusage>=greedylevel && bufferusage<greedylevel) {
        strm->greedystate=1;
        if (strm->state==STREAM_RUNNING) FILESYS_priorityop(strm->fop,strm->priorityhigh);
    }
}

static REQUESTSTRUCT* getfreerequest(STREAMHEADER* strm)
{
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    REQUESTSTRUCT* req=strm->freereq;
    if (req) {
        strm->freereq=req->next;
        requestidcounter+=256;
        if (!requestidcounter) requestidcounter=256;
        req->id=(req->id&255)|requestidcounter;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    return req;
}

static void queuerequest(STREAMHEADER* strm,REQUESTSTRUCT* req)
{
    req->state=STREAMREQUEST_PENDING;
    req->next=0;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    if (!strm->lastreq) {
        req->prev=0;
        strm->firstreq=req;
        strm->curreq=req;
        strm->lastreq=req;
    } else {
        req->prev=strm->lastreq;
        strm->lastreq->next=req;
        strm->lastreq=req;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
}

static REQUESTSTRUCT* locaterequest(STREAMHEADER* strm,int requestid)
{
    int i=requestid&255;
    if (i>=strm->requests) return 0;
    REQUESTSTRUCT* req=&strm->request[i];
    if (requestid!=req->id) return 0;
    if (req->state==STREAMREQUEST_FREE) return 0;
    return req;
}

static void freerequest(STREAMHEADER* strm,REQUESTSTRUCT* req)
{
    if (req==strm->firstreq) strm->firstreq=req->next;
    else req->prev->next=req->next;
    if (req==strm->lastreq) strm->lastreq=req->prev;
    else req->next->prev=req->prev;
    if (req==strm->curreq) strm->curreq=req->next ? req->next : req->prev;
    req->state=STREAMREQUEST_FREE;
    req->next=strm->freereq;
    strm->freereq=req;
}

static int filterchunk(STREAMHEADER* strm,STREAMCHUNKHDR* chunk)
{
    int chunktype=chunk->type;
    for (int i=0; i<strm->filters; ++i) {
        FILTERSTRUCT* filt=&strm->filter[i];
        if ((chunktype&filt->mask)==filt->value) return filt->tapnum;
    }
    return STREAM_ABORTTAP;
}

int STREAM_overhead(int requests,int filters,int taps)
{
    return requests*static_cast<int>(sizeof(REQUESTSTRUCT)) + filters*static_cast<int>(sizeof(FILTERSTRUCT)) + taps*static_cast<int>(sizeof(TAPSTRUCT)) + static_cast<int>(sizeof(STREAMHEADER)) + 64;
}

STREAMHANDLE STREAM_create(int requests,int filters,int taps,void* buffer,int size)
{
    int overhead=STREAM_overhead(requests,filters,taps);
    int remaining=size-overhead;
    if (remaining<AUDIO_STREAM_MIN_BUFFER_BYTES || requests<2 || requests>256 || filters<1 || filters>16 || taps<1 || taps>filters) return 0;
    STREAMHEADER* strm=static_cast<STREAMHEADER*>(buffer);
    strm->id=AUDIO_CHUNK_STREAM_SIGNATURE;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Create();
    strm->request=reinterpret_cast<REQUESTSTRUCT*>(static_cast<char*>(buffer)+sizeof(STREAMHEADER));
    strm->requests=requests;
    strm->filter=reinterpret_cast<FILTERSTRUCT*>(strm->request+requests);
    strm->filters=filters;
    strm->tap=reinterpret_cast<TAPSTRUCT*>(strm->filter+filters);
    strm->taps=taps;
    strm->actualbufferstart=reinterpret_cast<char*>((reinterpret_cast<std::uintptr_t>(strm->tap+taps)&~std::uintptr_t(63))+64);
    strm->bufferstart=strm->actualbufferstart;
    strm->datastart=strm->actualbufferstart;
    strm->datatail=strm->actualbufferstart;
    strm->dataend=strm->actualbufferstart;
    strm->bufferend=static_cast<char*>(buffer)+size;
    strm->state=STREAM_IDLE;
    strm->prioritylow=150;
    strm->priorityhigh=50;
    strm->greedylevel=0;
    strm->greedystate=0;
    strm->bufferusage=0;
    strm->firstreq=0;
    strm->curreq=0;
    strm->lastreq=0;
    strm->freereq=strm->request;
    MEM_clear(strm->fname,260);
    strm->fhandle=0;
    if (remaining<AUDIO_STREAM_MIN_BUFFER_FOR_4K_READ_BYTES) strm->readblocksize=AUDIO_STREAM_READ_BLOCK_2K_BYTES;
    else if (remaining<AUDIO_STREAM_MIN_BUFFER_FOR_8K_READ_BYTES) strm->readblocksize=AUDIO_STREAM_READ_BLOCK_4K_BYTES;
    else if (remaining<AUDIO_STREAM_MIN_BUFFER_FOR_16K_READ_BYTES) strm->readblocksize=AUDIO_STREAM_READ_BLOCK_8K_BYTES;
    else if (remaining<AUDIO_STREAM_MIN_BUFFER_FOR_32K_READ_BYTES) strm->readblocksize=AUDIO_STREAM_READ_BLOCK_16K_BYTES;
    else strm->readblocksize=AUDIO_STREAM_READ_BLOCK_32K_BYTES;
    for (int i=0; i<requests; ++i) {
        REQUESTSTRUCT* req=&strm->request[i];
        req->id=i;
        req->state=STREAMREQUEST_FREE;
        req->next=&strm->request[i+1];
    }
    strm->request[requests-1].next=0;
    for (int i=0; i<filters; ++i) {
        FILTERSTRUCT* filt=&strm->filter[i];
        filt->mask=0;
        filt->value=0;
        filt->tapnum=1;
    }
    for (int i=0; i<taps; ++i) {
        TAPSTRUCT* tap=&strm->tap[i];
        tap->stream=strm;
        tap->tapnum=i+1;
        tap->gettable=0;
    }
    return static_cast<STREAMHANDLE>(reinterpret_cast<std::uintptr_t>(strm->tap));
}

void STREAM_setfilter(STREAMHANDLE handle,int filternum,int mask,int value,int tapnum)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap) || filternum<1 || filternum>strm->filters) return;
    if (filternum==strm->filters && (mask|value)) return;
    if (tapnum<1 && tapnum!=STREAM_NULLTAP && tapnum!=STREAM_ABORTTAP) return;
    if (tapnum>strm->taps || strm->state!=STREAM_IDLE) return;
    FILTERSTRUCT* filt=&strm->filter[filternum-1];
    filt->mask=mask;
    filt->value=value;
    filt->tapnum=tapnum;
}

void STREAM_setpriority(STREAMHANDLE handle,int prioritylow,int priorityhigh)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (!validatehandle(handle,&strm,&tap)) {
        strm->prioritylow=prioritylow;
        strm->priorityhigh=priorityhigh;
    }
}

void STREAM_setgreedystate(STREAMHANDLE handle,int greedystate)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (!validatehandle(handle,&strm,&tap)) {
        strm->greedystate=greedystate;
        if (greedystate && strm->state==STREAM_RUNNING) FILESYS_priorityop(strm->fop,strm->priorityhigh);
    }
}

void STREAM_setgreedylevel(STREAMHANDLE handle,int greedylevel)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (!validatehandle(handle,&strm,&tap)) {
        int oldgreedylevel=strm->greedylevel;
        strm->greedylevel=greedylevel;
        int bufferusage=strm->bufferusage;
        int oldside=bufferusage<oldgreedylevel;
        int newside=bufferusage<greedylevel;
        if (oldside!=newside) STREAM_setgreedystate(handle,newside);
    }
}

STREAMHANDLE STREAM_taphandle(STREAMHANDLE handle,int tapnum)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap) || tapnum<1 || tapnum>strm->taps) return 0;
    return static_cast<STREAMHANDLE>(reinterpret_cast<std::uintptr_t>(&strm->tap[tapnum-1]));
}

int STREAM_tapnum(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    return tap->tapnum;
}

int STREAM_gettable(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    return tap->gettable;
}

STREAMSTATE STREAM_state(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return STREAM_IDLE;
    return strm->state;
}

int STREAM_bufferusage(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    return strm->bufferusage;
}

int STREAM_buffersize(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    return static_cast<int>(strm->bufferend-strm->actualbufferstart);
}

bool STREAM_isendofstream(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return false;
    return strm->state==STREAM_IDLE && tap->gettable==0;
}

STREAMREQUESTSTATE STREAM_requeststate(STREAMHANDLE handle,STREAMREQUESTID requestid)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return STREAMREQUEST_FREE;
    REQUESTSTRUCT* req=locaterequest(strm,requestid);
    return req ? req->state : STREAMREQUEST_FREE;
}

STREAMREQUESTID STREAM_taprequestid(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    if (!tap->gettable) return 0;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    char* ptr=tap->getptr;
    REQUESTSTRUCT* req=strm->firstreq;
    char* startptr=strm->datastart;
    while (req->next && req->next->state!=STREAMREQUEST_PENDING) {
        char* endptr=req->next->datastart;
        if (inbetween(startptr,endptr,ptr)) break;
        req=req->next;
        startptr=endptr;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    return req->id;
}

static int parsechunks(STREAMHEADER* strm)
{
    REQUESTSTRUCT* req=strm->curreq;
    while (strm->dataend-strm->datatail>=8) {
        STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(strm->datatail);
        int chunksize=chunk->size;
        if (static_cast<unsigned int>(chunksize)&AUDIO_STREAM_TAP_ID_MASK) {
            chunk->type=req->endchunkid;
            chunksize=8;
            chunk->size=chunksize;
        }
        if (strm->datatail+chunksize>strm->dataend) break;
        if (chunk->type==req->endchunkid) {
            unsigned int tail_floor=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(strm->datatail))&63;
            chunksize=((chunksize+tail_floor+63)&~63u)-tail_floor;
        }
        int tapnum=filterchunk(strm,chunk);
        int canceled;
        if (tapnum<0) {
            reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
            canceled=req->state==STREAMREQUEST_CANCELED;
            if (!canceled) {
                chunk->type=-2;
                strm->datatail+=chunksize;
            }
            reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
        } else {
            chunk->size=static_cast<unsigned int>(chunksize)|(static_cast<unsigned int>(tapnum)<<24);
            reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
            canceled=req->state==STREAMREQUEST_CANCELED;
            if (!canceled) {
                TAPSTRUCT* tap=&strm->tap[tapnum-1];
                tap->gettable+=chunksize;
                if (tap->gettable==chunksize) tap->getptr=reinterpret_cast<char*>(chunk);
                strm->datatail+=chunksize;
                int oldbufferusage=strm->bufferusage;
                int bufferusage=oldbufferusage+chunksize;
                strm->bufferusage=bufferusage;
                if (oldbufferusage<strm->greedylevel && bufferusage>=strm->greedylevel) strm->greedystate=0;
            }
            reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
        }
        if (canceled) {
            if (chunk->type!=req->endchunkid) {
                unsigned int tail_floor=static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(strm->datatail))&63;
                chunksize=((chunksize+tail_floor+63)&~63u)-tail_floor;
                chunk->size=static_cast<unsigned int>(chunksize)|(static_cast<unsigned int>(tapnum)<<24);
            }
            break;
        }
        if (chunk->type==req->endchunkid) return 1;
    }
    return 0;
}

static void opencallback(int asyncHandle,int resultCode,void* userdata)
{
    STREAMHEADER* strm=static_cast<STREAMHEADER*>(userdata);
    strm->fhandle=static_cast<int>(FILESYS_completeop64(strm->fop));
    if (!strm->fhandle) {
        strm->state=STREAM_IDLE;
        freerequest(strm,strm->firstreq);
        if (strm->greedystate) startnextrequest(strm,strm->priorityhigh);
        else startnextrequest(strm,strm->prioritylow);
    } else restartstream(strm,strm->priorityhigh);
}

static void closecallback(int asyncHandle,int resultCode,void* userdata)
{
    STREAMHEADER* strm=static_cast<STREAMHEADER*>(userdata);
    FILESYS_completeop(strm->fop);
    strm->fop=FILESYS_open(strm->fname,1,strm->priorityhigh,strm);
    if (strm->fop) FILESYS_callbackop(strm->fop,opencallback);
}

static void readcallback(int asyncHandle,int resultCode,void* userdata)
{
    bReadCallbackToggle=true;
    STREAMHEADER* strm=static_cast<STREAMHEADER*>(userdata);
    REQUESTSTRUCT* req=strm->curreq;
    int bytesread,endoffile;
    if (req->type==MEMREAD) {
        bytesread=strm->readsize;
        endoffile=strm->foffset+bytesread>=req->parm;
    } else {
        bytesread=static_cast<int>(FILESYS_completeop64(strm->fop));
        endoffile=bytesread<strm->readsize;
    }
    strm->foffset+=bytesread;
    strm->dataend+=bytesread;
    int endchunk=parsechunks(strm);
    if (req->state==STREAMREQUEST_CANCELED) {
        startnextrequest(strm,strm->priorityhigh);
    } else if (endoffile || endchunk) {
        reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
        if (req->state!=STREAMREQUEST_CANCELED) req->state=STREAMREQUEST_COMPLETED;
        reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
        startnextrequest(strm,strm->priorityhigh);
    } else restartstream(strm,strm->priorityhigh-1);
}

static void startnextrequest(STREAMHEADER* strm,int priority)
{
    REQUESTSTRUCT* req=0;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    int nopendingrequest=1;
    if (strm->curreq) {
        if (strm->curreq->state==STREAMREQUEST_PENDING) nopendingrequest=0;
        else if (strm->curreq->next) {
            strm->curreq=strm->curreq->next;
            nopendingrequest=0;
        }
    }
    if (nopendingrequest) strm->state=STREAM_IDLE;
    else {
        req=strm->curreq;
        req->datastart=strm->datatail;
        req->state=STREAMREQUEST_EXECUTING;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (nopendingrequest) return;
    strm->dataend=strm->datatail;
    if (req->type==MEMREAD) {
        strm->foffset=0;
    } else {
        strm->foffset=req->parm;
        if (std::strcmp(req->fname,strm->fname)) {
            std::strcpy(strm->fname, req->fname);
            if (!strm->fhandle) {
                strm->fop=FILESYS_open(strm->fname,1,priority,strm);
                if (strm->fop) FILESYS_callbackop(strm->fop,opencallback);
            } else {
                strm->fop=FILESYS_close(strm->fhandle,priority,strm);
                if (strm->fop) FILESYS_callbackop(strm->fop,closecallback);
            }
            return;
        }
    }
    restartstream(strm,priority);
}

STREAMREQUESTID STREAM_queuefile(STREAMHANDLE handle,const char* fname,int offset,int endchunkid)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    REQUESTSTRUCT* req=getfreerequest(strm);
    if (!req) return 0;
    req->type=FILEREAD;
    std::strncpy(req->fname, fname, 259);
    req->parm=offset;
    req->endchunkid=endchunkid;
    queuerequest(strm,req);
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    STREAMSTATE state=strm->state;
    if (state==STREAM_IDLE) strm->state=STREAM_RUNNING;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (state==STREAM_IDLE) {
        if (strm->greedystate) startnextrequest(strm,strm->priorityhigh);
        else startnextrequest(strm,strm->prioritylow);
    }
    return req->id;
}

STREAMREQUESTID STREAM_queuemem(STREAMHANDLE handle,void* address,int size,int endchunkid)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    REQUESTSTRUCT* req=getfreerequest(strm);
    if (!req) return 0;
    if (!size) {
        STREAMCHUNKHDR* chunk=static_cast<STREAMCHUNKHDR*>(address);
        while (chunk->type!=endchunkid) {
            int chunksize=chunk->size;
            chunk=reinterpret_cast<STREAMCHUNKHDR*>(reinterpret_cast<char*>(chunk)+chunksize);
            size+=chunksize;
        }
        size+=chunk->size;
    }
    req->type=MEMREAD;
    req->address=static_cast<char*>(address);
    req->parm=size;
    req->endchunkid=endchunkid;
    queuerequest(strm,req);
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    STREAMSTATE state=strm->state;
    if (state==STREAM_IDLE) strm->state=STREAM_RUNNING;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (state==STREAM_IDLE) startnextrequest(strm,0);
    return req->id;
}

STREAMCHUNKHDR* STREAM_get(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return 0;
    if (!tap->gettable) return 0;
    STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(tap->getptr);
    int chunksize=chunk->size&AUDIO_STREAM_CHUNK_SIZE_MASK;
    chunk->size=chunksize;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    int gettable=tap->gettable-chunksize;
    tap->gettable=gettable;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (gettable>0) {
        char* nextChunkAddress=reinterpret_cast<char*>(chunk)+chunksize;
        unsigned int tapid=static_cast<unsigned int>(tap->tapnum)<<24;
        while ((static_cast<unsigned int>(reinterpret_cast<STREAMCHUNKHDR*>(nextChunkAddress)->size)&AUDIO_STREAM_TAP_ID_MASK)!=tapid) {
            STREAMCHUNKHDR* nextchunk=reinterpret_cast<STREAMCHUNKHDR*>(nextChunkAddress);
            if (nextchunk->type==-1) nextChunkAddress=strm->bufferstart;
            else nextChunkAddress+=nextchunk->size&AUDIO_STREAM_CHUNK_SIZE_MASK;
        }
        tap->getptr=nextChunkAddress;
    }
    return chunk;
}

void STREAM_release(STREAMHANDLE handle,STREAMCHUNKHDR* chunk)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return;
    if (reinterpret_cast<char*>(chunk)<strm->bufferstart || reinterpret_cast<char*>(chunk)>strm->bufferend-8 || chunk->type==-2) return;
    int chunksize=chunk->size;
    chunk->type=-2;
    decbufferusage(strm,chunksize);
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    STREAMSTATE state=strm->state;
    if (state==STREAM_STOPPED) strm->state=STREAM_RUNNING;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (state==STREAM_STOPPED) {
        if (strm->greedystate) restartstream(strm,strm->priorityhigh);
        else restartstream(strm,strm->prioritylow);
    }
}

void STREAM_cancelrequest(STREAMHANDLE handle,STREAMREQUESTID requestid)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return;
    char *startptr=0,*endptr=0,*datastart=0;
    int done=0;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    REQUESTSTRUCT* req=locaterequest(strm,requestid);
    if (!req || req->state==STREAMREQUEST_CANCELED) done=1;
    else if (req->state==STREAMREQUEST_PENDING) {
        freerequest(strm,req);
        done=1;
    } else {
        req->state=STREAMREQUEST_CANCELED;
        datastart=strm->datastart;
        startptr=req==strm->firstreq ? datastart : req->datastart;
        if (req->next && req->next->state!=STREAMREQUEST_PENDING) endptr=req->next->datastart;
        else endptr=strm->datatail;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    if (done) return;
    for (int i=0; i<strm->taps; ++i) {
        tap=&strm->tap[i];
        if (tap->gettable<=0) continue;
        if (inbetween(datastart,startptr,tap->getptr)) {
            unsigned int tapid=static_cast<unsigned int>(tap->tapnum)<<24;
            char* chunkCursor=startptr;
            while (chunkCursor!=endptr) {
                STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(chunkCursor);
                if (chunk->type==-1) chunkCursor=strm->bufferstart;
                else {
                    int chunksize=chunk->size&AUDIO_STREAM_CHUNK_SIZE_MASK;
                    if ((static_cast<unsigned int>(chunk->size)&AUDIO_STREAM_TAP_ID_MASK)==tapid) {
                        reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
                        tap->gettable-=chunksize;
                        reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
                        decbufferusage(strm,chunksize);
                        chunk->type=-2;
                        chunk->size=chunksize;
                    }
                    chunkCursor+=chunksize;
                }
            }
        } else {
            while (tap->gettable>0 && inbetween(startptr,endptr,tap->getptr)) {
                STREAMHANDLE taphandle=static_cast<STREAMHANDLE>(reinterpret_cast<std::uintptr_t>(tap));
                STREAM_release(taphandle,STREAM_get(taphandle));
            }
        }
    }
}

#pragma optimize("y", off)
void STREAM_kill(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap) || !strm->lastreq) return;
    while (strm->lastreq->state==STREAMREQUEST_PENDING || strm->lastreq->state==STREAMREQUEST_EXECUTING)
        STREAM_cancelrequest(handle,strm->lastreq->id);
    while (strm->firstreq!=strm->curreq) freerequest(strm,strm->firstreq);
    strm->curreq->state=STREAMREQUEST_CANCELED;
    for (int i=0; i<strm->taps; ++i) strm->tap[i].gettable=0;
    decbufferusage(strm,strm->bufferusage);
    char* chunkCursor=strm->datastart;
    int chunksize=0;
    while (chunkCursor!=strm->datatail) {
        STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(chunkCursor);
        if (chunk->type==-1) chunkCursor=strm->bufferstart;
        else {
            chunksize=chunk->size&AUDIO_STREAM_CHUNK_SIZE_MASK;
            chunk->type=-2;
            chunk->size=chunksize;
            chunkCursor+=chunksize;
        }
    }
    if (strm->state==STREAM_STOPPED) {
        if (chunkCursor==strm->bufferstart) {
            strm->datatail=strm->actualbufferstart;
            strm->bufferstart=strm->actualbufferstart;
        } else {
            int alignment=64-(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(strm->datatail))&63);
            if (alignment==64) alignment=0;
            reinterpret_cast<STREAMCHUNKHDR*>(strm->datatail-chunksize)->size=chunksize+alignment;
            strm->datatail+=alignment;
        }
        strm->state=STREAM_IDLE;
    }
}
#pragma optimize("", on)

void STREAM_destroy(STREAMHANDLE handle)
{
    STREAMHEADER* strm;
    TAPSTRUCT* tap;
    if (validatehandle(handle,&strm,&tap)) return;
    STREAM_kill(handle);
    while (strm->state==STREAM_RUNNING) {
        SYNCTASK_run();
        THREAD_yield(0);
    }
    strm->id=0;
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Destroy();
    if (strm->fhandle) FILESYS_closesync(strm->fhandle,100);
}

static void restartstream(STREAMHEADER* strm,int priority)
{
    while (strm->datastart!=strm->datatail) {
        STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(strm->datastart);
        if (chunk->type==-1) strm->datastart=strm->bufferstart;
        else if (chunk->type==-2) strm->datastart+=chunk->size;
        else break;
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Lock();
    while (strm->firstreq->next && strm->firstreq->next->state!=STREAMREQUEST_PENDING) {
        char* reqend=strm->firstreq->next->datastart-1;
        if (inbetween(strm->datastart,strm->dataend,reqend)) break;
        freerequest(strm,strm->firstreq);
    }
    reinterpret_cast<RealSystem::Mutex*>(&strm->mutex)->Unlock();
    int largestread;
    if (strm->datastart>strm->dataend) largestread=static_cast<int>(strm->datastart-strm->dataend)-65;
    else {
        largestread=static_cast<int>(strm->bufferend-strm->dataend)-64;
        if (largestread<strm->readblocksize) {
            int tailsize=static_cast<int>(strm->dataend-strm->datatail);
            int available=static_cast<int>(strm->datastart-strm->bufferstart);
            if (strm->curreq->type!=MEMREAD) available-=64;
            if (available<tailsize+1) {
                strm->state=STREAM_STOPPED;
                return;
            }
            int remainder=tailsize%64;
            if (remainder && strm->curreq->type!=MEMREAD) strm->bufferstart=strm->actualbufferstart-remainder+64;
            else strm->bufferstart=strm->actualbufferstart;
            MEM_copy(strm->bufferstart,strm->datatail,tailsize);
            STREAMCHUNKHDR* chunk=reinterpret_cast<STREAMCHUNKHDR*>(strm->datatail);
            chunk->type=-1;
            chunk->size=8;
            char* reqend=strm->bufferstart+tailsize;
            strm->datatail=strm->bufferstart;
            strm->dataend=reqend;
            chunk=reinterpret_cast<STREAMCHUNKHDR*>(strm->datastart);
            if (chunk->type==-1) {
                strm->datastart=strm->bufferstart;
                largestread=static_cast<int>(strm->bufferend-reqend)-64;
            } else largestread=static_cast<int>(reinterpret_cast<char*>(chunk)-reqend)-1;
        }
    }
    if (!strm->greedystate && priority>strm->priorityhigh && IsWorldDataStreaming(static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(strm->tap)))) {
        bGetTickerDifference(utickreadcallback);
        gbWorldDataBlocksAudioRead=true;
        strm->state=STREAM_STOPPED;
        uTicksSinceLastAudioReadBailed=bGetTicker();
        return;
    }
    gbAudioInterruptsWorldDataRead=IsWorldDataStreaming(static_cast<unsigned int>(strm->fhandle));
    gbWorldDataBlocksAudioRead=false;
    if (largestread<strm->readblocksize) {
        strm->state=STREAM_STOPPED;
        return;
    }
    REQUESTSTRUCT* req=strm->curreq;
    if (req->type==MEMREAD) {
        if (strm->foffset+largestread>req->parm) strm->readsize=req->parm-strm->foffset;
        else strm->readsize=largestread;
        MEM_copy(strm->dataend,req->address,strm->readsize);
        req->address+=strm->readsize;
        readcallback(0,0,strm);
        return;
    }
    if (largestread>strm->readblocksize) strm->readsize=(largestread/strm->readblocksize)*strm->readblocksize;
    else strm->readsize=strm->readblocksize;
    bReadCallbackToggle=false;
    strm->fop=FILESYS_read(strm->fhandle,strm->foffset,strm->dataend,strm->readsize,priority,strm);
    if (strm->fop) FILESYS_callbackop(strm->fop,readcallback);
}
