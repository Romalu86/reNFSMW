#pragma once
#include "../Identifiers/EngineLimits.hpp"
#include "QueuedFile.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"

enum QueuedFileStatus { QWAITING = 0, QREADING = 1, QDONE = 2, QERROR = 3 };

struct NativeQueuedFileParams : QueuedFileParams
{
    NativeQueuedFileParams()
    {
        Priority = QueuedFileDefaultPriority;
        BlockSize = QUEUED_FILE_DEFAULT_BLOCK_SIZE;
        Compressed = false;
        UncompressedSize = 0;
    }
};

class QueuedFile : public bTNode<QueuedFile>
{
public:
    void* pBuf;
    const char* Filename;
    int FilePos;
    int NumBytes;
    int NumRead;
    NativeQueuedFileParams Params;
    void* CallbackFunction;
    int CallbackParam;
    int CallbackParam2;
    int CallbackModeUseParam2;
    int Handle;
    QueuedFileStatus Status;
    float StartReadTime;
    QueuedFile(void* buf, const char* filename, int file_pos, int num_bytes, void* callback_function, int callback_param, QueuedFileParams* params);
    ~QueuedFile();
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
    static int CurrentHandle;
    int GetHandle();
    void* GetBuffer();
    float GetStartReadTime();
    unsigned int CalculateChecksum();
    void* GetCallback();
    const char* GetFilename();
    int GetFilePos();
    int GetNumBytes();
    int GetNumRead();
    int GetPriority();
    QueuedFileStatus GetStatus();
    void SetStatus(QueuedFileStatus status);
    int IsFinishedAllReading();
    void SetCallbackParam2(int param);
    void CallDoneCallback(int status);
    char* GetDebugPrintHeader();
    void BeginRead();
    static void ReadDoneCallback(int param);
    static int SortByPriority(QueuedFile* before, QueuedFile* after);
    static int SortBySeekPosition(QueuedFile* before, QueuedFile* after);
};

extern SlotPool* QueuedFileSlotPool;
extern bTList<QueuedFile> WaitingQueuedFileList;

#ifndef QUEUEDFILE_INLINE_API
#define QUEUEDFILE_INLINE_API inline
#endif

QUEUEDFILE_INLINE_API void QueuedFile::operator delete(void* memory) { bFree(QueuedFileSlotPool, memory); }

QUEUEDFILE_INLINE_API const char* QueuedFile::GetFilename() { return Filename; }
