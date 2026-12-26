#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/EngineLimits.hpp"
#include "../Identifiers/MemoryFlags.hpp"
#include "QueuedFile.hpp"
#include <stdlib.h>
#include "Joylog.hpp"
#include "Timer.hpp"
#include "bFileInternal.hpp"
#include "JoylogInline.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"
#include <string.h>
#include <stdint.h>
#include <stddef.h>

void THREAD_yield(int ticks);
#include "QueuedFileInternal.hpp"

class QueuedFileBundle
{
public:
    char* ReadBuffer;
    int ReadBufferBot;
    int ReadBufferTop;
    int NumBytesQueued;
    short MemoryPoolNumber;
    short NumQueuedFiles;
    QueuedFile* QueuedFiles[10];
    QueuedFileBundle();
    ~QueuedFileBundle();
    static void* operator new(unsigned int size);
    const char* GetFilename();
    bool TestAddQueuedFile(QueuedFile* q);
    static void operator delete(void* memory);
    void BeginRead();
    void ReadCallback(int error_status);
    static void ReadCallbackBridge(int parameter, int error_status);
};

#pragma data_seg(push, ".data$F1")
int QueuedFileDefaultPriority = 5;
#pragma data_seg(pop)
#pragma bss_seg(".bss$327")
int QueuedFileMinPriority;
#pragma bss_seg()
#pragma data_seg(".data$052")
bool QueuedFileJoylogEnabled = true;
#pragma data_seg()
#pragma bss_seg(".bss$330")
SlotPool* QueuedFileSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$333")
int QueuedFileNumReadsInProgress;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W14")
bTList<QueuedFile> WaitingQueuedFileList;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$329")
float QueuedFileDebugTimeStart;
#pragma bss_seg()
float GetDebugRealTime();

#pragma data_seg(push, ".data$F2")
int QueuedFile::CurrentHandle = 1;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$W15")
bTList<QueuedFile> ReadingQueuedFileList;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$100")
int QueuedFileMinPriorityTimeoutCounter;
#pragma bss_seg()
#pragma data_seg(".data$054")
int EnableQueuedFileBundle = 1;
#pragma data_seg()
#pragma bss_seg(".bss$468")
char LastQueuedFilename[100];
#pragma bss_seg()
extern int CarLoaderMemoryPoolNumber;
#pragma bss_seg(".bss$300")
QueuedFile* gPcQueuedFileDecompressionTable[32];
#pragma bss_seg()
#pragma bss_seg(".bss$331")
int gPcQueuedFileDecompressionBottom;
#pragma bss_seg()
#pragma bss_seg(".bss$332")
int gPcQueuedFileDecompressionTop;
#pragma bss_seg()

void ResetQueuedFileDebugTime() { QueuedFileDebugTimeStart=GetDebugRealTime(); }

float GetQueuedFileDebugTime() { return GetDebugRealTime()-QueuedFileDebugTimeStart; }

bool IsQueuedFileJoyloggable(const char* filename)
{
    if (bMatchNameWithWildcard("Sound\\Speech\\CopSpeech*.big", filename) == 0) return true;
    return false;
}

void SetQueuedFileMinPriority(int priority) { QueuedFileMinPriority = priority; }

int QueuedFile::SortByPriority(QueuedFile* before, QueuedFile* after)
{
    return before->Params.Priority >= after->Params.Priority;
}

int QueuedFile::SortBySeekPosition(QueuedFile* before, QueuedFile* after)
{
    return before->FilePos <= after->FilePos;
}

QueuedFileBundle::~QueuedFileBundle() { if (ReadBuffer) bFree(ReadBuffer); }

void QueuedFileBundle::operator delete(void* memory) { bFree(QueuedFileSlotPool, memory); }

void QueuedFileBundle::BeginRead()
{
    int size = ReadBufferTop - ReadBufferBot;
    ReadBuffer = static_cast<char*>(bMalloc(size, (static_cast<unsigned char>(MemoryPoolNumber) & 15) | B_MEMORY_ALIGN_64_FROM_TOP));
    AddQueuedFile(ReadBuffer, QueuedFiles[0]->Filename, ReadBufferBot, size, ReadCallbackBridge,
                  static_cast<int>(reinterpret_cast<uintptr_t>(this)), 0);
    bNode* listNode = WaitingQueuedFileList.RemoveTail();
    WaitingQueuedFileList.AddHead(listNode);
}

void QueuedFileBundle::ReadCallback(int error_status)
{
    for (int i = 0; i < NumQueuedFiles; ++i)
    {
        QueuedFile* file = QueuedFiles[i];
        memcpy(file->pBuf, ReadBuffer + file->FilePos - ReadBufferBot, static_cast<unsigned int>(file->NumBytes));
        if (file->CallbackFunction)
        {
            if (file->CallbackModeUseParam2)
                reinterpret_cast<void (*)(int, int, int)>(file->CallbackFunction)(file->CallbackParam, error_status, file->CallbackParam2);
            else
                reinterpret_cast<void (*)(int, int)>(file->CallbackFunction)(file->CallbackParam, error_status);
        }
        delete file;
    }
}

void QueuedFileBundle::ReadCallbackBridge(int param, int error_status)
{
    QueuedFileBundle* bundle = reinterpret_cast<QueuedFileBundle*>(static_cast<uintptr_t>(param));
    bundle->ReadCallback(error_status);
    delete bundle;
}

void ServiceQueuedFiles()
{
    CheckQueuedFileCallbacks();
    StartQueuedFileReading();
}

bool IsQueuedFileBusy()
{
    return QueuedFileNumReadsInProgress != 0 || WaitingQueuedFileList.HeadNode.Next != &WaitingQueuedFileList.HeadNode;
}

void BlockWhileQueuedFileBusy()
{
    for (;;)
    {
        CheckQueuedFileCallbacks();
        StartQueuedFileReading();
        if (!QueuedFileNumReadsInProgress && WaitingQueuedFileList.HeadNode.Next == &WaitingQueuedFileList.HeadNode) return;
        THREAD_yield(8);
    }
}

void InitQueuedFiles() { QueuedFileSlotPool = bNewSlotPool(72, 200, "QueuedFileSlotPool", 0); }

void CloseQueuedFiles() { if (QueuedFileSlotPool) bDeleteSlotPool(QueuedFileSlotPool); }

int GetQueuedFileSize(const char* filename) { return bFileSize(filename); }

void QueuedFileSetJoylogEnabled(bool enabled) { QueuedFileJoylogEnabled = enabled; }

QueuedFile::QueuedFile(void* buf, const char* filename, int file_pos, int num_bytes,
                       void* callback_function, int callback_param, QueuedFileParams* params)
{
    pBuf = buf;
    FilePos = file_pos;
    NumBytes = num_bytes;
    NumRead = 0;
    if (params)
    {
        Params.Priority = params->Priority;
        Params.BlockSize = params->BlockSize;

        memcpy(&Params.Compressed, &params->Compressed, sizeof(unsigned int));
        Params.UncompressedSize = params->UncompressedSize;
    }
    Filename = bAllocateSharedString(filename);
    CallbackFunction = callback_function;
    CallbackParam = callback_param;
    CallbackParam2 = 0;
    CallbackModeUseParam2 = 0;
    Status = QWAITING;
    Handle = CurrentHandle;
    StartReadTime = 0.0f;
    ++CurrentHandle;
    if (CurrentHandle > 100000)
        CurrentHandle = 1;
    if (Joylog::IsCapturing())
    {
        int filename_length = bStrLen(filename) + 1;
        Joylog::AddData(filename_length, 8, JOYLOG_CHANNEL_QUEUEDFILENAME);
        Joylog::AddData(filename, filename_length, JOYLOG_CHANNEL_QUEUEDFILENAME);
    }
    else if (Joylog::IsReplaying())
    {
        char saved_filename[128];
        int filename_length = Joylog::GetData(8, JOYLOG_CHANNEL_QUEUEDFILENAME);
        Joylog::GetData(saved_filename, filename_length, JOYLOG_CHANNEL_QUEUEDFILENAME);
        if (bStrICmp(saved_filename, filename))
            bBreak();
    }
}

char* QueuedFile::GetDebugPrintHeader()
{
    static char headerText[64];
    bSPrintf(headerText, "%d %s(%d)", RealLoopCounter, Filename, Handle);
    return headerText;
}

void QueuedFile::BeginRead()
{
    StartReadTime = GetQueuedFileDebugTime();
    if (!NumBytes)
    {
        Status = QDONE;
        return;
    }
    bFile* f = bOpen(Filename, 1, 1);
    if (!f)
    {
        Status = QERROR;
        return;
    }
    int num_to_read = NumBytes - NumRead;
    if (num_to_read > Params.BlockSize)
        num_to_read = Params.BlockSize;
    if (FilePos + NumRead + num_to_read > bFileSize(f))
        Status = QERROR;
    else
    {
        Status = QREADING;
        bSeek(f, FilePos + NumRead, 0);
        bReadAsync(f, static_cast<char*>(pBuf) + NumRead, num_to_read,
                   ReadDoneCallback, static_cast<int>(reinterpret_cast<uintptr_t>(this)));
        NumRead += num_to_read;
    }
    bClose(f);
}

void QueuedFile::ReadDoneCallback(int param)
{
    QueuedFile* q = reinterpret_cast<QueuedFile*>(static_cast<uintptr_t>(param));
    if (q->Params.Compressed)
    {
        gPcQueuedFileDecompressionTable[gPcQueuedFileDecompressionTop % 32] = q;
        ++gPcQueuedFileDecompressionTop;
    }
    else
        q->Status = QDONE;
}

void PcDecompressQueuedBlocks(unsigned char* buffer, int unpackedSize, int compressedSize);

void PcServiceQueuedDecompression()
{
    while (gPcQueuedFileDecompressionBottom < gPcQueuedFileDecompressionTop)
    {
        const int slot = gPcQueuedFileDecompressionBottom % 32;
        QueuedFile* file = gPcQueuedFileDecompressionTable[slot];
        bGetTicker();
        PcDecompressQueuedBlocks(static_cast<unsigned char*>(file->pBuf),
                                 file->Params.UncompressedSize, file->NumBytes);
        file->Status = QDONE;
        gPcQueuedFileDecompressionTable[slot] = 0;
        ++gPcQueuedFileDecompressionBottom;
    }
}

bool QueuedFileBundle::TestAddQueuedFile(QueuedFile* q)
{
    if (NumQueuedFiles >= 10)
        return false;
    if (q->GetNumRead())
        return false;
    if (q->Params.Compressed)
        return false;
    if (NumQueuedFiles > 0 && bStrCmp(q->GetFilename(), QueuedFiles[0]->GetFilename()))
        return false;
    int read_buffer_bot = q->GetFilePos() & ~2047;
    int read_buffer_top = q->GetFilePos() + q->GetNumBytes();
    int num_bytes_queued = NumBytesQueued + q->GetNumBytes();
    if (NumQueuedFiles > 0)
    {
        if (read_buffer_bot > ReadBufferBot)
            read_buffer_bot = ReadBufferBot;
        if (read_buffer_top < ReadBufferTop)
            read_buffer_top = ReadBufferTop;
    }
    int read_size = read_buffer_top - read_buffer_bot;
    if (read_size > QUEUED_FILE_MAX_COMBINED_READ_BYTES)
        return false;
    int prev_read_size = ReadBufferTop - ReadBufferBot;
    int gap = read_size - prev_read_size - q->GetNumBytes();
    if (gap > QUEUED_FILE_MAX_READ_GAP_BYTES)
        return false;
    bool not_enough_memory = read_size * 2 > bLargestMalloc(0) - QUEUED_FILE_MEMORY_RESERVE_BYTES;
    int memory_pool = 0;
    if (not_enough_memory && !bStrNICmp(q->GetFilename(), "CARS\\", 5))
    {
        not_enough_memory = read_size > bLargestMalloc(CarLoaderMemoryPoolNumber);
        memory_pool = CarLoaderMemoryPoolNumber;
    }
    bool logged_not_enough_memory = Joylog::AddOrGetData(not_enough_memory, 1,
                                           JOYLOG_CHANNEL_QUEUEDFILE_STATUS) != 0;
    if (logged_not_enough_memory != not_enough_memory)
        not_enough_memory = logged_not_enough_memory;
    if (not_enough_memory)
        return false;
    MemoryPoolNumber = static_cast<short>(memory_pool);
    ReadBufferBot = read_buffer_bot;
    ReadBufferTop = read_buffer_top;
    NumBytesQueued = num_bytes_queued;
    QueuedFiles[NumQueuedFiles] = q;
    ++NumQueuedFiles;
    return true;
}

void CheckQueuedFileCallbacks()
{
    bServiceFileSystem();
    if (!QueuedFileNumReadsInProgress)
        return;
    QueuedFile* q = ReadingQueuedFileList.GetHead();
    QueuedFileStatus status = q->GetStatus();
    if (QueuedFileJoylogEnabled)
    {
        if (Joylog::IsReplaying())
        {
            status = static_cast<QueuedFileStatus>(Joylog::GetData(4, JOYLOG_CHANNEL_QUEUEDFILE_STATUS));
            if (status != QREADING)
                while (q->GetStatus() == QREADING)
                {
                    bThreadYield(8);
                    bServiceFileSystem();
                }
        }
        else
            Joylog::AddData(status, 4, JOYLOG_CHANNEL_QUEUEDFILE_STATUS);
    }
    if (status == QDONE)
    {
        q->Remove();
        --QueuedFileNumReadsInProgress;
        if (q->IsFinishedAllReading())
        {
            q->CallDoneCallback(0);
            delete q;
        }
        else
        {
            q->SetStatus(QWAITING);
            WaitingQueuedFileList.bList::AddTail(q);
        }
    }
    else if (status == QERROR)
    {
        q->Remove();
        --QueuedFileNumReadsInProgress;
        q->CallDoneCallback(1);
        delete q;
    }
}

void StartQueuedFileReading()
{
    while (QueuedFileNumReadsInProgress + gPcQueuedFileDecompressionBottom -
           gPcQueuedFileDecompressionTop < 3)
    {
        if (WaitingQueuedFileList.IsEmpty())
            return;
        WaitingQueuedFileList.Sort(reinterpret_cast<int (*)(bNode*, bNode*)>(QueuedFile::SortByPriority));
        if (QueuedFileNumReadsInProgress > 0 &&
            bStrCmp(WaitingQueuedFileList.GetHead()->GetFilename(), LastQueuedFilename))
            return;
        if (EnableQueuedFileBundle)
        {
            QueuedFileBundle* bundle = new QueuedFileBundle;
            QueuedFile* q = WaitingQueuedFileList.GetHead();
            while (q != WaitingQueuedFileList.EndOfList())
            {
                if (!bundle->TestAddQueuedFile(q))
                    break;
                q = q->GetNext();
            }
            if (bundle->NumQueuedFiles < 2)
                delete bundle;
            else
            {
                bundle->BeginRead();
                for (int n = 0; n < bundle->NumQueuedFiles; ++n)
                    bundle->QueuedFiles[n]->Remove();
            }
        }
        QueuedFile* q = WaitingQueuedFileList.GetHead();
        if (q->GetPriority() < QueuedFileMinPriority)
        {
            if (!QueuedFileNumReadsInProgress && QueuedFileMinPriorityTimeoutCounter++ > 10)
                QueuedFileMinPriority = 0;
            return;
        }
        QueuedFileMinPriorityTimeoutCounter = 0;
        bSafeStrCpy(LastQueuedFilename, q->GetFilename(), 100);
        q->BeginRead();
        q->Remove();
        ReadingQueuedFileList.bList::AddTail(q);
        ++QueuedFileNumReadsInProgress;
    }
}

void AddQueuedFile(void* buf, const char* filename, int file_pos, int num_bytes,
                   void (*callback)(int, int), int callback_param, QueuedFileParams* params)
{
    if (!IsQueuedFileJoyloggable(filename))
    {
        bFile* f = bOpen(filename, 1, 1);
        if (f)
        {
            bSeek(f, file_pos, 0);

            void* const speechCallback = reinterpret_cast<void*>(callback);
            bReadAsync(f, buf, num_bytes, reinterpret_cast<void (*)(int)>(speechCallback), callback_param);
            bClose(f);
        }
    }
    else
    {
        QueuedFile* q = new QueuedFile(buf, filename, file_pos, num_bytes,
                                      reinterpret_cast<void*>(callback), callback_param, params);
        WaitingQueuedFileList.bList::AddTail(q);
    }
}

void AddQueuedFile2(void* buf, const char* filename, int file_pos, int num_bytes,
                    void (*callback)(int, int, int), int callback_param, int callback_param2,
                    QueuedFileParams* params)
{
    QueuedFile* q = new QueuedFile(buf, filename, file_pos, num_bytes,
                                  reinterpret_cast<void*>(callback), callback_param, params);
    q->SetCallbackParam2(callback_param2);
    WaitingQueuedFileList.bList::AddTail(q);
}

void* QueuedFile::operator new(unsigned int size)
{
    return bOMalloc(QueuedFileSlotPool);
}

void* QueuedFileBundle::operator new(unsigned int size)
{
    return bOMalloc(QueuedFileSlotPool);
}

QueuedFileBundle::QueuedFileBundle()
{
    ReadBuffer = 0;
    ReadBufferBot = 0;
    ReadBufferTop = 0;
    NumBytesQueued = 0;
    NumQueuedFiles = 0;
    MemoryPoolNumber = 0;
}

void QueuedFile::SetCallbackParam2(int param)
{
    CallbackParam2 = param;
    CallbackModeUseParam2 = 1;
}

void QueuedFile::CallDoneCallback(int status)
{
    if (CallbackFunction)
    {
        if (CallbackModeUseParam2)
            reinterpret_cast<void (*)(int, int, int)>(CallbackFunction)(CallbackParam, status, CallbackParam2);
        else
            reinterpret_cast<void (*)(int, int)>(CallbackFunction)(CallbackParam, status);
    }
}

int QueuedFile::GetHandle() { return Handle; }

int QueuedFile::GetFilePos() { return FilePos; }
int QueuedFile::GetNumBytes() { return NumBytes; }
int QueuedFile::GetNumRead() { return NumRead; }
void* QueuedFile::GetBuffer() { return pBuf; }
float QueuedFile::GetStartReadTime() { return StartReadTime; }
int QueuedFile::GetPriority() { return Params.Priority; }
QueuedFileStatus QueuedFile::GetStatus() { return Status; }
void QueuedFile::SetStatus(QueuedFileStatus status) { Status = status; }
int QueuedFile::IsFinishedAllReading() { return NumRead == NumBytes; }
unsigned int QueuedFile::CalculateChecksum()
{
    return bCalculateCrc32(pBuf, NumBytes, QUEUED_FILE_INITIAL_CRC);
}
void* QueuedFile::GetCallback() { return CallbackFunction; }
const char* QueuedFileBundle::GetFilename() { return QueuedFiles[0]->GetFilename(); }

int PcGetQueuedDecompressionCount()
{
    return static_cast<int>(static_cast<unsigned int>(gPcQueuedFileDecompressionTop) -
                            static_cast<unsigned int>(gPcQueuedFileDecompressionBottom));
}
