#include "../Identifiers/AsciiCodes.hpp"
#include "../Identifiers/CommonValues.hpp"
#include "../Identifiers/MemoryFlags.hpp"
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
    unsigned int Magic;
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
    bFileCallbackEntry(bFile* file, void* buf, int position, int num_bytes, void (*callback)(int), int callback_param);
    static void* operator new(std::size_t size);
    static void operator delete(void* memory);
};

#pragma bss_seg(".bss$335")
SlotPool* bFileSlotPool;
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

RealSystem::Mutex bFileMutex;

float bFileGetDebugTime() { return 0.0f; }

float bFileGetDeltaDebugTime()
{
    static float last_debug_time=0.0f;
    float previous=last_debug_time;
    last_debug_time=0.0f;
    return -previous;
}

void bSyncTaskRun()
{
    SYNCTASK_run();
}

bool bIsMainThread()
{
    return THREAD_iscurrent(0);
}

unsigned int bFileGetFilenameHash(const char* filename)
{
    char normalized[160];
    int length = bStrLen(filename);
    int i = 0;
    while (i < length)
    {
        char c = filename[i];
        if (c >= 'a' && c <= 'z')
            c &= ASCII_UPPERCASE_MASK;
        if (c == '/')
            c = '\\';
        normalized[i++] = c;
    }
    normalized[i] = 0;
    return bStringHash(normalized);
}

int GetRealFileOpenFlags(bFileOpenMode open_mode)
{
    if (open_mode == BOPEN_MODE_READONLY) return open_mode;
    if (open_mode == BOPEN_MODE_WRITE) return open_mode;
    if (open_mode == BOPEN_MODE_APPEND) return open_mode;
    return 1;
}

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

void RemoveMemoryFile(void* pmemory_file)
{
    MemoryFile* file = static_cast<MemoryFile*>(pmemory_file);
    file->Remove();
}

MemoryFileEntry* FindMemoryFileEntry(const char* filename)
{
    unsigned int hash = bFileGetFilenameHash(filename);
    for (bNode* listNode = MemoryFileList.HeadNode.Next; listNode != &MemoryFileList.HeadNode; listNode = listNode->Next)
    {
        MemoryFile* file = static_cast<MemoryFile*>(listNode);
        const int count = file->NumFileEntries;
        for (int i = 0; i < count; ++i)
        {
            MemoryFileEntry* entry = &file->FileEntries[i];
            if (entry->Hash == hash) return entry;
        }
    }
    return 0;
}

void AsyncCloseFileCallback(int operation, int status, void* userdata)
{
    FILESYS_completeop(operation);
}

inline void* bFileCallbackEntry::operator new(std::size_t size) { return bOMalloc(bFileSlotPool); }

CachedRealFileHandle* CachedRealFileHandle::FindHandle(const char* filename)
{
    for (bNode* listNode = HandleList.HeadNode.Next; listNode != &HandleList.HeadNode; listNode = listNode->Next)
    {
        CachedRealFileHandle* entry = static_cast<CachedRealFileHandle*>(listNode);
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

void CachedRealFileHandle::FlushUnusedHandle(const char* filename)
{
    CachedRealFileHandle* entry = FindHandle(filename);
    if (entry)
    {
        entry->Remove();
        delete entry;
    }
}

void CachedRealFileHandle::FlushUnusedHandles(bool print_warning)
{
    while (RemoveUnusedHandle()) {}
}
#pragma optimize("", on)

void bFileFlushCachedFiles()
{
    CachedRealFileHandle::FlushUnusedHandles(false);
}

void bFileFlushCacheFile(const char* filename)
{
    CachedRealFileHandle* entry = CachedRealFileHandle::FindHandle(filename);
    if (entry)
    {
        entry->Remove();
        delete entry;
    }
}

void* bFile::operator new(std::size_t size)
{
    return bOMalloc(bFileSlotPool);
}

void bFileCallbackEntry::operator delete(void* ptr)
{
    bFree(bFileSlotPool, ptr);
}

void bFile::Seek(int pos, int mode)
{
    switch (mode)
    {
    case 0: Position = pos; break;
    case 1: Position = FileSize - pos; break;
    case 2: Position += pos; break;
    }
}

void bFile::FlushWriteBuffer()
{
    if (WriteBufferNumBytes)
    {
        FILESYS_writesync(FileHandle, WriteBufferPos, WriteBuffer, WriteBufferNumBytes, 100);
        WriteBufferNumBytes = 0;
        WriteBufferPos = Position;
    }
}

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

int bFilePosition(bFile* f)
{
    if (f && f->FileSize >= 0)
        return f->Position;
    return 0;
}

void bGetFilename(bFile* f, char* filename, int max_size)
{
    if (f)
        bStrNCpy(filename, f->Filename, max_size - 1);
}

void bWrite(bFile* f, const void* buf, int numbytes)
{
    f->Write(buf, numbytes);
}

void bInitFileSystem()
{
    if (!bFileSlotPool)
    {
        bFileMutex.Create();
        bFileSlotPool = bNewSlotPool(64, 68, "bFile System", 0);
    }
}

bFile* bOpen(const char* filename, int open_mode, int warn_if_cant_open)
{
    if (!bFileSlotPool)
    {
        bFileMutex.Create();
        bFileSlotPool = bNewSlotPool(64, 68, "bFile System", 0);
    }
    bFile* file = new bFile(filename, static_cast<bFileOpenMode>(open_mode));
    if (file->FileSize < 0)
    {
        delete file;
        return 0;
    }
    return file;
}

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

void bRead(bFile* f, void* buf, int numbytes)
{
    if (f && f->FileSize >= 0)
        f->ReadAsync(buf, numbytes, 0, 0);
    bWaitUntilAsyncDone(f);
}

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

void bFile::HandleCompletedCallbacks()
{
    bFileMutex.Lock();
    while (!CompletedCallbackList.IsEmpty())
    {
        bFileCallbackEntry* entry = static_cast<bFileCallbackEntry*>(CompletedCallbackList.GetHead()->Remove());
        bFile* file = entry->File;
        --file->NumPendingCallbacks;
        --TotalNumPendingCallbacks;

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

int bIsAsyncDone(bFile* f)
{
    if (bFile::TotalNumPendingCallbacks)
    {
        SYNCTASK_run();
        bFile::HandleCompletedCallbacks();
    }
    return f ? f->NumPendingCallbacks == 0 : bFile::TotalNumPendingCallbacks == 0;
}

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

void* bGetFile(const char* filename, int* size, int allocation_params)
{
    bFile* file = bOpen(filename, 1, 1);
    if (!file)
        return 0;
    if (size)
        *size = bFileSize(file);
    int alignment = (allocation_params >> 6) & B_MEMORY_ALIGNMENT_MASK;
    if (alignment == 0 || alignment == 16)
        allocation_params |= B_MEMORY_ALIGN_128;
    void* memory = bMalloc(bFileSize(file), allocation_params);
    bReadAsync(file, memory, bFileSize(file), 0, 0);
    while (!bIsAsyncDone(file))
        THREAD_yield(8);
    bClose(file);
    return memory;
}

int bFPrintf(bFile* file, const char* fmt, ...)
{
    va_list arguments;
    va_start(arguments, fmt);
    if (!file)
    {
        int result = bVPrintf(fmt, arguments);
        va_end(arguments);
        return result;
    }
    char* buffer = static_cast<char*>(std::malloc(8192));
    int bytes = bVSPrintf(buffer, fmt, arguments);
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
    OpenDisculatorFile(bFileDirectoryEntry& entry, const char* fileName);
    ~OpenDisculatorFile();
    static void* operator new(std::size_t size);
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
    int Open(const char* filename, int oflags, int* pParentFileHandle) ;
    void Close(int handle) ;
    int Read(int handle, void* buffer, unsigned int bufsize, RealFile::DeviceDriver* ddParent, int ddFileHandle) ;
    int Write(int h, const void* buf, unsigned int bufsize, RealFile::DeviceDriver* ddParent, int ddFileHandle) ;
    unsigned long long Seek(int handle, unsigned long long offset, int whence, RealFile::DeviceDriver* ddParent, int ddFileHandle) ;
    unsigned long long Getsize(int handle) ;
    unsigned long long QueryLocation(int handle) ;
    bool Remove(const char* name) ;
    unsigned long long Getspace() ;
    static DisculatorDriver* Get();
    static DisculatorDriver* Create(const char* dir_filename, const char* data_filename);
    const char* GetDirectoryFileOffset(int* poffset, const char* filename);
    bool LoadGiantFiles(const char* giant_dir_filename, const char* giant_data_filename_base);
    bFileDirectoryEntry* FindDirectoryEntry(const char* filename);
    char* GetGiantDataFileName(int file_number);
};
#pragma bss_seg(".bss$337")
SlotPool* OpenDisculatorFileSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$338")
DisculatorDriver* DisculatorDriver::sDisculatorDriver;
#pragma bss_seg()

OpenDisculatorFile::~OpenDisculatorFile()
{
    bFreeSharedString(filename);
}

inline void* OpenDisculatorFile::operator new(std::size_t size)
{
    return bOMalloc(OpenDisculatorFileSlotPool);
}

void OpenDisculatorFile::operator delete(void* ptr)
{
    bFree(OpenDisculatorFileSlotPool, ptr);
}

DisculatorDriver::DisculatorDriver() : RealFile::DeviceDriver("discu:")
{
}

DisculatorDriver::~DisculatorDriver()
{
}

bool DisculatorDriver::Init()
{
    OpenDisculatorFileSlotPool = bNewSlotPool(40, 68, "OpenDisculatorFileSlotPool", 0);
    CurrentSector = 0;
    TotalDeltaSector = 0;
    return true;
}

void DisculatorDriver::Restore()
{
}

bool DisculatorDriver::Remove(const char* name)
{
    return false;
}

unsigned long long DisculatorDriver::Getspace()
{
    return 0;
}

char* DisculatorDriver::GetGiantDataFileName(int file_number)
{
    return GiantDataFileName[file_number];
}

DisculatorDriver* DisculatorDriver::Get()
{
    return sDisculatorDriver;
}

int DisculatorDriver::Open(const char* filename, int oflags, int* pParentFileHandle)
{
    if (bStrNCmp(filename, "discu:", 6) == 0)
        filename += 6;
    while (*filename == '\\' || *filename == '/')
        ++filename;
    bFileDirectoryEntry* directoryEntry = FindDirectoryEntry(filename);
    if (!directoryEntry || GiantDataFileHandle[directoryEntry->FileNumber] == -1)
        return -1;
    OpenDisculatorFile* file = new OpenDisculatorFile(*directoryEntry, filename);
    *pParentFileHandle = GiantDataFileHandle[directoryEntry->FileNumber];
    return reinterpret_cast<int>(file);
}

void DisculatorDriver::Close(int h)
{
    OpenDisculatorFile* file = reinterpret_cast<OpenDisculatorFile*>(h);
    if (file)
    {
        bFreeSharedString(file->filename);
        bFree(OpenDisculatorFileSlotPool, file);
    }
}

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

    long long offset = static_cast<int>(static_cast<unsigned int>(file->localSectorOffset) << 11);
    ddParent->Seek(ddFileHandle, file->seekPos + offset, 0, 0, 0);
    int result = ddParent->Read(ddFileHandle, buf, bufsize, 0, 0);
    file->seekPos += static_cast<long long>(result);
    return result;
}

int DisculatorDriver::Write(int h, const void* buf, unsigned int bufsize, RealFile::DeviceDriver* ddParent, int ddFileHandle)
{
    return 0;
}

unsigned long long DisculatorDriver::Seek(int handle, unsigned long long offset, int whence, RealFile::DeviceDriver* ddParent, int ddFileHandle)
{
    OpenDisculatorFile* file = reinterpret_cast<OpenDisculatorFile*>(handle);
    if (offset <= file->size)
        file->seekPos = offset;
    return file->seekPos;
}

unsigned long long DisculatorDriver::Getsize(int handle)
{
    return reinterpret_cast<OpenDisculatorFile*>(handle)->size;
}

unsigned long long DisculatorDriver::QueryLocation(int handle)
{
    return reinterpret_cast<OpenDisculatorFile*>(handle)->seekPos;
}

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
    int closest = B_FILE_MAX_SECTOR_DISTANCE;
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

namespace RealFile
{
bool GetInfoFastByName(const char* filename, unsigned int flags,
                       unsigned long long& location, unsigned long long& size);
}

char gPcFileFallbackDriveLetter = 'A';

int PcFileOpenFailureResult(int status );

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

int CachedRealFileHandle::GetFileHandle() { return FileHandle; }
int CachedRealFileHandle::GetFileSize() { return FileSize; }
void CachedRealFileHandle::AddReference() { ++NumReferences; }
void CachedRealFileHandle::RemoveReference() { --NumReferences; }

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

bool bFile::IsOpen() { return FileSize >= 0; }
const char* bFile::GetFilename() { return Filename; }
int bFile::GetFileSize() { return FileSize; }
int bFile::GetPosition() { return Position; }
int bFile::GetNumPendingCallbacks() { return NumPendingCallbacks; }
void bFile::SetCloseAfterCallbacks() { CloseAfterCallbacks = 1; }
int bFile::GetTotalNumPendingCallbacks() { return TotalNumPendingCallbacks; }

void bFile::PcCacheReadHandle()
{
    if (FileHandle && !pCachedRealFileHandle && OpenMode == BOPEN_MODE_READONLY)
    {
        CachedRealFileHandle* c = CachedRealFileHandle::AddHandle(Filename, FileHandle, FileSize);
        ++c->NumReferences;
        pCachedRealFileHandle = c;
    }
}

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

void PcFileSearchPathChanged();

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
