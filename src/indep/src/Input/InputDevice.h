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
    // Preserve the factory subobject at its PC location under GNU empty-base optimization.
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
    InputDevice(int index);
    virtual ~InputDevice();
    virtual bool IsConnected() { return false; }
    virtual bool IsWheel() { return false; }
    virtual void Initialize() = 0;
    virtual void PollDevice() = 0;
    virtual int GetNumDeviceScalar() = 0;
    virtual void StartVibration() = 0;
    // R25: actual extra PC slot+1C; no arguments/result. Original spelling unknown.
    // Base table8A7B50 and derived table8A7B9C prove this distinct boundary.
    virtual void HandleControllerErrorPC() = 0;
    virtual UTL::COM::IUnknown* GetInterfaces() { return 0; }
    virtual UTL::COM::IUnknown* GetSecondaryDevice() { return 0; }
    virtual bool DeviceHasChanged();
    virtual bool DeviceHasAnyActivity();
    virtual float* SaveCurrentState();
    virtual void RestoreToState(float* state);
    DeviceScalar* GetDeviceScalar(int index)
    {
        return index >= 0 && index < GetNumDeviceScalar() ? fDeviceScalar + index : 0;
    }
    int GetDeviceIndex();
    int PcGetStoredControlByteSize();
    void* PcGetStoredControlData(int index);
    // Actual native boundaries634DA0/63CD80. Bodies pending; zero credit.
    unsigned int PcGetStoredDeviceNameHash(int kind);
    void PcResetStoredControlBindings();
    void SetControllerCurve(float curve) { fControllerCurve = curve; }
    float GetControllerCurve();
    void ControllerCurveApply(float& value);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory, unsigned int size);
protected:
    static void DeadZoneChop(float& value, float lower, float upper);
    static void DeadZoneScale(float& value, float lower, float upper);
};

// R26: complete typed inline operation644A37 in ActionQueue::IO_UpdateFromDevice.
inline int InputDevice::GetDeviceIndex() { return fDeviceIndex; }

// R26: complete typed read647AF8..647AFB in InputMapping construction.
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
