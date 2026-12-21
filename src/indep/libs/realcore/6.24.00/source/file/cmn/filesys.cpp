#include <C99Format.h>
#include "../../../include/common/realcore/file.h"
#include <cstdio>
#include "../../../include/common/realcore/system.h"
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#if defined(_MSC_VER)
#include <malloc.h>
#endif

void MEM_clear(void*, int);
void MEM_copy(void*, const void*, int);

namespace RealStd
{
struct ListNodeS
{
    ListNodeS* next;
};

template<class T> class ListSingle
{
    T* head;
    T* tail;
    unsigned int nNodes;
public:
    ListSingle() : head(0), tail(0), nNodes(0) {}
    ~ListSingle()
    {
        ListNodeS* node = head;
        while (node && node->next)
        {
            ListNodeS* following = node->next;
            node->next = 0;
            node = following;
        }
        tail = 0;
        head = 0;
        nNodes = 0;
    }
    T* Head() { return head; }
    unsigned int GetCount() { return nNodes; }
    void Push(T* node)
    {
        node->next = head;
        ++nNodes;
        head = node;
        if (!node->next) tail = node;
    }
    void PushTail(T* node)
    {
        ListNodeS* previous = tail;
        node->next = 0;
        ++nNodes;
        tail = node;
        if (previous) previous->next = node;
        else head = node;
    }
    T* Pop()
    {
        T* node = head;
        if (node)
        {
            if (node == tail) tail = head = 0;
            else head = static_cast<T*>(node->next);
            --nNodes;
            node->next = 0;
        }
        return node;
    }
    void InsertAfter(T* previous, T* node)
    {
        if (!previous)
            Push(node);
        else
        {
            if (!previous->next) tail = node;
            node->next = previous->next;
            previous->next = node;
            ++nNodes;
        }
    }
    bool Remove(T* node, T*)
    {
        bool removed = false;
        if (node == head)
        {
            --nNodes;
            removed = true;
            if (node == tail)
            {
                head = 0;
                tail = 0;
            }
            else head = static_cast<T*>(node->next);
        }
        else if (head)
        {
            T* previous = head;
            while (previous->next && previous->next != static_cast<ListNodeS*>(node))
                previous = static_cast<T*>(previous->next);
            if (previous->next && previous->next == static_cast<ListNodeS*>(node))
            {
                --nNodes;
                previous->next = node->next;
                removed = true;
                if (node == tail) tail = previous;
            }
        }
        if (removed) node->next = 0;
        return removed;
    }
};
}

struct FILEDEVICE;
struct FILESYSHANDLE;
static void iStartDevice(FILEDEVICE* device);
static int iDeviceCommandProcessorThreadFunc(void* parameter);

class FILEOPERATION : public RealStd::ListNodeS
{
public:
    FILEOPERATION(int priority, void* userdata, FILEDEVICE* device);
    virtual ~FILEOPERATION() {}
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    virtual void Exec(FILEDEVICE*) = 0;
    virtual long long Complete() = 0;
    virtual void Cancel(FILEDEVICE* device);
    void SetName(const char* name);
    void AddToQueue();
    int GetId() { return id; }
    int GetPriority() { return priority; }
    int GetStatus() { return status; }
    void (*GetCallback())(int, int, void*) { return callback; }
    bool IsCancelled() { return cancelled == true; }
    void* GetUserData() { return userdata; }
    void ClearId() { id = 0; }
    void SetPriority(unsigned char priorityValue) { priority = priorityValue; }
    void SetCallback(void (*completion)(int, int, void*)) { callback = completion; }
    static FILEDEVICE* GetDevice(int id);
protected:
    int id;
    bool cancelled;
    signed char status;
    unsigned char priority;
    FILESYSHANDLE* filehandle;
    void* userdata;
    void (*callback)(int, int, void*);
    long long value;
    long long amount;
    void* data;
    unsigned long long totalbytes;
private:
    int iGetNextOpId(FILEDEVICE* device);
};

class FileOperationQueue : public RealStd::ListSingle<FILEOPERATION>
{
public:
    FILEOPERATION* Find(int id, bool remove);
};

struct FILEDEVICE : public RealStd::ListNodeS
{
    int running;
    int terminate;
    FILEOPERATION* current;
    FileOperationQueue pending;
    FileOperationQueue completed;
    RealSystem::Mutex mutex;
    SIGNAL signal;
    RealSystem::Mutex atomic;
    THREAD deviceThread;
    void* pThreadStack;
    HANDLE attention;
    int minpriority;
    RealFile::DeviceDriver* drv;
};

struct FILESYSHANDLE : public RealStd::ListNodeS
{
    FILESYSHANDLE* pParentFile;
    int hFile;
    FILEDEVICE* dev;
    long long length;
    long long offset;
};

struct FILESYSINFO
{
    RealStd::ListSingle<FILEOPERATION> FreeOps;
    RealSystem::Mutex FreeOpsMutex;
    RealStd::ListSingle<FILESYSHANDLE> FreeFileSysHandles;
    RealSystem::Mutex FreeFileSysHandlesMutex;
    int NextOp;
    RealSystem::Mutex NextOpMutex;
    RealStd::ListSingle<FILEDEVICE> FreeDevices;
    RealStd::ListSingle<FILEDEVICE> AllocatedDevices;
    char** psearchpaths;
    char* searchpath;
    FILEOPERATION* OpMemory;
    FILESYSHANDLE* FileSysHandleMemory;
    FILEDEVICE* DeviceMemory;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(FILEOPERATION) == 64, "Native PC operation allocation");
static_assert(sizeof(FILEDEVICE) == 132, "Native PC device stride");
static_assert(sizeof(FILESYSHANDLE) == 32, "Native PC handle stride");
static_assert(sizeof(FILESYSINFO) == 156, "Native PC file runtime state");
#endif

static FILESYSINFO* gpFileSysInfo = 0;
static void* pDeviceMem = 0;

class NullFileDriver : public RealFile::DeviceDriver
{
public:
    explicit NullFileDriver(const char* name) : DeviceDriver(name) {}
    ~NullFileDriver()  {}
    int Open(const char*, int, int*)  { return -1; }
    void Close(int)  {}
    int Read(int, void*, unsigned int, RealFile::DeviceDriver*, int)  { return 0; }
    unsigned long long Seek(int, unsigned long long, int, RealFile::DeviceDriver*, int)  { return 0; }
    unsigned long long Getsize(int)  { return 0; }
};
static NullFileDriver nulldrv("null:");

// Actual PC drive table and enumeration boundary, completed in the PC driver
// family. The declaration does not supply substitute drivers or null entries.
extern RealFile::DeviceDriver* platformFileDriveTable[26];
static RealFile::DeviceDriver* availableFileDrives[26];
static int EnumeratePlatformFileDrives()
{
    const DWORD drives = GetLogicalDrives();
    MEM_clear(availableFileDrives, 104);
    int count = 0;
    for (unsigned int drive = 0; drive < 26; ++drive)
        if (drives & (1u << drive))
            availableFileDrives[count++] = platformFileDriveTable[drive];
    return count;
}

RealFile::DeviceDriver::DeviceDriver(const char* name)
{
    std::strcpy(mDeviceName, name);
}


int FILE_overhead()
{
    const unsigned int handlesAndOperations = static_cast<unsigned int>(gFileSysOpts.MaxOpenFiles) +
        2u * static_cast<unsigned int>(gFileSysOpts.MaxFileOps);
    return static_cast<int>(4u * (static_cast<unsigned int>(gFileSysOpts.nSearchLocs) +
        8u * handlesAndOperations) + 133u * static_cast<unsigned int>(gFileSysOpts.MaxDevices) +
        static_cast<unsigned int>(gFileSysOpts.nSearchPathLength) + 180u);
}

void RealFile::SetSearchPath(const char* path)
{
    MEM_clear(gpFileSysInfo->searchpath, gFileSysOpts.nSearchPathLength);
    MEM_clear(gpFileSysInfo->psearchpaths, gFileSysOpts.nSearchLocs * 4);
    std::strcpy(gpFileSysInfo->searchpath, path);
    char* location = gpFileSysInfo->searchpath;
    gpFileSysInfo->psearchpaths[0] = location;
    unsigned int count = 1;
    char* separator = std::strchr(location, ';');
    while (separator)
    {
        const char previous = separator[-1];
        *separator = 0;
        if (previous == '/' || previous == '\\') separator[-1] = 0;
        location = separator + 1;
        gpFileSysInfo->psearchpaths[count++] = location;
        separator = std::strchr(location, ';');
    }
    location = gpFileSysInfo->psearchpaths[count - 1];
    location += std::strlen(location);
    const char last = location[-1];
    if (last == '/' || last == '\\') location[-1] = 0;
}

void RealFile::AddSearchLocation(const char* path, bool first)
{
    char* cursor = gpFileSysInfo->searchpath;
    while (cursor[1])
    {
        while (*cursor) ++cursor;
        if (!cursor[1] && cursor[2])
        {
            ++cursor;
            *cursor = '/';
        }
        *cursor = ';';
    }
    *cursor = 0;
#if defined(_MSC_VER)
    char* combined = static_cast<char*>(_alloca(gFileSysOpts.nSearchPathLength));
#else
    char* combined = static_cast<char*>(__builtin_alloca(gFileSysOpts.nSearchPathLength));
#endif
    MEM_clear(combined, gFileSysOpts.nSearchPathLength);
    if (first == true)
    {
        std::strcpy(combined, path);
        std::strcat(combined, ";");
        std::strcat(combined, gpFileSysInfo->searchpath);
    }
    else
    {
        std::strcpy(combined, gpFileSysInfo->searchpath);
        std::strcat(combined, ";");
        std::strcat(combined, path);
    }
    SetSearchPath(combined);
}

unsigned int RealFile::AddDevice(DeviceDriver* driver)
{
    FILEDEVICE* device = gpFileSysInfo->FreeDevices.Pop();
    device->drv = driver;
    gpFileSysInfo->AllocatedDevices.PushTail(device);
    return static_cast<unsigned int>(device - gpFileSysInfo->DeviceMemory);
}

bool RealFile::RemoveSearchLocation(const char* path)
{
    int index = 0;
    while (index < gFileSysOpts.nSearchLocs)
    {
        const char* location = gpFileSysInfo->psearchpaths[index];
        if (!location) return false;
        if (std::strcmp(location, path) == 0) break;
        ++index;
    }
    if (index == gFileSysOpts.nSearchLocs) return false;
    char* cursor = gpFileSysInfo->searchpath;
    while (cursor[1])
    {
        while (*cursor) ++cursor;
        if (!cursor[1] && cursor[2])
        {
            ++cursor;
            *cursor = '/';
        }
        *cursor = ';';
    }
    *cursor = 0;
    const char* found = std::strstr(gpFileSysInfo->searchpath, path);
#if defined(_MSC_VER)
    char* combined = static_cast<char*>(_alloca(gFileSysOpts.nSearchPathLength));
#else
    char* combined = static_cast<char*>(__builtin_alloca(gFileSysOpts.nSearchPathLength));
#endif
    MEM_clear(combined, gFileSysOpts.nSearchPathLength);
    const int prefix = static_cast<int>(found - gpFileSysInfo->searchpath);
    C99Format::Print(combined, gFileSysOpts.nSearchPathLength, "%.*s%s", prefix,
                  gpFileSysInfo->searchpath, found + std::strlen(path) + 1);
    SetSearchPath(combined);
    return true;
}

FILEDEVICE* FILE_nametodevice(const char* path)
{
    char deviceName[16];
    if (std::strchr(path, ':'))
    {
        MEM_clear(deviceName, 16);
        const std::size_t size = std::strchr(path, ':') - path + 1;
        if (size >= sizeof(deviceName)) return 0;
        std::memcpy(deviceName, path, size);
    }
    else
    {
        if (path[0] != '/' && path[0] != '\\')
            return gpFileSysInfo->DeviceMemory;
        MEM_clear(deviceName, 16);
        const char* root = gpFileSysInfo->psearchpaths[0];
        const std::size_t size = std::strchr(root, ':') - root + 1;
        if (size >= sizeof(deviceName)) return 0;
        std::memcpy(deviceName, root, size);
    }
    FILEDEVICE* device = gpFileSysInfo->AllocatedDevices.Head();
    while (device)
    {
        if (_stricmp(device->drv->GetName(), deviceName) == 0) return device;
        device = static_cast<FILEDEVICE*>(device->next);
    }
    return 0;
}

static void iDefaultFilesysCallbackFunc(int, int, void*) {}

FILEOPERATION::FILEOPERATION(int operationPriority, void* parameter, FILEDEVICE* device)
{
    if (!device->running) iStartDevice(device);
    filehandle = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1));
    priority = static_cast<unsigned char>(operationPriority);
    cancelled = false;
    status = 0;
    userdata = parameter;
    callback = iDefaultFilesysCallbackFunc;
    value = 0;
    amount = 0;
    data = 0;
    id = iGetNextOpId(device);
}

FILEDEVICE* FILEOPERATION::GetDevice(int operation)
{
    return gpFileSysInfo->DeviceMemory + (operation & 255);
}

int FILEOPERATION::iGetNextOpId(FILEDEVICE* device)
{
    gpFileSysInfo->NextOpMutex.Lock();
    const int sequence = gpFileSysInfo->NextOp;
    gpFileSysInfo->NextOp = sequence + 1;
    if (gpFileSysInfo->NextOp == 65536) gpFileSysInfo->NextOp = 1;
    gpFileSysInfo->NextOpMutex.Unlock();
    const int index = static_cast<int>(device - gpFileSysInfo->DeviceMemory);
    return (sequence << 8) | index;
}

// A failed constructor must return its slot to the file operation pool.
void FILEOPERATION::operator delete(void* storage) noexcept
{
    gpFileSysInfo->FreeOpsMutex.Lock();
    gpFileSysInfo->FreeOps.PushTail(static_cast<FILEOPERATION*>(storage));
    gpFileSysInfo->FreeOpsMutex.Unlock();
}

void* FILEOPERATION::operator new(std::size_t)
{
    gpFileSysInfo->FreeOpsMutex.Lock();
    FILEOPERATION* operation = gpFileSysInfo->FreeOps.Pop();
    gpFileSysInfo->FreeOpsMutex.Unlock();
    return operation;
}

void FILEOPERATION::SetName(const char* name)
{
    if (!name) name = "";
    const unsigned int bytes = static_cast<unsigned int>(std::strlen(name)) + 1;
    EA::TagValuePair lifetime = {4u, {1}, 0};
    EA::TagValuePair allocationName = {1u, {0}, &lifetime};
    allocationName.mValue.mPointer = name;
    EA::TagValuePair sourceFile = {5u, {0}, &allocationName};
    sourceFile.mValue.mPointer = "d:\\\\packages\\\\realcore\\\\6.24.00\\\\source\\\\file\\\\cmn\\\\filesys.cpp";
    EA::TagValuePair sourceLine = {6u, {432}, &sourceFile};
    data = gFileSysOpts.allocator->Alloc(bytes, sourceLine);
    MEM_copy(data, name, bytes);
}

FILEOPERATION* FileOperationQueue::Find(int operationId, bool remove)
{
    FILEOPERATION* previous = 0;
    FILEOPERATION* operation = Head();
    while (operation)
    {
        if (operation->GetId() == operationId)
        {
            if (remove) Remove(operation, previous);
            return operation;
        }
        previous = operation;
        operation = static_cast<FILEOPERATION*>(operation->next);
    }
    return 0;
}

void FILEOPERATION::Cancel(FILEDEVICE* device)
{
    cancelled = true;
    if (device->pending.Remove(this, 0))
    {
        device->completed.Push(this);
        callback(id, -1, userdata);
    }
}

void FILEOPERATION::AddToQueue()
{
    FILEDEVICE* device = GetDevice(id);
    device->mutex.Lock();
    const unsigned int order = (static_cast<unsigned int>(priority) << 24) |
        (static_cast<unsigned int>(id) & 0xFFFF00u);
    FILEOPERATION* previous = 0;
    FILEOPERATION* operation = device->pending.Head();
    while (operation)
    {
        const unsigned int otherOrder = (static_cast<unsigned int>(operation->priority) << 24) |
            (static_cast<unsigned int>(operation->id) & 0xFFFF00u);
        if (order < otherOrder) break;
        previous = operation;
        operation = static_cast<FILEOPERATION*>(operation->next);
    }
    device->pending.InsertAfter(previous, this);
    device->mutex.Unlock();
    SIGNAL_set(&device->signal);
}

static int iDeviceCommandProcessorThreadFunc(void* parameter)
{
    FILEDEVICE* device = static_cast<FILEDEVICE*>(parameter);
    device->running = 1;
    SetEvent(device->attention);
    while (!device->terminate)
    {
        device->mutex.Lock();
        FILEOPERATION* operation = device->pending.Head();
        device->current = 0;
        if (operation && operation->GetPriority() <= device->minpriority)
            device->current = device->pending.Pop();
        device->mutex.Unlock();
        if (!device->current)
            SIGNAL_wait(&device->signal);
        else
        {
            if (!operation->IsCancelled()) operation->Exec(device);
            if (operation->GetStatus())
            {
                device->mutex.Lock();
                device->completed.Push(operation);
                device->current = 0;
                device->mutex.Unlock();
                const int result = operation->IsCancelled() ? -1 : operation->GetStatus();
                operation->GetCallback()(operation->GetId(), result, operation->GetUserData());
                SetEvent(device->attention);
            }
        }
    }
    device->running = 0;
    return 0;
}

static void iStartDevice(FILEDEVICE* device)
{
    gpFileSysInfo->FreeOpsMutex.Lock();
    device->mutex.Create();
    device->current = 0;
    SIGNAL_create(&device->signal);
    device->attention = CreateEventA(0, TRUE, FALSE, 0);
    device->atomic.Create();
    device->minpriority = 255;
    device->drv->Init();
    THREAD_create(&device->deviceThread, iDeviceCommandProcessorThreadFunc, device,
        device->pThreadStack, gFileSysOpts.ThreadStackSize, 1);
    WaitForSingleObject(device->attention, INFINITE);
    ResetEvent(device->attention);
    gpFileSysInfo->FreeOpsMutex.Unlock();
}

void RealFile::RemoveDevice(unsigned int deviceIndex)
{
    FILEDEVICE* device = gpFileSysInfo->DeviceMemory + deviceIndex;
    if (!gpFileSysInfo->AllocatedDevices.Remove(device, 0)) return;
    if (device->running)
    {
        device->terminate = 1;
        SIGNAL_set(&device->signal);
        while (device->running) THREAD_yield(0);
        SIGNAL_destroy(&device->signal);
        SetEvent(device->attention);
        CloseHandle(device->attention);
        THREAD_destroy(&device->deviceThread);
        device->mutex.Destroy();
        device->atomic.Destroy();
        device->drv->Restore();
    }
    MEM_clear(device, 4);
    gpFileSysInfo->FreeDevices.PushTail(device);
}

void FILE_restore()
{
    for (int device = 0; device < gFileSysOpts.MaxDevices; ++device)
        RealFile::RemoveDevice(static_cast<unsigned int>(device));
    gpFileSysInfo->NextOpMutex.Destroy();
    gpFileSysInfo->FreeFileSysHandlesMutex.Destroy();
    gpFileSysInfo->FreeOpsMutex.Destroy();
    gpFileSysInfo->~FILESYSINFO();
    gpFileSysInfo = 0;
    if (pDeviceMem)
    {
        gFileSysOpts.allocator->Free(pDeviceMem, 0);
        pDeviceMem = 0;
    }
    bIsFileSysInitialized = false;
}

bool FILE_init(void* memory, int bytes)
{
    if (!memory)
    {
        bytes = FILE_overhead();
        EA::TagValuePair tag = {1u, {0}, 0};
        tag.mValue.mPointer = "File System";
        pDeviceMem = gFileSysOpts.allocator->Alloc(bytes, tag);
        memory = pDeviceMem;
    }
    MEM_clear(memory, bytes);
    FILESYSINFO* info = memory ? new (memory) FILESYSINFO : 0;
    info->psearchpaths = reinterpret_cast<char**>(info + 1);
    info->searchpath = reinterpret_cast<char*>(info->psearchpaths + gFileSysOpts.nSearchLocs);
    std::uintptr_t cursor = (reinterpret_cast<std::uintptr_t>(info->searchpath) +
        gFileSysOpts.nSearchPathLength + 7u) & ~std::uintptr_t(7u);
    info->OpMemory = reinterpret_cast<FILEOPERATION*>(cursor);
    cursor = (cursor + gFileSysOpts.MaxFileOps * sizeof(FILEOPERATION) + 7u) & ~std::uintptr_t(7u);
    info->FileSysHandleMemory = reinterpret_cast<FILESYSHANDLE*>(cursor);
    info->DeviceMemory = reinterpret_cast<FILEDEVICE*>(info->FileSysHandleMemory + gFileSysOpts.MaxOpenFiles);
    gpFileSysInfo = info;
    info->FreeOpsMutex.Create();
    info->FreeFileSysHandlesMutex.Create();
    for (int index = 0; index < gFileSysOpts.MaxFileOps; ++index)
        info->FreeOps.PushTail(info->OpMemory + index);
    for (int index = 0; index < gFileSysOpts.MaxOpenFiles; ++index)
        info->FreeFileSysHandles.PushTail(info->FileSysHandleMemory + index);
    for (int index = 0; index < gFileSysOpts.MaxDevices; ++index)
        info->FreeDevices.PushTail(info->DeviceMemory + index);
    info->NextOp = 1;
    info->NextOpMutex.Create();
    const int driveCount = EnumeratePlatformFileDrives();
    RealFile::AddDevice(&nulldrv);
    for (int index = 0; index < driveCount; ++index)
        RealFile::AddDevice(availableFileDrives[index]);
    char directory[512];
    GetCurrentDirectoryA(512, directory);
    RealFile::SetSearchPath(directory);
    iStartDevice(FILE_nametodevice(gpFileSysInfo->psearchpaths[0]));
    std::atexit(FILE_restore);
    bIsFileSysInitialized = true;
    return true;
}

#pragma optimize("s", on)
#pragma optimize("y", off)
static FILEOPERATION* iGetOpFromHandle(FILEDEVICE* device, int operationId, int* queueState)
{
    FILEOPERATION* operation = 0;
    *queueState = 0;
    if (device->running)
    {
        operation = device->current;
        if (operation && operation->GetId() == operationId)
            *queueState = -1;
        else
        {
            operation = device->pending.Find(operationId, false);
            if (operation)
                *queueState = 1;
            else
                operation = device->completed.Find(operationId, false);
        }
    }
    return operation;
}
#pragma optimize("", on)

int FILESYS_opstatus(int operationId)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, operationId, &queueState);
    int result = 0;
    if (!queueState)
        result = operation ? (operation->IsCancelled() ? -1 : operation->GetStatus()) : -3;
    device->mutex.Unlock();
    return result;
}

void FILESYS_cancelop(int operationId)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, operationId, &queueState);
    if (operation && queueState) operation->Cancel(device);
    device->mutex.Unlock();
}

int FILESYS_waitop(int operationId)
{
    if (!operationId) return -3;
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    if (!device->running) return -3;
    int queueState;
    do
    {
        device->mutex.Lock();
        FILEOPERATION* operation = iGetOpFromHandle(device, operationId, &queueState);
        queueState &= operation != 0;
        device->mutex.Unlock();
        if (queueState)
        {
            if (THREAD_iscurrent(0))
            {
                SYNCTASK_run();
                THREAD_yield(1);
            }
            else
            {
                FILEDEVICE* waitDevice = FILEOPERATION::GetDevice(operationId);
                WaitForSingleObject(waitDevice->attention, INFINITE);
                ResetEvent(waitDevice->attention);
            }
        }
    } while (queueState);
    return FILESYS_opstatus(operationId);
}

#pragma optimize("s", on)
#pragma optimize("y", off)
long long FILESYS_completeop64(int operationId)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    device->mutex.Lock();
    FILEOPERATION* operation = device->completed.Find(operationId, true);
    device->mutex.Unlock();
    const long long result = operation->Complete();
    operation->ClearId();
    gpFileSysInfo->FreeOpsMutex.Lock();
    gpFileSysInfo->FreeOps.PushTail(operation);
    gpFileSysInfo->FreeOpsMutex.Unlock();
    return result;
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_completeop(int operationId)
{
    return static_cast<int>(FILESYS_completeop64(operationId));
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
void FILESYS_callbackop(int operationId, void (*callback)(int, int, void*))
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, operationId, &queueState);
    if (queueState)
        operation->SetCallback(callback);
    else
        callback(operation->GetId(), operation->GetStatus(), operation->GetUserData());
    device->mutex.Unlock();
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
void FILESYS_priorityop(int operationId, int priority)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(operationId);
    if (!device) return;
    device->mutex.Lock();
    FILEOPERATION* operation = device->pending.Find(operationId, true);
    device->mutex.Unlock();
    if (operation)
    {
        operation->SetPriority(static_cast<unsigned char>(priority));
        operation->AddToQueue();
    }
}
#pragma optimize("", on)

static FILESYSHANDLE* iAllocateFileSysHandle()
{
    gpFileSysInfo->FreeFileSysHandlesMutex.Lock();
    FILESYSHANDLE* handle = gpFileSysInfo->FreeFileSysHandles.Pop();
    gpFileSysInfo->FreeFileSysHandlesMutex.Unlock();
    handle->hFile = -1;
    return handle;
}

static void iFreeFileSysHandle(FILESYSHANDLE* handle)
{
    MEM_clear(handle, 32);
    gpFileSysInfo->FreeFileSysHandlesMutex.Lock();
    gpFileSysInfo->FreeFileSysHandles.Push(handle);
    gpFileSysInfo->FreeFileSysHandlesMutex.Unlock();
}

static void iCloseFileSysHandle(FILESYSHANDLE* handle)
{
    handle->dev->drv->Close(handle->hFile);
    iFreeFileSysHandle(handle);
}

static FILESYSHANDLE* iOpenFileSysHandle(const char* filename, int flags, FILEDEVICE* device)
{
    int subhandle = -1;
    int handle = -1;
    if (device == gpFileSysInfo->DeviceMemory)
    {
        for (int index = 0; index < gFileSysOpts.nSearchLocs; ++index)
        {
            const char* location = gpFileSysInfo->psearchpaths[index];
            if (!location) return reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1));
            device = FILE_nametodevice(location);
            if (!device->running) iStartDevice(device);
            char fullName[264];
            C99Format::Print(fullName, sizeof(fullName), "%s/%s", location, filename);
            handle = device->drv->Open(fullName, flags, &subhandle);
            if (handle != -1) break;
        }
    }
    else
        handle = device->drv->Open(filename, flags, &subhandle);
    if (handle == -1) return reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1));
    if (flags & 0x10000)
    {
        device->drv->Close(handle);
        return reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(1));
    }
    FILESYSHANDLE* file = iAllocateFileSysHandle();
    file->hFile = handle;
    file->dev = device;
    file->length = static_cast<long long>(device->drv->Getsize(handle));
    file->pParentFile = file;
    if (subhandle != -1)
        file->pParentFile = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(subhandle));
    return file;
}

class ExistOperation : public FILEOPERATION
{
public:
    ExistOperation(const char* name, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        SetName(name);
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        FILESYSHANDLE* result = iOpenFileSysHandle(static_cast<const char*>(data), 0x30001, device);
        value = result != reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1));
        status = 1;
    }
    long long Complete() 
    {
        gFileSysOpts.allocator->Free(data, 0);
        return value;
    }
};

class DeleteOperation : public FILEOPERATION
{
public:
    DeleteOperation(const char* name, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        SetName(name);
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        status = device->drv->Remove(static_cast<const char*>(data)) ? 1 : -2;
    }
    long long Complete() 
    {
        gFileSysOpts.allocator->Free(data, 0);
        return status == 1 ? 1 : 0;
    }
    void Cancel(FILEDEVICE*)  {}
};

class OpenOperation : public FILEOPERATION
{
public:
    OpenOperation(const char* name, unsigned int flags, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        SetName(name);
        value = flags;
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        filehandle = iOpenFileSysHandle(static_cast<const char*>(data), static_cast<int>(value), device);
        status = filehandle != reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1)) ? 1 : -2;
    }
    long long Complete() 
    {
        gFileSysOpts.allocator->Free(data, 0);
        if (cancelled == true && filehandle != reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1)))
        {
            iCloseFileSysHandle(filehandle);
            return 0;
        }
        if (filehandle == reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1))) return 0;
        return reinterpret_cast<std::intptr_t>(filehandle);
    }
};

class CloseOperation : public FILEOPERATION
{
public:
    __declspec(nothrow) __declspec(noinline) CloseOperation(FILESYSHANDLE* handle, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        filehandle = handle;
        AddToQueue();
    }
    void Exec(FILEDEVICE*)  { status = 1; }
    long long Complete()  { iCloseFileSysHandle(filehandle); return 1; }
    void Cancel(FILEDEVICE*)  {}
};

class ReadOperation : public FILEOPERATION
{
public:
    __declspec(nothrow) __declspec(noinline) ReadOperation(FILESYSHANDLE* handle, int bytes, int position, void* buffer,
                  int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        totalbytes = 0;
        filehandle = handle;
        amount = bytes;
        value = position;
        data = buffer;
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        FILESYSHANDLE* parent = filehandle->pParentFile;
        parent->offset = static_cast<long long>(device->drv->Seek(filehandle->hFile,
            static_cast<unsigned long long>(value), 0, parent->dev->drv, parent->hFile));
        unsigned int bytes = static_cast<unsigned int>(amount);
        const unsigned int optimal = static_cast<unsigned int>(device->drv->GetOptimalReadSize());
        if (optimal && bytes > optimal) bytes = optimal;
        parent = filehandle->pParentFile;
        const unsigned int transferred = static_cast<unsigned int>(device->drv->Read(
            filehandle->hFile, data, bytes, parent->dev->drv, parent->hFile));
        amount -= transferred;
        value += transferred;
        totalbytes += transferred;
        data = static_cast<unsigned char*>(data) + transferred;
        if (amount > 0 && transferred == bytes) AddToQueue();
        else status = 1;
    }
    long long Complete()  { return static_cast<long long>(totalbytes); }
};

class ReadLargeOperation : public FILEOPERATION
{
public:
    ReadLargeOperation(FILESYSHANDLE* handle, unsigned long long bytes, unsigned long long position,
                       void* buffer, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        totalbytes = 0;
        filehandle = handle;
        amount = static_cast<long long>(bytes);
        value = static_cast<long long>(position);
        data = buffer;
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        FILESYSHANDLE* parent = filehandle->pParentFile;
        parent->offset = static_cast<long long>(device->drv->Seek(filehandle->hFile,
            static_cast<unsigned long long>(value), 0, parent->dev->drv, parent->hFile));
        unsigned int bytes = static_cast<unsigned int>(amount);
        if (bytes >= gFileSysOpts.LargeReadSliceSize) bytes = gFileSysOpts.LargeReadSliceSize;
        const unsigned int optimal = static_cast<unsigned int>(device->drv->GetOptimalReadSize());
        if (optimal && bytes > optimal) bytes = optimal;
        parent = filehandle->pParentFile;
        const unsigned int transferred = static_cast<unsigned int>(device->drv->Read(
            filehandle->hFile, data, bytes, parent->dev->drv, parent->hFile));
        amount -= transferred;
        value += transferred;
        totalbytes += transferred;
        data = static_cast<unsigned char*>(data) + transferred;
        if (amount > 0 && transferred == bytes) AddToQueue();
        else status = 1;
    }
    long long Complete()  { return static_cast<long long>(totalbytes); }
};

class WriteOperation : public FILEOPERATION
{
public:
    WriteOperation(FILESYSHANDLE* handle, int bytes, int position, void* buffer,
                   int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        filehandle = handle;
        amount = bytes;
        value = position;
        data = buffer;
        AddToQueue();
    }
    void Exec(FILEDEVICE* device) 
    {
        FILESYSHANDLE* parent = filehandle->pParentFile;
        if (value != parent->offset)
            parent->offset = static_cast<long long>(device->drv->Seek(filehandle->hFile,
                static_cast<unsigned long long>(value), 0, 0, 0));
        amount = static_cast<unsigned int>(device->drv->Write(filehandle->hFile, data,
            static_cast<unsigned int>(amount), 0, 0));
        filehandle->pParentFile->offset += amount;
        status = 1;
    }
    long long Complete()  { return amount; }
};

class SizeOperation : public FILEOPERATION
{
public:
    SizeOperation(FILESYSHANDLE* handle, int priority, void* userdata, FILEDEVICE* device)
        : FILEOPERATION(priority, userdata, device)
    {
        filehandle = handle;
        AddToQueue();
    }
    void Exec(FILEDEVICE*)  { value = filehandle->length; status = 1; }
    long long Complete()  { return value; }
};

int FILESYS_exists(const char* filename, int priority, void* parameter)
{
    return (new ExistOperation(filename, priority, parameter, FILE_nametodevice(filename)))->GetId();
}

int FILESYS_delete(const char* filename, int priority, void* parameter)
{
    char fullName[260];
    FILEDEVICE* device;
    if (!std::strchr(filename, ':'))
    {
        device = FILE_nametodevice(gpFileSysInfo->psearchpaths[0]);
        C99Format::Print(fullName, sizeof(fullName), "%s%s", device->drv->GetName(), filename);
        filename = fullName;
    }
    else
        device = FILE_nametodevice(filename);
    return (new DeleteOperation(filename, priority, parameter, device))->GetId();
}

int FILESYS_open(const char* filename, unsigned int flags, int priority, void* parameter)
{
    return (new OpenOperation(filename, flags, priority, parameter, FILE_nametodevice(filename)))->GetId();
}

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_close(int handle, int priority, void* parameter)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    return (new CloseOperation(file, priority, parameter, file->dev))->GetId();
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_read(int handle, int position, void* buffer, int bytes, int priority, void* parameter)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    return (new ReadOperation(file, bytes, position, buffer, priority, parameter, file->dev))->GetId();
}
#pragma optimize("", on)

int FILESYS_readlarge(int handle, unsigned long long position, void* buffer,
                     unsigned long long bytes, int priority, void* parameter)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    return (new ReadLargeOperation(file, bytes, position, buffer, priority, parameter, file->dev))->GetId();
}

int FILESYS_write(int handle, int position, void* buffer, int bytes, int priority, void* parameter)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    return (new WriteOperation(file, bytes, position, buffer, priority, parameter, file->dev))->GetId();
}

int FILESYS_size(int handle, int priority, void* parameter)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    return (new SizeOperation(file, priority, parameter, file->dev))->GetId();
}

int FILESYS_atomic(int (*function)(int, void*), FILEDEVICE* device, int priority, void* parameter)
{
    if (!device->running) iStartDevice(device);
    device->atomic.Lock();
    const int previousPriority = device->minpriority;
    device->minpriority = priority;
    const int result = function(priority, parameter);
    device->minpriority = previousPriority;
    SIGNAL_set(&device->signal);
    device->atomic.Unlock();
    return result;
}

int FILESYS_opensync(const char* filename, unsigned int flags, int priority)
{
    const int operation = FILESYS_open(filename, flags, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation);
}

int FILESYS_readsync(int handle, int position, void* buffer, int bytes, int priority)
{
    const int operation = FILESYS_readlarge(handle, static_cast<unsigned long long>(static_cast<long long>(position)),
        buffer, static_cast<unsigned long long>(static_cast<long long>(bytes)), priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation);
}

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_writesync(int handle, int position, void* buffer, int bytes, int priority)
{
    const int operation = FILESYS_write(handle, position, buffer, bytes, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation);
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
bool FILESYS_closesync(int handle, int priority)
{
    const int operation = FILESYS_close(handle, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation) != 0;
}
#pragma optimize("", on)

int FILESYS_sizesync(int handle, int priority)
{
    const int operation = FILESYS_size(handle, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation);
}

bool FILESYS_existssync(const char* filename, int priority)
{
    const int operation = FILESYS_exists(filename, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation) != 0;
}

bool FILESYS_deletesync(const char* filename, int priority)
{
    const int operation = FILESYS_delete(filename, priority, 0);
    FILESYS_waitop(operation);
    return FILESYS_completeop(operation) != 0;
}

void RealFile::GetInfoFastByHandle(int handle, unsigned long long& location, unsigned long long& length)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(handle));
    location = file->dev->drv->QueryLocation(file->hFile);
    length = static_cast<unsigned long long>(file->length);
}

bool RealFile::GetInfoFastByName(const char* name, unsigned int flags,
                               unsigned long long& location, unsigned long long& length)
{
    FILEDEVICE* device = FILE_nametodevice(name);
    FILESYSHANDLE* file = iOpenFileSysHandle(name, flags | 0x20001u, device);
    if (file != reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1)))
    {
        GetInfoFastByHandle(static_cast<int>(reinterpret_cast<std::intptr_t>(file)), location, length);
        iCloseFileSysHandle(file);
        return true;
    }
    location = 0;
    length = 0;
    return false;
}

bool FILESYS_getinfodirect(const char* name, unsigned int flags, unsigned long long* length)
{
    unsigned long long location;
    unsigned long long fileLength;
    const bool result = RealFile::GetInfoFastByName(name, flags, location, fileLength);
    if (length) *length = fileLength;
    return result;
}

unsigned long long FILE_getdrivespace(const char* path)
{
    return FILE_nametodevice(path)->drv->Getspace();
}
