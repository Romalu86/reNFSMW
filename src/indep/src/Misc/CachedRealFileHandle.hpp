#ifndef NFSMW_CACHED_REAL_FILE_HANDLE_HPP
#define NFSMW_CACHED_REAL_FILE_HANDLE_HPP

#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/file.h"
#include <cstddef>

#ifdef NFSMW_CACHED_HANDLE_ADD_PROVIDER
#define NFSMW_CACHED_HANDLE_BODY inline
#define NFSMW_CACHED_HANDLE_DTOR_POLICY
#define NFSMW_CACHED_HANDLE_REMOVE_POLICY __forceinline
#else
#define NFSMW_CACHED_HANDLE_BODY inline
#define NFSMW_CACHED_HANDLE_DTOR_POLICY __declspec(noinline)
#define NFSMW_CACHED_HANDLE_REMOVE_POLICY
#endif

extern SlotPool* bFileSlotPool;
void bFree(SlotPool* pool, void* memory);
void AsyncCloseFileCallback(int operation, int status, void* parameter);

class CachedRealFileHandle : public bTNode<CachedRealFileHandle>
{
public:
    int NumReferences;
    int FileHandle;
    int FileSize;
    const char* Filename;
    static int NumInstances;
    static bTList<CachedRealFileHandle> HandleList;
    CachedRealFileHandle(const char* filename, int handle, int size);
    static void* operator new(std::size_t size);
    int GetFileHandle();
    int GetFileSize();
    void AddReference();
    void RemoveReference();
    NFSMW_CACHED_HANDLE_DTOR_POLICY ~CachedRealFileHandle();
    static CachedRealFileHandle* FindHandle(const char* filename);
    static CachedRealFileHandle* AddHandle(const char* filename, int handle, int size);
    static NFSMW_CACHED_HANDLE_REMOVE_POLICY bool RemoveUnusedHandle();
    static void FlushUnusedHandle(const char* filename);
    static void FlushUnusedHandles(bool print_warning);
    static void operator delete(void* memory);
};

NFSMW_CACHED_HANDLE_BODY void AsyncCloseFile(int file_handle)
{
    const int operation = FILESYS_close(file_handle, 100, 0);
    FILESYS_callbackop(operation, AsyncCloseFileCallback);
}

inline void* CachedRealFileHandle::operator new(std::size_t size) { return bOMalloc(bFileSlotPool); }

NFSMW_CACHED_HANDLE_BODY void CachedRealFileHandle::operator delete(void* ptr)
{
    bFree(bFileSlotPool, ptr);
}

NFSMW_CACHED_HANDLE_BODY CachedRealFileHandle::CachedRealFileHandle(const char* filename, int handle, int size)
{
    ++NumInstances;
    NumReferences = 0;
    FileHandle = handle;
    FileSize = size;
    Filename = bAllocateSharedString(filename);
}

NFSMW_CACHED_HANDLE_BODY CachedRealFileHandle::~CachedRealFileHandle()
{
    --NumInstances;
    AsyncCloseFile(FileHandle);
    bFreeSharedString(Filename);
}

NFSMW_CACHED_HANDLE_BODY NFSMW_CACHED_HANDLE_REMOVE_POLICY bool CachedRealFileHandle::RemoveUnusedHandle()
{
    for (bNode* listNode = HandleList.HeadNode.Next; listNode != &HandleList.HeadNode; listNode = listNode->Next)
    {
        CachedRealFileHandle* entry = static_cast<CachedRealFileHandle*>(listNode);
        if (entry->NumReferences == 0)
        {
            entry->Remove();
            delete entry;
            return true;
        }
    }
    return false;
}

#undef NFSMW_CACHED_HANDLE_BODY
#undef NFSMW_CACHED_HANDLE_DTOR_POLICY
#undef NFSMW_CACHED_HANDLE_REMOVE_POLICY

#endif
