#pragma once

typedef int STREAMHANDLE;
typedef int STREAMREQUESTID;
struct STREAMCHUNKHDR { int type,size; };
enum STREAMSTATE { STREAM_IDLE=0,STREAM_RUNNING=1,STREAM_STOPPED=2 };
enum STREAMREQUESTSTATE { STREAMREQUEST_FREE=0,STREAMREQUEST_PENDING=1,STREAMREQUEST_EXECUTING=2,STREAMREQUEST_COMPLETED=3,STREAMREQUEST_CANCELED=4 };

int STREAM_overhead(int requests,int filters,int taps);
STREAMHANDLE STREAM_create(int requests,int filters,int taps,void* buffer,int size);
void STREAM_setfilter(STREAMHANDLE handle,int filter,int mask,int value,int tap);
void STREAM_setpriority(STREAMHANDLE handle,int low,int high);
void STREAM_setgreedystate(STREAMHANDLE handle,int greedystate);
void STREAM_setgreedylevel(STREAMHANDLE handle,int greedylevel);
STREAMHANDLE STREAM_taphandle(STREAMHANDLE handle,int tap);
int STREAM_tapnum(STREAMHANDLE handle);
int STREAM_gettable(STREAMHANDLE handle);
STREAMSTATE STREAM_state(STREAMHANDLE handle);
int STREAM_bufferusage(STREAMHANDLE handle);
int STREAM_buffersize(STREAMHANDLE handle);
bool STREAM_isendofstream(STREAMHANDLE handle);
STREAMREQUESTSTATE STREAM_requeststate(STREAMHANDLE handle,STREAMREQUESTID requestid);
STREAMREQUESTID STREAM_taprequestid(STREAMHANDLE handle);
STREAMREQUESTID STREAM_queuefile(STREAMHANDLE handle,const char* fname,int offset,int endchunk);
STREAMREQUESTID STREAM_queuemem(STREAMHANDLE handle,void* address,int bytes,int endchunk);
STREAMCHUNKHDR* STREAM_get(STREAMHANDLE handle);
void STREAM_release(STREAMHANDLE handle,STREAMCHUNKHDR* chunk);
void STREAM_cancelrequest(STREAMHANDLE handle,STREAMREQUESTID requestid);
void STREAM_kill(STREAMHANDLE handle);
void STREAM_destroy(STREAMHANDLE handle);
