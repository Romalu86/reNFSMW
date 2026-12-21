#include "PcCombinedInputDevice.hpp"
#include <cstddef>

#include "PcInputForceBackend.hpp"

// Native concrete overrides: empty bodies below are complete observed RETs.
bool PcCombinedInputDevice::IsConnected() { return true; }
void PcCombinedInputDevice::StartVibration() {}
void PcCombinedInputDevice::HandleControllerErrorPC() {}

UTL::COM::IUnknown* PcCombinedInputDevice::GetInterfaces()
{
    return this ? static_cast<IFeedback*>(this) : 0;
}

void PcCombinedInputDevice::PauseEffects()
{
    int port = GetDeviceIndex();
    if (!pcInputForceBackend->HasDevice(port))
        return;
    // Each expression reloads the global, preserving the native call sequence.
    pcInputForceBackend->StopEffectGroupZero(port);
    pcInputForceBackend->StopEffectGroupThree(port);
    pcInputForceBackend->StopEffectTypeTwo(port);
    pcInputForceBackend->ResumeDeferredEffects(port);
    pcInputForceBackend->RestoreInterruptedEffects(port);
    pcInputForceBackend->SetSpringForce(port, 0, 200, 200);
}

void PcCombinedInputDevice::ResumeEffects() {}
void PcCombinedInputDevice::ResetEffects() { PauseEffects(); }
void PcCombinedInputDevice::BeginUpdate() {}
void PcCombinedInputDevice::EndUpdate() {}
void PcCombinedInputDevice::UpdateRoadNoise(bool, const SimSurface&, float) {}
void PcCombinedInputDevice::UpdateTireSkid(bool, const SimSurface&, float) {}
void PcCombinedInputDevice::UpdateTireSlip(bool, const SimSurface&, float) {}
void PcCombinedInputDevice::UpdateRPM(float, float, float) {}
void PcCombinedInputDevice::UpdateShiftPotential(ShiftPotential) {}
void PcCombinedInputDevice::UpdateNOS(bool, float) {}
void PcCombinedInputDevice::UpdateEngineBlown(bool) {}
void PcCombinedInputDevice::UpdateShifting(bool) {}
void PcCombinedInputDevice::ReportCollision(const Sim::Collision::Info&, bool) {}

namespace
{
const PcControlRecord defaultPcControlRecords[76] = {
    { "GAME_ACTION_GAS", { {1,200,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_BRAKE", { {1,208,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_STEERLEFT", { {1,203,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_STEERRIGHT", { {1,205,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_HANDBRAKE", { {1,57,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_GAMEBREAKER", { {1,157,0}, {1,34,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_NOS", { {1,56,0}, {1,45,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_SHIFTDOWN", { {1,29,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_SHIFTUP", { {1,42,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "GAME_ACTION_RESET", { {1,19,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_ENGAGE_EVENT", { {1,28,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_PAD_DOWN", { {1,48,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_PAD_LEFT", { {1,50,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_PAD_RIGHT", { {1,15,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_B2", { {1,20,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "CAM_ACTION_CHANGE", { {1,46,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "CAM_ACTION_LOOKBACK", { {1,38,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "CAM_ACTION_PULLBACK", { {1,25,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_PAUSEREQUEST", { {1,1,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_LEFT", { {1,203,0}, {0,0,0}, {3,0,3}, {0,0,0} } },
    { "FE_ACTION_RIGHT", { {1,205,0}, {0,0,0}, {3,0,1}, {0,0,0} } },
    { "FE_ACTION_UP", { {1,200,0}, {0,0,0}, {3,0,0}, {0,0,0} } },
    { "FE_ACTION_DOWN", { {1,208,0}, {0,0,0}, {3,0,2}, {0,0,0} } },
    { "HUDACTION_SKIPNIS", { {1,28,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "HUDACTION_NEXTSONG", { {1,20,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_W", { {1,17,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_A", { {1,30,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_S", { {1,31,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_D", { {1,32,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_RTRIGGER", { {1,59,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_LTRIGGER", { {1,60,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_BACKSLASH", { {1,43,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_ACCEPT", { {1,28,0}, {0,0,0}, {2,0,1}, {0,0,0} } },
    { "FE_ACTION_CANCEL", { {1,1,0}, {0,0,0}, {2,0,2}, {0,0,0} } },
    { "FE_ACTION_START", { {1,57,0}, {0,0,0}, {2,0,9}, {0,0,0} } },
    { "FE_ACTION_LTRIG", { {1,10,0}, {0,0,0}, {2,0,4}, {0,0,0} } },
    { "FE_ACTION_RTRIG", { {1,11,0}, {0,0,0}, {2,0,5}, {0,0,0} } },
    { "FE_ACTION_B0", { {1,4,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_B1", { {1,50,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_B3", { {1,5,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_B4", { {1,3,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "FE_ACTION_B5", { {1,2,0}, {0,0,0}, {2,0,0}, {0,0,0} } },
    { "DEBUG_ACTION_TOGGLECAM", { {1,24,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "DEBUG_ACTION_TOGGLECARCOLOR", { {1,23,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_Z", { {1,44,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_X", { {1,45,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_C", { {1,46,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_V", { {1,47,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_F1", { {1,59,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_MINUS", { {1,12,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_EQUALS", { {1,13,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_LBRACKET", { {1,26,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_RBRACKET", { {1,27,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_LALT", { {1,56,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_RALT", { {1,184,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_NUMPADENTER", { {1,156,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_PAGEUP", { {1,201,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_PAGEDOWN", { {1,209,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_RETURN", { {1,28,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_ESCAPE", { {1,1,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_SPACE", { {1,57,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_INSERT", { {1,210,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_BACK", { {1,14,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_NUMPAD1", { {1,79,0}, {0,0,0}, {2,0,6}, {0,0,0} } },
    { "SC_NUMPAD2", { {1,80,0}, {0,0,0}, {5,0,1}, {0,0,0} } },
    { "SC_NUMPAD3", { {1,81,0}, {0,0,0}, {7,0,2}, {0,0,0} } },
    { "SC_NUMPAD4", { {1,75,0}, {0,0,0}, {4,0,0}, {0,0,0} } },
    { "SC_NUMPAD5", { {1,76,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_NUMPAD6", { {1,77,0}, {0,0,0}, {5,0,0}, {0,0,0} } },
    { "SC_NUMPAD7", { {1,71,0}, {0,0,0}, {2,0,4}, {0,0,0} } },
    { "SC_NUMPAD8", { {1,72,0}, {0,0,0}, {4,0,1}, {0,0,0} } },
    { "SC_NUMPAD9", { {1,73,0}, {0,0,0}, {6,0,2}, {0,0,0} } },
    { "SC_NUMPAD0", { {1,82,0}, {0,0,0}, {4,0,2}, {0,0,0} } },
    { "SC_DECIMAL", { {1,83,0}, {0,0,0}, {5,0,2}, {0,0,0} } },
    { "SC_SUBTRACT", { {1,74,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
    { "SC_ADD", { {1,78,0}, {0,0,0}, {0,0,0}, {0,0,0} } },
};
}
#pragma bss_seg(push, ".bss$762")
PcControlRecord pcControlRecords[76];
#pragma bss_seg(pop)

#include "PcSteeringWheel.hpp"
#include "PCMouseInput.hpp"
#include "../../../indep/bware/inc/bMemoryAllocator.hpp"
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include "../../../indep/bware/inc/bware.hpp"

enum eLanguages;
eLanguages GetCurrentLanguage();
void GetLocalizedString(char*,unsigned int,unsigned int);

unsigned int bStringHashUpper(const char*);
extern int windowIsActive;

RealInput::Device* pcJoystickProviders[8];
RealInput::Device* pcKeyboardProvider;
RealInput::Device* pcMouseProvider;

// SDK PC expanded joystick state, with its exact native producer widths.
typedef RealInput::Device::Data::Joystick PcJoystickInputState;
static PcJoystickInputState initialJoystickState;
static unsigned char primaryPressed,primaryReleased;
static unsigned char secondaryPressed,secondaryReleased;
static unsigned char middlePressed,middleReleased;

RealInput::Interface* pcInputPlatform;
static int registeredJoystickCount;

namespace
{
const char* ProviderProductName(RealInput::Device* provider)
{
    return provider->GetInfo()->productName;
}

// Native006283D0..0062840E, called by the provider factory callback.
int RegisterPcInputProvider(RealInput::Device* provider,unsigned int,RealInput::Interface*)
{
    const int kind=static_cast<int>(provider->GetInfo()->mType);
    if(kind==1) pcKeyboardProvider=provider;
    else if(kind==2) pcMouseProvider=provider;
    else pcJoystickProviders[registeredJoystickCount++]=provider;
    return 1;
}

// Native00628410..00628493. The allocator reuses its existing canonical global.
void InitializePcInputPlatform()
{
    std::memcpy(pcControlRecords,defaultPcControlRecords,sizeof(pcControlRecords));
    for(unsigned idx=0;idx<sizeof(pcJoystickProviders)/sizeof(pcJoystickProviders[0]);++idx) pcJoystickProviders[idx]=0;
    RealInput::ConfigOptions description={gMemoryAllocator,0,RegisterPcInputProvider,0,32,0};
    pcInputPlatform=RealInput::Interface::CreateInstance(description);
    pcInputPlatform->AddRef();
}

// Native006284A0..006284D0. Poll once, then drain the actual event ring.
void PollPcInputPlatform()
{
    pcInputPlatform->Update();
    while(pcInputPlatform->GetEvent()) {}
}

float ReadPcAxisHalf(int value,int negative)
{
    long double result=(32767.5L-value)*(negative ? -1.0L:1.0L);
    return static_cast<float>((result>0 ? result:0)*0.0000305180437862873077392578125f);
}
}

// Native00628BF0..00628BF7. The scalar count is stored, not a fixed capacity.
int PcCombinedInputDevice::GetNumDeviceScalar()
{
    return scalarCount;
}

// Native00634CC0..00634CD2; the actual secondary-device virtual is IsConnected.
bool PcCombinedInputDevice::IsWheel()
{
    ISteeringWheel* wheel=steeringWheel;
    if (wheel) {
        return wheel->IsConnected();
    }
    return false;
}
UTL::COM::IUnknown* PcCombinedInputDevice::GetSecondaryDevice()
{
    return steeringWheel;
}

// Native00634DA0..00634DEE. The receiver is intentionally not dereferenced.
unsigned int InputDevice::PcGetStoredDeviceNameHash(int kind)
{
    RealInput::Device* provider;
    switch (kind) {
        case 1: provider=pcKeyboardProvider; break;
        case 3: provider=pcJoystickProviders[0]; break;
        default: return bStringHashUpper("");
    }
    RealInput::Device::Info* info=provider ? provider->GetInfo() : 0;
    if(!info) return bStringHashUpper("");
    const char* productName=info->productName;
    return productName ? bStringHashUpper(productName) : 0;
}

// Native0063F850..0063F99C, including the original0x230-byte snapshot and
// special product hash. The full concrete lifetime is defined below.
void PcCombinedInputDevice::Initialize()
{
    if(GetDeviceIndex()!=0) return;
    pcRawMousePrimary=primaryPressed=primaryReleased=0;
    pcRawMouseSecondary=secondaryPressed=secondaryReleased=0;
    pcRawMouseMiddle=middlePressed=middleReleased=0;
    pcRawMouseWheel=0;
    scalarCount=0;
    for(int i=0;i<76;++i)
    {
        fDeviceScalar[i].InitializeDeviceScalar(kAnalogButton,pcControlRecords[i].name,
                                               fPrevValues+i,fCurrentValues+i);
        ++scalarCount;
    }
    if(pcJoystickProviders[0])
    {
        pcJoystickProviders[0]->Update();
        std::memcpy(&initialJoystickState,pcJoystickProviders[0]->GetData(),sizeof(initialJoystickState));
        if(bStringHashUpper(ProviderProductName(pcJoystickProviders[0]))==0x5FB6CCBAu)
        {
            initialJoystickState.position[1]=0xFFFF;
            initialJoystickState.rotation[2]=0xFFFF;
        }
    }
    else std::memset(&initialJoystickState,0,sizeof(initialJoystickState));
    PcResetStoredControlBindings();
}

// Native00628940..00628BB5, including its direction tables. No device-index
// bounds or extra clamps are added to the observed binding contract.
float PcCombinedInputDevice::GetBindingValue(int control,int binding)
{
    const PcControlBinding& input=pcControlRecords[control].bindings[binding];
    if(input.type==1) return pcKeyboardProvider->GetKeyState(input.device) ? 1.0f:0.0f;
    if(input.type<2 || input.type>9) return 0.0f;
    RealInput::Device* provider=pcJoystickProviders[input.device];
    if(!provider) return 0.0f;
    const PcJoystickInputState* state=&provider->GetData()->mJoystick;
    if(input.type==2) return static_cast<int>(state->buttons[input.object])*0.0078125f;
    if(input.type==3)
    {
        const unsigned int angle=state->pov[0];
        switch(static_cast<unsigned int>(input.object))
        {
            case 0: return angle==31500 || angle==0 || angle==4500 ? 1.0f:0.0f;
            case 1: return angle==4500 || angle==9000 || angle==13500 ? 1.0f:0.0f;
            case 2: return angle==13500 || angle==18000 || angle==22500 ? 1.0f:0.0f;
            case 3: return angle==22500 || angle==27000 || angle==31500 ? 1.0f:0.0f;
            default: return 0.0f;
        }
    }
    const int axis=input.type<=5 ? state->position[input.object==0 ? 0:input.object==1 ? 1:2]
        : input.type<=7 ? state->rotation[input.object==0 ? 0:input.object==1 ? 1:2]
        : state->slider[input.object];
    return ReadPcAxisHalf(axis,input.type==5 || input.type==7 || input.type==9);
}

// This local helper holds the native628940 result inST0 through the caller's
// ordered comparison, avoiding an extra float store between the two bodies.
void PcCombinedInputDevice::AccumulateBinding(int control,int binding,float* value)
{
    const float incoming=GetBindingValue(control,binding);
    *value=*value>incoming ? *value:incoming;
}

// Native006349B0..00634B44. Raw mouse transitions precede provider polling;
// each of the76scalars takes the ordered maximum of its fourbindings.
void PcCombinedInputDevice::PollDevice()
{
    if(GetDeviceIndex()!=0 || !windowIsActive) return;
    if(assignmentActive)
    {
        PollControlAssignment();
        return;
    }
    std::memcpy(fPrevValues,fCurrentValues,256*sizeof(float));
    if(!pcKeyboardProvider) return;
    pcRawMouseWheel=pcMouseProvider->GetData()->mMouse.mZ;
    pcMouseProvider->GetData()->mMouse.mZ=0;
    unsigned char button=pcMouseProvider->GetData()->mMouse.mButtons[0]!=0;
    primaryPressed=static_cast<unsigned char>((pcRawMousePrimary==0)&button);
    primaryReleased=static_cast<unsigned char>((button==0)&pcRawMousePrimary);
    pcRawMousePrimary=button;
    button=pcMouseProvider->GetData()->mMouse.mButtons[1]!=0;
    secondaryPressed=static_cast<unsigned char>((pcRawMouseSecondary==0)&button);
    secondaryReleased=static_cast<unsigned char>((button==0)&pcRawMouseSecondary);
    pcRawMouseSecondary=button;
    button=pcMouseProvider->GetData()->mMouse.mButtons[2]!=0;
    middlePressed=static_cast<unsigned char>((pcRawMouseMiddle==0)&button);
    middleReleased=static_cast<unsigned char>((button==0)&pcRawMouseMiddle);
    pcRawMouseMiddle=button;
    PollPcInputPlatform();
    for(int control=0;control<76;++control)
    {
        fCurrentValues[control]=0.0f;
        for(int binding=0;binding<4;++binding)
            if(pcControlRecords[control].bindings[binding].type)
                AccumulateBinding(control,binding,fCurrentValues+control);
    }
}

// Native006285F0..006287BE. Duplicate bindings are removed only from the
// nineteen remappable controls; keyboard and joystick occupy separate pairs.
void PcCombinedInputDevice::AssignControlBinding(RealInput::Event* event,const PcControlBinding& input)
{
    RealInput::Device* provider=event->mpDevice;
    const bool joystick=static_cast<int>(provider->GetInfo()->mType)==3;
    const int first=joystick ? 2:0;
    const int second=joystick ? 3:1;
    const int control=assignmentControl;
    const int selected=assignmentSlot;
    PcControlBinding* slots=pcControlRecords[control].bindings;
    if(selected==second && slots[first].type==0) slots[first]=input;
    else if(selected==second && std::memcmp(&slots[first],&input,sizeof(input))==0)
        slots[second]=PcControlBinding();
    else if(selected==first && std::memcmp(&slots[second],&input,sizeof(input))==0)
    {
        slots[first]=input;
        slots[second]=PcControlBinding();
    }
    else slots[selected]=input;
    for(int other=0;other<19;++other)
    {
        if(other==control) continue;
        slots=pcControlRecords[other].bindings;
        if(std::memcmp(&slots[first],&input,sizeof(input))==0)
        {
            slots[first]=slots[second];
            slots[second]=PcControlBinding();
        }
        else if(std::memcmp(&slots[second],&input,sizeof(input))==0)
            slots[second]=PcControlBinding();
    }
}

// Native00634490..006348F4, including the six-way category table. The
// translation limits and original first-device binding convention are retained.
bool PcCombinedInputDevice::TryAssignJoystickControl(RealInput::Event* event)
{
    PcControlBinding input={};
    const unsigned int category=static_cast<unsigned int>(event->mObject);
    const int object=static_cast<int>(event->mObjectIndex);
    if(category==1)
    {
        input.type=2;
        input.object=object;
    }
    else if(category==6)
    {
        RealInput::Device* provider=event->mpDevice;
        const PcJoystickInputState* state=&provider->GetData()->mJoystick;
        const unsigned int angle=state->pov[object];
        input.type=3;
        if(angle==0) input.object=0;
        else if(angle==9000) input.object=1;
        else if(angle==18000) input.object=2;
        else if(angle==27000) input.object=3;
        else return false;
    }
    else if(category==3 || category==4)
    {
        RealInput::Device* provider=event->mpDevice;
        const PcJoystickInputState& state=provider->GetData()->mJoystick;
        const int lowType=category==3 ? 4:6;
        const unsigned int offset=category==3
            ? static_cast<unsigned int>(object)*sizeof(state.position)
            : offsetof(PcJoystickInputState,rotation);
        const unsigned char* values=reinterpret_cast<const unsigned char*>(&state)+offset;
        const unsigned char* initial=reinterpret_cast<const unsigned char*>(&initialJoystickState)+offset;
        for(int component=0;component<3;++component)
        {
            unsigned int value,original;
            std::memcpy(&value,values+component*sizeof(int),sizeof(value));
            std::memcpy(&original,initial+component*sizeof(int),sizeof(original));
            if(value==original) continue;
            if(value<=512u) input.type=lowType;
            else if(value>=65023u) input.type=lowType+1;
            else continue;
            input.object=component;
            AssignControlBinding(event,input);
            return true;
        }
        return false;
    }
    else if(category==5)
    {
        RealInput::Device* provider=event->mpDevice;
        const PcJoystickInputState* state=&provider->GetData()->mJoystick;
        const unsigned int value=static_cast<unsigned int>(state->slider[object]);
        if(value<=512u) input.type=8;
        else if(value>=65023u) input.type=9;
        else return false;
        input.object=object;
    }
    else return false;
    AssignControlBinding(event,input);
    return true;
}

// Native00634900..006349AD. Escape cancels keyboard capture; accepted joystick
// changes and successful key assignments clear capture after their real update.
void PcCombinedInputDevice::PollControlAssignment()
{
    pcInputPlatform->Update();
    for(RealInput::Event* event=pcInputPlatform->GetEvent();event;event=pcInputPlatform->GetEvent())
    {
        RealInput::Device* provider=event->mpDevice;
        const int kind=static_cast<int>(provider->GetInfo()->mType);
        if(kind==1)
        {
            const int key=static_cast<int>(event->mObjectIndex);
            if(key==1) assignmentActive=false;
            else if(assignmentKind==1 && static_cast<int>(event->mType)==2)
            {
                const PcControlBinding input={1,key,0};
                AssignControlBinding(event,input);
                assignmentActive=false;
            }
        }
        else if(kind==3 && assignmentKind==3)
        {
            const int type=static_cast<int>(event->mType);
            if((type==2 || type==4) && TryAssignJoystickControl(event))
                assignmentActive=false;
        }
    }
}

namespace
{
const PcControlBinding controllerBindingProfiles[11][24][2] = {
    {
        { {2,0,1}, {0,0,0} },
        { {2,0,0}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,8}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,1}, {6,0,2} },
        { {2,0,0}, {7,0,2} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,8}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,9}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {4,0,2}, {0,0,0} },
        { {5,0,2}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {7,0,1}, {0,0,0} },
        { {6,0,1}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {2,0,8}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {0,0,0}, {4,0,0} },
        { {0,0,0}, {5,0,0} },
        { {0,0,0}, {4,0,1} },
        { {0,0,0}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {4,0,1}, {2,0,0} },
        { {6,0,2}, {2,0,2} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,5}, {2,0,11} },
        { {2,0,4}, {2,0,10} },
        { {2,0,6}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,9}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,1}, {0,0,0} },
        { {2,0,0}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {2,0,10}, {0,0,0} },
        { {2,0,9}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,8}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {8,0,0}, {0,0,0} },
        { {9,0,0}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,0}, {2,0,9} },
        { {2,0,1}, {2,0,8} },
        { {0,0,0}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {8,0,0}, {0,0,0} },
        { {9,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,1}, {0,0,0} },
        { {2,0,0}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,8}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {8,0,0}, {0,0,0} },
        { {9,0,0}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {2,0,0}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {5,0,1}, {0,0,0} },
        { {4,0,1}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,9}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {4,0,1}, {0,0,0} },
        { {5,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
    },
    {
        { {2,0,0}, {0,0,0} },
        { {2,0,2}, {0,0,0} },
        { {4,0,0}, {0,0,0} },
        { {5,0,0}, {0,0,0} },
        { {2,0,1}, {0,0,0} },
        { {2,0,3}, {0,0,0} },
        { {2,0,6}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,5}, {0,0,0} },
        { {3,0,0}, {0,0,0} },
        { {3,0,2}, {0,0,0} },
        { {3,0,3}, {0,0,0} },
        { {3,0,1}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,4}, {0,0,0} },
        { {0,0,0}, {0,0,0} },
        { {2,0,7}, {0,0,0} },
        { {3,0,3}, {4,0,0} },
        { {3,0,1}, {5,0,0} },
        { {3,0,0}, {4,0,1} },
        { {3,0,2}, {5,0,1} },
        { {0,0,0}, {0,0,0} },
    },
};

// Native00627BA0: stop at the first returned effect, without inspecting its GUID.
BOOL CALLBACK FindDefaultBindingEffect(const DIEFFECTINFOA*,void* context)
{
    *static_cast<bool*>(context)=true;
    return DIENUM_STOP;
}
// Native00628530: preserve native flags0x10 and ignored EnumEffects HRESULT.
bool HasDefaultBindingEffect()
{
    bool found=false;
    if(pcJoystickProviders[0])
    {
        IDirectInputDevice8A* device=static_cast<IDirectInputDevice8A*>(pcJoystickProviders[0]->GetInfo()->directInputDevice);
        device->EnumEffects(FindDefaultBindingEffect,&found,0x10);
    }
    return found;
}
}

// Native0063CD80..0063F842: exact product-hash tables and effect-selected
// fallback. Only joystick slots2/3 of the first24named records are replaced.
void InputDevice::PcResetStoredControlBindings()
{
    const unsigned int hash=bStringHashUpper(pcJoystickProviders[0]
        ? ProviderProductName(pcJoystickProviders[0]):"");
    const PcControlBinding (*profile)[2];
    switch(hash)
    {
        case 0x2829B425u: profile=controllerBindingProfiles[0]; break;
        case 0x2E19C5A5u: profile=controllerBindingProfiles[1]; break;
        case 0x3F5996E0u: profile=controllerBindingProfiles[2]; break;
        case 0x48C6C364u: profile=controllerBindingProfiles[3]; break;
        case 0x5FB6CCBAu: profile=controllerBindingProfiles[4]; break;
        case 0x6006C8BCu: profile=controllerBindingProfiles[1]; break;
        case 0x79046F57u: profile=controllerBindingProfiles[5]; break;
        case 0x89E99E26u: profile=controllerBindingProfiles[1]; break;
        case 0xADDE9F04u: profile=controllerBindingProfiles[6]; break;
        case 0xB7C24363u: profile=controllerBindingProfiles[7]; break;
        case 0xB84BC4E5u: profile=controllerBindingProfiles[8]; break;
        default: profile=controllerBindingProfiles[HasDefaultBindingEffect() ? 10:9]; break;
    }
    for(int row=0;row<24;++row)
    {
        pcControlRecords[row].bindings[2]=profile[row][0];
        pcControlRecords[row].bindings[3]=profile[row][1];
    }
}

#include <new>
void WideStringToPackedString(char*,int,const unsigned short*);
int bStrLen(const char*);
unsigned char pcInputAxisNameEndsInZero;
namespace PcInput { int gameInputDeviceCount; }
using PcInput::gameInputDeviceCount;
namespace
{

// Whole native6282E0..62839D, including its original encoding conversions.
void DetectPcInputAxisNameSuffix()
{
    pcInputAxisNameEndsInZero=0;
    if(!pcJoystickProviders[0]) return;
    IDirectInputDevice8A* device=static_cast<IDirectInputDevice8A*>(pcJoystickProviders[0]->GetInfo()->directInputDevice);
    DIDEVICEOBJECTINSTANCEA information={};
#if defined(_MSC_VER) && defined(_M_IX86)
    static_assert(sizeof(information)==0x13C,"Native object information extent");
#endif
    information.dwSize=sizeof(information);
    if(device->GetObjectInfo(&information,4,2)!=0) return;
    wchar_t wideName[260]={};
    MultiByteToWideChar(0,0,information.tszName,-1,wideName,260);
    char packedName[260];
    WideStringToPackedString(packedName,260,reinterpret_cast<const unsigned short*>(wideName));
    if(packedName[bStrLen(packedName)-1]=='0') pcInputAxisNameEndsInZero=1;
}
}

// Scalar members construct normally; scalar values and capture state are
// initialized only along the first-device path.
PcCombinedInputDevice::PcCombinedInputDevice(int index):InputDevice(index),IFeedback(this)
{
    scalarCount=0;
    if(gameInputDeviceCount==0)
    {
        InitializePcInputPlatform();
        fDeviceScalar=scalars;
        fPrevValues=previousValues;
        fCurrentValues=currentValues;
        std::memset(fPrevValues,0,0x400);
        std::memset(fCurrentValues,0,0x400);
        assignmentActive=false;
        assignmentKind=1;
        assignmentControl=0;
        assignmentSlot=0;
    }
    void* memory=::operator new[](sizeof(PcSteeringWheel));
    PcSteeringWheel* wheel=memory ? ::new(memory) PcSteeringWheel(index):0;
    steeringWheel=wheel;
    DetectPcInputAxisNameSuffix();
    ++gameInputDeviceCount;
}

// Native634D00..634D9A: native base teardown follows the wheel destruction.
PcCombinedInputDevice::~PcCombinedInputDevice()
{
    if(--gameInputDeviceCount==0) pcInputPlatform->Release();
    PcSteeringWheel* wheel=steeringWheel;
    if(wheel) delete wheel;
}

// Native63CD10..63CD72. Full1858-byte class size reaches the real allocator.
InputDevice* PcCombinedInputDevice::Construct(int index)
{
    return new PcCombinedInputDevice(index);
}
// Actual native886B80 registration; existing factory template has0newcredit.
InputDevice::Prototype gameInputDevicePrototype(UCrc32("GameDevice"),&PcCombinedInputDevice::Construct);

void* PcCombinedInputDevice::operator new(unsigned int) noexcept
{ return gFastMem.Alloc(0x1858,0); }
void PcCombinedInputDevice::operator delete(void* memory,unsigned int)
{ InputDevice::operator delete(memory,0x1858); }

void PcCombinedInputDevice::StartControlAssignment(int kind,int control,bool primary)
{
    assignmentActive=true;
    assignmentKind=kind;
    assignmentControl=control;
    if(kind==1) assignmentSlot=primary ? 0:1;
    else if(kind==3) assignmentSlot=primary ? 2:3;
}
bool PcCombinedInputDevice::HasJoystick() const
{
    return pcJoystickProviders[0]!=0;
}

const char* PcCombinedInputDevice::GetDeviceName(int kind) const
{
    RealInput::Device* provider=kind==1 ? pcKeyboardProvider : kind==3 ? pcJoystickProviders[0] : 0;
    return provider && provider->GetInfo() ? provider->GetInfo()->productName : "";
}

bool PcCombinedInputDevice::IsControlAssignmentActive() const
{ return assignmentActive; }

unsigned int GetPcControlNameHash(int control)
{ return bStringHash(pcControlRecords[control].name); }

void ResetPcKeyboardControlBindings()
{
    for(int row=0;row<19;++row)
    {
        pcControlRecords[row].bindings[0]=defaultPcControlRecords[row].bindings[0];
        pcControlRecords[row].bindings[1]=defaultPcControlRecords[row].bindings[1];
    }
}

void ClearPcControlBinding(int kind,int control,bool primary)
{
    const int slot=kind==1 ? (primary ? 0:1):(primary ? 2:3);
    if(slot==0 || slot==2)
    {
        pcControlRecords[control].bindings[slot]=pcControlRecords[control].bindings[slot+1];
        pcControlRecords[control].bindings[slot+1]=PcControlBinding();
    }
    else pcControlRecords[control].bindings[slot]=PcControlBinding();
}

namespace
{
unsigned int GetKeyboardControlTextHash(const PcControlBinding& binding)
{
    if(binding.type!=1) return 0;
    switch(binding.device)
    {
        case 14: return 0x8B9759F5u;
        case 15: return 0x8FDE18FBu;
        case 28: return 0xF47A1F24u;
        case 29: return 0xCBD7BEF1u;
        case 42: return 0xE771B94Eu;
        case 54: return 0xF570AD14u;
        case 56: return 0x8B9CD6F1u;
        case 57: return 0xFFBE6990u;
        case 58: return 0xF770E262u;
        case 59: return 0x59B163BBu;
        case 60: return 0x59B163BCu;
        case 61: return 0x59B163BDu;
        case 62: return 0x59B163BEu;
        case 63: return 0x59B163BFu;
        case 64: return 0x59B163C0u;
        case 65: return 0x59B163C1u;
        case 66: return 0x59B163C2u;
        case 67: return 0x59B163C3u;
        case 68: return 0x8FDDDB4Bu;
        case 69: return 0x74A3F1DDu;
        case 70: return 0xF6A9E3B3u;
        case 71: return 0x74A5E7E0u;
        case 72: return 0x74A5E7E1u;
        case 73: return 0x74A5E7E2u;
        case 75: return 0x74A5E7DDu;
        case 76: return 0x74A5E7DEu;
        case 77: return 0x74A5E7DFu;
        case 79: return 0x74A5E7DAu;
        case 80: return 0x74A5E7DBu;
        case 81: return 0x74A5E7DCu;
        case 82: return 0x74A5E7D9u;
        case 83: return 0x4CD46553u;
        case 87: return 0x8FDDDB4Cu;
        case 88: return 0x8FDDDB4Du;
        case 100: return 0x8FDDDB4Eu;
        case 101: return 0x8FDDDB4Fu;
        case 102: return 0x8FDDDB50u;
        case 156: return 0xA4406307u;
        case 157: return 0x5562BC37u;
        case 181: return 0xD41B2C39u;
        case 184: return 0x8BA02137u;
        case 197: return 0xFF803D82u;
        case 199: return 0x8B9AE10Du;
        case 200: return 0x59B165C9u;
        case 201: return 0xFF895C70u;
        case 203: return 0x8B9CE72Fu;
        case 205: return 0xFFA894A2u;
        case 207: return 0x8FDDDADBu;
        case 208: return 0x8B98B0DCu;
        case 209: return 0x8B9E0243u;
        case 210: return 0xE01DBD99u;
        case 211: return 0xD3CD3F77u;
        default: return 0;
    }
}

void AdvanceControllerButtonName(char* name,int capacity)
{
    if(!pcInputAxisNameEndsInZero) return;
    char* temporary=new char[capacity];
    bStrNCpy(temporary,name,capacity);
    char* suffix=temporary+bStrLen(temporary)-1;
    while(suffix!=temporary && *suffix>='0' && *suffix<='9') --suffix;
    ++suffix;
    if(*suffix>='0' && *suffix<='9')
    {
        const int number=std::atoi(suffix)+1;
        *suffix=0;
        bSNPrintf(name,capacity,"%s%d",temporary,number);
    }
}

void FormatTranslatedKeyboardBinding(char* destination,int capacity,int kind,const PcControlBinding& binding)
{
    bStrNCpy(destination,"",capacity);
    if(kind==1)
    {
        MapVirtualKeyA(binding.device,3);
        wchar_t text[260]={};
        const unsigned char* keyboardState=pcKeyboardProvider->GetData()->mKeyboard.mMap;
        const unsigned int key=MapVirtualKeyA(binding.device,3);
        const int result=ToUnicode(key,0,keyboardState,text,260,0);
        if(result) WideStringToPackedString(destination,capacity,reinterpret_cast<unsigned short*>(text));
        const char first=*destination;
        if(first!=' ' && first!=8 && first!=9 && first!=13 && result) return;
    }
    const unsigned int hash=GetKeyboardControlTextHash(binding);
    if(hash) GetLocalizedString(destination,capacity,hash);
}

void FormatDeviceObjectBinding(char* destination,int capacity,int kind,const PcControlBinding& binding)
{
    bStrNCpy(destination,"",capacity);
    RealInput::Device* provider=kind==1 ? pcKeyboardProvider:pcJoystickProviders[0];
    IDirectInputDevice8A* device=static_cast<IDirectInputDevice8A*>(provider->GetInfo()->directInputDevice);
    unsigned int objectIndex=kind==1 ? binding.device:binding.object;
    unsigned int objectType;
    switch(binding.type)
    {
        case 1: case 2: objectType=4;break;
        case 3: objectType=16;objectIndex=0;break;
        case 4: case 5: objectType=2;break;
        case 6: case 7: objectType=2;objectIndex+=3;break;
        case 8: case 9: objectType=2;++objectIndex;break;
        default: objectType=128;break;
    }
    const unsigned int object=(objectIndex&0xFFFFu)*256u|objectType;
    DIDEVICEOBJECTINSTANCEA information={};
    information.dwSize=sizeof(information);
    if(device->GetObjectInfo(&information,object,2)!=0) return;
    wchar_t text[260]={};
    MultiByteToWideChar(0,0,information.tszName,-1,text,260);
    WideStringToPackedString(destination,capacity,reinterpret_cast<unsigned short*>(text));
    if(binding.type==2) AdvanceControllerButtonName(destination,capacity);
    if(bStrCmp(destination,"LEER")==0) bStrNCpy(destination,"LEERTASTE",capacity);
}
}

void FormatPcControlBinding(char* destination,int kind,int control,bool primary)
{
    int slot;
    bool translated=false;
    if(kind==1)
    {
        slot=primary ? 0:1;
        if(static_cast<int>(GetCurrentLanguage())==12 || static_cast<int>(GetCurrentLanguage())==5)
            translated=true;
    }
    else slot=primary ? 2:3;
    const PcControlBinding& binding=pcControlRecords[control].bindings[slot];
    if(binding.type==0) bStrNCpy(destination,"---",260);
    else if(translated) FormatTranslatedKeyboardBinding(destination,260,kind,binding);
    else FormatDeviceObjectBinding(destination,260,kind,binding);
}
