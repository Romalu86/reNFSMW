#pragma once
#include "QueuedFile.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"

enum QueuedFileStatus { QWAITING = 0, QREADING = 1, QDONE = 2, QERROR = 3 };

// Descriptive PC-only type name. The 16-byte request parameter member starts
// at +1C; its default constructor completes before the QueuedFile body.
// This type name is provisional, not claimed as an original PC identifier.
struct NativeQueuedFileParams : QueuedFileParams
{
    NativeQueuedFileParams()
    {
        Priority = QueuedFileDefaultPriority;
        BlockSize = 0x07ffffff;
        Compressed = false;
        UncompressedSize = 0;
    }
};

class QueuedFile : public bTNode<QueuedFile>
{
public:
    void* pBuf;                  // PC +08
    const char* Filename;        // +0C
    int FilePos;                // +10
    int NumBytes;               // +14
    int NumRead;                // +18
    NativeQueuedFileParams Params;
    void* CallbackFunction;     // +2C
    int CallbackParam;          // +30
    int CallbackParam2;         // +34
    int CallbackModeUseParam2;  // +38
    int Handle;                 // +3C
    QueuedFileStatus Status;    // +40
    float StartReadTime;        // +44
    QueuedFile(void*, const char*, int, int, void*, int, QueuedFileParams*);
    ~QueuedFile();
    static void* operator new(unsigned int);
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
    void SetStatus(QueuedFileStatus);
    int IsFinishedAllReading();
    void SetCallbackParam2(int param);
    void CallDoneCallback(int status);
    char* GetDebugPrintHeader();
    void BeginRead();
    static void ReadDoneCallback(int param);
    static int SortByPriority(QueuedFile* first, QueuedFile* second);
    static int SortBySeekPosition(QueuedFile* first, QueuedFile* second);
};

extern SlotPool* QueuedFileSlotPool;
extern bTList<QueuedFile> WaitingQueuedFileList;

#ifndef QUEUEDFILE_INLINE_API
#define QUEUEDFILE_INLINE_API inline
#endif

QUEUEDFILE_INLINE_API void QueuedFile::operator delete(void* memory) { bFree(QueuedFileSlotPool, memory); }

QUEUEDFILE_INLINE_API const char* QueuedFile::GetFilename() { return Filename; }

