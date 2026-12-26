#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UCrc.h"

enum DeviceScalarType { kJoyAxis, kAnalogButton, kDigitalButton };

class DeviceScalar
{
    DeviceScalarType fType;
    UCrc32 fName;
    float* fPrevValue;
    float* fCurrentValue;
public:
    DeviceScalar();
    void InitializeDeviceScalar(DeviceScalarType type, const char* name, float* previous, float* current);
    DeviceScalarType GetScalarType();
    UCrc32 GetDeviceScalarName();
    float GetValue() { return *fCurrentValue; }
    float GetPrevValue();
    bool HasChanged();
    void OverwriteValue(float value);
    void OverwritePrevValue(float value);
    bool isDown();
    bool isUp();
    bool isDownTransition();
    bool isUpTransition();
    bool isDownTransitionThreshold(float threshold);
    bool isUpTransitionThreshold(float threshold);
    bool isUpThreshold(float threshold);
    bool isDownThreshold(float threshold);
    bool isCenteredTransition(float threshold);
    bool isCentered(float threshold);
};

#if defined(__GNUC__) && defined(__i386__) && !defined(_MSC_VER)
class InputDevice : public UTL::COM::Object
{

    struct DeviceFactory : UTL::COM::Factory<int, InputDevice, UCrc32> {} mFactory;
public:
    typedef DeviceFactory::Prototype Prototype;
    static const auto& CreateInstance = DeviceFactory::CreateInstance;
protected:
#else
class InputDevice : public UTL::COM::Object,
                    public UTL::COM::Factory<int, InputDevice, UCrc32>
{
protected:
#endif
    DeviceScalar* fDeviceScalar;
    float* fPrevValues;
    float* fCurrentValues;
private:
    int fDeviceIndex;
    float fControllerCurve;
public:
    InputDevice(int deviceIndex);
    virtual ~InputDevice();
    virtual bool IsConnected() { return false; }
    virtual bool IsWheel() { return false; }
    virtual void Initialize() = 0;
    virtual void PollDevice() = 0;
    virtual int GetNumDeviceScalar() = 0;
    virtual void StartVibration() = 0;

    virtual void HandleControllerErrorPC() = 0;
    virtual UTL::COM::IUnknown* GetInterfaces() { return 0; }
    virtual UTL::COM::IUnknown* GetSecondaryDevice() { return 0; }
    virtual bool DeviceHasChanged();
    virtual bool DeviceHasAnyActivity();
    virtual float* SaveCurrentState();
    virtual void RestoreToState(float* currentState);
    DeviceScalar* GetDeviceScalar(int index)
    {
        return index >= 0 && index < GetNumDeviceScalar() ? fDeviceScalar + index : 0;
    }
    int GetDeviceIndex();
    int PcGetStoredControlByteSize();
    void* PcGetStoredControlData(int index);

    unsigned int PcGetStoredDeviceNameHash(int kind);
    void PcResetStoredControlBindings();
    void SetControllerCurve(float value) { fControllerCurve = value; }
    float GetControllerCurve();
    void ControllerCurveApply(float& value);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory, unsigned int size);
protected:
    static void DeadZoneChop(float& value, float lower, float upper);
    static void DeadZoneScale(float& value, float lower, float upper);
};

inline int InputDevice::GetDeviceIndex() { return fDeviceIndex; }

inline UCrc32 DeviceScalar::GetDeviceScalarName() { return fName; }

inline DeviceScalar::DeviceScalar()
{
    fType=kJoyAxis;
    fName=UCrc32::kNull;
    fPrevValue=0;
    fCurrentValue=0;
}

inline void DeviceScalar::InitializeDeviceScalar(DeviceScalarType type, const char* name, float* previous, float* current)
{
    fType = type;
    fName = UCrc32(name);
    fPrevValue = previous;
    fCurrentValue = current;
}
