#pragma once
#include "../misc/Timer.hpp"
class InputDevice;

class IOModule
{
    bool fUpdateEnabled;
    int fNumDevices;
    InputDevice* fDevices[16];
    int fDisconnected;
    Timer LastTimeDeviceChanged;
public:
    // Registered PC shutdown adapter88E5E0 is empty; implicit cleanup has no credit.
    ~IOModule() {}
    void Release();
    void Initialize();
    void UpdateAllDevices();
    static IOModule& GetIOModule();
    void Update();
    bool EnableUpdating(bool enabled);
    bool MultitapConnected();
    bool IsUnplugged(int port);
    void SetAttributeData();
    int GetNumDevices();
    InputDevice* GetDevice(int index) { return fDevices[index]; }
    bool IsActiveDevice(int port);
    Timer GetLastTimeAnyInputRecieved();
private:
    IOModule();
    IOModule(const IOModule&);
    IOModule& operator=(const IOModule&);
    void CreateDevices();
    void ReleaseDevices();
    bool CheckUnplugged();
    void PollDevices();
    bool HaveAnyDevicesChanged();
};

// R26: complete typed inline operation in IsJoystickTypeWheel63442F.
inline int IOModule::GetNumDevices() { return fNumDevices; }

// R26: complete typed read64BBA7..64BBAA in the PC inactivity check.
inline Timer IOModule::GetLastTimeAnyInputRecieved() { return LastTimeDeviceChanged; }
