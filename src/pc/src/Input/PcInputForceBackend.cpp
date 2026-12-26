#include "../../../indep/src/Identifiers/InputLayout.hpp"
#include "../../../indep/src/Identifiers/InputFlags.hpp"
#include "../../../indep/src/Identifiers/Controls.hpp"
#include "PcInputForceBackend.hpp"
#define DIRECTINPUT_VERSION 0x0800
#include <windows.h>
#include <dinput.h>
#include <cstdarg>
#include <cstddef>
#include <cstring>

namespace
{
template <class T> T ReadForceValue(const void* receiver, unsigned int offset)
{
    T value;
    std::memcpy(&value, static_cast<const unsigned char*>(receiver) + offset,
                sizeof(value));
    return value;
}

template <class T> void WriteForceValue(void* receiver, unsigned int offset, T value)
{
    std::memcpy(static_cast<unsigned char*>(receiver) + offset, &value,
                sizeof(value));
}

void ReportForceError(const char* format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    wvsprintfA(text, format, arguments);
    va_end(arguments);
    OutputDebugStringA(text);
    OutputDebugStringA("\r\n");
}

}

PcForceEffectGroup::PcForceEffectGroup()
{
        for (int i = 0; i != 16; ++i)
        {
            active[i] = 0;
            effects[i] = 0;
        }
    }

HRESULT PcForceEffectGroup::Start(int port, int type, IDirectInputDevice8A** device)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (!effects[index])
        {
            ReportForceError("ERROR: Trying to start force effect on channel %d but we have an invalid effectid\n", port);
            return 0;
        }
        const HRESULT acquired = (*device)->Acquire();
        if (acquired < 0)
            return acquired;
        const HRESULT result = effects[index]->Start(1, 0);
        if (result < 0)
        {
            ReportForceError("ERROR: Failed to start force effect on channel %d\n", port);
            return result;
        }
        active[index] = 1;
        return result;
    }

HRESULT PcForceEffectGroup::Stop(int port, int type, IDirectInputDevice8A** device)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (!active[index])
            return 0;
        if (!effects[index])
        {
            ReportForceError("ERROR: Trying to stop force effect on channel %d but we have an invalid effectid\n", port);
            return 0;
        }
        (*device)->Acquire();
        const HRESULT result = effects[index]->Stop();
        if (result < 0)
        {
            ReportForceError("ERROR: Failed to stop force effect on channel %d\n", port);
            return result;
        }
        active[index] = 0;
        return result;
    }

HRESULT PcForceEffectGroup::Unload(int port, int type, IDirectInputDevice8A** device)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (!effects[index])
        {
            ReportForceError("ERROR: Trying to unload force effect on channel %d but we have an invalid effectid\n", port);
            return 0;
        }
        (*device)->Acquire();
        const HRESULT result = effects[index]->Unload();
        if (result < 0)
        {
            ReportForceError("ERROR: Failed to unload force effect on channel %d\n", port);
            return result;
        }
        effects[index] = 0;
        active[index] = 0;
        return result;
    }

int PcForceEffectGroup::IsPlaying(int port, int type)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (!effects[index])
            return 0;
        DWORD status = 0;
        const HRESULT result = effects[index]->GetEffectStatus(&status);
        return result >= 0 && status == 1;
    }

HRESULT PcForceEffectGroup::CreateCondition(int port, int type, IDirectInputDevice8A** device,
                            const DIEFFECT& parameters, const GUID& guid)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (effects[index])
            Unload(port, type, device);
        IDirectInputDevice8A* current = *device;
        HRESULT result = 0;
        if (current)
        {
            result = current->CreateEffect(guid, &parameters, &effects[index], 0);
            if (result < 0)
            {
                ReportForceError("ERROR: Failed to create condition effect on channel %d\n", port);
                return result;
            }
        }
        return effects[index] ? result : E_FAIL;
    }

HRESULT PcForceEffectGroup::UpdateCondition(int port, int type, const DIEFFECT& parameters)
{
        const unsigned int index = static_cast<unsigned int>(port) * 8 + type;
        if (!effects[index])
            return 0;
        const HRESULT result = effects[index]->SetParameters(&parameters, FORCE_EFFECT_SET_DIRECTION_AND_PARAMETERS);
        if (result < 0)
            ReportForceError("ERROR: Failed to update condition force on channel %d\n", port);
        return result;
    }

namespace
{

PcForceEffectGroup* ForceGroup(void* receiver, unsigned int offset)
{
    return reinterpret_cast<PcForceEffectGroup*>(
        static_cast<unsigned char*>(receiver) + offset);
}

IDirectInputDevice8A** ForceDevice(void* receiver, int port)
{
    return reinterpret_cast<IDirectInputDevice8A**>(
        static_cast<unsigned char*>(receiver) + FORCE_BACKEND_OFFSET_DEVICE
        + static_cast<unsigned int>(port) * 4);
}
}

PcInputForceBackend* pcInputForceBackend;

int PcInputForceBackend::HasDevice(int port)
{
    return ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_DEVICE + 4u * port) != 0;
}

unsigned int PcInputForceBackend::GetPortProperty(int port, int property)
{
    switch (property)
    {
    case 0: return ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_PORT_PROPERTY_PRIMARY + 4u * port);
    case 1: return ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_PORT_PROPERTY_SECONDARY + 4u * port);
    case 2: return ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_PORT_PROPERTY_TERTIARY + 4u * port);
    default: return 0;
    }
}

unsigned int PcInputForceBackend::GetWheelForceDisabled(int port) const
{
    return ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_WHEEL_FORCE_DISABLED + 4u * port);
}

int PcInputForceBackend::WasButtonPressed(int port, int button)
{
    const unsigned int index = static_cast<unsigned int>(port) * FORCE_BACKEND_BUTTON_PORT_STRIDE + button;
    const unsigned char previous = ReadForceValue<unsigned char>(this, FORCE_BACKEND_OFFSET_PREVIOUS_BUTTONS + index);
    return !(previous & INPUT_DEVICE_BUTTON_DOWN) &&
        (ReadForceValue<unsigned char>(this, FORCE_BACKEND_OFFSET_CURRENT_BUTTONS + index) & INPUT_DEVICE_BUTTON_DOWN) != 0;
}

int PcInputForceBackend::WasButtonReleased(int port, int button)
{
    const unsigned int index = static_cast<unsigned int>(port) * FORCE_BACKEND_BUTTON_PORT_STRIDE + button;
    const unsigned char previous = ReadForceValue<unsigned char>(this, FORCE_BACKEND_OFFSET_PREVIOUS_BUTTONS + index);
    return (previous & INPUT_DEVICE_BUTTON_DOWN) != 0 &&
        !(ReadForceValue<unsigned char>(this, FORCE_BACKEND_OFFSET_CURRENT_BUTTONS + index) & INPUT_DEVICE_BUTTON_DOWN);
}

unsigned int PcInputForceBackend::GetButtonState(int port, int button)
{
    return ReadForceValue<unsigned char>(this,
        FORCE_BACKEND_OFFSET_CURRENT_BUTTONS + static_cast<unsigned int>(port) * FORCE_BACKEND_BUTTON_PORT_STRIDE + button) & INPUT_DEVICE_BUTTON_DOWN;
}

int PcInputForceBackend::MatchesSpringForce(int port, int value, int attack, int fade)
{
    const unsigned int index = static_cast<unsigned int>(port) * 12;
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SPRING_VALUE + index) == value
        && ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SPRING_ATTACK + index) == attack
        && ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SPRING_FADE + index) == fade;
}

int PcInputForceBackend::MatchesConstantForce(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_CONSTANT_VALUE + 8u * port) == value;
}

int PcInputForceBackend::MatchesDamperCoefficient(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port) == value;
}

int PcInputForceBackend::MatchesSecondaryConstantForce(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SECONDARY_CONSTANT_VALUE + 8u * port) == value;
}

int PcInputForceBackend::MatchesSquareWaveForce(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SQUARE_WAVE + 4u * port) == value;
}
int PcInputForceBackend::MatchesSineWaveForce(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SINE_WAVE + 4u * port) == value;
}
int PcInputForceBackend::MatchesAlternateSquareWaveForce(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_ALTERNATE_SQUARE_WAVE + 4u * port) == value;
}
int PcInputForceBackend::MatchesOverrideDamperCoefficient(int port, int value)
{
    return ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_OVERRIDE + 4u * port) == value;
}

void PcInputForceBackend::StopEffectTypeZero(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        StopEffectType(port, 0);
}
void PcInputForceBackend::StopEffectTypeTwo(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        StopEffectType(port, 2);
}

void PcInputForceBackend::StopEffectGroupZero(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
    {
        PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_CONSTANT_GROUP);
        if (group->IsPlaying(port, 0))
            group->Stop(port, 0, ForceDevice(this, port));
    }
}

void PcInputForceBackend::StopEffectGroupOne(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
    {
        PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
        if (group->IsPlaying(port, 1))
            group->Stop(port, 1, ForceDevice(this, port));
    }
}

void PcInputForceBackend::StopEffectGroupTwo(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
    {
        PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
        if (group->IsPlaying(port, 2))
            group->Stop(port, 2, ForceDevice(this, port));
    }
}

void PcInputForceBackend::StopEffectGroupThree(int port)
{
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
    {
        PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
        if (group->IsPlaying(port, 3))
            group->Stop(port, 3, ForceDevice(this, port));
    }
}

void PcInputForceBackend::SetSpringForce(int port, int value, int attack, int fade)
{
    PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_CONDITION_GROUP);
    if (group->IsPlaying(port, 2))
        return;
    IDirectInputDevice8A** device = ForceDevice(this, port);
    if (!*device || ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_DEFERRED + 4u * port)
        || !ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        return;

    const bool playing = group->IsPlaying(port, 0) != 0;
    if (playing && MatchesSpringForce(port, value, attack, fade))
        return;

    DWORD conditionData[12];
    conditionData[0] = static_cast<DWORD>(value);
    conditionData[1] = static_cast<DWORD>(fade);
    conditionData[2] = static_cast<DWORD>(fade);
    conditionData[3] = static_cast<DWORD>(attack);
    conditionData[4] = static_cast<DWORD>(attack);
    conditionData[5] = 0;
    conditionData[6] = 0;
    conditionData[7] = conditionData[8] = conditionData[9] = conditionData[10] = 8000;
    conditionData[11] = 500;
    DWORD axes[2] = {0, 4};
    LONG directions[2] = {1, 1};
    DIEFFECT parameters = {};
    parameters.dwSize = 56;
    parameters.dwFlags = FORCE_EFFECT_CARTESIAN_OBJECT_OFFSETS;
    parameters.dwDuration = FORCE_EFFECT_INFINITE_DURATION;
    parameters.dwGain = 10000;
    parameters.dwTriggerButton = FORCE_EFFECT_NO_TRIGGER_BUTTON;
    parameters.cAxes = ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port);
    parameters.rgdwAxes = axes;
    parameters.rglDirection = directions;
    parameters.cbTypeSpecificParams = parameters.cAxes * 24;
    parameters.lpvTypeSpecificParams = conditionData;
    const unsigned int cache = FORCE_BACKEND_OFFSET_SPRING_VALUE + static_cast<unsigned int>(port) * 12;

    if (playing)
    {
        if (group->UpdateCondition(port, 0, parameters) >= 0)
        {
            WriteForceValue(this, cache, value);
            WriteForceValue(this, cache + 8, fade);
            WriteForceValue(this, cache + 4, attack);
        }
        return;
    }

    if (!group->effects[static_cast<unsigned int>(port) * 8])
    {
        const GUID springGuid = {0x13541C27, 0x8E33, 0x11D0,
                             {0x9A, 0xD0, 0x00, 0xA0, 0xC9, 0xA0, 0x6E, 0x35}};
        if (group->CreateCondition(port, 0, device, parameters, springGuid) >= 0)
        {
            WriteForceValue(this, cache, value);
            WriteForceValue(this, cache + 4, attack);
            WriteForceValue(this, cache + 8, fade);
        }
    }
    else if (!MatchesSpringForce(port, value, attack, fade))
    {
        if (group->UpdateCondition(port, 0, parameters) >= 0)
        {
            WriteForceValue(this, cache, value);
            WriteForceValue(this, cache + 4, attack);
            WriteForceValue(this, cache + 8, fade);
        }
    }
    group->Start(port, 0, device);
}

void PcInputForceBackend::SetDamperCoefficient(int port, int value)
{
    PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_CONDITION_GROUP);
    if (group->IsPlaying(port, 2))
        return;
    IDirectInputDevice8A** device = ForceDevice(this, port);
    if (!*device || ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_DEFERRED + 4u * port)
        || !ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        return;
    const bool playing = group->IsPlaying(port, 1) != 0;
    if (playing && ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port) == value)
        return;

    DWORD conditionData[12];
    conditionData[0] = 0;
    conditionData[1] = conditionData[2] = static_cast<DWORD>(value);
    conditionData[3] = conditionData[4] = 10000;
    conditionData[5] = conditionData[6] = 0;
    conditionData[7] = conditionData[8] = conditionData[9] = conditionData[10] = 8000;
    conditionData[11] = 500;
    DWORD axes[2] = {0, 4};
    LONG directions[2] = {1, 0};
    DIEFFECT parameters = {};
    parameters.dwSize = 56;
    parameters.dwFlags = FORCE_EFFECT_CARTESIAN_OBJECT_OFFSETS;
    parameters.dwDuration = FORCE_EFFECT_INFINITE_DURATION;
    parameters.dwGain = 10000;
    parameters.dwTriggerButton = FORCE_EFFECT_NO_TRIGGER_BUTTON;
    parameters.cAxes = ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port);
    parameters.rgdwAxes = axes;
    parameters.rglDirection = directions;
    parameters.cbTypeSpecificParams = parameters.cAxes * 24;
    parameters.lpvTypeSpecificParams = conditionData;
    if (playing)
    {
        if (group->UpdateCondition(port, 1, parameters) >= 0)
            WriteForceValue(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port, value);
        return;
    }
    if (!group->effects[static_cast<unsigned int>(port) * 8 + 1])
    {
        const GUID damperGuid = {0x13541C28, 0x8E33, 0x11D0,
                             {0x9A, 0xD0, 0x00, 0xA0, 0xC9, 0xA0, 0x6E, 0x35}};
        if (group->CreateCondition(port, 1, device, parameters, damperGuid) >= 0)
            WriteForceValue(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port, value);
    }
    else if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port) != value)
    {
        if (group->UpdateCondition(port, 1, parameters) >= 0)
            WriteForceValue(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port, value);
    }
    group->Start(port, 1, device);
}

void PcInputForceBackend::RestoreInterruptedEffects(int port)
{
    if (!ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        return;
    RestoreInterruptedEffectsUnchecked(port, false);
}

void PcInputForceBackend::RestoreInterruptedEffectsUnchecked(int port, bool clearPendingFirst)
{
    PcForceEffectGroup* group = ForceGroup(this, FORCE_BACKEND_OFFSET_CONDITION_GROUP);
    if (group->IsPlaying(port, 2))
        group->Stop(port, 2, ForceDevice(this, port));
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_RESTORE_DAMPER + 4u * port))
    {
        SetDamperCoefficient(port, ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port));
        WriteForceValue(this, FORCE_BACKEND_OFFSET_DAMPER_PLAYING + 32u * port, 1);
        WriteForceValue(this, FORCE_BACKEND_OFFSET_RESTORE_DAMPER + 4u * port, 0);
    }
    if (ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_RESTORE_SPRING + 4u * port))
    {
        const unsigned int cache = FORCE_BACKEND_OFFSET_SPRING_VALUE + static_cast<unsigned int>(port) * 12;
        const int fade = ReadForceValue<int>(this, cache + 8);
        const int attack = ReadForceValue<int>(this, cache + 4);
        const int value = ReadForceValue<int>(this, cache);
        SetSpringForce(port, value, attack, fade);
        if (clearPendingFirst)
            WriteForceValue(this, FORCE_BACKEND_OFFSET_RESTORE_SPRING + 4u * port, 0);
        WriteForceValue(this, FORCE_BACKEND_OFFSET_CONDITION_GROUP + 32u * port, 1);
        if (!clearPendingFirst)
            WriteForceValue(this, FORCE_BACKEND_OFFSET_RESTORE_SPRING + 4u * port, 0);
    }
}

void PcInputForceBackend::ResumeDeferredEffects(int port)
{
    if (!ReadForceValue<unsigned int>(this, FORCE_BACKEND_OFFSET_AXIS_COUNT + 4u * port))
        return;
    ResumeDeferredEffectsUnchecked(port);
}

void PcInputForceBackend::ResumeDeferredEffectsUnchecked(int port)
{
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DEFERRED + 4u * port) != 1)
        return;
    WriteForceValue(this, FORCE_BACKEND_OFFSET_DEFERRED + 4u * port, 0);
    const unsigned int flags = static_cast<unsigned int>(port) * 40;
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_EFFECTS + flags) == 1)
    {
        const unsigned int cache = FORCE_BACKEND_OFFSET_SPRING_VALUE + static_cast<unsigned int>(port) * 12;
        const int fade = ReadForceValue<int>(this, cache + 8);
        const int attack = ReadForceValue<int>(this, cache + 4);
        const int value = ReadForceValue<int>(this, cache);
        SetSpringForce(port, value, attack, fade);
    }
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_CONSTANT + flags) == 1)
    {
        const int angle = ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_CONSTANT_DIRECTION + 8u * port);
        const int value = ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_CONSTANT_VALUE + 8u * port);
        SetDirectionalConstantForce(port, value, angle);
    }
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_DAMPER + flags) == 1)
        SetDamperCoefficient(port, ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_COEFFICIENT + 4u * port));
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_SINE + flags) == 1)
        SetSineWaveForce(port, ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_SINE_WAVE + 4u * port));
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_ALTERNATE_SQUARE + flags) == 1)
        SetAlternateSquareWaveForce(port, ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_ALTERNATE_SQUARE_WAVE + 4u * port));
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_DAMPER_OVERRIDE + flags) == 1)
        SetOverrideDamperCoefficient(port, ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_DAMPER_OVERRIDE + 4u * port));
    if (ReadForceValue<int>(this, FORCE_BACKEND_OFFSET_PENDING_SURFACE + flags) == 1)
    {
        const unsigned int cache = FORCE_BACKEND_OFFSET_SURFACE_FORCE + static_cast<unsigned int>(port) * 12;
        const int period = ReadForceValue<int>(this, cache + 8);
        const int value = ReadForceValue<int>(this, cache + 4);
        const int type = ReadForceValue<int>(this, cache);
        SetSurfaceForce(port, type, value, period);
    }
    for (unsigned int offset = 0; offset != 40; offset += 4)
        WriteForceValue(this, FORCE_BACKEND_OFFSET_PENDING_EFFECTS + flags + offset, 0);
}

void PcInputForceBackend::StopEffectType(int port, int type)
{
    unsigned int offset;
    int effect;
    switch (type)
    {
    case 0: offset = FORCE_BACKEND_OFFSET_CONDITION_GROUP; effect = 0; break;
    case 1: offset = FORCE_BACKEND_OFFSET_CONSTANT_GROUP; effect = 0; break;
    case 2: offset = FORCE_BACKEND_OFFSET_CONDITION_GROUP; effect = 1; break;
    case 3: offset = FORCE_BACKEND_OFFSET_CONSTANT_GROUP; effect = 1; break;
    case 4: offset = FORCE_BACKEND_OFFSET_PERIODIC_GROUP; effect = 0; break;
    case 5: offset = FORCE_BACKEND_OFFSET_PERIODIC_GROUP; effect = 1; break;
    case 6: offset = FORCE_BACKEND_OFFSET_PERIODIC_GROUP; effect = 2; break;
    case 7: RestoreInterruptedEffectsUnchecked(port, true); return;
    case 8: offset = FORCE_BACKEND_OFFSET_PERIODIC_GROUP; effect = 3; break;
    case 9: ResumeDeferredEffectsUnchecked(port); return;
    default: return;
    }
    PcForceEffectGroup* group = ForceGroup(this, offset);
    if (group->IsPlaying(port, effect))
        group->Stop(port, effect, ForceDevice(this, port));
}

#include <cmath>
#include <new>
#include <sys/timeb.h>

namespace
{
#pragma bss_seg(push, ".bss$FI1")
IDirectInput8A* wheelDirectInput;
IDirectInputDevice8A* enumeratedWheelDevices[2];
unsigned int enumeratedWheel[2];
unsigned int enumeratedGamepad[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$FI2")
unsigned int enumeratedJoystick[2];
unsigned int enumeratedForceAxes[2];
#pragma bss_seg(pop)

BOOL CALLBACK EnumerateWheelDevice(const DIDEVICEINSTANCEA* instance,void* context)
{
    int port=0;
    while(port<2 && enumeratedWheelDevices[port]) ++port;
    if(port==2) return DIENUM_CONTINUE;
    DIPROPDWORD property;
    property.diph.dwSize=sizeof(property);
    property.diph.dwHeaderSize=sizeof(property.diph);
    property.diph.dwObj=0;
    property.diph.dwHow=0;
    property.dwData=0;
    HRESULT result=wheelDirectInput->CreateDevice(instance->guidInstance,&enumeratedWheelDevices[port],0);
    if(result<0)
        ReportForceError("ERROR: Failed to obtain an interface for the enumerated FF device %d.\n",port);
    else
    {
        switch(instance->dwDevType&INPUT_DEVICE_TYPE_MASK)
        {
            case INPUT_DEVICE_JOYSTICK: enumeratedJoystick[port]=1; break;
            case INPUT_DEVICE_GAMEPAD: enumeratedGamepad[port]=1; break;
            case INPUT_DEVICE_WHEEL: enumeratedWheel[port]=1; break;
        }
        result=enumeratedWheelDevices[port]->SetProperty(DIPROP_AUTOCENTER,&property.diph);
        if(result<0)
            ReportForceError("ERROR: failed to disable autocenter property for device %d. OK if non FF wheel plugged in.\n",port);
    }
    return DIENUM_CONTINUE;
}

BOOL CALLBACK CountWheelForceAxes(const DIDEVICEOBJECTINSTANCEA* object,void* context)
{
    unsigned int& count=*static_cast<unsigned int*>(context);
    if(object->dwFlags&1u) ++count;
    if(count>2u) count=2u;
    return DIENUM_CONTINUE;
}

BOOL CALLBACK ConfigureWheelAxis(const DIDEVICEOBJECTINSTANCEA* object,void* context)
{
    IDirectInputDevice8A* device=static_cast<IDirectInputDevice8A*>(context);
    if(!device) return DIENUM_STOP;
    if(device && (object->dwType&3u))
    {
        DIPROPRANGE range;
        range.diph.dwSize=sizeof(range);
        range.diph.dwHeaderSize=sizeof(range.diph);
        range.diph.dwObj=object->dwType;
        range.diph.dwHow=2;
        range.lMin=-10000;
        range.lMax=10000;
        if(device->SetProperty(DIPROP_RANGE,&range.diph)<0)
        {
            ReportForceError("ERROR: SetProperty failed\n");
            return DIENUM_STOP;
        }
    }
    return DIENUM_CONTINUE;
}

#if defined(__GNUC__) && defined(__i386__) && !defined(__clang__)
__attribute__((optimize("unsafe-math-optimizations","no-associative-math","no-reciprocal-math")))
#endif
int WheelSineSample(int index)
{
    return static_cast<int>(::sinl(static_cast<long double>(index)*3.14159265400000009549330570735037326812744140625*0.005555555555555555767577313730498644872568547725677490234375)*1000.0L);
}

int WheelAxisSample(int index,int curve)
{
    const long double strength=static_cast<long double>(curve)*0.00999999977648258209228515625f;
    const long double x=(static_cast<long double>(index)-511.0f)*0.001956947147846221923828125f;
    return static_cast<int>(((1.0L-strength)*x+(x*x*x)*strength)*10000.0f);
}
}

PcInputControllerState::PcInputControllerState()
{
    for(int port=0;port<2;++port)
    {
        devices[port]=0;
        enumeratedWheelDevices[port]=0;
        forceDeviceReady[port]=0;
        forceAxisCount[port]=0;
        enumeratedForceAxes[port]=0;
        isJoystick[port]=0;
        enumeratedJoystick[port]=0;
        isWheel[port]=0;
        enumeratedWheel[port]=0;
        isGamepad[port]=0;
        enumeratedGamepad[port]=0;
        specialWheelModel[port]=0;
        wheelForceDisabled[port]=0;
    }
    std::memset(current,0,sizeof(current));
    std::memset(previous,0,sizeof(previous));
    std::memset(axisResponse,0,sizeof(axisResponse));
}

HRESULT PcInputControllerState::Initialize()
{
    HRESULT result=wheelDirectInput->EnumDevices(4,EnumerateWheelDevice,0,1);
    if(result<0)
    {
        ReportForceError("ERROR: could not enumerate devices\n");
        return result;
    }
    for(int port=0;port<2;++port)
    {
        isJoystick[port]=enumeratedJoystick[port];
        isWheel[port]=enumeratedWheel[port];
        isGamepad[port]=enumeratedGamepad[port];
    }
    DIDEVICEINSTANCEA info;
    if(!enumeratedWheelDevices[0]) return 0;
    if(enumeratedWheelDevices[0])
    {
        devices[0]=enumeratedWheelDevices[0];
        result=devices[0]->EnumObjects(CountWheelForceAxes,&enumeratedForceAxes[0],3);
        if(result<0)
        {
            ReportForceError("ERROR: failed to enumerate force feedback axes for device 0\n");
            return result;
        }
        forceAxisCount[0]=enumeratedForceAxes[0];
        info.dwSize=sizeof(info);
        devices[0]->GetDeviceInfo(&info);
        if(info.guidProduct.Data1==INPUT_DEVICE_LOGITECH_WHEEL) specialWheelModel[0]=1;
        else if(info.guidProduct.Data1==INPUT_DEVICE_LOGITECH_PAD) wheelForceDisabled[0]=1;
    }
    if(enumeratedWheelDevices[1])
    {
        devices[1]=enumeratedWheelDevices[1];
        result=devices[1]->EnumObjects(CountWheelForceAxes,&enumeratedForceAxes[1],3);
        if(result<0)
        {
            ReportForceError("ERROR: failed to enumerate force feedback axes for device 1\n");
            return result;
        }
        forceAxisCount[1]=enumeratedForceAxes[1];
        info.dwSize=sizeof(info);
        devices[0]->GetDeviceInfo(&info);
        if(info.guidProduct.Data1==INPUT_DEVICE_LOGITECH_WHEEL) specialWheelModel[1]=1;
    }
    return 0;
}

HRESULT PcInputControllerState::ConfigureWindow(HWND window)
{
    for(int port=0;port<2;++port)
    {
        if(!enumeratedWheelDevices[port]) continue;
        HRESULT result=enumeratedWheelDevices[port]->SetDataFormat(&c_dfDIJoystick2);
        if(result<0)
        {
            ReportForceError("ERROR: couldn't set data format for wheel on channel %d\n",port);
            return result;
        }
        result=enumeratedWheelDevices[port]->SetCooperativeLevel(window,5);
        if(result<0)
        {
            ReportForceError("ERROR: couldn't set cooperative level for wheel on channel %d\n",port);
            return result;
        }
    }
    return 0;
}

HRESULT PcInputControllerState::Poll(int port)
{
    if(!devices[port])
    {
        ReportForceError("ERROR: trying to read a wheel on channel %d that doesn't have a handle\n",port);
        return 0;
    }
    HRESULT result=devices[port]->Poll();
    if(result<0)
    {
        if(devices[port]->Acquire()>=0)
        {
            result=devices[port]->SendForceFeedbackCommand(16);
            if(result<0)
            {
                ReportForceError("ERROR: ReadChannel %d: failed to set actuators to ON\n",port);
                forceDeviceReady[port]=0;
                return result;
            }
            forceDeviceReady[port]=1;
        }
        return 0;
    }
    if(!forceDeviceReady[port] && forceAxisCount[port])
    {
        result=devices[port]->SendForceFeedbackCommand(16);
        if(result<0)
        {
            ReportForceError("ERROR: ReadChannel %d: failed to set actuators to ON\n",port);
            forceDeviceReady[port]=0;
            return result;
        }
        forceDeviceReady[port]=1;
    }
    std::memcpy(&previous[port],&current[port],sizeof(DIJOYSTATE2));
    result=devices[port]->GetDeviceState(sizeof(DIJOYSTATE2),&current[port]);
    if(result>=0) return 0;
    ReportForceError("ERROR: could not retrieve positional information for wheel on channel %d\n",port);
    if(result==static_cast<HRESULT>(INPUT_DEVICE_INPUT_LOST))
    {
        ReportForceError("Wheel got unplugged on channel %d!\n",port);
        devices[port]=0;
    }
    return result;
}

void PcInputControllerState::BuildAxisResponse(int port,int curve)
{
    for(int i=0;i<1023;++i) axisResponse[port][i]=WheelAxisSample(i,curve);
    axisResponse[port][1023]=axisResponse[port][1022];
}

void PcInputForceBackend::ConfigureDevices(HWND window)
{
    controller.ConfigureWindow(window);
    for(int port=0;port<2;++port)
    {
        if(!controller.devices[port] || !enumeratedWheelDevices[port]) continue;
        const HRESULT result=enumeratedWheelDevices[port]->EnumObjects(
            ConfigureWheelAxis,enumeratedWheelDevices[port],0);
        if(result<0)
            ReportForceError("ERROR: couldn't enumerate objects for wheel on channel %d\n",port);
        else controller.devices[port]=enumeratedWheelDevices[port];
    }
}

void PcInputForceBackend::InitializeForceState()
{
    struct _timeb stamp;

    _ftime(&stamp);
    for(int group=1;group<5;++group)
    {
        std::memset(effectGroups[group].group().active,0,sizeof(effectGroups[group].group().active));
        std::memset(effectGroups[group].group().effects,0,sizeof(effectGroups[group].group().effects));
    }
    for(int port=0;port<2;++port)
    {
        interruptedForce[port]=0;
        pendingForceRestore[port]=0;
        deferredForceActive[port]=0;
        forceTimeCache[0][port]=static_cast<unsigned int>(stamp.time);
        forceTimeCache[1][port]=stamp.millitm;
        forceTimeCache[2][port]=static_cast<unsigned int>(stamp.time);
        forceTimeCache[3][port]=stamp.millitm;
        forceTimeCache[4][port]=0;
        forceTimeCache[5][port]=0;
        for(int effect=0; effect<10; ++effect) deferredEffects[port][effect]=0;
    }
}

void PcInputForceBackend::BuildSineLookup()
{
    for(int i=0;i<360;++i) sineLookup[i]=WheelSineSample(i);
}

PcInputForceBackend::PcInputForceBackend(HWND window)
{
    const HRESULT result=DirectInput8Create(GetModuleHandleA(0),INPUT_DEVICE_DIRECT_INPUT_VERSION,IID_IDirectInput8A,
                                           reinterpret_cast<void**>(&wheelDirectInput),0);
    if(result<0) ReportForceError("ERROR: failed to create a DInput object\n");
    controller.Initialize();
    for(int group=0;group<5;++group) ::new(static_cast<void*>(&effectGroups[group])) PcForceEffectGroup;
    InitializeForceState();
    ConfigureDevices(window);
    BuildSineLookup();
    ReportForceError("EZ Wheel Wrapper v4.60.001\n");
}

void PcInputForceBackend::PollDevices()
{
    for(int port=0;port<2;++port)
        if(controller.devices[port]) controller.Poll(port);
    std::memcpy(joystickSnapshot,controller.current,sizeof(joystickSnapshot));
}

void PcInputForceBackend::SetAxisResponse(int port,int curve)
{
    controller.BuildAxisResponse(port,curve);
    std::memcpy(axisResponseSnapshot,controller.axisResponse,sizeof(axisResponseSnapshot));
}

extern HWND gameWindow;

void InitializePcInputControllers()
{
    if(pcInputForceBackend) return;
    void* memory=::operator new[](sizeof(PcInputForceBackend));
    pcInputForceBackend=memory ? ::new(memory) PcInputForceBackend(gameWindow) : 0;
    pcInputForceBackend->PollDevices();
    for(int port=0;port<2;++port)
        if(pcInputForceBackend->HasDevice(port)) pcInputForceBackend->SetSpringForce(port,0,180,180);
}

void PcForceEffectGroup::Release()
{
    for(int i=0;i<16;++i)
        if(effects[i])
        {
            effects[i]->Release();
            effects[i]=0;
        }
}
PcForceEffectGroup::~PcForceEffectGroup() { Release(); }

void PcInputControllerState::Release()
{
    for(int port=0;port<2;++port)
        if(devices[port])
        {
            devices[port]->Unacquire();
            if(devices[port])
            {
                devices[port]->Release();
                devices[port]=0;
            }
        }
    if(wheelDirectInput)
    {
        wheelDirectInput->Release();
        wheelDirectInput=0;
    }
}
PcInputControllerState::~PcInputControllerState() { Release(); }

PcInputForceBackend::~PcInputForceBackend()
{
    for(int port=0;port<2;++port)
        if(controller.devices[port])
        {
            DIPROPDWORD gain;
            gain.diph.dwSize=sizeof(gain);
            gain.diph.dwHeaderSize=sizeof(gain.diph);
            gain.diph.dwObj=0;
            gain.diph.dwHow=0;
            const HRESULT result=controller.devices[port]->GetProperty(DIPROP_FFGAIN,&gain.diph);
            unsigned int percent;
            if(result<0)
            {
                ReportForceError("ERROR: Failed to get overall force gain\n");
                percent=~0u;
            }
            else percent=(gain.dwData*100u)/10000u;
            if(percent!=100u)
            {
                gain.diph.dwSize=sizeof(gain);
                gain.diph.dwHeaderSize=sizeof(gain.diph);
                gain.diph.dwObj=0;
                gain.diph.dwHow=0;
                gain.dwData=10000;
                ReportForceError("Setting gain to %d\n",100);
                if(controller.devices[port] &&
                   controller.devices[port]->SetProperty(DIPROP_FFGAIN,&gain.diph)<0)
                    ReportForceError("ERROR: Failed to set overall force gain\n");
            }
        }
    effectGroups[2].group().Release();
    effectGroups[3].group().Release();
    effectGroups[4].group().Release();
    effectGroups[1].group().Release();
    controller.Release();
    for(int group=4;group>=0;--group) effectGroups[group].group().~PcForceEffectGroup();
}

namespace
{

struct PreparedForce
{
    DWORD axes[2];
    LONG directions[2];
    DIENVELOPE envelope;
    DICONSTANTFORCE constant;
    DIPERIODIC periodic;
    DIEFFECT parameters;
    PreparedForce(unsigned int axisCount,int value,DWORD duration)
    {
        axes[0]=0;axes[1]=4;directions[0]=1;directions[1]=0;
        envelope.dwSize=20;
        envelope.dwAttackLevel=envelope.dwAttackTime=envelope.dwFadeLevel=envelope.dwFadeTime=0;
        constant.lMagnitude=value;
        periodic.dwMagnitude=static_cast<DWORD>(value);
        periodic.lOffset=0;periodic.dwPhase=0;periodic.dwPeriod=0;
        std::memset(&parameters,0,sizeof(parameters));
        parameters.dwSize=56;parameters.dwFlags=FORCE_EFFECT_CARTESIAN_OBJECT_OFFSETS;
        parameters.dwDuration=duration;parameters.dwGain=10000;
        parameters.dwTriggerButton=~0u;
        parameters.cAxes=axisCount;parameters.rgdwAxes=axes;parameters.rglDirection=directions;
        parameters.lpEnvelope=&envelope;
        parameters.cbTypeSpecificParams=4;parameters.lpvTypeSpecificParams=&constant;
    }
    void MakePeriodic(DWORD period,DWORD fadeTime)
    {
        periodic.dwPeriod=period;envelope.dwFadeTime=fadeTime;
        parameters.cbTypeSpecificParams=16;parameters.lpvTypeSpecificParams=&periodic;
    }
};
HRESULT CreatePreparedForce(PcForceEffectGroup* group,int port,int type,IDirectInputDevice8A** device,
                            const DIEFFECT& parameters,const GUID& guid,const char* error)
{
    const unsigned int index=static_cast<unsigned int>(port)*8u+type;
    if(group->effects[index]) group->Unload(port,type,device);
    HRESULT result=0;
    if(*device)
    {
        result=(*device)->CreateEffect(guid,&parameters,&group->effects[index],0);
        if(result<0) { ReportForceError(error,port);return result; }
    }
    return group->effects[index] ? result:E_FAIL;
}
HRESULT UpdatePreparedForce(PcForceEffectGroup* group,int port,int type,const DIEFFECT& parameters,const char* error)
{
    IDirectInputEffect* effect=group->effects[static_cast<unsigned int>(port)*8u+type];
    if(!effect) return 0;
    const HRESULT result=effect->SetParameters(&parameters,FORCE_EFFECT_SET_DIRECTION_AND_PARAMETERS);
    if(result<0) ReportForceError(error,port);
    return result;
}
bool ForceUnavailable(void* receiver,int port,bool wheelOnly,bool checkDeferred)
{
    return !*ForceDevice(receiver,port)
        || (wheelOnly && ReadForceValue<unsigned int>(receiver,FORCE_BACKEND_OFFSET_WHEEL_FORCE_FILTER+4u*port))
        || (checkDeferred && ReadForceValue<unsigned int>(receiver,FORCE_BACKEND_OFFSET_DEFERRED+4u*port))
        || !ReadForceValue<unsigned int>(receiver,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port);
}

int AccumulateForcePulse(void* receiver,int port,int value,unsigned int secondsOffset,unsigned int millisOffset,unsigned int valueOffset)
{
    struct _timeb stamp;
    _ftime(&stamp);
    const int seconds=static_cast<int>(stamp.time)-ReadForceValue<int>(receiver,secondsOffset+4u*port);
    const int milliseconds=static_cast<int>(stamp.millitm)-ReadForceValue<int>(receiver,millisOffset+4u*port);
    if((seconds==0 && milliseconds<=150) || (seconds==1 && milliseconds+1000<=150))
        value=static_cast<int>(static_cast<unsigned int>(value)+ReadForceValue<unsigned int>(receiver,valueOffset+4u*port));
    WriteForceValue(receiver,millisOffset+4u*port,static_cast<int>(stamp.millitm));
    WriteForceValue(receiver,secondsOffset+4u*port,static_cast<int>(stamp.time));
    WriteForceValue(receiver,valueOffset+4u*port,value);
    return value;
}
const char* const constantCreateError="ERROR: Failed to create constant effect on channel %d\n";
const char* const constantUpdateError="ERROR: Failed to update constant force on channel %d\n";
const char* const periodicCreateError="ERROR: Failed to create periodic effect on channel %d\n";
const char* const periodicUpdateError="ERROR: Failed to update periodic force on channel %d\n";

void ApplySimplePeriodic(void* receiver,int port,int value,int effect,unsigned int cache,const GUID& guid,DWORD period,DWORD activePeriod)
{
    if(ForceUnavailable(receiver,port,true,true)) return;
    PcForceEffectGroup* group=ForceGroup(receiver,FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
    IDirectInputDevice8A** device=ForceDevice(receiver,port);
    const bool playing=group->IsPlaying(port,effect)!=0;
    if(playing && ReadForceValue<int>(receiver,cache+4u*port)==value) return;
    PreparedForce prepared(ReadForceValue<unsigned int>(receiver,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,~0u);
    prepared.MakePeriodic(playing ? activePeriod:period,0);
    if(playing)
    {
        if(UpdatePreparedForce(group,port,effect,prepared.parameters,periodicUpdateError)>=0)
            WriteForceValue(receiver,cache+4u*port,value);
        return;
    }
    const unsigned int index=static_cast<unsigned int>(port)*8u+effect;
    if(!group->effects[index])
    {
        if(CreatePreparedForce(group,port,effect,device,prepared.parameters,guid,periodicCreateError)>=0)
            WriteForceValue(receiver,cache+4u*port,value);
    }
    else if(ReadForceValue<int>(receiver,cache+4u*port)!=value)
    {
        if(UpdatePreparedForce(group,port,effect,prepared.parameters,periodicUpdateError)>=0)
            WriteForceValue(receiver,cache+4u*port,value);
    }
    group->Start(port,effect,device);
}
}

bool PcInputForceBackend::IsEffectTypePlaying(int port,int type)
{
    unsigned int offset;int effect;
    switch(type)
    {
        case 0:offset=FORCE_BACKEND_OFFSET_CONDITION_GROUP;effect=0;break;
        case 1:offset=FORCE_BACKEND_OFFSET_CONSTANT_GROUP;effect=0;break;
        case 2:offset=FORCE_BACKEND_OFFSET_CONDITION_GROUP;effect=1;break;
        case 3:offset=FORCE_BACKEND_OFFSET_CONSTANT_GROUP;effect=1;break;
        case 4:offset=FORCE_BACKEND_OFFSET_PERIODIC_GROUP;effect=0;break;
        case 5:offset=FORCE_BACKEND_OFFSET_PERIODIC_GROUP;effect=1;break;
        case 6:offset=FORCE_BACKEND_OFFSET_PERIODIC_GROUP;effect=2;break;
        case 7:offset=FORCE_BACKEND_OFFSET_CONDITION_GROUP;effect=2;break;
        case 8:offset=FORCE_BACKEND_OFFSET_PERIODIC_GROUP;effect=3;break;
        case 9:return ReadForceValue<int>(this,FORCE_BACKEND_OFFSET_DEFERRED+4u*port)==1;
        default:return false;
    }
    return ForceGroup(this,offset)->IsPlaying(port,effect)!=0;
}

void PcInputForceBackend::SetConstantForce(int port,int value)
{
    if(!*ForceDevice(this,port) || ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_WHEEL_FORCE_DISABLED+4u*port)
       || ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_DEFERRED+4u*port)
       || !ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port)) return;
    PcForceEffectGroup* group=ForceGroup(this,FORCE_BACKEND_OFFSET_CONSTANT_GROUP);
    IDirectInputDevice8A** device=ForceDevice(this,port);
    const unsigned int cache=FORCE_BACKEND_OFFSET_CONSTANT_VALUE+8u*port;
    const bool playing=group->IsPlaying(port,0)!=0;
    if(playing && ReadForceValue<int>(this,cache)==value) return;
    PreparedForce prepared(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,~0u);
    if(playing)
    {
        if(UpdatePreparedForce(group,port,0,prepared.parameters,constantUpdateError)>=0) WriteForceValue(this,cache,value);
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_WHEEL_FORCE_FILTER+4u*port))
        { group->Start(port,0,device);group->Start(port,0,device); }
        return;
    }
    if(!group->effects[static_cast<unsigned int>(port)*8u])
    {
        if(CreatePreparedForce(group,port,0,device,prepared.parameters,GUID_ConstantForce,constantCreateError)>=0) WriteForceValue(this,cache,value);
    }
    else if(ReadForceValue<int>(this,cache)!=value)
    {
        if(UpdatePreparedForce(group,port,0,prepared.parameters,constantUpdateError)>=0) WriteForceValue(this,cache,value);
    }
    group->Start(port,0,device);
}
void PcInputForceBackend::SetDirectionalConstantForce(int port,int value,int angle)
{
    const int product=static_cast<int>(static_cast<unsigned int>(sineLookup[angle%360])*static_cast<unsigned int>(value));
    SetConstantForce(port,product/1000);
}

void PcInputForceBackend::SetSecondaryConstantForce(int port,int value)
{
    value=AccumulateForcePulse(this,port,value,FORCE_BACKEND_OFFSET_SECONDARY_SECONDS,FORCE_BACKEND_OFFSET_SECONDARY_MILLISECONDS,FORCE_BACKEND_OFFSET_SECONDARY_PEAK);
    if(ForceUnavailable(this,port,false,false)) return;
    PcForceEffectGroup* group=ForceGroup(this,FORCE_BACKEND_OFFSET_CONSTANT_GROUP);
    IDirectInputDevice8A** device=ForceDevice(this,port);
    const unsigned int cache=FORCE_BACKEND_OFFSET_SECONDARY_CONSTANT_VALUE+8u*port,index=static_cast<unsigned int>(port)*8u+1;
    const bool playing=group->IsPlaying(port,1)!=0;
    PreparedForce prepared(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,150000);
    if(playing)
    {
        if(ReadForceValue<int>(this,cache)!=value && UpdatePreparedForce(group,port,1,prepared.parameters,constantUpdateError)>=0) WriteForceValue(this,cache,value);
        group->Start(port,1,device);return;
    }
    if(!group->effects[index])
    {
        if(CreatePreparedForce(group,port,1,device,prepared.parameters,GUID_ConstantForce,constantCreateError)>=0) WriteForceValue(this,cache,value);
    }
    else if(ReadForceValue<int>(this,cache)!=value)
    {
        if(UpdatePreparedForce(group,port,1,prepared.parameters,constantUpdateError)>=0) WriteForceValue(this,cache,value);
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_WHEEL_FORCE_FILTER+4u*port)) group->Stop(port,1,device);
    }
    group->Start(port,1,device);
}
void PcInputForceBackend::SetSecondaryDirectionalConstantForce(int port,int value,int angle)
{
    const int product=static_cast<int>(static_cast<unsigned int>(sineLookup[angle%360])*static_cast<unsigned int>(value));
    SetSecondaryConstantForce(port,product/1000);
}

void PcInputForceBackend::SetSquareWaveForce(int port,int value)
{
    value=AccumulateForcePulse(this,port,value,FORCE_BACKEND_OFFSET_SQUARE_SECONDS,FORCE_BACKEND_OFFSET_SQUARE_MILLISECONDS,FORCE_BACKEND_OFFSET_SQUARE_PEAK);
    if(ForceUnavailable(this,port,false,false)) return;
    PcForceEffectGroup* group=ForceGroup(this,FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
    IDirectInputDevice8A** device=ForceDevice(this,port);
    const unsigned int cache=FORCE_BACKEND_OFFSET_SQUARE_WAVE+4u*port,index=static_cast<unsigned int>(port)*8u;
    const bool playing=group->IsPlaying(port,0)!=0;
    PreparedForce prepared(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,150000);
    prepared.MakePeriodic(75000,19999);
    if(playing)
    {
        if(ReadForceValue<int>(this,cache)!=value && UpdatePreparedForce(group,port,0,prepared.parameters,periodicUpdateError)>=0) WriteForceValue(this,cache,value);
        group->Start(port,0,device);return;
    }
    if(!group->effects[index])
    {
        if(CreatePreparedForce(group,port,0,device,prepared.parameters,GUID_Square,periodicCreateError)>=0) WriteForceValue(this,cache,value);
    }
    else if(ReadForceValue<int>(this,cache)!=value)
    {
        if(UpdatePreparedForce(group,port,0,prepared.parameters,periodicUpdateError)>=0) WriteForceValue(this,cache,value);
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_WHEEL_FORCE_FILTER+4u*port)) group->Stop(port,0,device);
    }
    group->Start(port,0,device);
}
void PcInputForceBackend::SetSineWaveForce(int port,int value)
{ ApplySimplePeriodic(this,port,value,1,FORCE_BACKEND_OFFSET_SINE_WAVE,GUID_Sine,65000,64999); }
void PcInputForceBackend::SetAlternateSquareWaveForce(int port,int value)
{ ApplySimplePeriodic(this,port,value,2,FORCE_BACKEND_OFFSET_ALTERNATE_SQUARE_WAVE,GUID_Square,100000,100000); }

void PcInputForceBackend::SetOverrideDamperCoefficient(int port,int value)
{
    PcForceEffectGroup* group=ForceGroup(this,FORCE_BACKEND_OFFSET_CONDITION_GROUP);
    if(group->IsPlaying(port,1))
    {
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port)) StopEffectType(port,2);
        group->active[static_cast<unsigned int>(port)*8u+1]=0;
        WriteForceValue(this,FORCE_BACKEND_OFFSET_RESTORE_DAMPER+4u*port,1);
    }
    if(group->IsPlaying(port,0))
    {
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port)) StopEffectType(port,0);
        group->active[static_cast<unsigned int>(port)*8u]=0;
        WriteForceValue(this,FORCE_BACKEND_OFFSET_RESTORE_SPRING+4u*port,1);
    }
    if(ForceUnavailable(this,port,false,true)) return;
    const bool playing=group->IsPlaying(port,2)!=0;
    const unsigned int cache=FORCE_BACKEND_OFFSET_DAMPER_OVERRIDE+4u*port,index=static_cast<unsigned int>(port)*8u+2;
    if(playing && ReadForceValue<int>(this,cache)==value) return;
    const int coefficient=static_cast<int>(0u-static_cast<unsigned int>(value));
    DWORD conditions[12]={0,static_cast<DWORD>(coefficient),static_cast<DWORD>(coefficient),10000,10000,0,0,8000,8000,8000,8000,500};
    PreparedForce prepared(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,~0u);
    prepared.parameters.lpEnvelope=0;
    prepared.parameters.cbTypeSpecificParams=prepared.parameters.cAxes*24;
    prepared.parameters.lpvTypeSpecificParams=conditions;
    IDirectInputDevice8A** device=ForceDevice(this,port);
    if(playing)
    {
        if(group->UpdateCondition(port,2,prepared.parameters)>=0) WriteForceValue(this,cache,value);
        return;
    }
    if(!group->effects[index])
    {
        if(group->CreateCondition(port,2,device,prepared.parameters,GUID_Damper)>=0) WriteForceValue(this,cache,value);
    }
    else if(ReadForceValue<int>(this,cache)!=value)
    {
        if(group->UpdateCondition(port,2,prepared.parameters)>=0) WriteForceValue(this,cache,value);
    }
    group->Start(port,2,device);
}

void PcInputForceBackend::SetSurfaceForce(int port,int type,int value,int period)
{
    if(period>150) period=150;
    if(ForceUnavailable(this,port,true,true)) return;
    const GUID* guid=0;
    switch(type)
    {
        case 0:guid=&GUID_Square;break;case 1:guid=&GUID_Sine;break;
        case 2:guid=&GUID_Triangle;break;case 3:guid=&GUID_SawtoothUp;break;
        case 4:guid=&GUID_SawtoothDown;break;default:break;
    }
    PcForceEffectGroup* group=ForceGroup(this,FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
    IDirectInputDevice8A** device=ForceDevice(this,port);
    const unsigned int cache=FORCE_BACKEND_OFFSET_SURFACE_FORCE+12u*port,index=static_cast<unsigned int>(port)*8u+3;
    const bool playing=group->IsPlaying(port,3)!=0;
    const bool missing=!group->effects[index];
    const bool equal=(!playing && missing) ? false:
        ReadForceValue<int>(this,cache)==type && ReadForceValue<int>(this,cache+4)==value && ReadForceValue<int>(this,cache+8)==period;
    if(playing && equal) return;
    PreparedForce prepared(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port),value,~0u);
    prepared.MakePeriodic(static_cast<DWORD>(period)*1000u,0);
    HRESULT result=0;
    if(!playing && missing)
        result=CreatePreparedForce(group,port,3,device,prepared.parameters,*guid,periodicCreateError);
    else if(!equal)
    {
        if(ReadForceValue<int>(this,cache)!=type)
        {
            group->Unload(port,3,device);
            result=CreatePreparedForce(group,port,3,device,prepared.parameters,*guid,periodicCreateError);
            if(playing) group->Start(port,3,device);
        }
        else result=UpdatePreparedForce(group,port,3,prepared.parameters,periodicUpdateError);
    }
    if(!equal && result>=0)
    {
        WriteForceValue(this,cache,type);WriteForceValue(this,cache+4,value);WriteForceValue(this,cache+8,period);
    }
    if(!playing) group->Start(port,3,device);
}

void PcInputForceBackend::SuspendForceEffects(int port)
{
    if(ForceUnavailable(this,port,false,true)) return;
    WriteForceValue(this,FORCE_BACKEND_OFFSET_DEFERRED+4u*port,1);
    PcForceEffectGroup* conditions=ForceGroup(this,FORCE_BACKEND_OFFSET_CONDITION_GROUP);
    PcForceEffectGroup* periodic=ForceGroup(this,FORCE_BACKEND_OFFSET_PERIODIC_GROUP);
    const unsigned int flags=FORCE_BACKEND_OFFSET_PENDING_EFFECTS+40u*port;
    IDirectInputDevice8A** device=ForceDevice(this,port);
    if(conditions->IsPlaying(port,0))
    {
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port) && conditions->IsPlaying(port,0)) conditions->Stop(port,0,device);
        WriteForceValue(this,flags,1);
    }
    if(ForceGroup(this,FORCE_BACKEND_OFFSET_CONSTANT_GROUP)->IsPlaying(port,0)) { StopEffectGroupZero(port);WriteForceValue(this,flags+4,1); }
    if(conditions->IsPlaying(port,1))
    {
        if(ReadForceValue<unsigned int>(this,FORCE_BACKEND_OFFSET_AXIS_COUNT+4u*port) && conditions->IsPlaying(port,1)) conditions->Stop(port,1,device);
        WriteForceValue(this,flags+8,1);
    }
    if(periodic->IsPlaying(port,1)) { StopEffectGroupOne(port);WriteForceValue(this,flags+20,1); }
    if(periodic->IsPlaying(port,2)) { StopEffectGroupTwo(port);WriteForceValue(this,flags+24,1); }
    if(conditions->IsPlaying(port,2)) { RestoreInterruptedEffects(port);WriteForceValue(this,flags+28,1); }
    if(periodic->IsPlaying(port,3)) { StopEffectGroupThree(port);WriteForceValue(this,flags+32,1); }
}
