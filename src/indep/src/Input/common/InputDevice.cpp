#define UTL_COM_OUT_OF_LINE_DESTRUCTOR
#include "../InputDevice.h"
#include <cmath>



bool DeviceScalar::isDown()
{
    if (fType == kDigitalButton) {
        if (*fCurrentValue == 1.0f) return true;
        return false;
    }
    if (fType == kAnalogButton) {
        if (*fCurrentValue >= 0.5f) return true;
        return false;
    }
    if (*fCurrentValue >= 0.5f) return true;
    return false;
}

bool DeviceScalar::isUp()
{
    if (fType == kDigitalButton) {
        if (*fCurrentValue == 0.0f) return true;
        return false;
    }
    if (fType == kAnalogButton) {
        if (*fCurrentValue < 0.5f) return true;
        return false;
    }
    if (*fCurrentValue < -0.5f) return true;
    return false;
}

bool DeviceScalar::isDownTransition()
{
    if (fType == kDigitalButton) {
        if (*fCurrentValue == 1.0f && *fPrevValue == 0.0f) return true;
        return false;
    }
    if (fType == kAnalogButton) {
        if (*fCurrentValue >= 0.5f && *fPrevValue < 0.5f) return true;
        return false;
    }
    if (*fCurrentValue >= 0.5f && *fPrevValue < 0.5f) return true;
    return false;
}

bool DeviceScalar::isUpTransition()
{
    if (fType == kDigitalButton) {
        if (*fCurrentValue == 0.0f && *fPrevValue == 1.0f) return true;
        return false;
    }
    if (fType == kAnalogButton) {
        if (*fCurrentValue < 0.5f && *fPrevValue >= 0.5f) return true;
        return false;
    }
    if (*fCurrentValue < -0.5f && *fPrevValue >= -0.5f) return true;
    return false;
}

bool DeviceScalar::isDownTransitionThreshold(float threshold)
{
    if (*fCurrentValue >= threshold && *fPrevValue < threshold) return true;
    return false;
}

bool DeviceScalar::isUpTransitionThreshold(float threshold)
{
    if (*fCurrentValue < threshold && *fPrevValue >= threshold) return true;
    return false;
}

bool DeviceScalar::isDownThreshold(float threshold) { if (*fCurrentValue >= threshold) return true;
    return false; }
bool DeviceScalar::isUpThreshold(float threshold) { if (*fCurrentValue < threshold) return true;
    return false; }

bool DeviceScalar::isCentered(float threshold)
{
    if (-threshold <= *fCurrentValue && *fCurrentValue <= threshold) return true;
    return false;
}

bool DeviceScalar::isCenteredTransition(float threshold)
{
    if (*fCurrentValue >= -threshold && *fCurrentValue <= threshold &&
           !(*fPrevValue >= -threshold && *fPrevValue <= threshold)) return true;
    return false;
}

InputDevice::InputDevice(int index) : UTL::COM::Object(4), fDeviceIndex(index), fControllerCurve(1.0f) {}
#pragma optimize("s", on)
InputDevice::~InputDevice() {}
#pragma optimize("", on)

bool InputDevice::DeviceHasChanged()
{
    int count = GetNumDeviceScalar();
    for (int i = 0; i < count; ++i)
        if (std::fabs(fCurrentValues[i] - fPrevValues[i]) > 0.029999999329447746f)
            return true;
    return false;
}

bool InputDevice::DeviceHasAnyActivity()
{
    int count = GetNumDeviceScalar();
    for (int i = 0; i < count; ++i)
        if (fCurrentValues[i] != 0.0f)
            return true;
    return false;
}

float* InputDevice::SaveCurrentState()
{
    float* state = new float[GetNumDeviceScalar()];
    for (int i = 0; i < GetNumDeviceScalar(); ++i)
        state[i] = fCurrentValues[i];
    return state;
}

void InputDevice::RestoreToState(float* state)
{
    for (int i = 0; i < GetNumDeviceScalar(); ++i)
        fCurrentValues[i] = state[i];
}

void InputDevice::ControllerCurveApply(float& value)
{
    if (value < 0.0f)
        value = -std::pow(-value, fControllerCurve);
    else
        value = std::pow(value, fControllerCurve);
}

void InputDevice::DeadZoneChop(float& value, float lower, float upper)
{
    if (value > lower && value < upper)
        value = 0.0f;
}

void InputDevice::DeadZoneScale(float& value, float lower, float upper)
{
    if (value > upper)
        value = (value - upper) / (1.0f - upper);
    else if (value < lower)
        value = (lower - value) / (-1.0f - lower);
    else
        value = 0.0f;
}

// Native factory63CD10 and deleting wrapper63F9A0 inline these allocator calls.
// Existing FastMem925B30 owns allocation; these wrappers add no new author body.
void* InputDevice::operator new(unsigned int size)
{
    return gFastMem.Alloc(size,0);
}
void InputDevice::operator delete(void* memory,unsigned int size)
{
    if(memory) gFastMem.Free(memory,size,0);
}

// Whole native flush operation inIOModule::CheckUnplugged, current-value pointer+0C.
void DeviceScalar::OverwriteValue(float value) { *fCurrentValue=value; }
static_assert(sizeof(DeviceScalar)==16,"Native complete device scalar extent");
