#include "../IOModule.h"
#include "../InputDevice.h"
#include "../ActionQueue.h"
#include "../../misc/Joylog.hpp"

IOModule& IOModule::GetIOModule()
{
    static IOModule instance;
    return instance;
}

bool IOModule::EnableUpdating(bool enabled) { fUpdateEnabled = enabled; return enabled; }
IOModule::IOModule() : fUpdateEnabled(false), fNumDevices(0), fDisconnected(0)
{
    LastTimeDeviceChanged = RealTimer;
}

// Native00628D30 initializes the PC controller backend. Its real dependency
// remains declared while the backend object and hardware methods are recovered.
void InitializePcInputControllers();

// PC0063CBF0..0063CCFA. The game slot is counted even when its factory fails;
// mouse and keyboard slots are counted only when their factory succeeds.
void IOModule::CreateDevices()
{
    fDisconnected = 0;
    InputDevice* newDevice = InputDevice::CreateInstance(UCrc32("GameDevice"), 0);
    if (newDevice)
    {
        newDevice->Initialize();
        fDevices[fNumDevices] = newDevice;
        fDisconnected |= 1;
    }
    else
        fDevices[fNumDevices] = 0;
    ++fNumDevices;
    InitializePcInputControllers();

    InputDevice* mse = InputDevice::CreateInstance(UCrc32("MouseDevice"), fNumDevices);
    if (mse)
    {
        fDevices[fNumDevices] = mse;
        fDisconnected |= static_cast<int>(1u << fNumDevices);
        ++fNumDevices;
    }
    InputDevice* keybrd = InputDevice::CreateInstance(UCrc32("KeyboardDevice"), fNumDevices);
    if (keybrd)
    {
        fDevices[fNumDevices] = keybrd;
        fDisconnected |= static_cast<int>(1u << fNumDevices);
        ++fNumDevices;
    }
}

// PC0063CD00..0063CD05 is the original Initialize tail-call boundary.
void IOModule::Initialize()
{
    CreateDevices();
}

void IOModule::PollDevices()
{
    for (int index = 0; index < fNumDevices; ++index)
    {
        InputDevice* device = fDevices[index];
        if (device)
            device->PollDevice();
    }
}

void IOModule::ReleaseDevices()
{
    for (int index = 0; index < fNumDevices; ++index)
        if (fDevices[index])
        {
            delete fDevices[index];
            fDevices[index] = 0;
        }
    fNumDevices = 0;
}

bool IOModule::HaveAnyDevicesChanged()
{
    for (int index = 0; index < fNumDevices; ++index)
    {
        InputDevice* device = fDevices[index];
        if (device && device->IsConnected() && device->DeviceHasChanged())
            return true;
    }
    return false;
}

void IOModule::UpdateAllDevices()
{
    if (HaveAnyDevicesChanged())
        LastTimeDeviceChanged = RealTimer;
    bool unplugged = CheckUnplugged();
    ActionQueue::List& queues = ActionQueue::GetList();
    for (ActionQueue** queue = queues.begin(); queue != queues.end(); ++queue)
    {
        ActionQueue* current = *queue;
        if (!unplugged || (current->mRequired && current->mPort >= 0))
            current->IO_UpdateFromDevice();
    }
}

void IOModule::Update()
{
    if (fUpdateEnabled)
    {
        ActionQueue::BeginJoylogFrame();
        if (!Joylog::IsReplaying())
        {
            PollDevices();
            UpdateAllDevices();
        }
        if (!Joylog::IsReplaying())
            Joylog::AddData(-1, 8, JOYLOG_CHANNEL_JOYEVENTS);
        ActionQueue::sInJoylogFrame = false;
    }
}


#include "../../../tools/attribsys/runtime/attribsys.h"
#include "../../frontend/FEJoyInput.hpp"

// Native9B3918 is the existing WWorld::fgWorld; its first member is fAttributes.
#include "../../World/WWorld.h"

// PC 00627A70..00627A78.
void IOModule::Release()
{
    fUpdateEnabled = false;
    ReleaseDevices();
}

// PC 00627A80..00627AA2.
bool IOModule::IsActiveDevice(int port)
{
    if (port < 0 || port >= fNumDevices)
        return false;
    InputDevice* device = fDevices[port];
    return device ? device->IsConnected() : false;
}

// PC 006343C0..0063441F. Unordered curve values pass the native nonpositive test.
void IOModule::SetAttributeData()
{
    // VC7.1 Win32: fAttributes is the first member of WWorld.
    const float* pcCurvePointer = static_cast<const float*>(
        reinterpret_cast<const Attrib::Gen::world&>(WWorld::Get()).GetAttributePointer(0x98B567DCu, 0));
    if (!pcCurvePointer)
        pcCurvePointer = reinterpret_cast<const float*>(Attrib::gDefaultDataArea);
    float controllerCurve = *pcCurvePointer;
    if (controllerCurve <= 0.0f)
        return;
    for (int i = 0; i < fNumDevices; ++i)
        if (fDevices[i])
            fDevices[i]->SetControllerCurve(controllerCurve);
}

// PC 00634420..00634452. Both singleton calls are preserved.
bool IsJoystickTypeWheel(JoystickPort port)
{
    if (port > JOYSTICK_PORT_NONE && port < IOModule::GetIOModule().GetNumDevices())
    {
        InputDevice* pcDevice = IOModule::GetIOModule().GetDevice(port);
        if (pcDevice && pcDevice->IsWheel())
            return true;
    }
    return false;
}

// PC 00644E40..006450BA; original IOModule friendship permits queue access.
bool IOModule::CheckUnplugged()
{
    unsigned int requiredports = 0;
    ActionQueue::List& pcQueues = ActionQueue::GetList();
    ActionQueue** pcRequiredEnd = pcQueues.end();
    for (ActionQueue** iter = pcQueues.begin(); iter != pcRequiredEnd; ++iter) {
        ActionQueue* q = *iter;
        int port = q->mPort;
        if (port >= 0 && fDevices[port] && q->mRequired && q->IsEnabled())
            requiredports |= 1u << (static_cast<unsigned int>(port) & 31u);
    }
    unsigned int disconnected = 0;
    for (int port = 0; port < fNumDevices; ++port) {
        InputDevice* device = fDevices[port];
        if (device && !device->IsConnected())
            disconnected |= 1u << (static_cast<unsigned int>(port) & 31u);
    }
    bool has_required_ports = requiredports != 0;
    bool pcAllRequiredConnected = (disconnected & requiredports) == 0;
    bool flush = has_required_ports &&
        (((static_cast<unsigned int>(fDisconnected) & requiredports) == 0) != pcAllRequiredConnected);
    for (ActionQueue** iter = pcQueues.begin(); iter != pcQueues.end(); ++iter) {
        ActionQueue* q = *iter;
        int port = q->mPort;
        if (port < 0 || !fDevices[port])
            continue;
        if (flush && q->IsEnabled()) {
            ActionData pcAction(ACTION_FLUSH, 0.0f, port);
            q->ReceiveAction(pcAction);
        }
        if (disconnected & (1u << (static_cast<unsigned int>(port) & 31u))) {
            if (q->IsConnected()) {
                ActionData pcAction(ACTION_UNPLUGGED, 0.0f, q->mPort);
                q->ReceiveAction(pcAction);
            }
        } else if (!q->IsConnected()) {
            ActionData pcAction(ACTION_PLUGGED, 0.0f, q->mPort);
            q->ReceiveAction(pcAction);
        }
    }
    if (flush) {
        for (int i = 0; i < fNumDevices; ++i) {
            InputDevice* device = fDevices[i];
            if (!device)
                continue;
            for (int j = 0; j < device->GetNumDeviceScalar(); ++j) {
                // The native repeatedly uses outer device index i here, not j.
                DeviceScalar* pcScalar = device->GetDeviceScalar(i);
                if (pcScalar)
                    pcScalar->OverwriteValue(0.0f);
            }
        }
    }
    fDisconnected = static_cast<int>(disconnected);
    if (has_required_ports && !pcAllRequiredConnected) return true;
    return false;
}
