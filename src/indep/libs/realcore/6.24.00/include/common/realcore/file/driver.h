#pragma once

namespace RealFile
{
class DeviceDriver
{
protected:
    // PC vptr +00, copied device name +04..+13. Base size 0x14.
    char mDeviceName[16];
public:
    DeviceDriver(const char* name);
    virtual ~DeviceDriver() {}
    // PC 0064AF90..0064AF93. PS2 Init__Q28RealFile12DeviceDriver.
    virtual bool Init() { return true; }
    // PC 0064AFA0..0064AFA1. PS2 Restore__Q28RealFile12DeviceDriver.
    virtual void Restore() {}
    virtual int Open(const char* name, int flags, int* subhandle) = 0;
    virtual void Close(int handle) = 0;
    virtual int Read(int handle, void* buffer, unsigned int bytes, DeviceDriver* driver, int subhandle) = 0;
    // PC 0064AFB0..0064AFB5. PS2 Write__Q28RealFile12DeviceDriveriPCvUiPQ28RealFile12DeviceDriveri.
    virtual int Write(int, const void*, unsigned int, DeviceDriver*, int) { return 0; }
    virtual unsigned long long Seek(int handle, unsigned long long position, int mode, DeviceDriver* driver, int subhandle) = 0;
    virtual unsigned long long Getsize(int handle) = 0;
    // PC 0064AFC0..0064AFC7. PS2 QueryLocation__Q28RealFile12DeviceDriveri.
    virtual unsigned long long QueryLocation(int) { return 0; }
    // PC 0064AFD0..0064AFD5. PS2 Remove__Q28RealFile12DeviceDriverPCc.
    virtual bool Remove(const char*) { return false; }
    // PC 0064AFE0..0064AFE5. PS2 Getspace__Q28RealFile12DeviceDriver.
    virtual unsigned long long Getspace() { return 0; }
    // PC 0064AFF0..0064AFF4. PS2 GetName__Q28RealFile12DeviceDriver.
    virtual const char* GetName() { return mDeviceName; }
    // PC 0064B000..0064B003. PS2 GetOptimalReadSize__Q28RealFile12DeviceDriver.
    virtual int GetOptimalReadSize() { return 0; }
};
unsigned int AddDevice(DeviceDriver* driver);
}
