#pragma once
#include "bFile.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"

class CachedRealFileHandle;
class bFileCallbackEntry;
extern SlotPool* bFileSlotPool;
void bFree(SlotPool* pool, void* memory);
void SYNCTASK_run();
void THREAD_yield(int ticks);

#ifndef BFILE_INLINE_API
#define BFILE_INLINE_API inline
#endif

// One class definition and the complete original file API wrappers, shared
// by the file implementation and the queued-file implementation.
class bFile : public bTNode<bFile>
{
public:
    bFileOpenMode OpenMode;
    int FileSize;
    int Position;
    int FileHandle;
    CachedRealFileHandle* pCachedRealFileHandle;
    int CloseAfterCallbacks;
    int NumPendingCallbacks;
    const char* Filename;
    int WriteBufferPos;
    int WriteBufferNumBytes;
    int WriteBufferSize;
    unsigned char* WriteBuffer;
    static int TotalNumPendingCallbacks;
    static bTList<bFileCallbackEntry> PendingCallbackList;
    static bTList<bFileCallbackEntry> CompletedCallbackList;
    bFile(const char* filename, bFileOpenMode mode);
    ~bFile();
    static void* operator new(std::size_t);
    static void operator delete(void* memory);
    void OpenLowLevel();
    bool IsOpen();
    const char* GetFilename();
    int GetFileSize();
    int GetPosition();
    int GetNumPendingCallbacks();
    void SetCloseAfterCallbacks();
    static int GetTotalNumPendingCallbacks();
    void PcCacheReadHandle();
    void Seek(int position, int mode);
    void ReadAsync(void* buffer, int bytes, void (*callback)(int), int parameter);
    void FlushWriteBuffer();
    void Write(const void* buffer, int bytes);
    static void CallbackFunctionOpen(int operation, int status, void* parameter);
    static void CallbackFunctionRead(int operation, int status, void* parameter);
    static void HandleCompletedCallbacks();
};

BFILE_INLINE_API void bFile::operator delete(void* ptr)
{
    bFree(bFileSlotPool, ptr);
}

BFILE_INLINE_API void bThreadYield(int a)
{
    THREAD_yield(a);
}

BFILE_INLINE_API void bClose(bFile* f)
{
    if (f)
    {
        if (f->NumPendingCallbacks > 0)
            f->CloseAfterCallbacks = 1;
        else
            delete f;
    }
}

BFILE_INLINE_API int bFileSize(bFile* file)
{
    if (file && file->FileSize >= 0)
        return file->FileSize;
    return 0;
}

BFILE_INLINE_API void bSeek(bFile* file, int position, int mode)
{
    if (file)
    {
        switch (mode)
        {
        case 0: file->Position = position; break;
        case 1: file->Position = file->FileSize - position; break;
        case 2: file->Position += position; break;
        }
    }
}

BFILE_INLINE_API void bReadAsync(bFile* file, void* buffer, int bytes, void (*callback)(int), int parameter)
{
    if (file && file->FileSize >= 0)
        file->ReadAsync(buffer, bytes, callback, parameter);
}

BFILE_INLINE_API void bServiceFileSystem()
{
    if (bFile::TotalNumPendingCallbacks)
    {
        SYNCTASK_run();
        bFile::HandleCompletedCallbacks();
    }
}
