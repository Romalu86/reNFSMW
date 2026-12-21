#pragma once
#include "../../../../../allocator/1.5.0/include/allocator/iallocator.h"
#include "file/driver.h"

// RealCore options consumed by the PC executable. The PC cache suffix differs
// from the PS2 disc fields; its descriptive names are recorded in the journal.
struct FILESYSOPTS
{
    int size;
    EA::Allocator::IAllocator* allocator;
    int MaxOpenFiles;
    int MaxFileOps;
    int nSearchLocs;
    int nSearchPathLength;
    int MaxDevices;
    int ThreadStackSize;
    int (*decompresssize)();
    int (*decompress)();
    unsigned int LargeReadSliceSize;
    unsigned int AllocAlignBoundary;
    const char* cacheDestinationRoot;
    const char* cacheSourceRoot;
    long long cacheMaximumBytes;
    long long cacheMinimumFreeBytes;
    // These eight bytes are copied by the original versioned options API.
    // Their individual field meanings are not established by the PC consumers.
    unsigned char optionsExtension[8];
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(FILESYSOPTS) == 0x50, "Native PC FILESYSOPTS storage");
#endif

extern FILESYSOPTS gFileSysOpts;
extern EA::TagValuePair FileAlignTvp;
extern bool bIsFileSysInitialized;
struct FILEDEVICE;
FILEDEVICE* FILE_nametodevice(const char*);
int FILESYS_atomic(int (*)(int,void*),FILEDEVICE*,int,void*);
bool FILE_getopts(FILESYSOPTS* options);
bool FILE_setopts(FILESYSOPTS* options);
int FILE_overhead();
bool FILE_init(void* memory, int bytes);
void FILE_restore();

namespace RealFile
{
void SetSearchPath(const char* path);
void AddSearchLocation(const char* path, bool first);
bool RemoveSearchLocation(const char* path);
void RemoveDevice(unsigned int device);
void GetInfoFastByHandle(int handle, unsigned long long& location, unsigned long long& length);
bool GetInfoFastByName(const char* name, unsigned int flags,
    unsigned long long& location, unsigned long long& length);
}

unsigned long long FILE_getdrivespace(const char* path);
bool FILESYS_getinfodirect(const char* name, unsigned int flags, unsigned long long* length);

int FILESYS_opstatus(int operation);
void FILESYS_cancelop(int operation);
int FILESYS_waitop(int operation);
long long FILESYS_completeop64(int operation);
int FILESYS_completeop(int operation);
void FILESYS_callbackop(int operation, void (*callback)(int, int, void*));
void FILESYS_priorityop(int operation, int priority);
int FILESYS_open(const char* filename, unsigned int flags, int priority, void* parameter);
int FILESYS_close(int handle, int priority, void* parameter);
int FILESYS_read(int handle, int position, void* buffer, int bytes, int priority, void* parameter);
int FILESYS_size(int handle, int priority, void* parameter);
int FILESYS_opensync(const char* filename, unsigned int flags, int priority);
int FILESYS_writesync(int handle, int position, void* buffer, int bytes, int priority);
bool FILESYS_closesync(int handle, int priority);
int FILESYS_readsync(int handle, int position, void* buffer, int bytes, int priority);
int FILESYS_sizesync(int handle, int priority);
bool FILESYS_existssync(const char* filename, int priority);
bool FILESYS_deletesync(const char* filename, int priority);

enum ASYNCFILE_STATUS { ASYNCFILE_DONE=1,ASYNCFILE_BUSY=0,ASYNCFILE_UNKNOWN=-1 };
typedef void ASYNCFILE_CALLBACK(int);
void ASYNCFILE_init(int requests,int flags);
void ASYNCFILE_restore();
int ASYNCFILE_load(const char*,int flags);
int ASYNCFILE_loadat(const char*,void*,int bytes);
int ASYNCFILE_read(int handle,int offset,void* destination,int bytes);
void ASYNCFILE_setcallback(int,ASYNCFILE_CALLBACK*);
int ASYNCFILE_getstatus(int);
int ASYNCFILE_release(int,void** data,int* bytes);
int ASYNCFILE_cancel(int);
