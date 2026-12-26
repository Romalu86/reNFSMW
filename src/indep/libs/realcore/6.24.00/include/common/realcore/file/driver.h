#pragma once

namespace RealFile
{
class DeviceDriver
{
protected:

    char mDeviceName[16];
public:
    DeviceDriver(const char* name);
    virtual ~DeviceDriver() {}

    virtual bool Init() { return true; }

    virtual void Restore() {}
    virtual int Open(const char* name, int flags, int* subhandle) = 0;
    virtual void Close(int handle) = 0;
    virtual int Read(int handle, void* buffer, unsigned int bytes, DeviceDriver* driver, int subhandle) = 0;

    virtual int Write(int h, const void* buf, unsigned int bufsize, DeviceDriver* ddParent, int ddFileHandle) { return 0; }
    virtual unsigned long long Seek(int handle, unsigned long long position, int mode, DeviceDriver* driver, int subhandle) = 0;
    virtual unsigned long long Getsize(int handle) = 0;

    virtual unsigned long long QueryLocation(int h) { return 0; }

    virtual bool Remove(const char* name) { return false; }

    virtual unsigned long long Getspace() { return 0; }

    virtual const char* GetName() { return mDeviceName; }

    virtual int GetOptimalReadSize() { return 0; }
};
unsigned int AddDevice(DeviceDriver* drv);
}
