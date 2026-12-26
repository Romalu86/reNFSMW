#include "../../../../../../src/Identifiers/EngineFlags.hpp"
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

void MEM_clear(void* dest, int count);
void MEM_copy(void* destination, const void* source, int bytes);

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
    bool Remove(T* node, T* previousNode)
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
static void iStartDevice(FILEDEVICE* dev);
static int iDeviceCommandProcessorThreadFunc(void* parameter);

class FILEOPERATION : public RealStd::ListNodeS
{
public:
    FILEOPERATION(int priority, void* userdata, FILEDEVICE* device);
    virtual ~FILEOPERATION() {}
    static void* operator new(std::size_t size);
    static void operator delete(void* storage) noexcept;
    virtual void Exec(FILEDEVICE* device) = 0;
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
    static FILEDEVICE* GetDevice(int ophandle);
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
    int iGetNextOpId(FILEDEVICE* dev);
};

class FileOperationQueue : public RealStd::ListSingle<FILEOPERATION>
{
public:
    FILEOPERATION* Find(int ophandle, bool bRemoveFromQueue);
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

static FILESYSINFO* gpFileSysInfo = 0;
static void* pDeviceMem = 0;

class NullFileDriver : public RealFile::DeviceDriver
{
public:
    explicit NullFileDriver(const char* name) : DeviceDriver(name) {}
    ~NullFileDriver()  {}
    int Open(const char* fileName, int openFlags, int* parentHandle)  { return -1; }
    void Close(int fileHandle)  {}
    int Read(int fileHandle, void* buffer, unsigned int bufferSize, RealFile::DeviceDriver* parentDriver, int parentFileHandle)  { return 0; }
    unsigned long long Seek(int fileHandle, unsigned long long offset, int seekOrigin, RealFile::DeviceDriver* parentDriver, int parentFileHandle)  { return 0; }
    unsigned long long Getsize(int fileHandle)  { return 0; }
};
static NullFileDriver nulldrv("null:");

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

void RealFile::AddSearchLocation(const char* pszLoc, bool head)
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
    if (head == true)
    {
        std::strcpy(combined, pszLoc);
        std::strcat(combined, ";");
        std::strcat(combined, gpFileSysInfo->searchpath);
    }
    else
    {
        std::strcpy(combined, gpFileSysInfo->searchpath);
        std::strcat(combined, ";");
        std::strcat(combined, pszLoc);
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

bool RealFile::RemoveSearchLocation(const char* pszLoc)
{
    int index = 0;
    while (index < gFileSysOpts.nSearchLocs)
    {
        const char* location = gpFileSysInfo->psearchpaths[index];
        if (!location) return false;
        if (std::strcmp(location, pszLoc) == 0) break;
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
    const char* found = std::strstr(gpFileSysInfo->searchpath, pszLoc);
#if defined(_MSC_VER)
    char* combined = static_cast<char*>(_alloca(gFileSysOpts.nSearchPathLength));
#else
    char* combined = static_cast<char*>(__builtin_alloca(gFileSysOpts.nSearchPathLength));
#endif
    MEM_clear(combined, gFileSysOpts.nSearchPathLength);
    const int prefix = static_cast<int>(found - gpFileSysInfo->searchpath);
    C99Format::Print(combined, gFileSysOpts.nSearchPathLength, "%.*s%s", prefix,
                  gpFileSysInfo->searchpath, found + std::strlen(pszLoc) + 1);
    SetSearchPath(combined);
    return true;
}

FILEDEVICE* FILE_nametodevice(const char* name)
{
    char deviceName[16];
    if (std::strchr(name, ':'))
    {
        MEM_clear(deviceName, 16);
        const std::size_t size = std::strchr(name, ':') - name + 1;
        if (size >= sizeof(deviceName)) return 0;
        std::memcpy(deviceName, name, size);
    }
    else
    {
        if (name[0] != '/' && name[0] != '\\')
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

static void iDefaultFilesysCallbackFunc(int fileHandle, int resultCode, void* context) {}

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

FILEDEVICE* FILEOPERATION::GetDevice(int ophandle)
{
    return gpFileSysInfo->DeviceMemory + (ophandle & 255);
}

int FILEOPERATION::iGetNextOpId(FILEDEVICE* dev)
{
    gpFileSysInfo->NextOpMutex.Lock();
    const int sequence = gpFileSysInfo->NextOp;
    gpFileSysInfo->NextOp = sequence + 1;
    if (gpFileSysInfo->NextOp == 65536) gpFileSysInfo->NextOp = 1;
    gpFileSysInfo->NextOpMutex.Unlock();
    const int index = static_cast<int>(dev - gpFileSysInfo->DeviceMemory);
    return (sequence << 8) | index;
}

void FILEOPERATION::operator delete(void* storage) noexcept
{
    gpFileSysInfo->FreeOpsMutex.Lock();
    gpFileSysInfo->FreeOps.PushTail(static_cast<FILEOPERATION*>(storage));
    gpFileSysInfo->FreeOpsMutex.Unlock();
}

void* FILEOPERATION::operator new(std::size_t size)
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

FILEOPERATION* FileOperationQueue::Find(int ophandle, bool bRemoveFromQueue)
{
    FILEOPERATION* previous = 0;
    FILEOPERATION* operation = Head();
    while (operation)
    {
        if (operation->GetId() == ophandle)
        {
            if (bRemoveFromQueue) Remove(operation, previous);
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
        (static_cast<unsigned int>(id) & FILE_OPERATION_GENERATION_MASK);
    FILEOPERATION* previous = 0;
    FILEOPERATION* operation = device->pending.Head();
    while (operation)
    {
        const unsigned int otherOrder = (static_cast<unsigned int>(operation->priority) << 24) |
            (static_cast<unsigned int>(operation->id) & FILE_OPERATION_GENERATION_MASK);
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

static void iStartDevice(FILEDEVICE* dev)
{
    gpFileSysInfo->FreeOpsMutex.Lock();
    dev->mutex.Create();
    dev->current = 0;
    SIGNAL_create(&dev->signal);
    dev->attention = CreateEventA(0, TRUE, FALSE, 0);
    dev->atomic.Create();
    dev->minpriority = 255;
    dev->drv->Init();
    THREAD_create(&dev->deviceThread, iDeviceCommandProcessorThreadFunc, dev,
        dev->pThreadStack, gFileSysOpts.ThreadStackSize, 1);
    WaitForSingleObject(dev->attention, INFINITE);
    ResetEvent(dev->attention);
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

bool FILE_init(void* memory, int bufsize)
{
    if (!memory)
    {
        bufsize = FILE_overhead();
        EA::TagValuePair tag = {1u, {0}, 0};
        tag.mValue.mPointer = "File System";
        pDeviceMem = gFileSysOpts.allocator->Alloc(bufsize, tag);
        memory = pDeviceMem;
    }
    MEM_clear(memory, bufsize);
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
static FILEOPERATION* iGetOpFromHandle(FILEDEVICE* device, int ophandle, int* ispending)
{
    FILEOPERATION* operation = 0;
    *ispending = 0;
    if (device->running)
    {
        operation = device->current;
        if (operation && operation->GetId() == ophandle)
            *ispending = -1;
        else
        {
            operation = device->pending.Find(ophandle, false);
            if (operation)
                *ispending = 1;
            else
                operation = device->completed.Find(ophandle, false);
        }
    }
    return operation;
}
#pragma optimize("", on)

int FILESYS_opstatus(int ophandle)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, ophandle, &queueState);
    int result = 0;
    if (!queueState)
        result = operation ? (operation->IsCancelled() ? -1 : operation->GetStatus()) : -3;
    device->mutex.Unlock();
    return result;
}

void FILESYS_cancelop(int ophandle)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, ophandle, &queueState);
    if (operation && queueState) operation->Cancel(device);
    device->mutex.Unlock();
}

int FILESYS_waitop(int ophandle)
{
    if (!ophandle) return -3;
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    if (!device->running) return -3;
    int queueState;
    do
    {
        device->mutex.Lock();
        FILEOPERATION* operation = iGetOpFromHandle(device, ophandle, &queueState);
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
                FILEDEVICE* waitDevice = FILEOPERATION::GetDevice(ophandle);
                WaitForSingleObject(waitDevice->attention, INFINITE);
                ResetEvent(waitDevice->attention);
            }
        }
    } while (queueState);
    return FILESYS_opstatus(ophandle);
}

#pragma optimize("s", on)
#pragma optimize("y", off)
long long FILESYS_completeop64(int ophandle)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    device->mutex.Lock();
    FILEOPERATION* operation = device->completed.Find(ophandle, true);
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
int FILESYS_completeop(int ophandle)
{
    return static_cast<int>(FILESYS_completeop64(ophandle));
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
void FILESYS_callbackop(int ophandle, void (*callback)(int, int, void*))
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    device->mutex.Lock();
    int queueState;
    FILEOPERATION* operation = iGetOpFromHandle(device, ophandle, &queueState);
    if (queueState)
        operation->SetCallback(callback);
    else
        callback(operation->GetId(), operation->GetStatus(), operation->GetUserData());
    device->mutex.Unlock();
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
void FILESYS_priorityop(int ophandle, int priority)
{
    FILEDEVICE* device = FILEOPERATION::GetDevice(ophandle);
    if (!device) return;
    device->mutex.Lock();
    FILEOPERATION* operation = device->pending.Find(ophandle, true);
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

static void iFreeFileSysHandle(FILESYSHANDLE* fs_h)
{
    MEM_clear(fs_h, 32);
    gpFileSysInfo->FreeFileSysHandlesMutex.Lock();
    gpFileSysInfo->FreeFileSysHandles.Push(fs_h);
    gpFileSysInfo->FreeFileSysHandlesMutex.Unlock();
}

static void iCloseFileSysHandle(FILESYSHANDLE* handle)
{
    handle->dev->drv->Close(handle->hFile);
    iFreeFileSysHandle(handle);
}

static FILESYSHANDLE* iOpenFileSysHandle(const char* filename, int modeflags, FILEDEVICE* device)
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
            handle = device->drv->Open(fullName, modeflags, &subhandle);
            if (handle != -1) break;
        }
    }
    else
        handle = device->drv->Open(filename, modeflags, &subhandle);
    if (handle == -1) return reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1));
    if (modeflags & FILE_CLOSE_AFTER_OPEN)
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
        FILESYSHANDLE* result = iOpenFileSysHandle(static_cast<const char*>(data), FILE_EXISTENCE_CHECK_FLAGS, device);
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
    void Cancel(FILEDEVICE* filedevice)  {}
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
    void Exec(FILEDEVICE* device)  { status = 1; }
    long long Complete()  { iCloseFileSysHandle(filehandle); return 1; }
    void Cancel(FILEDEVICE* filedevice)  {}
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
    void Exec(FILEDEVICE* device)  { value = filehandle->length; status = 1; }
    long long Complete()  { return value; }
};

int FILESYS_exists(const char* filename, int priority, void* userdata)
{
    return (new ExistOperation(filename, priority, userdata, FILE_nametodevice(filename)))->GetId();
}

int FILESYS_delete(const char* filename, int priority, void* userdata)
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
    return (new DeleteOperation(filename, priority, userdata, device))->GetId();
}

int FILESYS_open(const char* filename, unsigned int modeflags, int priority, void* userdata)
{
    return (new OpenOperation(filename, modeflags, priority, userdata, FILE_nametodevice(filename)))->GetId();
}

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_close(int filehandle, int priority, void* userdata)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    return (new CloseOperation(file, priority, userdata, file->dev))->GetId();
}
#pragma optimize("", on)

#pragma optimize("s", on)
#pragma optimize("y", off)
int FILESYS_read(int filehandle, int offset, void* buffer, int bytes, int priority, void* userdata)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    return (new ReadOperation(file, bytes, offset, buffer, priority, userdata, file->dev))->GetId();
}
#pragma optimize("", on)

int FILESYS_readlarge(int filehandle, unsigned long long offset, void* buffer,
                     unsigned long long bytes, int priority, void* userdata)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    return (new ReadLargeOperation(file, bytes, offset, buffer, priority, userdata, file->dev))->GetId();
}

int FILESYS_write(int filehandle, int offset, void* buffer, int bytes, int priority, void* userdata)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    return (new WriteOperation(file, bytes, offset, buffer, priority, userdata, file->dev))->GetId();
}

int FILESYS_size(int filehandle, int priority, void* userdata)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    return (new SizeOperation(file, priority, userdata, file->dev))->GetId();
}

int FILESYS_atomic(int (*function)(int, void*), FILEDEVICE* device, int priority, void* userdata)
{
    if (!device->running) iStartDevice(device);
    device->atomic.Lock();
    const int previousPriority = device->minpriority;
    device->minpriority = priority;
    const int result = function(priority, userdata);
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

void RealFile::GetInfoFastByHandle(int filehandle, unsigned long long& location, unsigned long long& length)
{
    FILESYSHANDLE* file = reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(filehandle));
    location = file->dev->drv->QueryLocation(file->hFile);
    length = static_cast<unsigned long long>(file->length);
}

bool RealFile::GetInfoFastByName(const char* name, unsigned int modeflags,
                               unsigned long long& location, unsigned long long& size)
{
    FILEDEVICE* device = FILE_nametodevice(name);
    FILESYSHANDLE* file = iOpenFileSysHandle(name, modeflags | FILE_LOCATION_QUERY_FLAGS, device);
    if (file != reinterpret_cast<FILESYSHANDLE*>(static_cast<std::intptr_t>(-1)))
    {
        GetInfoFastByHandle(static_cast<int>(reinterpret_cast<std::intptr_t>(file)), location, size);
        iCloseFileSysHandle(file);
        return true;
    }
    location = 0;
    size = 0;
    return false;
}

bool FILESYS_getinfodirect(const char* name, unsigned int modeflags, unsigned long long* size)
{
    unsigned long long location;
    unsigned long long fileLength;
    const bool result = RealFile::GetInfoFastByName(name, modeflags, location, fileLength);
    if (size) *size = fileLength;
    return result;
}

unsigned long long FILE_getdrivespace(const char* devicename)
{
    return FILE_nametodevice(devicename)->drv->Getspace();
}
