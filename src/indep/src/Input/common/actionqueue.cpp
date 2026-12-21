#include "../ActionQueue.h"
#include "../InputDevice.h"
#include "../InputDefParser.h"
#include "../IOModule.h"
#include "../../misc/Joylog.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../../bware/inc/bMath.hpp"
#include "../../../tools/attribsys/runtime/attribsys.h"

#pragma bss_seg(".bss$574")
bool ActionQueue::sInJoylogFrame;
#pragma bss_seg()
Timer ActionQueue::mLastAnyActionTime;

ActionQueue::ActionQueue(bool required)
    : mPort(-1), mState(AQS_ENABLED), mMappings(0), mConfig(0), mRequired(required)
{
    mUniqueID = AssignUniqueID();
    mConnected = false;
    mQueueName = "Unnamed";
    fQueue.reset();
}

ActionQueue::ActionQueue(int port, unsigned int config, const char* name, bool required)
    : mPort(-1), mState(AQS_ENABLED), mMappings(0), mConfig(0), mRequired(required)
{
    mUniqueID = AssignUniqueID();
    mQueueName = name;
    mConnected = false;
    fQueue.reset();
    mPort = port;
    Init(port, config);
}

// PC 006466E2 and 0064808E clear the list before releasing its sentinel.
InputMapping::~InputMapping() {}

ActionQueue::~ActionQueue() { delete mMappings; }

bool ActionQueue::IsConnected() const {
    if (mPort < 0) return false;
    return mConnected;
}
bool ActionQueue::IsEnabled() const { return mState > AQS_DISABLED; }

void ActionQueue::PrintHeader()
{
    char text[128];
    bSPrintf(text, "ACTIONQUEUE: %3d  Port %d, id =%2d  %s", RealLoopCounter, mPort, mUniqueID, mQueueName);
}

ActionQueue* ActionQueue::FindActionQueue(int id)
{
    List& queues = GetList();
    for (ActionQueue** queue = queues.begin(), **end = queues.end(); queue != end; ++queue) {
        ActionQueue* current = *queue;
        if (current->mUniqueID == id) return current;
    }
    return 0;
}

ActionQueue* ActionQueue::FindActionQueue(unsigned int config, int port)
{
    List& queues = GetList();
    for (ActionQueue** queue = queues.begin(), **end = queues.end(); queue != end; ++queue)
    {
        ActionQueue* current = *queue;
        if (current->mConfig == config && current->mPort == port)
            return current;
    }
    return 0;
}

int ActionQueue::AssignUniqueID()
{
    List& queues = GetList();
    ActionQueue** end = queues.end();
    ActionQueue** begin = queues.begin();
    for (int id = 0; ; ++id)
    {
        ActionQueue** queue = begin;
        for (; queue != end; ++queue)
        {
            if ((*queue)->mUniqueID == id)
                break;
        }
        if (queue == end)
            return id;
    }
}

void ActionQueue::OnActivationChange()
{
    const bool active = IsActive();
    const bool wasActive = mActivationTime.IsSet() != 0;
    if (active != wasActive)
    {
        if (active)
            mActivationTime = RealTimer;
        else
            mActivationTime.ResetLow();
    }
}

bool ActionQueue::IsEmpty() { return fQueue.size() == 0; }
void ActionQueue::PopAction() { if (fQueue.size() > 0) fQueue.dequeue(); }
ActionRef ActionQueue::GetAction()
{
    if (fQueue.size() > 0) return ActionRef(fQueue.tail());
    return ActionRef();
}

void ActionQueue::Flush()
{
    fQueue.reset();
    if (mMappings)
    {
        UTL::Std::list<InputMapEntry>& entries = mMappings->GetEntries();
        for (UTL::Std::list<InputMapEntry>::iterator entry = entries.begin(); entry != entries.end(); ++entry)
            entry->CurrentValue = entry->PreviousValue = -1.0f;
    }
}

void ActionQueue::Enable(bool enabled)
{
    if (enabled)
    {
        if (mState == AQS_DISABLED)
        {
            mState = AQS_ENABLED;
            Flush();
        }
    }
    else if (mState != AQS_DISABLED)
    {
        mState = AQS_DISABLED;
        Flush();
    }
    OnActivationChange();
}

bool ActionQueue::ReceiveAction(ActionData& action)
{
    if (action.Slot() != mPort)
        return false;
    if (action.ID() != ACTION_UNPLUGGED)
        mLastAnyActionTime = RealTimer;
    Joylog::AddData(mUniqueID, 8, JOYLOG_CHANNEL_JOYEVENTS);
    Joylog::AddData(action.ID(), 8, JOYLOG_CHANNEL_JOYEVENTS);
    Joylog::AddData(action.Data(), JOYLOG_CHANNEL_JOYEVENTS);
    if (action.ID() == ACTION_UNPLUGGED)
    {
        Flush();
        mConnected = false;
        OnActivationChange();
    }
    else if (action.ID() == ACTION_PLUGGED)
    {
        Flush();
        mConnected = true;
        OnActivationChange();
    }
    else if (action.ID() == ACTION_FLUSH)
        Flush();
    mActionTime = RealTimer;
    fQueue.enqueue(action);
    return true;
}

void ActionQueue::IO_SetConnected(bool connected)
{
    if (mPort >= 0 && mConnected != connected)
    {
        if (connected)
        {
            ActionData action(ACTION_PLUGGED, 0.0f, mPort);
            ReceiveAction(action);
        }
        else
        {
            ActionData action(ACTION_UNPLUGGED, 0.0f, mPort);
            ReceiveAction(action);
        }
    }
}

void ActionQueue::IO_Flush()
{
    if (mPort >= 0)
    {
        ActionData action(ACTION_FLUSH, 0.0f, mPort);
        ReceiveAction(action);
    }
}

void ActionQueue::Init(int port, unsigned int config)
{
    if (port == mPort && config == mConfig)
        return;
    mPort = port;
    mConfig = config;
    if (mMappings)
    {
        delete mMappings;
        mMappings = 0;
    }
    if (port >= 0)
    {
        InputDevice* device = IOModule::GetIOModule().GetDevice(port);
        if (device)
        {
            const Attrib::Collection* collection = Attrib::FindCollection(0x2dee1998, mConfig);
            if (collection)
                mMappings = new InputMapping(device, collection);
        }
    }
    OnActivationChange();
}

void ActionQueue::SetPort(int port) { Init(port, mConfig); }
void ActionQueue::SetConfig(unsigned int config, const char* name) { mQueueName = name; Init(mPort, config); }

void ActionQueue::BeginJoylogFrame()
{
    sInJoylogFrame = true;
    if (Joylog::IsReplaying())
    {
        int id = Joylog::GetSignedData(8, JOYLOG_CHANNEL_JOYEVENTS);
        while (id != -1)
        {
            ActionQueue* queue = FindActionQueue(id);
            int action_id = Joylog::GetData(8, JOYLOG_CHANNEL_JOYEVENTS);
            float value = Joylog::GetData(JOYLOG_CHANNEL_JOYEVENTS);
            ActionData action(action_id, value, queue->mPort);
            queue->ReceiveAction(action);
            id = Joylog::GetSignedData(8, JOYLOG_CHANNEL_JOYEVENTS);
        }
    }
}

void ActionQueue::EndJoylogFrame()
{
    if (!Joylog::IsReplaying())
        Joylog::AddData(-1, 8, JOYLOG_CHANNEL_JOYEVENTS);
    sInJoylogFrame = false;
}

unsigned int ActionQueue::ConvertFromChar(char* string, int size)
{
    unsigned int value = 0;
    if (size > 0)
    {
        uintptr_t cursor = reinterpret_cast<uintptr_t>(string) + size - 1;
        do
        {
            value = (value << 8) | *reinterpret_cast<const unsigned char*>(cursor);
            --cursor;
        } while (--size);
    }
    return value;
}


// PC 00642C90..00642D4F; jump table00642D50 supplies cases0..4.
void ActionQueue::FetchCurrentValues(InputDevice* device)
{
    UTL::Std::list<InputMapEntry>& pcEntries = mMappings->GetEntries();
    for (UTL::Std::list<InputMapEntry>::iterator iter = pcEntries.begin(); iter != pcEntries.end(); ++iter) {
        DeviceScalar* pcScalar = device->GetDeviceScalar(iter->DeviceScalarIndex);
        if (!pcScalar) {
            iter->PreviousValue = -1.0f;
            iter->CurrentValue = -1.0f;
            continue;
        }
        switch (iter->UpdateType) {
        case kUpdate: {
            float arange = 1.0f - iter->UpperDZ;
            iter->CurrentValue = PcClampedRangeFraction(pcScalar->GetValue(), iter->LowerDZ, arange);
            break;
        }
        case kPress:
        case kRelease:
            iter->CurrentValue = pcScalar->GetValue() >= 0.5f ? 1.0f : 0.0f;
            break;
        case kAnalogPress:
        case kAnalogRelease:
            iter->CurrentValue = pcScalar->GetValue() >= iter->LowerDZ ? 1.0f : 0.0f;
            break;
        default:
            break;
        }
    }
}

// PC 006448E0..00644A75; jump table00644A78 supplies cases0..4.
void ActionQueue::IO_UpdateFromDevice()
{
    if (!mMappings || mState == AQS_DISABLED || mPort < 0)
        return;
    InputDevice* device = IOModule::GetIOModule().GetDevice(mPort);
    if (!device)
        return;
    ActionData ad;
    FetchCurrentValues(device);
    UTL::Std::list<InputMapEntry>& pcEntries = mMappings->GetEntries();
    UTL::Std::list<InputMapEntry>::iterator iaction = pcEntries.begin();
    for (UTL::Std::list<InputMapEntry>::iterator iter = pcEntries.begin(); iter != pcEntries.end(); ++iter) {
        if (iter->Action != iaction->Action)
            iaction = iter;
        if (iter->CurrentValue < 0.0f)
            continue;
        float result = static_cast<float>(iter->CurrentValue) - iter->PreviousValue;
        if (result < 0.0L)
            result = -result;
        if (!(result > 1.0e-6f))
            continue;
        bool ignore_device = false;
        if (iter->UpdateType == kUpdate) {
            for (UTL::Std::list<InputMapEntry>::iterator dupe = iaction; dupe != pcEntries.end(); ++dupe) {
                if (dupe == iter)
                    continue;
                if (dupe->Action != iter->Action)
                    break;
                if (dupe->UpdateType == kUpdate && dupe->CurrentValue > iter->CurrentValue) {
                    ignore_device = true;
                    break;
                }
            }
        }
        if (!ignore_device) {
            bool pcEmit = false;
            switch (iter->UpdateType) {
            case kUpdate:
                pcEmit = true;
                break;
            case kPress:
            case kAnalogPress:
                pcEmit = iter->CurrentValue >= 0.5f &&
                    iter->PreviousValue < 0.5f && iter->PreviousValue >= 0.0f;
                break;
            case kRelease:
            case kAnalogRelease:
                pcEmit = iter->CurrentValue < 0.5f && iter->PreviousValue >= 0.5f;
                break;
            default:
                break;
            }
            if (pcEmit) {
                ad = ActionData(iter->Action, iter->CurrentValue, device->GetDeviceIndex());
                if (ad.ID())
                    ReceiveAction(ad);
            }
        }
        iter->PreviousValue = iter->CurrentValue;
    }
}

// Native514B2F/514B3F are exactly one required-byte store, with no flush.
void ActionQueue::SetRequired(bool required) { mRequired=required; }

#include "../../../libs/support/utility/FastMem.h"
// Existing FastMem925B30 owns allocation and release; no replacement heap.
void* InputMapping::operator new(unsigned int size) { return gFastMem.Alloc(size,0); }
void InputMapping::operator delete(void* memory,unsigned int size)
{
    if(memory)gFastMem.Free(memory,size,0);
}
static_assert(sizeof(ActionQueue)==0x28C,"Native complete action queue extent");
static_assert(sizeof(InputMapping)==12,"Native input mapping extent");

unsigned int ActionQueue::GetConfig() const
{
    return mConfig;
}
