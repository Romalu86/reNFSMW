#include "../../../include/common/realcore/file.h"
#include "../../../include/common/realcore/system.h"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <new>

namespace {
struct REQUESTSTRUCTtag
{
    int id;
    REQUESTSTRUCTtag* nextreq;
    int bytesread;
    volatile LONG releaseflag,cancelflag;
    unsigned char* loadaddr;
    ASYNCFILE_CALLBACK* callback;
    volatile LONG fop;
    int fhandle,foffset,readsize;
    unsigned char* destaddr;
};
struct REQUESTQUEUE { REQUESTSTRUCTtag *head,*tail; };
REQUESTSTRUCTtag* request;
REQUESTQUEUE freeRequests;
int numrequests;
unsigned int requestidcounter;
RealSystem::Mutex mutex;

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(REQUESTSTRUCTtag)==48,"Asynchronous file request fields");
static_assert(offsetof(REQUESTSTRUCTtag,callback)==24 && offsetof(REQUESTSTRUCTtag,fop)==28,"Asynchronous completion fields");
static_assert(sizeof(REQUESTQUEUE)==8,"Asynchronous request queue fields");
#endif

void queueadd(REQUESTQUEUE* queue,REQUESTSTRUCTtag* item)
{
    mutex.Lock();
    if(!queue->head) queue->head=item;
    else queue->tail->nextreq=item;
    queue->tail=item;
    item->nextreq=0;
    mutex.Unlock();
}
REQUESTSTRUCTtag* queuefetch(REQUESTQUEUE* queue)
{
    mutex.Lock();
    REQUESTSTRUCTtag* result=queue->head;
    if(result) queue->head=result->nextreq;
    mutex.Unlock();
    return result;
}
void newrequestid(REQUESTSTRUCTtag* item)
{
    requestidcounter+=256;
    if(!requestidcounter) requestidcounter=256;
    item->id=static_cast<int>((static_cast<unsigned int>(item->id)&255u)|requestidcounter);
}
REQUESTSTRUCTtag* locaterequest(int id)
{
    const unsigned int index=static_cast<unsigned int>(id)&255u;
    if(id<256 || static_cast<int>(index)>=numrequests) return 0;
    REQUESTSTRUCTtag* item=&request[index];
    return item->id==id ? item : 0;
}
void releaserequest(REQUESTSTRUCTtag* item)
{
    if(InterlockedCompareExchange(&item->cancelflag,0,0) && reinterpret_cast<std::uintptr_t>(item->loadaddr)>1)
        gFileSysOpts.allocator->Free(item->loadaddr,0);
    item->id&=255;
    InterlockedExchange(&item->fop,0);
    queueadd(&freeRequests,item);
}
void finishrequest(REQUESTSTRUCTtag* item)
{
    mutex.Lock();
    ASYNCFILE_CALLBACK* callback=item->callback;
    const int canceled=InterlockedCompareExchange(&item->cancelflag,0,0);
    const int released=InterlockedCompareExchange(&item->releaseflag,0,0);
    InterlockedExchange(&item->fop,0);
    mutex.Unlock();
    if(canceled)
    {
        if(!released) releaserequest(item);
    }
    else if(callback) callback(item->id);
}
void loadfileclosecallback(int,int,void* context)
{
    REQUESTSTRUCTtag* item=static_cast<REQUESTSTRUCTtag*>(context);
    FILESYS_completeop(InterlockedCompareExchange(&item->fop,0,0));
    finishrequest(item);
}
void loadfilereadcallback(int,int,void* context)
{
    REQUESTSTRUCTtag* item=static_cast<REQUESTSTRUCTtag*>(context);
    const int bytes=FILESYS_completeop(InterlockedCompareExchange(&item->fop,0,0));
    item->destaddr+=bytes;
    item->bytesread+=bytes;
    if(static_cast<unsigned int>(bytes)>=gFileSysOpts.LargeReadSliceSize && !InterlockedCompareExchange(&item->cancelflag,0,0))
    {
        item->foffset+=bytes;
        item->readsize-=bytes;
        unsigned int next=static_cast<unsigned int>(item->readsize);
        if(next>gFileSysOpts.LargeReadSliceSize) next=gFileSysOpts.LargeReadSliceSize;
        InterlockedExchange(&item->fop,FILESYS_read(item->fhandle,item->foffset,item->destaddr,static_cast<int>(next),99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfilereadcallback);
    }
    else
    {
        InterlockedExchange(&item->fop,FILESYS_close(item->fhandle,99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfileclosecallback);
    }
}
void* AllocateFileMemory(unsigned int bytes,int flags,const char* name,int line)
{
    EA::TagValuePair lifetime={static_cast<unsigned int>((static_cast<unsigned int>(flags)>>6)&4u),{1},0};
    EA::TagValuePair alignment={static_cast<unsigned int>((static_cast<unsigned int>(flags)>>9)&2u),{0},&lifetime};
    alignment.mValue.mSize=gFileSysOpts.AllocAlignBoundary;
    EA::TagValuePair allocationName={1u,{0},&alignment};
    allocationName.mValue.mPointer=name;
    EA::TagValuePair sourceFile={5u,{0},&allocationName};
    sourceFile.mValue.mPointer="d:\\\\packages\\\\realcore\\\\6.24.00\\\\source\\\\file\\\\cmn\\\\hlafile.cpp";
    EA::TagValuePair sourceLine={6u,{line},&sourceFile};
    return gFileSysOpts.allocator->Alloc(bytes,sourceLine);
}
void loadfilesizecallback(int,int,void* context)
{
    REQUESTSTRUCTtag* item=static_cast<REQUESTSTRUCTtag*>(context);
    const int bytes=FILESYS_completeop(InterlockedCompareExchange(&item->fop,0,0));
    if(InterlockedCompareExchange(&item->cancelflag,0,0))
    {
        InterlockedExchange(&item->fop,FILESYS_close(item->fhandle,99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfileclosecallback);
        return;
    }
    const int flags=item->readsize;
    item->readsize=bytes;
    item->loadaddr=static_cast<unsigned char*>(AllocateFileMemory(static_cast<unsigned int>(bytes),flags,"ASYNCFILE BUF",319));
    item->destaddr=item->loadaddr;
    unsigned int count=static_cast<unsigned int>(item->readsize);
    if(count>gFileSysOpts.LargeReadSliceSize) count=gFileSysOpts.LargeReadSliceSize;
    InterlockedExchange(&item->fop,FILESYS_read(item->fhandle,item->foffset,item->destaddr,static_cast<int>(count),99,item));
    if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfilereadcallback);
}
void loadfileopencallback(int,int,void* context)
{
    REQUESTSTRUCTtag* item=static_cast<REQUESTSTRUCTtag*>(context);
    item->fhandle=FILESYS_completeop(InterlockedCompareExchange(&item->fop,0,0));
    if(!item->fhandle) { finishrequest(item);return; }
    if(InterlockedCompareExchange(&item->cancelflag,0,0))
    {
        InterlockedExchange(&item->fop,FILESYS_close(item->fhandle,99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfileclosecallback);
    }
    else if(!item->loadaddr)
    {
        unsigned int count=static_cast<unsigned int>(item->readsize);
        if(count>gFileSysOpts.LargeReadSliceSize) count=gFileSysOpts.LargeReadSliceSize;
        InterlockedExchange(&item->fop,FILESYS_read(item->fhandle,item->foffset,item->destaddr,static_cast<int>(count),99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfilereadcallback);
    }
    else
    {
        InterlockedExchange(&item->fop,FILESYS_size(item->fhandle,99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfilesizecallback);
    }
}
void readfilereadcallback(int,int,void* context)
{
    REQUESTSTRUCTtag* item=static_cast<REQUESTSTRUCTtag*>(context);
    const int bytes=FILESYS_completeop(InterlockedCompareExchange(&item->fop,0,0));
    item->destaddr+=bytes;
    item->bytesread+=bytes;
    if(static_cast<unsigned int>(bytes)>=gFileSysOpts.LargeReadSliceSize && !InterlockedCompareExchange(&item->cancelflag,0,0))
    {
        item->foffset+=bytes;
        item->readsize-=bytes;
        unsigned int count=static_cast<unsigned int>(item->readsize);
        if(count>gFileSysOpts.LargeReadSliceSize) count=gFileSysOpts.LargeReadSliceSize;
        InterlockedExchange(&item->fop,FILESYS_read(item->fhandle,item->foffset,item->destaddr,static_cast<int>(count),99,item));
        if(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),readfilereadcallback);
    }
    else finishrequest(item);
}
}

void ASYNCFILE_init(int requests,int flags)
{
    if(request || requests>256) return;
    numrequests=requests;
    request=static_cast<REQUESTSTRUCTtag*>(AllocateFileMemory(static_cast<unsigned int>(requests)*sizeof(REQUESTSTRUCTtag),flags,"ASYNCFILE",498));
    freeRequests.head=request;
    freeRequests.tail=&request[requests-1];
    mutex.Create();
    for(int index=0;index<requests;++index)
    {
        ::new (static_cast<void*>(&request[index])) REQUESTSTRUCTtag;
        request[index].id=index;
        InterlockedExchange(&request[index].fop,0);
        request[index].nextreq=&request[index+1];
    }
    request[requests-1].nextreq=0;
}

int ASYNCFILE_load(const char* name,int flags)
{
    REQUESTSTRUCTtag* item=queuefetch(&freeRequests);
    if(!item) return 0;
    newrequestid(item);
    item->bytesread=0;InterlockedExchange(&item->releaseflag,0);InterlockedExchange(&item->cancelflag,0);
    item->loadaddr=reinterpret_cast<unsigned char*>(1);
    item->callback=0;item->foffset=0;item->readsize=flags;item->destaddr=0;
    InterlockedExchange(&item->fop,FILESYS_open(name,1,100,item));
    if(!InterlockedCompareExchange(&item->fop,0,0)) return 0;
    FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfileopencallback);
    return item->id;
}
int ASYNCFILE_loadat(const char* name,void* destination,int bytes)
{
    REQUESTSTRUCTtag* item=queuefetch(&freeRequests);
    newrequestid(item);
    item->bytesread=0;InterlockedExchange(&item->releaseflag,0);InterlockedExchange(&item->cancelflag,0);
    item->loadaddr=0;item->callback=0;item->foffset=0;
    item->readsize=bytes;item->destaddr=static_cast<unsigned char*>(destination);
    InterlockedExchange(&item->fop,FILESYS_open(name,1,100,item));
    FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),loadfileopencallback);
    return item->id;
}
int ASYNCFILE_read(int handle,int offset,void* destination,int bytes)
{
    REQUESTSTRUCTtag* item=queuefetch(&freeRequests);
    if(!item) return 0;
    newrequestid(item);
    item->bytesread=0;InterlockedExchange(&item->releaseflag,0);InterlockedExchange(&item->cancelflag,0);
    item->loadaddr=0;item->callback=0;item->fhandle=handle;item->foffset=offset;
    item->readsize=bytes;item->destaddr=static_cast<unsigned char*>(destination);
    unsigned int count=static_cast<unsigned int>(bytes);
    if(count>gFileSysOpts.LargeReadSliceSize) count=gFileSysOpts.LargeReadSliceSize;
    InterlockedExchange(&item->fop,FILESYS_read(handle,offset,destination,static_cast<int>(count),100,item));
    if(!InterlockedCompareExchange(&item->fop,0,0)) return 0;
    FILESYS_callbackop(InterlockedCompareExchange(&item->fop,0,0),readfilereadcallback);
    return item->id;
}
void ASYNCFILE_setcallback(int id,ASYNCFILE_CALLBACK* callback)
{
    REQUESTSTRUCTtag* item=locaterequest(id);
    if(!item || item->callback) return;
    mutex.Lock();
    item->callback=callback;
    const bool finished=InterlockedCompareExchange(&item->fop,0,0)==0;
    mutex.Unlock();
    if(finished) callback(id);
}
int ASYNCFILE_getstatus(int id)
{
    mutex.Lock();
    REQUESTSTRUCTtag* item=locaterequest(id);
    const int result=item ? (InterlockedCompareExchange(&item->fop,0,0)==0 ? ASYNCFILE_DONE : ASYNCFILE_BUSY) : ASYNCFILE_UNKNOWN;
    mutex.Unlock();
    return result;
}
int ASYNCFILE_release(int id,void** data,int* bytes)
{
    mutex.Lock();
    REQUESTSTRUCTtag* item=locaterequest(id);
    const int canceled=item ? InterlockedCompareExchange(&item->cancelflag,0,0) : 0;
    if(item && !canceled) InterlockedExchange(&item->releaseflag,1);
    mutex.Unlock();
    if(!item || canceled) return -1;
    while(InterlockedCompareExchange(&item->fop,0,0)) FILESYS_waitop(InterlockedCompareExchange(&item->fop,0,0));
    int result;
    if(InterlockedCompareExchange(&item->cancelflag,0,0))
    {
        if(data) *data=0;
        if(bytes) *bytes=0;
        result=-1;
    }
    else
    {
        if(data) *data=item->bytesread ? item->destaddr-item->bytesread : item->destaddr;
        if(bytes) *bytes=item->bytesread;
        result=1;
    }
    releaserequest(item);
    return result;
}
int ASYNCFILE_cancel(int id)
{
    mutex.Lock();
    REQUESTSTRUCTtag* item=locaterequest(id);
    int previousCancel=0,operation=0,released=0;
    if(item)
    {
        previousCancel=InterlockedCompareExchange(&item->cancelflag,0,0);operation=InterlockedCompareExchange(&item->fop,0,0);released=InterlockedCompareExchange(&item->releaseflag,0,0);
        if(operation || !released) InterlockedExchange(&item->cancelflag,1);
    }
    mutex.Unlock();
    if(!item || previousCancel || !InterlockedCompareExchange(&item->cancelflag,0,0)) return -1;
    if(operation) FILESYS_cancelop(operation);
    else if(!released) releaserequest(item);
    return 1;
}
void ASYNCFILE_restore()
{
    if(!request) return;
    for(int index=0;index<numrequests;++index) ASYNCFILE_cancel(request[index].id);
    for(;;)
    {
        bool pending=false;
        for(int index=0;index<numrequests;++index) if(InterlockedCompareExchange(&request[index].fop,0,0)) pending=true;
        if(!pending) break;
        SYNCTASK_run();
        THREAD_yield(0);
    }
    gFileSysOpts.allocator->Free(request,0);
    mutex.Destroy();
    request=0;
}
