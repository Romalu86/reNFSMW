#include <C99Format.h>
#include "../../indep/libs/realcore/6.24.00/include/common/realcore/file/driver.h"
#include <cstdio>
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <cstdint>
#include <cstring>

class WindowsFileDriver : public RealFile::DeviceDriver
{
public:
    explicit WindowsFileDriver(const char* name) : DeviceDriver(name) {}
    ~WindowsFileDriver()  {}
    int Open(const char* name, int flags, int* subhandle) ;
    void Close(int handle) ;
    int Read(int handle, void* buffer, unsigned int bytes, DeviceDriver* parentDriver, int parentFileHandle) ;
    int Write(int handle, const void* buffer, unsigned int bytes, DeviceDriver* parentDriver, int parentFileHandle) ;
    unsigned long long Seek(int handle, unsigned long long position, int mode, DeviceDriver* parentDriver, int parentFileHandle) ;
    unsigned long long Getsize(int handle) ;
    bool Remove(const char* name) ;
    unsigned long long Getspace() ;
};

int WindowsFileDriver::Open(const char* name, int flags, int* parentHandle)
{
    DWORD sharing = 0;
    DWORD access = GENERIC_READ;
    DWORD attributes = FILE_ATTRIBUTE_NORMAL;
    if (flags & 1) sharing = FILE_SHARE_READ;
    else access = GENERIC_READ | GENERIC_WRITE;
    DWORD disposition;
    if (flags & 2)
        disposition = ((~(static_cast<unsigned int>(flags) >> 2)) & 1u) | 2u;
    else
        disposition = (flags & 4) ? TRUNCATE_EXISTING : OPEN_EXISTING;
    if (flags & 8) attributes = FILE_ATTRIBUTE_NORMAL | FILE_FLAG_NO_BUFFERING;
    if (flags & 16) attributes |= FILE_FLAG_SEQUENTIAL_SCAN;
    char fullName[264];
    if (name[0] == '/' || name[0] == '\\')
    {
        C99Format::Print(fullName, sizeof(fullName), "%s%s", GetName(), name);
        name = fullName;
    }
    HANDLE file = CreateFileA(name, access, sharing, 0, disposition, attributes, 0);
    if (file == INVALID_HANDLE_VALUE && (flags & 2) && !(flags & 4))
    {
        disposition = (disposition & ~2u) | 1u;
        file = CreateFileA(name, access, sharing, 0, disposition, attributes, 0);
    }
    return static_cast<int>(reinterpret_cast<std::intptr_t>(file));
}

void WindowsFileDriver::Close(int handle)
{
    CloseHandle(reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(handle)));
}

int WindowsFileDriver::Read(int handle, void* buffer, unsigned int bytes, RealFile::DeviceDriver* parentDriver, int parentFileHandle)
{
    DWORD transferred = bytes;
    ReadFile(reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(handle)), buffer, bytes, &transferred, 0);
    return static_cast<int>(transferred);
}

int WindowsFileDriver::Write(int handle, const void* buffer, unsigned int bytes, RealFile::DeviceDriver* parentDriver, int parentFileHandle)
{
    DWORD transferred = bytes;
    WriteFile(reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(handle)), buffer, bytes, &transferred, 0);
    return static_cast<int>(transferred);
}

unsigned long long WindowsFileDriver::Seek(int handle, unsigned long long position, int mode,
                                         RealFile::DeviceDriver* parentDriver, int parentFileHandle)
{
    const DWORD method = mode == 1 ? FILE_CURRENT : FILE_BEGIN;
    return SetFilePointer(reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(handle)),
        static_cast<LONG>(position), 0, method);
}

unsigned long long WindowsFileDriver::Getsize(int handle)
{
    return GetFileSize(reinterpret_cast<HANDLE>(static_cast<std::intptr_t>(handle)), 0);
}

bool WindowsFileDriver::Remove(const char* name)
{
    return DeleteFileA(name) == 1;
}

unsigned long long WindowsFileDriver::Getspace()
{
    ULARGE_INTEGER available;
    ULARGE_INTEGER total;
    if (GetDiskFreeSpaceExA(mDeviceName, &available, &total, 0))
        return available.QuadPart;
    return 0;
}

static WindowsFileDriver driveA("A:");
static WindowsFileDriver driveB("B:");
static WindowsFileDriver driveC("C:");
static WindowsFileDriver driveD("D:");
static WindowsFileDriver driveE("E:");
static WindowsFileDriver driveF("F:");
static WindowsFileDriver driveG("G:");
static WindowsFileDriver driveH("H:");
static WindowsFileDriver driveI("I:");
static WindowsFileDriver driveJ("J:");
static WindowsFileDriver driveK("K:");
static WindowsFileDriver driveL("L:");
static WindowsFileDriver driveM("M:");
static WindowsFileDriver driveN("N:");
static WindowsFileDriver driveO("O:");
static WindowsFileDriver driveP("P:");
static WindowsFileDriver driveQ("Q:");
static WindowsFileDriver driveR("R:");
static WindowsFileDriver driveS("S:");
static WindowsFileDriver driveT("T:");
static WindowsFileDriver driveU("U:");
static WindowsFileDriver driveV("V:");
static WindowsFileDriver driveW("W:");
static WindowsFileDriver driveX("X:");
static WindowsFileDriver driveY("Y:");
static WindowsFileDriver driveZ("Z:");

RealFile::DeviceDriver* platformFileDriveTable[26] = {
    &driveA, &driveB, &driveC, &driveD, &driveE, &driveF, &driveG,
    &driveH, &driveI, &driveJ, &driveK, &driveL, &driveM, &driveN,
    &driveO, &driveP, &driveQ, &driveR, &driveS, &driveT, &driveU,
    &driveV, &driveW, &driveX, &driveY, &driveZ
};
