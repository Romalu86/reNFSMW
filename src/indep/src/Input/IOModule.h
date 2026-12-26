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

    ~IOModule() {}
    void Release();
    void Initialize();
    void UpdateAllDevices();
    static IOModule& GetIOModule();
    void Update();
    bool EnableUpdating(bool enable);
    bool MultitapConnected();
    bool IsUnplugged(int port);
    void SetAttributeData();
    int GetNumDevices();
    InputDevice* GetDevice(int index) { return fDevices[index]; }
    bool IsActiveDevice(int port);
    Timer GetLastTimeAnyInputRecieved();
private:
    IOModule();
    IOModule(const IOModule& ioModule);
    IOModule& operator=(const IOModule& other);
    void CreateDevices();
    void ReleaseDevices();
    bool CheckUnplugged();
    void PollDevices();
    bool HaveAnyDevicesChanged();
};

inline int IOModule::GetNumDevices() { return fNumDevices; }

inline Timer IOModule::GetLastTimeAnyInputRecieved() { return LastTimeDeviceChanged; }
