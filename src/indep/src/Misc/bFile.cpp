#include "bFile.hpp"
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/file.h"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include <windows.h>
#include <cstddef>
#include <cstdarg>
#include <cstring>
#include <new>
#include <cstdlib>

// Real original dependencies. These declarations do not supply implementations.
void SYNCTASK_run();
void THREAD_yield(int ticks);
struct THREAD;
bool THREAD_iscurrent(THREAD* thread);
void bFree(SlotPool* pool, void* memory);

struct MemoryFileEntry
{
    unsigned int Hash;
    int Offset;
    int FileSize;
    int MemorySize;
    unsigned char* Data;
};
class MemoryFile : public bTNode<MemoryFile>
{
public:
    unsigned char padding_08[4];
    int NumFileEntries;
    MemoryFileEntry FileEntries[1];
};

#include "CachedRealFileHandle.hpp"

class bFileCallbackEntry;
#include "bFileInternal.hpp"

class bFileCallbackEntry : public bTNode<bFileCallbackEntry>
{
public:
    bFile* File;
    void* Buf;
    int Position;
    int NumBytes;
    void (*Callback)(int);
    int CallbackParam;
    int FileHandleToClose;
    bFileCallbackEntry(bFile*, void*, int, int, void (*)(int), int);
    static void* operator new(std::size_t);
    static void operator delete(void* memory);
};

#pragma bss_seg(".bss$335")
SlotPool* bFileSlotPool; // PC 00925914
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W16")
bTList<MemoryFile> MemoryFileList;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$336")
int CachedRealFileHandle::NumInstances;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W17")
bTList<CachedRealFileHandle> CachedRealFileHandle::HandleList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$Z15")
bTList<bFile> bFileList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W18")
int bFileNumInstances;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$340")
int bFile::TotalNumPendingCallbacks;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$FP1")
bTList<bFileCallbackEntry> bFile::PendingCallbackList;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W19")
bTList<bFileCallbackEntry> bFile::CompletedCallbackList;
#pragma bss_seg(pop)
// Original RealSystem::Mutex bFileMutex, native009257BC. Its28-byte
// SDK storage includes the live prefix and Windows critical-section payload.
RealSystem::Mutex bFileMutex;

// PC 0064CF90..0064CF97. PS2 bFileGetDebugTime__Fv.
float bFileGetDebugTime() { return 0.0f; }

// PC 0064CFA0..0064CFB3. PS2 bFileGetDeltaDebugTime__Fv.
float bFileGetDeltaDebugTime()
{
    static float last_debug_time=0.0f; // PC 00925F38; original local 0x013143D4.
    float previous=last_debug_time;
    last_debug_time=0.0f;
    return -previous;
}

// PC 0064CEF0..0064CEF5. PS2 bSyncTaskRun__Fv.
void bSyncTaskRun()
{
    SYNCTASK_run();
}

// PC 0064CF00..0064CF05. PS2 bThreadYield__Fi.


// PC 0064CF10..0064CF1B. PS2 bIsMainThread__Fv.
bool bIsMainThread()
{
    return THREAD_iscurrent(0);
}

// PC 0064CF20..0064CF81. PS2 bFileGetFilenameHash__FPCc.
unsigned int bFileGetFilenameHash(const char* filename)
{
    char normalized[160];
    int length = bStrLen(filename);
    int i = 0;
    while (i < length)
    {
        char c = filename[i];
        if (c >= 'a' && c <= 'z')
            c &= 0x5F;
        if (c == '/')
            c = '\\';
        normalized[i++] = c;
    }
    normalized[i] = 0;
    return bStringHash(normalized);
}

// PC 0064CFF0..0064D00C. PS2 GetRealFileOpenFlags__F13bFileOpenMode.
int GetRealFileOpenFlags(bFileOpenMode open_mode)
{
    if (open_mode == BOPEN_MODE_READONLY) return open_mode;
    if (open_mode == BOPEN_MODE_WRITE) return open_mode;
    if (open_mode == BOPEN_MODE_APPEND) return open_mode;
    return 1;
}

// PC 0065AA00..0065AA3B. PS2 AddMemoryFile__FPv.
void AddMemoryFile(void* pmemory_file)
{
    MemoryFile* file = static_cast<MemoryFile*>(pmemory_file);
    bNode* tail = MemoryFileList.HeadNode.Prev;
    tail->Next = file;
    MemoryFileList.HeadNode.Prev = file;
    file->Prev = tail;
    file->Next = &MemoryFileList.HeadNode;
    for (int i = 0; i < file->NumFileEntries; ++i)
        file->FileEntries[i].Data = static_cast<unsigned char*>(pmemory_file) + file->FileEntries[i].Offset;
}

// PC 0065AA40..0065AA4F. PS2 RemoveMemoryFile__FPv.
void RemoveMemoryFile(void* memory)
{
    MemoryFile* file = static_cast<MemoryFile*>(memory);
    file->Remove();
}

// PC 0065AA50..0065AA9B. PS2 FindMemoryFileEntry__FPCc.
MemoryFileEntry* FindMemoryFileEntry(const char* filename)
{
    unsigned int hash = bFileGetFilenameHash(filename);
    for (bNode* node = MemoryFileList.HeadNode.Next; node != &MemoryFileList.HeadNode; node = node->Next)
    {
        MemoryFile* file = static_cast<MemoryFile*>(node);
        const int count = file->NumFileEntries;
        for (int i = 0; i < count; ++i)
        {
            MemoryFileEntry* entry = &file->FileEntries[i];
            if (entry->Hash == hash) return entry;
        }
    }
    return 0;
}

// PC 0064D060..0064D06C. PS2 AsyncCloseFileCallback__FiiPv.
void AsyncCloseFileCallback(int operation, int, void*)
{
    FILESYS_completeop(operation);
}

inline void* bFileCallbackEntry::operator new(std::size_t) { return bOMalloc(bFileSlotPool); }

// PC 0065AB60..0065ABB9. PS2 FindHandle__20CachedRealFileHandlePCc.
CachedRealFileHandle* CachedRealFileHandle::FindHandle(const char* filename)
{
    for (bNode* node = HandleList.HeadNode.Next; node != &HandleList.HeadNode; node = node->Next)
    {
        CachedRealFileHandle* entry = static_cast<CachedRealFileHandle*>(node);
        if (bStrCmp(entry->Filename, filename) == 0)
        {
            entry->Remove();
            bNode* tail = HandleList.HeadNode.Prev;
            tail->Next = entry;
            HandleList.HeadNode.Prev = entry;
            entry->Prev = tail;
            entry->Next = &HandleList.HeadNode;
            return entry;
        }
    }
    return 0;
}

// PC 0065ABF0..0065AC27. PS2 FlushUnusedHandle__20CachedRealFileHandlePCc.
void CachedRealFileHandle::FlushUnusedHandle(const char* filename)
{
    CachedRealFileHandle* entry = FindHandle(filename);
    if (entry)
    {
        entry->Remove();
        delete entry;
    }
}

// PC 0065D860..0065D8A5. PS2 FlushUnusedHandles__20CachedRealFileHandleb.
void CachedRealFileHandle::FlushUnusedHandles(bool)
{
    while (RemoveUnusedHandle()) {}
}
#pragma optimize("", on)


// PC 0065D8B0..0065D8B9. PS2 bFileFlushCachedFiles__Fv.
void bFileFlushCachedFiles()
{
    CachedRealFileHandle::FlushUnusedHandles(false);
}

// PC 0065AC30..0065AC67. PS2 bFileFlushCacheFile__FPCc.
void bFileFlushCacheFile(const char* filename)
{
    CachedRealFileHandle* entry = CachedRealFileHandle::FindHandle(filename);
    if (entry)
    {
        entry->Remove();
        delete entry;
    }
}

void* bFile::operator new(std::size_t)
{
    return bOMalloc(bFileSlotPool);
}

// PC 0064D550..0064D565. PS2 __dl__5bFilePv.


// PC 0064D040..0064D055. PS2 __dl__18bFileCallbackEntryPv.
void bFileCallbackEntry::operator delete(void* ptr)
{
    bFree(bFileSlotPool, ptr);
}

// PC 0064D780..0064D7B5. PS2 Seek__5bFileii.
void bFile::Seek(int pos, int mode)
{
    switch (mode)
    {
    case 0: Position = pos; break;
    case 1: Position = FileSize - pos; break;
    case 2: Position += pos; break;
    }
}

// PC 0064D7C0..0064D7F0. PS2 FlushWriteBuffer__5bFile.
void bFile::FlushWriteBuffer()
{
    if (WriteBufferNumBytes)
    {
        FILESYS_writesync(FileHandle, WriteBufferPos, WriteBuffer, WriteBufferNumBytes, 100);
        WriteBufferNumBytes = 0;
        WriteBufferPos = Position;
    }
}

// PC 0064D7F0..0064D8BB. PS2 Write__5bFilePCvi.
void bFile::Write(const void* buf, int num_bytes)
{
    if (WriteBufferPos + WriteBufferNumBytes != Position && WriteBufferNumBytes)
    {
        FILESYS_writesync(FileHandle, WriteBufferPos, WriteBuffer, WriteBufferNumBytes, 100);
        WriteBufferNumBytes = 0;
        WriteBufferPos = Position;
    }
    if (WriteBufferNumBytes + num_bytes > WriteBufferSize && WriteBufferNumBytes)
    {
        FILESYS_writesync(FileHandle, WriteBufferPos, WriteBuffer, WriteBufferNumBytes, 100);
        WriteBufferNumBytes = 0;
        WriteBufferPos = Position;
    }
    if (num_bytes > WriteBufferSize)
        FILESYS_writesync(FileHandle, Position, const_cast<void*>(buf), num_bytes, 100);
    else
    {
        if (!WriteBufferNumBytes)
            WriteBufferPos = Position;
        std::memcpy(WriteBuffer + WriteBufferNumBytes, buf, num_bytes);
        WriteBufferNumBytes += num_bytes;
    }
    Position += num_bytes;
    if (Position > FileSize)
        FileSize = Position;
}

// PC 0065AD80..0065AE1C. PS2 _$_5bFile.
bFile::~bFile()
{
    if (WriteBuffer)
    {
        if (WriteBufferNumBytes)
        {
            FILESYS_writesync(FileHandle, WriteBufferPos, WriteBuffer, WriteBufferNumBytes, 100);
            WriteBufferNumBytes = 0;
            WriteBufferPos = Position;
        }
        bFree(WriteBuffer);
        WriteBuffer = 0;
    }
    bNode::Remove();
    --bFileNumInstances;
    if (FileSize >= 0)
    {
        if (pCachedRealFileHandle)
            --pCachedRealFileHandle->NumReferences;
        else if (FileHandle)
            AsyncCloseFile(FileHandle);
        FileSize = -1;
    }
    bFreeSharedString(Filename);
}

// PC 0065AED0..0065AF01. PS2 bClose__FP5bFile.


// PC 0064D8F0..0064D902. PS2 bFileSize__FP5bFile.


// PC 0064D910..0064D926. PS2 bFilePosition__FP5bFile.
int bFilePosition(bFile* f)
{
    if (f && f->FileSize >= 0)
        return f->Position;
    return 0;
}

// PC 0064D930..0064D950. PS2 bGetFilename__FP5bFilePci.
void bGetFilename(bFile* f, char* filename, int max_size)
{
    if (f)
        bStrNCpy(filename, f->Filename, max_size - 1);
}

// PC 0064D950..0064D987. PS2 bSeek__FP5bFileii.


// PC 0064D990..0064D9A4. PS2 bWrite__FP5bFilePCvi.
void bWrite(bFile* f, const void* buf, int numbytes)
{
    f->Write(buf, numbytes);
}

// PC 0064D8C0..0064D8EC. PS2 bInitFileSystem__Fv.
void bInitFileSystem()
{
    if (!bFileSlotPool)
    {
        bFileMutex.Create();
        bFileSlotPool = bNewSlotPool(64, 68, "bFile System", 0);
    }
}

// PC00661210..0066127A; original bCloseFileSystem__Fv.


// PC 0065F680..0065F73B. PS2 bOpen__FPCcii.
bFile* bOpen(const char* filename, int mode, int)
{
    if (!bFileSlotPool)
    {
        bFileMutex.Create();
        bFileSlotPool = bNewSlotPool(64, 68, "bFile System", 0);
    }
    bFile* file = new bFile(filename, static_cast<bFileOpenMode>(mode));
    if (file->FileSize < 0)
    {
        delete file;
        return 0;
    }
    return file;
}


// PC 0065F740..0065F79C. PS2 bFileSize__FPCc.
int bFileSize(const char* filename)
{
    bFile* file = bOpen(filename, 1, 1);
    if (file)
    {
        int result = bFileSize(file);
        bClose(file);
        return result;
    }
    return -1;
}

// PC 0065F7A0..0065F7F6. PS2 bFileExists__FPCc.
int bFileExists(const char* filename)
{
    bGetTicker();
    bFile* file=bOpen(filename,1,0);
    if (file) {
        int size=file->FileSize;
        if (file->NumPendingCallbacks>0) file->CloseAfterCallbacks=1;
        else delete file;
        return static_cast<int>(static_cast<unsigned int>(size)+1u);
    }
    return 0;
}

// PC 0065F800..0065F829. PS2 bReadAsync__FP5bFilePviPFi_vi.


// PC 0065F830..0065F860. PS2 bRead__FP5bFilePvi.
void bRead(bFile* f, void* buf, int numbytes)
{
    if (f && f->FileSize >= 0)
        f->ReadAsync(buf, numbytes, 0, 0);
    bWaitUntilAsyncDone(f);
}

// PC 0065F940..0065F991. PS2 bWriteToFile__FPCcPvi.
void bWriteToFile(const char* filename, void* buf, int num_bytes)
{
    bFile* file = bOpen(filename, 6, 1);
    if (file)
    {
        file->Write(buf, num_bytes);
        if (file->NumPendingCallbacks > 0)
            file->CloseAfterCallbacks = 1;
        else
            delete file;
    }
}

// PC 0065F9A0..0065F9F1. PS2 bAppendToFile__FPCcPvi.
void bAppendToFile(const char* filename, void* buf, int num_bytes)
{
    bFile* file = bOpen(filename, 2, 1);
    if (file)
    {
        file->Write(buf, num_bytes);
        if (file->NumPendingCallbacks > 0)
            file->CloseAfterCallbacks = 1;
        else
            delete file;
    }
}

// PC 0065E930..0065EA16. PS2 HandleCompletedCallbacks__5bFile.
void bFile::HandleCompletedCallbacks()
{
    bFileMutex.Lock();
    while (!CompletedCallbackList.IsEmpty())
    {
        bFileCallbackEntry* entry = static_cast<bFileCallbackEntry*>(CompletedCallbackList.GetHead()->Remove());
        bFile* file = entry->File;
        --file->NumPendingCallbacks;
        --TotalNumPendingCallbacks;
        // This cache block is inline in this PC body; there is no 65E720 call.
        if (file->FileHandle && !file->pCachedRealFileHandle && file->OpenMode == BOPEN_MODE_READONLY)
        {
            CachedRealFileHandle* handle = CachedRealFileHandle::AddHandle(file->Filename, file->FileHandle, file->FileSize);
            ++handle->NumReferences;
            file->pCachedRealFileHandle = handle;
        }
        bool close = false;
        if (file->CloseAfterCallbacks && file->NumPendingCallbacks == 0)
            close = true;
        if (entry->Callback)
        {
            bFileMutex.Unlock();
            entry->Callback(entry->CallbackParam);
            bFileMutex.Lock();
        }
        bFree(bFileSlotPool, entry);
        if (close)
            delete file;
    }
    bFileMutex.Unlock();
}

// PC 0065EA20..0065EA34. PS2 bServiceFileSystem__Fv.


// PC 0065EA40..0065EA76. PS2 bIsAsyncDone__FP5bFile.
int bIsAsyncDone(bFile* f)
{
    if (bFile::TotalNumPendingCallbacks)
    {
        SYNCTASK_run();
        bFile::HandleCompletedCallbacks();
    }
    return f ? f->NumPendingCallbacks == 0 : bFile::TotalNumPendingCallbacks == 0;
}

// PC 0065F640..0065F680. PS2 bWaitUntilAsyncDone__FP5bFile.
void bWaitUntilAsyncDone(bFile* f)
{
    while (!bIsAsyncDone(f))
        THREAD_yield(8);
}

void bCloseFileSystem()
{
    if (bFileSlotPool)
    {
        while (!bIsAsyncDone(0))
            THREAD_yield(8);
        CachedRealFileHandle::FlushUnusedHandles(true);
        bDeleteSlotPool(bFileSlotPool);
        bFileSlotPool = 0;
        bFileMutex.Destroy();
    }
}

// PC 0065F860..0065F93F. PS2 bGetFile__FPCcPii.
void* bGetFile(const char* filename, int* size, int allocation_params)
{
    bFile* file = bOpen(filename, 1, 1);
    if (!file)
        return 0;
    if (size)
        *size = bFileSize(file);
    int alignment = (allocation_params >> 6) & 0x1FFC;
    if (alignment == 0 || alignment == 16)
        allocation_params |= 0x2000;
    void* memory = bMalloc(bFileSize(file), allocation_params);
    bReadAsync(file, memory, bFileSize(file), 0, 0);
    while (!bIsAsyncDone(file))
        THREAD_yield(8);
    bClose(file);
    return memory;
}

// PC 0065AF10..0065AF68. PS2 bFPrintf__FP5bFilePCce.
int bFPrintf(bFile* file, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    if (!file)
    {
        int result = bVPrintf(format, arguments);
        va_end(arguments);
        return result;
    }
    char* buffer = static_cast<char*>(std::malloc(8192));
    int bytes = bVSPrintf(buffer, format, arguments);
    va_end(arguments);
    file->Write(buffer, bytes);
    std::free(buffer);
    return bytes;
}

#include "../../libs/realcore/6.24.00/include/common/realcore/file/driver.h"

struct bFileDirectoryEntry
{
    unsigned int Hash;
    int FileNumber;
    int LocalSectorOffset;
    int TotalSectorOffset;
    int Size;
    unsigned int Checksum;
};
class OpenDisculatorFile
{
public:
    const char* filename;
    int nameHash;
    int giantFileNum;
    int localSectorOffset;
    int totalSectorOffset;
    unsigned char UnusedAlignment[4];
    unsigned long long size;
    unsigned long long seekPos;
    OpenDisculatorFile(bFileDirectoryEntry&, const char*);
    ~OpenDisculatorFile();
    static void* operator new(std::size_t);
    static void operator delete(void* memory);
};
class DisculatorDriver : public RealFile::DeviceDriver
{
public:
    bFileDirectoryEntry* pDirectoryEntryTable;
    int NumDirectoryEntries;
    char GiantDataFileName[30][64];
    int GiantDataFileHandle[30];
    int CurrentSector;
    int TotalDeltaSector;
    static DisculatorDriver* sDisculatorDriver;
    DisculatorDriver();
    ~DisculatorDriver() ;
    static void* operator new(std::size_t size) { return std::malloc(size); }
    static void operator delete(void* pointer) { std::free(pointer); }
    bool Init() ;
    void Restore() ;
    int Open(const char* filename, int flags, int* subhandle) ;
    void Close(int handle) ;
    int Read(int handle, void* buffer, unsigned int bytes, RealFile::DeviceDriver* driver, int subhandle) ;
    int Write(int, const void*, unsigned int, RealFile::DeviceDriver*, int) ;
    unsigned long long Seek(int handle, unsigned long long position, int mode, RealFile::DeviceDriver* driver, int subhandle) ;
    unsigned long long Getsize(int handle) ;
    unsigned long long QueryLocation(int handle) ;
    bool Remove(const char*) ;
    unsigned long long Getspace() ;
    static DisculatorDriver* Get();
    static DisculatorDriver* Create(const char* directoryFilename, const char* giantDataFilename);
    const char* GetDirectoryFileOffset(int* offset, const char* filename);
    bool LoadGiantFiles(const char* directoryFilename, const char* giantDataFilename);
    bFileDirectoryEntry* FindDirectoryEntry(const char* filename);
    char* GetGiantDataFileName(int fileNumber);
};
#pragma bss_seg(".bss$337")
SlotPool* OpenDisculatorFileSlotPool; // PC 0092591C; original string 008A8A64
#pragma bss_seg()
#pragma bss_seg(".bss$338")
DisculatorDriver* DisculatorDriver::sDisculatorDriver;
#pragma bss_seg()

// PC 0064D160..0064D16A. PS2 _$_18OpenDisculatorFile.
OpenDisculatorFile::~OpenDisculatorFile()
{
    bFreeSharedString(filename);
}

// PC 0064D180..0064D195. PS2 __dl__18OpenDisculatorFilePv.
inline void* OpenDisculatorFile::operator new(std::size_t)
{
    return bOMalloc(OpenDisculatorFileSlotPool);
}

void OpenDisculatorFile::operator delete(void* ptr)
{
    bFree(OpenDisculatorFileSlotPool, ptr);
}

// PC 0064D1A0..0064D1B7. PS2 __16DisculatorDriver.
DisculatorDriver::DisculatorDriver() : RealFile::DeviceDriver("discu:")
{
}

// PC 0065AC90..0065AC97. PS2 _$_16DisculatorDriver.
DisculatorDriver::~DisculatorDriver()
{
}

// PC 0064D200..0064D233. PS2 Init__16DisculatorDriver.
bool DisculatorDriver::Init()
{
    OpenDisculatorFileSlotPool = bNewSlotPool(40, 68, "OpenDisculatorFileSlotPool", 0);
    CurrentSector = 0;
    TotalDeltaSector = 0;
    return true;
}

// PC 0064D240..0064D241. PS2 Restore__16DisculatorDriver.
void DisculatorDriver::Restore()
{
}

// PC 0064D1C0..0064D1C5. PS2 Remove__16DisculatorDriverPCc.
bool DisculatorDriver::Remove(const char*)
{
    return false;
}

// PC 0064D1D0..0064D1D5. PS2 Getspace__16DisculatorDriver.
unsigned long long DisculatorDriver::Getspace()
{
    return 0;
}

// PC 0064D1E0..0064D1EE. PS2 GetGiantDataFileName__16DisculatorDriveri.
char* DisculatorDriver::GetGiantDataFileName(int file_number)
{
    return GiantDataFileName[file_number];
}

// PC 0064D1F0..0064D1F6. PS2 Get__16DisculatorDriver.
DisculatorDriver* DisculatorDriver::Get()
{
    return sDisculatorDriver;
}

// PC 0065ACA0..0065AD4F. PS2 Open__16DisculatorDriverPCciPi.
int DisculatorDriver::Open(const char* filename, int, int* subhandle)
{
    if (bStrNCmp(filename, "discu:", 6) == 0)
        filename += 6;
    while (*filename == '\\' || *filename == '/')
        ++filename;
    bFileDirectoryEntry* directoryEntry = FindDirectoryEntry(filename);
    if (!directoryEntry || GiantDataFileHandle[directoryEntry->FileNumber] == -1)
        return -1;
    OpenDisculatorFile* file = new OpenDisculatorFile(*directoryEntry, filename);
    *subhandle = GiantDataFileHandle[directoryEntry->FileNumber];
    return reinterpret_cast<int>(file);
}

// PC 0065AD50..0065AD75. PS2 Close__16DisculatorDriveri.
void DisculatorDriver::Close(int h)
{
    OpenDisculatorFile* file = reinterpret_cast<OpenDisculatorFile*>(h);
    if (file)
    {
        bFreeSharedString(file->filename);
        bFree(OpenDisculatorFileSlotPool, file);
    }
}

// PC 0064D280..0064D34A. PS2 Read__16DisculatorDriveriPvUiPQ28RealFile12DeviceDriveri.
int DisculatorDriver::Read(int h, void* buf, unsigned int bufsize, RealFile::DeviceDriver* ddParent, int ddFileHandle)
{
    OpenDisculatorFile* file = reinterpret_cast<OpenDisculatorFile*>(h);
    if (static_cast<unsigned long long>(bufsize) > file->size - file->seekPos)
        bufsize = static_cast<unsigned int>(file->size - file->seekPos);
    int baseSector = file->totalSectorOffset;
    int endSector = ((file->seekPos + bufsize) >> 11) + baseSector;
    int delta = (file->seekPos >> 11) + baseSector - CurrentSector;
    TotalDeltaSector += delta < 0 ? -delta : delta;
    CurrentSector = endSector;
    // The local sector offset is shifted as signed 32-bit and sign-extended.
    long long offset = static_cast<int>(static_cast<unsigned int>(file->localSectorOffset) << 11);
    ddParent->Seek(ddFileHandle, file->seekPos + offset, 0, 0, 0);
    int result = ddParent->Read(ddFileHandle, buf, bufsize, 0, 0);
    file->seekPos += static_cast<long long>(result);
    return result;
}

// PC 0064D350..0064D355. PS2 Write__16DisculatorDriveriPCvUiPQ28RealFile12DeviceDriveri.
int DisculatorDriver::Write(int, const void*, unsigned int, RealFile::DeviceDriver*, int)
{
    return 0;
}

// PC 0064D360..0064D387. PS2 Seek__16DisculatorDriveriUliPQ28RealFile12DeviceDriveri.
unsigned long long DisculatorDriver::Seek(int handle, unsigned long long position, int, RealFile::DeviceDriver*, int)
{
    OpenDisculatorFile* file = reinterpret_cast<OpenDisculatorFile*>(handle);
    if (position <= file->size)
        file->seekPos = position;
    return file->seekPos;
}

// PC 0064D390..0064D39D. PS2 Getsize__16DisculatorDriveri.
unsigned long long DisculatorDriver::Getsize(int handle)
{
    return reinterpret_cast<OpenDisculatorFile*>(handle)->size;
}

// PC 0064D3A0..0064D3AD. PS2 QueryLocation__16DisculatorDriveri.
unsigned long long DisculatorDriver::QueryLocation(int handle)
{
    return reinterpret_cast<OpenDisculatorFile*>(handle)->seekPos;
}

// PC 0064D3B0..0064D483. PS2 FindDirectoryEntry__16DisculatorDriverPCc.
bFileDirectoryEntry* DisculatorDriver::FindDirectoryEntry(const char* filename)
{
    if (!NumDirectoryEntries)
        return 0;
    unsigned int hash = bFileGetFilenameHash(filename);
    int high = NumDirectoryEntries;
    int match = -1;
    if (high)
    {
        int low = 0;
        while (low <= high)
        {
            int middle = (low + high) >> 1;
            unsigned int key = pDirectoryEntryTable[middle].Hash;
            if (key == hash && (middle == 0 || pDirectoryEntryTable[middle - 1].Hash != hash))
            {
                match = middle;
                break;
            }
            if (key >= hash)
                high = middle - 1;
            else
                low = middle + 1;
        }
    }
    if (match < 0)
        return 0;
    int best = match;
    int closest = 0x7FFFFFFF;
    while (pDirectoryEntryTable[match].Hash == hash)
    {
        int distance = pDirectoryEntryTable[match].TotalSectorOffset - CurrentSector;
        if (distance < 0)
            distance = -distance;
        if (distance < closest)
        {
            closest = distance;
            best = match;
        }
        ++match;
    }
    return &pDirectoryEntryTable[best];
}

// PC 0064D490..0064D4CD. PS2 GetDirectoryFileOffset__16DisculatorDriverPiPCc.
const char* DisculatorDriver::GetDirectoryFileOffset(int* poffset, const char* filename)
{
    *poffset = 0;
    bFileDirectoryEntry* entry = FindDirectoryEntry(filename);
    if (entry)
    {
        *poffset = static_cast<unsigned int>(entry->LocalSectorOffset) << 11;
        return GiantDataFileName[entry->FileNumber];
    }
    return filename;
}

// PC 0064D4F0..0064D53F. PS2 bFileGetDisculatorOffset__FPiPCc.
const char* bFileGetDisculatorOffset(int* poffset, const char* filename)
{
    DisculatorDriver* driver = DisculatorDriver::sDisculatorDriver;
    if (!driver)
    {
        *poffset = 0;
        return filename;
    }
    return driver->GetDirectoryFileOffset(poffset, filename);
}

bool FILESYS_existssync(const char* filename, int priority);

// PC 006610B0..00661206. PS2 LoadGiantFiles__16DisculatorDriverPCcT1.
bool DisculatorDriver::LoadGiantFiles(const char* giant_dir_filename, const char* giant_data_filename_base)
{
    if (bFileExists(giant_dir_filename))
    {
    bFile* file = bOpen(giant_dir_filename, 1, 1);
    int size = file && file->FileSize >= 0 ? file->FileSize : 0;
    unsigned int count = static_cast<unsigned int>(size) / 24;
    bFileDirectoryEntry* entries = static_cast<bFileDirectoryEntry*>(std::malloc(count * 24));
    if (file && file->FileSize >= 0)
        file->ReadAsync(entries, size, 0, 0);
    bWaitUntilAsyncDone(file);
    NumDirectoryEntries = count;
    pDirectoryEntryTable = entries;
    for (int i = 0; i < 30; ++i)
    {
        bSPrintf(GiantDataFileName[i], "%s%d.BIN", giant_data_filename_base, i);
        GiantDataFileHandle[i] = -1;
    }
    for (int i = 0; i < 30; ++i)
    {
        if (!FILESYS_existssync(GiantDataFileName[i], 100))
            break;
        GiantDataFileHandle[i] = FILESYS_opensync(GiantDataFileName[i], 1, 100);
    }
    if (file)
    {
        if (file->NumPendingCallbacks > 0)
            file->CloseAfterCallbacks = 1;
        else
            delete file;
    }
    return true;
    }
    return false;
}

// PC 00661CC0..00661D7C. PS2 Create__16DisculatorDriverPCcT1.
DisculatorDriver* DisculatorDriver::Create(const char* dir_filename, const char* data_filename)
{
    if (!sDisculatorDriver)
    {
        DisculatorDriver* driver = new DisculatorDriver;
        sDisculatorDriver = driver;
        if (driver->LoadGiantFiles(dir_filename, data_filename))
            return sDisculatorDriver;
        if (sDisculatorDriver)
            delete sDisculatorDriver;
        sDisculatorDriver = 0;
    }
    return 0;
}


// R26: complete RealCore ABI boundary, SDK implementation has no source credit.
// PC 007EE073; two 64-bit outputs are location and size, respectively.
namespace RealFile
{
bool GetInfoFastByName(const char* filename, unsigned int flags,
                       unsigned long long& location, unsigned long long& size);
}

// PC storage 008F945C, initialized to 'A'. Original spelling is unconfirmed.
char gPcFileFallbackDriveLetter = 'A';

// PC 006CBA50..006CBA53. Real called boundary; original name/owner unconfirmed.
int PcFileOpenFailureResult(int status );

// R26 PC 0065AAA0..0065AAD6; the node links remain uninitialized here.
bFileCallbackEntry::bFileCallbackEntry(bFile* file, void* buf, int position,
                                     int num_bytes, void (*callback)(int), int callback_param)
{
    File = file;
    Buf = buf;
    Position = position;
    NumBytes = num_bytes;
    Callback = callback;
    CallbackParam = callback_param;
    FileHandleToClose = 0;
}

// R26 PC 0065AAE0..0065AB14; list insertion belongs to the caller.


int CachedRealFileHandle::GetFileHandle() { return FileHandle; }
int CachedRealFileHandle::GetFileSize() { return FileSize; }
void CachedRealFileHandle::AddReference() { ++NumReferences; }
void CachedRealFileHandle::RemoveReference() { --NumReferences; }

// R26 PC 0064D110..0064D155. Size is sign-extended from the 32-bit entry.
OpenDisculatorFile::OpenDisculatorFile(bFileDirectoryEntry& entry, const char* fileName)
{
    filename = bAllocateSharedString(fileName);
    nameHash = static_cast<int>(entry.Hash);
    giantFileNum = entry.FileNumber;
    localSectorOffset = entry.LocalSectorOffset;
    totalSectorOffset = entry.TotalSectorOffset;
    size = static_cast<unsigned long long>(static_cast<long long>(entry.Size));
    seekPos = 0;
}

// R26 complete standalone bFile state operations.
bool bFile::IsOpen() { return FileSize >= 0; }
const char* bFile::GetFilename() { return Filename; }
int bFile::GetFileSize() { return FileSize; }
int bFile::GetPosition() { return Position; }
int bFile::GetNumPendingCallbacks() { return NumPendingCallbacks; }
void bFile::SetCloseAfterCallbacks() { CloseAfterCallbacks = 1; }
int bFile::GetTotalNumPendingCallbacks() { return TotalNumPendingCallbacks; }

// R26 PC 0065E720..0065E754. Provisional name for an actual called method.
void bFile::PcCacheReadHandle()
{
    if (FileHandle && !pCachedRealFileHandle && OpenMode == BOPEN_MODE_READONLY)
    {
        CachedRealFileHandle* c = CachedRealFileHandle::AddHandle(Filename, FileHandle, FileSize);
        ++c->NumReferences;
        pCachedRealFileHandle = c;
    }
}

// R26 PC 0065F510..0065F63C.
bFile::bFile(const char* filename, bFileOpenMode open_mode)
{
    bNode* new_prev = bFileList.HeadNode.Prev;
    new_prev->Next = this;
    bFileList.HeadNode.Prev = this;
    Prev = new_prev;
    Next = &bFileList.HeadNode;
    ++bFileNumInstances;
    Filename = bAllocateSharedString(filename);
    pCachedRealFileHandle = 0;
    OpenMode = open_mode;
    FileSize = -1;
    Position = 0;
    FileHandle = 0;
    CloseAfterCallbacks = 0;
    NumPendingCallbacks = 0;
    WriteBufferPos = 0;
    WriteBufferNumBytes = 0;
    WriteBufferSize = 0;
    WriteBuffer = 0;
    if (OpenMode == BOPEN_MODE_WRITE || OpenMode == BOPEN_MODE_APPEND)
    {
        CachedRealFileHandle* c = CachedRealFileHandle::FindHandle(Filename);
        if (c)
        {
            c->Remove();
            delete c;
        }
        WriteBufferSize = 8192;
        WriteBuffer = static_cast<unsigned char*>(bMalloc(8192, 0));
    }
    CachedRealFileHandle* c = CachedRealFileHandle::FindHandle(filename);
    if (c && OpenMode == BOPEN_MODE_READONLY)
    {
        c->AddReference();
        FileHandle = c->GetFileHandle();
        FileSize = c->GetFileSize();
        pCachedRealFileHandle = c;
        return;
    }
    if (FindMemoryFileEntry(Filename))
    {
        FileSize = FindMemoryFileEntry(Filename)->FileSize;
        return;
    }
    OpenLowLevel();
    if (FileSize >= 0)
    {
        if (OpenMode == BOPEN_MODE_APPEND)
            Position = FileSize;
        PcCacheReadHandle();
    }
}

// R26 PC 0064D600..0064D780; preserve all retry, wait and complete operations.
void bFile::OpenLowLevel()
{
    int open_flags = GetRealFileOpenFlags(OpenMode);
    if (open_flags == 2)
    {
        int file_handle = FILESYS_opensync(Filename, 1, 100);
        if (file_handle)
        {
            open_flags = 0;
            FILESYS_closesync(file_handle, 100);
        }
    }
    if (open_flags == 1)
    {
        unsigned long long location_64;
        unsigned long long filesize_64;
        if (RealFile::GetInfoFastByName(Filename, 1, location_64, filesize_64))
            FileSize = static_cast<int>(filesize_64);
    }
    else
    {
        bGetTicker();
        int fop = FILESYS_open(Filename, open_flags, 100, 0);
        int status = FILESYS_waitop(fop);
        int result = FILESYS_completeop(fop);
        if (status == 1)
            FileHandle = result;
        else if (gPcFileFallbackDriveLetter)
        {
            char fallback_path[200];
            fallback_path[0] = gPcFileFallbackDriveLetter;
            fallback_path[1] = ':';
            fallback_path[2] = '\\';
            fallback_path[3] = 0;
            bStrCat(fallback_path, fallback_path, Filename);
            fop = FILESYS_open(fallback_path, open_flags, 100, 0);
            status = FILESYS_waitop(fop);
            result = FILESYS_completeop(fop);
            if (status == 1)
                FileHandle = result;
            if (!FileHandle)
            {
                PcFileOpenFailureResult(status);
                fop = FILESYS_open(fallback_path, open_flags, 100, 0);
                status = FILESYS_waitop(fop);
                result = FILESYS_completeop(fop);
                if (status == 1)
                    FileHandle = result;
            }
        }
    }
    if (FileHandle)
    {
        bGetTicker();
        int fop = FILESYS_size(FileHandle, 100, 0);
        int status = FILESYS_waitop(fop);
        int file_size = FILESYS_completeop(fop);
        if (status == 1)
            FileSize = file_size;
    }
}

// R26 PC 0065E760..0065E923.
void bFile::ReadAsync(void* buf, int num_bytes, void (*callback)(int), int callback_param)
{
    bGetTicker();
    if (static_cast<int>(static_cast<unsigned int>(Position) + static_cast<unsigned int>(num_bytes)) > FileSize)
        num_bytes = static_cast<int>(static_cast<unsigned int>(FileSize) - static_cast<unsigned int>(Position));
    MemoryFileEntry* memory_file_entry = FindMemoryFileEntry(Filename);
    if (memory_file_entry && Position < memory_file_entry->MemorySize)
    {
        int extra_bytes = static_cast<int>(static_cast<unsigned int>(Position) -
            static_cast<unsigned int>(memory_file_entry->MemorySize) + static_cast<unsigned int>(num_bytes));
        if (extra_bytes > 0)
        {
            std::memset(static_cast<unsigned char*>(buf) + num_bytes - extra_bytes, '!', extra_bytes);
            num_bytes = static_cast<int>(static_cast<unsigned int>(num_bytes) - static_cast<unsigned int>(extra_bytes));
        }
        std::memcpy(buf, memory_file_entry->Data + Position, static_cast<unsigned int>(num_bytes));
        Position = static_cast<int>(static_cast<unsigned int>(Position) + static_cast<unsigned int>(num_bytes));
        if (callback)
            callback(callback_param);
        return;
    }
    bFileMutex.Lock();
    bFileCallbackEntry* entry = new bFileCallbackEntry(this, buf, Position, num_bytes, callback, callback_param);
    bNode* new_prev = PendingCallbackList.HeadNode.Prev;
    new_prev->Next = entry;
    PendingCallbackList.HeadNode.Prev = entry;
    entry->Prev = new_prev;
    entry->Next = &PendingCallbackList.HeadNode;
    ++TotalNumPendingCallbacks;
    ++NumPendingCallbacks;
    bFileMutex.Unlock();
    if (!FileHandle)
    {
        int fop = FILESYS_open(Filename, GetRealFileOpenFlags(OpenMode), 100, entry);
        FILESYS_callbackop(fop, CallbackFunctionOpen);
        if (FileHandle && !pCachedRealFileHandle && OpenMode == BOPEN_MODE_READONLY)
        {
            CachedRealFileHandle* c = CachedRealFileHandle::AddHandle(Filename, FileHandle, FileSize);
            ++c->NumReferences;
            pCachedRealFileHandle = c;
        }
    }
    else
    {
        int fop = FILESYS_read(FileHandle, Position, buf, num_bytes, 100, entry);
        FILESYS_callbackop(fop, CallbackFunctionRead);
    }
    Position = static_cast<int>(static_cast<unsigned int>(Position) + static_cast<unsigned int>(num_bytes));
}

// R26 PC 0065D8C0..0065D94A. Existing-handle and returned-handle differ.
void bFile::CallbackFunctionOpen(int fop, int status , void* userdata)
{
    bGetTicker();
    int file_handle = FILESYS_completeop(fop);
    bFileCallbackEntry* entry = static_cast<bFileCallbackEntry*>(userdata);
    bFile* file = entry->File;
    if (!file->FileHandle)
        file->FileHandle = file_handle;
    else
        entry->FileHandleToClose = file_handle;
    if (file->FileHandle)
    {
        int read_operation = FILESYS_read(file_handle, entry->Position, entry->Buf,
                                         entry->NumBytes, 100, entry);
        FILESYS_callbackop(read_operation, CallbackFunctionRead);
        return;
    }
    bFileMutex.Lock();
    entry->Remove();
    bNode* new_prev = CompletedCallbackList.HeadNode.Prev;
    new_prev->Next = entry;
    CompletedCallbackList.HeadNode.Prev = entry;
    entry->Prev = new_prev;
    entry->Next = &CompletedCallbackList.HeadNode;
    bFileMutex.Unlock();
}

// R26 PC 0065AE20..0065AE89; completion and close scheduling stay inside the lock.
void bFile::CallbackFunctionRead(int fop, int status , void* userdata)
{
    bGetTicker();
    bFileMutex.Lock();
    FILESYS_completeop(fop);
    bFileCallbackEntry* entry = static_cast<bFileCallbackEntry*>(userdata);
    bNode* next_node = entry->Next;
    bNode* prev_node = entry->Prev;
    prev_node->Next = next_node;
    next_node->Prev = prev_node;
    bNode* new_prev = CompletedCallbackList.HeadNode.Prev;
    new_prev->Next = entry;
    CompletedCallbackList.HeadNode.Prev = entry;
    entry->Prev = new_prev;
    entry->Next = &CompletedCallbackList.HeadNode;
    if (entry->FileHandleToClose)
    {
        int close_operation = FILESYS_close(entry->FileHandleToClose, 100, 0);
        FILESYS_callbackop(close_operation, AsyncCloseFileCallback);
    }
    bFileMutex.Unlock();
}


namespace RealFile { void AddSearchLocation(const char* location, bool first); }

// R26 PC 0065FA00..0065FA01. Actual no-argument post-setup call, no effects.
// Its original spelling and definition owner remain unconfirmed.
void PcFileSearchPathChanged();

// R26 PC 00662CA0..00662CD6.
bool bInitDisculatorDriver(const char* dir_filename, const char* data_filename)
{
    DisculatorDriver* driver = DisculatorDriver::Create(dir_filename, data_filename);
    if (driver)
    {
    RealFile::AddDevice(driver);
    RealFile::AddSearchLocation("discu:", true);
    PcFileSearchPathChanged();
    return true;
    }
    return false;
}

// R26 PC 00663C40..00663C82. Provisional name for actual default installation.
void PcInstallDefaultDisculator()
{
    if (bFileExists("NFS\\ZDIR.BIN"))
    {
        DisculatorDriver* driver = DisculatorDriver::Create("NFS\\ZDIR.BIN", "NFS\\ZZDATA");
        if (driver)
        {
            RealFile::AddDevice(driver);
            RealFile::AddSearchLocation("discu:", true);
            PcFileSearchPathChanged();
        }
    }
}

