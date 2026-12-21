#define UTL_COM_OUT_OF_LINE_DESTRUCTOR
#include "../EventSequencer.h"
#include "../Event.h"
#include "../EventDynamicData.h"
#include "../../../libs/support/miscellaneous/CARP.h"
#include "../../../libs/support/utility/FastMem.h"
#include <cstddef>

// Native shared BSS payload 0091F170..0091F1D3. Implicit construction has no stores.
EventDynamicData gEventDynamicData;
static_assert(sizeof(EventDynamicData)==100,"Native event data extent");
static_assert(offsetof(EventDynamicData,fTrigger)==64,"Native trigger offset");
static_assert(offsetof(EventDynamicData,fEventSeqState)==96,"Native event state offset");
#include <map>
#include <new>
#include "../../../bware/inc/bChunk.hpp"
#include "../../../libs/support/miscellaneous/PackedBinaryTree.h"
#include "../../../libs/support/utility/UGroup.h"
#include "../../../libs/support/miscellaneous/stringhash.h"

namespace Query
{
    bool Invoke(unsigned int, const UTL::COM::IUnknown*, const UTL::COM::IUnknown*,
                const void*, unsigned int, void*);
}
static CARP::ExprValType StimulusFilterLookup(unsigned int, unsigned int, const void*, const CARP::ExprValType*);

namespace EventSequencer
{
// Original static names: FDR19 0x01252634/40, 0x012846EC..0x01284764,
// 0x012C2E34. Hash initializers are present at PC8869A0..886AD3.
static unsigned int gNumActiveSystems = 0;
static float gLastUpdateTime = 0.0f;
#pragma bss_seg(push, ".bss$757")
static System* gActiveSystemList[1024];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$769")
static std::map<UCrc32, const UData*> gEngineData;
#pragma bss_seg(pop)
// Single original create-stimulus cell, also referenced by complete event actions.
#pragma bss_seg(push, ".bss$774")
unsigned int gCreateStimulus = stringhash32("create");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$773")
static unsigned int gTriggerStimulus = stringhash32("trigger");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BS3")
static unsigned int gStartAction = stringhash32("start");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$768")
static unsigned int gEndAction = stringhash32("end");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$767")
static unsigned int gStopAction = stringhash32("stop");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$770")
static unsigned int gPauseAction = stringhash32("pause");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$772")
static unsigned int gResumeAction = stringhash32("resume");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$771")
static unsigned int gUnloadAction = stringhash32("unload");
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BS3")
static unsigned int gStimulusParameter = stringhash32("stimulus");
static unsigned int gStimulusResult = stringhash32("result");
#pragma bss_seg(pop)
static bool EraseActiveSystem(unsigned int);

// Original private implementation type: FDR19 0x01252724 + 0x01252730.
// PC uses 48 bytes and an IEngine primary vptr; the original Object/STL ABI
// remains an explicit integration gate. No replacement layout is introduced.
class Engine : public UTL::COM::Object, public IEngine
{
public:
    Engine(UTL::COM::Object*, IContext*, const CARP::EventSeqEngine*, float, float);
    virtual ~Engine();
    static void* operator new(std::size_t);
    static void operator delete(void*, std::size_t);
    void Release();
    const char* Name() const;
    void Relocate(unsigned int);
    void Unload();
    IContext* GetContext() const;
    void SetContext(IContext*);
    unsigned int NumSystems() const;
    unsigned int GetSystemID(unsigned int) const;
    System* GetSystemByIndex(unsigned int) const;
    System* FindSystem(unsigned int) const;
    bool AnySystemInAction() const;
    void SetAllSystemsState(float, unsigned int);
    bool ProcessStimulus(unsigned int, unsigned int, float, IContext*, QueueMode);
    bool ProcessStimulus(unsigned int, float, IContext*, QueueMode);
    bool Trigger(float, IContext*, QueueMode);
    bool FireEventTag(unsigned int, IContext*);
    void Flush();
    void Stop(float, bool, IContext*);
    void Complete(float, bool, IContext*);
    void Pause(float, IContext*);
    void Resume(float, IContext*);
    void Reset(float);
    void SetVerbose(bool);
    IContext* Context() const;
    System* GetSystems() const;
    bool IsVerbose() const;
private:
    const CARP::EventSeqEngine* mEngine;
    IContext* mContext;
    System* mSystems;
    unsigned int mNumSystems;
    bool mVerbose;
};
// PC 0x006452C0 | PS2 Release__Q214EventSequencer6Engine
void Engine::Release()
{
    delete this;
}

// PC 0x006452D0 | PS2 Name__CQ214EventSequencer6Engine
const char* Engine::Name() const
{
    return mEngine ? mEngine->mName : 0;
}

// PC 0x006452E0 | PS2 GetContext__CQ214EventSequencer6Engine
IContext* Engine::GetContext() const
{
    return mContext;
}

// PC 0x006452F0 | PS2 SetContext__Q214EventSequencer6EnginePQ214EventSequencer8IContext
void Engine::SetContext(IContext* context)
{
    mContext = context;
}

// PC 0x00645300 | PS2 NumSystems__CQ214EventSequencer6Engine
unsigned int Engine::NumSystems() const
{
    return mNumSystems;
}

// PC 0x00645310 | PS2 GetSystemID__CQ214EventSequencer6EngineUi
unsigned int Engine::GetSystemID(unsigned int index) const
{
    return mEngine && index < mNumSystems ? mEngine->GetSystemIDs()[index] : 0;
}

// PC 0x00645330 | PS2 GetSystemByIndex__CQ214EventSequencer6EngineUi
System* Engine::GetSystemByIndex(unsigned int index) const
{
    return index < mNumSystems ? mSystems + index : 0;
}

// PC 0x00645350 | PS2 SetVerbose__Q214EventSequencer6Engineb
void Engine::SetVerbose(bool verbose)
{
    mVerbose = verbose;
}

// PC 0x00645360 | PS2 Relocate__Q214EventSequencer6EngineUi
void Engine::Relocate(unsigned int delta)
{
    if (mEngine)
        mEngine = reinterpret_cast<const CARP::EventSeqEngine*>(reinterpret_cast<const char*>(mEngine) + delta);
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Relocate(delta);
}

// PC 0x006453C0 | PS2 AnySystemInAction__CQ214EventSequencer6Engine
bool Engine::AnySystemInAction() const
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems && !result; ++index)
        result = mSystems[index].IsInAction();
    return result;
}

// PC 0x006453F0 | PS2 Flush__Q214EventSequencer6Engine
void Engine::Flush()
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Flush();
}

// PC 0x00645440 | PS2 Stop__Q214EventSequencer6EnginefbPQ214EventSequencer8IContext
void Engine::Stop(float externalTime, bool flush, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Stop(externalTime, flush, ifiringcontext);
}

// PC 0x006454A0 | PS2 FindSystem__CQ214EventSequencer6EngineUi
#pragma inline_depth(0)
System* Engine::FindSystem(unsigned int systemID) const
{
    return mEngine ? GetSystemByIndex(mEngine->FindSystemIndex(systemID)) : 0;
}
#pragma inline_depth()

// PC 0x006455E0 | PS2 SetAllSystemsState__Q214EventSequencer6EnginefUi
void Engine::SetAllSystemsState(float time, unsigned int state)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].SetState(time, state);
}

// PC 0x00645730 | PS2 FireEventTag__Q214EventSequencer6EngineUiPQ214EventSequencer8IContext
bool Engine::FireEventTag(unsigned int tag, IContext* context)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].FireEventTag(tag, context))
            result = true;
    return result;
}

// PC 0x00645800 | PS2 Pause__Q214EventSequencer6EnginefPQ214EventSequencer8IContext
void Engine::Pause(float externalTime, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Pause(externalTime, ifiringcontext);
}

// PC 0x00645860 | PS2 Resume__Q214EventSequencer6EnginefPQ214EventSequencer8IContext
void Engine::Resume(float externalTime, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Resume(externalTime, ifiringcontext);
}

// PC 0x00646730 | PS2 Unload__Q214EventSequencer6Engine
void Engine::Unload()
{
    if (mEngine)
    {
        mEngine = 0;
        for (unsigned int index = 0; index < mNumSystems; ++index)
            mSystems[index].Unload();
    }
}

// PC 0x006467B0 | PS2 ProcessStimulus__Q214EventSequencer6EngineUiUifPQ214EventSequencer8IContextQ214EventSequencer9QueueMode
bool Engine::ProcessStimulus(unsigned int systemID, unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    System* target = FindSystem(systemID);
    return target ? target->ProcessStimulus(stimulus, externalTime, ifiringcontext, mode) : false;
}

// PC 0x006467F0 | PS2 ProcessStimulus__Q214EventSequencer6EngineUifPQ214EventSequencer8IContextQ214EventSequencer9QueueMode
bool Engine::ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].ProcessStimulus(stimulus, externalTime, ifiringcontext, mode))
            result = true;
    return result;
}

// PC 0x00646850 | PS2 Trigger__Q214EventSequencer6EnginefPQ214EventSequencer8IContextQ214EventSequencer9QueueMode
bool Engine::Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].ProcessStimulus(gTriggerStimulus, externalTime, ifiringcontext, mode))
            result = true;
    return result;
}

// PC 0x006471B0 | PS2 Complete__Q214EventSequencer6EnginefbPQ214EventSequencer8IContext
void Engine::Complete(float externalTime, bool flush, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Complete(externalTime, flush, ifiringcontext);
}

// PC 0x00647230 | PS2 Reset__Q214EventSequencer6Enginef
void Engine::Reset(float externalTime)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Reset(externalTime, mSystems[index].GetActionRate(), 0);
    ProcessStimulus(gCreateStimulus, externalTime, 0, QUEUE_ALLOW);
}

// PC 0x00645540 | PS2 _$_Q214EventSequencer6Engine
Engine::~Engine()
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].~System();
    gFastMem.Free(mSystems, mNumSystems * sizeof(System), "EventSequencerSystems");
}

// PC 0x00634090 | PS2 Stop__Q214EventSequencer6SystemfbPQ214EventSequencer8IContext
void System::Stop(float externalTime, bool flush, IContext* ifiringcontext)
{
    TerminateAction(gStopAction, GetActiveIndex(), externalTime, flush, ifiringcontext);
}

// PC 0x006340D0 | PS2 _$_Q214EventSequencer6System
System::~System()
{
    if (IsInAction())
        EraseActiveSystem(GetActiveIndex());
}

// PC 0x00644280 | PS2 SetState__Q214EventSequencer6SystemfUi
void System::SetState(float externalTime, unsigned int state)
{
    if (mSystem)
    {
        if (IsInAction())
            Stop(externalTime, true, 0);
        mState = mSystem->FindState(state);
        if (!mState)
        {
            mState = mSystem->FindState(mSystem->mDefaultState);
            mCurrentState = mSystem->mDefaultState;
        }
        else
            mCurrentState = state;
    }
}

// PC 0x006442E0 | PS2 FireEventTag__CQ214EventSequencer6SystemUiPQ214EventSequencer8IContext
bool System::FireEventTag(unsigned int tag, IContext* ifiringcontext) const
{
    if (IsInAction())
    {
        unsigned int index = mAction->GetTagIndex(tag);
        if (index < mAction->mNumTags)
        {
            FireActionEventList(true, index, ifiringcontext);
            return true;
        }
    }
    return false;
}

// PC 0x00644B20 | PS2 Pause__Q214EventSequencer6SystemfPQ214EventSequencer8IContext
void System::Pause(float externalTime, IContext* ifiringcontext)
{
    if (!IsPaused())
    {
        mPausedAt = externalTime;
        FireEventTag(gPauseAction, ifiringcontext);
    }
}

// PC 0x00644B50 | PS2 Resume__Q214EventSequencer6SystemfPQ214EventSequencer8IContext
void System::Resume(float externalTime, IContext* ifiringcontext)
{
    if (IsPaused())
    {
        mActionLast = (externalTime - mPausedAt) + mActionLast;
        mPausedAt = -1.0f;
        FireEventTag(gResumeAction, ifiringcontext);
    }
}

// PC 0x00644B90 | PS2 __Q214EventSequencer6SystemPQ214EventSequencer6EnginePCQ24CARP14EventSeqSystemff
System::System(Engine* engine, const CARP::EventSeqSystem* system, float externalTime, float rate) : mEngine(engine), mSystem(system), mAction(0)
{
    InternalReset(externalTime, rate);
}

// PC 0x00645BA0 | PS2 Trigger__Q214EventSequencer6SystemfPQ214EventSequencer8IContextQ214EventSequencer9QueueMode
bool System::Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    return ProcessStimulus(gTriggerStimulus, externalTime, ifiringcontext, mode);
}

// PC 0x00644480 | PS2 InternalReset__Q214EventSequencer6Systemff
void System::InternalReset(float externalTime, float rate)
{
    if (IsInAction())
        EraseActiveSystem(GetActiveIndex());
    mAction = 0;
    mPausedAt = -1.0f;
    mActionRate = rate;
    mActionTime = 0.0f;
    mActionLast = -1.0f;
    mEndState = 0;
    mQueueEndState = 0;
    mQueueDuration = 0.0f;
    mState = mSystem->FindState(mSystem->mInitialState);
    if (!mState)
    {
        mState = mSystem->FindState(mSystem->mDefaultState);
        mCurrentState = mSystem->mDefaultState;
    }
    else
        mCurrentState = mSystem->mInitialState;
    for (unsigned int i = 0; i < 4; ++i)
        mQueuedStimuli[i] = 0;
}

// PC 0x006458C0 | PS2 Update__14EventSequencerf
void Update(float externalTime)
{
    if (!(externalTime <= gLastUpdateTime))
    {
        unsigned int index = 0;
        while (index < gNumActiveSystems)
            if (!gActiveSystemList[index]->Update(index, externalTime))
                ++index;
        gLastUpdateTime = externalTime;
    }
}

// PC 0x00645910 | PS2 UpdateDelta__14EventSequencerf
void UpdateDelta(float deltaTime)
{
    if (!(deltaTime <= 0.0f))
        Update(gLastUpdateTime + deltaTime);
}

// PC 0x00644240 | PS2 FindEngineData__14EventSequencerG6UCrc32
const UData* FindEngineData(UCrc32 name)
{
    const UCrc32 key(name);
    std::map<UCrc32, const UData*>::iterator found = gEngineData.find(key);
    if (found != gEngineData.end())
        return found->second;
    return 0;
}

// PC 0x006274A0 | PS2 Init__14EventSequencerf
void Init(float externalTime)
{
    gLastUpdateTime = externalTime;
    gNumActiveSystems = 0;
}

// PC 0x006274C0 | PS2 Reset__14EventSequencerf
void Reset(float externalTime)
{
    gLastUpdateTime = externalTime;
}

// PC 0x006274D0 | PS2 PrepareBinary__14EventSequencerPCv
const UGroup* PrepareBinary(const void* binData)
{
    const UGroup* group = UGroup::Deserialize(binData, true, 0);
    CARP::ResolveTagReferences(group, 0);
    return group;
}

// PC 0x006274F0 | PS2 StringToID__14EventSequencerPCc
unsigned int StringToID(const char* str)
{
    return stringhash32(str);
}

// PC 0x00627500 | PS2 IDToString__14EventSequencerUi
const char* IDToString(unsigned int)
{
    return "<unknown>";
}

// PC 0x00627510 | PS2 EraseActiveSystem__14EventSequencerUi
static bool EraseActiveSystem(unsigned int index)
{
    const unsigned int count = gNumActiveSystems;
    if (index < count)
    {
        const unsigned int last = count - 1;
        for (unsigned int i = index; i < last; ++i)
            gActiveSystemList[i] = gActiveSystemList[i + 1];
        gActiveSystemList[count - 1] = 0;
        gNumActiveSystems = last;
        return true;
    }
    return false;
}

// PC 0x00627560 | PS2 ID__CQ214EventSequencer6System
unsigned int System::ID() const
{
    if (mSystem)
    {
        const System* base = mEngine->GetSystems();
        const unsigned int index = static_cast<unsigned int>(this - base);
        return mEngine->GetSystemID(index);
    }
    return 0;
}

// PC 0x00627580 | PS2 GetEngine__CQ214EventSequencer6System
IEngine* System::GetEngine() const
{
    return mEngine;
}

// PC 0x00627590 | PS2 GetContext__CQ214EventSequencer6System
IContext* System::GetContext() const
{
    return mEngine->Context();
}

// PC 0x006275A0 | PS2 GetState__CQ214EventSequencer6System
unsigned int System::GetState() const
{
    return mCurrentState;
}

// PC 0x006275B0 | PS2 IsInAction__CQ214EventSequencer6System
bool System::IsInAction() const
{
    return mAction != 0;
}

// PC 0x006275C0 | PS2 IsPaused__CQ214EventSequencer6System
bool System::IsPaused() const
{
    return mPausedAt >= 0.0f;
}

// PC 0x006275E0 | PS2 GetActionRate__CQ214EventSequencer6System
float System::GetActionRate() const
{
    return mActionRate;
}

// PC 0x006275F0 | PS2 GetActionTime__CQ214EventSequencer6System
float System::GetActionTime() const
{
    return IsInAction() ? mActionTime * mActionRate : 0.0f;
}

// PC 0x00627610 | PS2 GetActionDuration__CQ214EventSequencer6System
float System::GetActionDuration() const
{
    if (IsInAction())
        return mAction->mDuration >= 0.0f ? mActionRate * mAction->mDuration : UMath::Infinity;
    return 0.0f;
}

// PC 0x00627640 | PS2 GetQueuedDuration__CQ214EventSequencer6System
float System::GetQueuedDuration() const
{
    return IsInAction() ? mQueueDuration * mActionRate : 0.0f;
}

// PC 0x00627660 | PS2 SetActionRate__Q214EventSequencer6Systemf
void System::SetActionRate(float rate)
{
    mActionRate = rate;
}

// PC 0x00627670 | PS2 Flush__Q214EventSequencer6System
void System::Flush()
{
    for (unsigned int i = 0; i < 4; ++i)
        mQueuedStimuli[i] = 0;
    mQueueEndState = mEndState;
    mQueueDuration = IsInAction() ? mAction->mDuration : 0.0f;
}

// PC 0x006276A0 | PS2 Relocate__Q214EventSequencer6SystemUi
void System::Relocate(unsigned int deltaAddress)
{
    if (mSystem)
    {
        mSystem = reinterpret_cast<const CARP::EventSeqSystem*>(reinterpret_cast<const char*>(mSystem) + deltaAddress);
        if (mState)
            mState = reinterpret_cast<const CARP::EventSeqState*>(reinterpret_cast<const char*>(mState) + deltaAddress);
        if (mAction)
            mAction = reinterpret_cast<const CARP::EventSeqAction*>(reinterpret_cast<const char*>(mAction) + deltaAddress);
    }
}

// PC 0x006276D0 | PS2 GetActiveIndex__CQ214EventSequencer6System
unsigned int System::GetActiveIndex() const
{
    for (unsigned int index = 0; index < gNumActiveSystems; ++index)
        if (gActiveSystemList[index] == this)
            return index;
    return ~0u;
}

// PC 0x00645CE0 | PS2 Unload__Q214EventSequencer6System
void System::Unload()
{
    if (mEngine)
    {
        TerminateAction(gUnloadAction, GetActiveIndex(), mActionLast, true, 0);
        mEngine = 0;
    }
}

// PC 0x006468B0 | PS2 Complete__Q214EventSequencer6SystemfbPQ214EventSequencer8IContext
void System::Complete(float externalTime, bool flush, IContext* ifiringcontext)
{
    if (IsInAction())
        FireTimedEvents(mActionLast, mAction->mDuration);
    TerminateAction(gEndAction, GetActiveIndex(), externalTime, flush, ifiringcontext);
}

// PC 0x00646910 | PS2 Reset__Q214EventSequencer6SystemffPQ214EventSequencer8IContext
void System::Reset(float externalTime, float rate, IContext* ifiringcontext)
{
    InternalReset(externalTime, rate);
    ProcessStimulus(gCreateStimulus, externalTime, ifiringcontext, QUEUE_ALLOW);
}

// PC 0x00644BC0 | PS2 Update__Q214EventSequencer6SystemUif
bool System::Update(unsigned int index, float externalTime)
{
    bool terminated = false;
    if (mActionLast < externalTime && !IsPaused())
    {
        float last = mActionTime;
        if (mActionLast < 0.0f)
            mActionTime = 0.0f;
        else
            mActionTime = (externalTime - mActionLast) * mActionRate + mActionTime;
        FireTimedEvents(last, mActionTime);
        if (mAction->mDuration >= 0.0f && mActionTime >= mAction->mDuration)
            terminated = TerminateAction(gEndAction, index, externalTime, false, 0);
        else
            mActionLast = externalTime;
    }
    return terminated;
}

// PC 0x00644C80 | PS2 InvokeStimulus__Q214EventSequencer6SystemUifPQ214EventSequencer8IContext
bool System::InvokeStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext)
{
    stimulus = ExecuteFilter(mState, stimulus, ifiringcontext);
    const CARP::EventSeqResponse* response = mState->FindResponse(stimulus);
    if (response)
    {
        mEndState = response->mEndState;
        mAction = response->mActionSeq;
        mActionTime = -1.0f;
        mActionLast = -1.0f;
        unsigned int index = gNumActiveSystems++;
        gActiveSystemList[index] = this;
        FireEventTag(gStartAction, ifiringcontext);
        Update(index, externalTime);
        return true;
    }
    return false;
}

// PC 0x00645A40 | PS2 ProcessStimulus__Q214EventSequencer6SystemUifPQ214EventSequencer8IContextQ214EventSequencer9QueueMode
bool System::ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    if (!mSystem)
        return false;
    if (mode == QUEUE_ABORT)
    {
        if (IsInAction())
            Stop(externalTime, true, 0);
    }
    else if (mode == QUEUE_FLUSH && mQueuedStimuli[0])
        Flush();
    if (!IsInAction())
        return InvokeStimulus(stimulus, externalTime, ifiringcontext);
    if (mode == QUEUE_DISABLE)
        return false;
    if (mode == QUEUE_SHALLOW)
    {
        if (mQueuedStimuli[0])
            return false;
    }
    else if (mode == QUEUE_ALLOW)
    {
        if (mQueuedStimuli[3])
            return false;
    }
    else
        return false;
    unsigned int index = 0;
    while (mQueuedStimuli[index])
        ++index;
    const CARP::EventSeqState* state = mSystem->FindState(mQueuedStimuli[0] ? mQueueEndState : mEndState);
    if (!state)
        state = mSystem->FindState(mSystem->mDefaultState);
    stimulus = ExecuteFilter(state, stimulus, ifiringcontext);
    const CARP::EventSeqResponse* response = state->FindResponse(stimulus);
    if (!response)
        return false;
    mQueuedStimuli[index] = stimulus;
    mQueueEndState = response->mEndState;
    if (response->mActionSeq->mDuration >= 0.0f)
        mQueueDuration = response->mActionSeq->mDuration + mQueueDuration;
    else
        mQueueDuration = UMath::Infinity;
    return true;
}

// PC 0x00645BC0 | PS2 TerminateAction__Q214EventSequencer6SystemUiUifbPQ214EventSequencer8IContext
bool System::TerminateAction(unsigned int tag, unsigned int index, float externalTime, bool flushQueue, IContext* ifiringcontext)
{
    bool deleted = false;
    if (flushQueue)
        Flush();
    if (IsInAction())
    {
        FireEventTag(tag, ifiringcontext);
        if (mAction->mDuration < 0.0f)
            mQueueDuration = 0.0f;
        else
            mQueueDuration = mQueueDuration - mAction->mDuration;
        mPausedAt = -1.0f;
        mAction = 0;
        deleted = EraseActiveSystem(index);
        SetState(externalTime, mEndState);
    }
    if (mQueuedStimuli[0])
    {
        unsigned int prev = 0;
        unsigned int i = 4;
        do
        {
            unsigned int temp = mQueuedStimuli[--i];
            mQueuedStimuli[i] = prev;
            prev = temp;
        } while (i);
        InvokeStimulus(prev, externalTime, ifiringcontext);
    }
    else
        mQueueDuration = 0.0f;
    return deleted;
}

// PC 0x00634130 | PS2 FireActionEventList__CQ214EventSequencer6SystembUiPQ214EventSequencer8IContext
void System::FireActionEventList(bool tagIndex, unsigned int index, IContext* ifiringcontext) const
{
    gEventDynamicData.Clear();
    gEventDynamicData.fEventSeqSystem = ID();
    gEventDynamicData.fEventSeqState = mCurrentState;
    gEventDynamicData.fEventSeqEngine = reinterpret_cast<unsigned int>(mEngine->GetInstanceHandle());
    IContext* engineContext = mEngine->Context();
    if (engineContext && !engineContext->SetDynamicData(this, &gEventDynamicData))
        return;
    if (ifiringcontext && !ifiringcontext->SetDynamicData(this, &gEventDynamicData))
        return;
    EventManager::FireEventList(mAction->GetEventList(tagIndex, index), mEngine->IsVerbose());
}

// PC 0x00644350 | PS2 FireTimedEvents__CQ214EventSequencer6Systemff
void System::FireTimedEvents(float startActionTime, float endActionTime) const
{
    unsigned int index = mAction->GetTimeIndex(startActionTime);
    const float* times = mAction->GetTimeList();
    if (index < mAction->mNumTimes)
    {
        if (times[index] == startActionTime)
            ++index;
        while (index < mAction->mNumTimes && times[index] <= endActionTime)
        {
            FireActionEventList(false, index, 0);
            ++index;
        }
    }
}

// PC 0x006341F0 | PS2 ExecuteFilter__CQ214EventSequencer6SystemPCQ24CARP13EventSeqStateUiPQ214EventSequencer8IContext
unsigned int System::ExecuteFilter(const CARP::EventSeqState* state, unsigned int stimulus, IContext* ifiringcontext) const
{
    if (state->mFilter) {
        CARP::ExprValType queryValues[64];
        for (unsigned int q = 0; q < state->mFilter->mNumQueries; ++q)
        {
            const CARP::QueryDesc* qDesc = state->mFilter->GetQueries() + q;
            if (qDesc->mQueryName)
                Query::Invoke(qDesc->mQueryName, GetContext(), ifiringcontext,
                              state->mFilter->GetStaticData() + qDesc->mDataOffset,
                              qDesc->mCount, queryValues + qDesc->mIndex);
            else
                queryValues[q].u = stimulus;
        }
        return CARP::ExpressionEvaluator(state->mFilter->GetExpression(),
                                        StimulusFilterLookup, state->mFilter, queryValues).u;
    }
    return stimulus;
}

// PC 0x00648190 | PS2 RegisterEngines__14EventSequencerPC6UGroup
void RegisterEngines(const UGroup* group)
{
    for (unsigned int index = 0; index < group->DataCountType(0x65452020); ++index)
    {
        const UData* data = group->DataLocateTag(index == ~0u ? 0x65452020 : 0x65450000 | index);
        const CARP::EventSeqEngine* engine = static_cast<const CARP::EventSeqEngine*>(data->GetDataConst());
        gEngineData[UCrc32(engine->mName)] = data;
    }
}

// PC 0x00647C20 | PS2 UnregisterEngines__14EventSequencerPC6UGroup
void UnregisterEngines(const UGroup* group)
{
    for (unsigned int index = 0; index < group->DataCountType(0x65452020); ++index)
    {
        const UData* data = group->DataLocateTag(index == ~0u ? 0x65452020 : 0x65450000 | index);
        const CARP::EventSeqEngine* engine = static_cast<const CARP::EventSeqEngine*>(data->GetDataConst());
        gEngineData.erase(UCrc32(engine->mName));
    }
}

// PC 0x00645940 | PS2 Create__14EventSequencerPQ33UTL3COM6ObjectPQ214EventSequencer8IContextPC5UDataff
IEngine* Create(UTL::COM::Object* baseObject, IContext* context, const UData* data, float externalTime, float rate)
{
    Engine* engine = new Engine(baseObject, context, static_cast<const CARP::EventSeqEngine*>(data->GetDataConst()), externalTime, rate);
    engine->ProcessStimulus(gCreateStimulus, externalTime, 0, QUEUE_ALLOW);
    return engine;
}

// PC 0x006459E0 | PS2 Create__14EventSequencerPQ33UTL3COM6ObjectPQ214EventSequencer8IContextG6UCrc32ff
IEngine* Create(UTL::COM::Object* object, IContext* context, UCrc32 name, float time, float rate)
{
    const UData* data = FindEngineData(name);
    return data ? Create(object, context, data, time, rate) : 0;
}

// PC 0x006451A0 | original __Q214EventSequencer6EnginePQ33UTL3COM6ObjectPQ214EventSequencer8IContextPCQ24CARP14EventSeqEngineff
Engine::Engine(UTL::COM::Object* object, IContext* context, const CARP::EventSeqEngine* engine, float time, float rate) : UTL::COM::Object(0), IEngine(object ? object : this), mEngine(engine), mContext(context), mNumSystems(engine->mNumSystems), mVerbose(false)
{
    const CARP::EventSeqSystem* const* systems = mEngine->GetSystems();
    mSystems = new (gFastMem.Alloc(mNumSystems * sizeof(System), "EventSequencerSystems")) System(this, systems[0], time, rate);
    for (unsigned int index = 1; index < mNumSystems; ++index)
        new (mSystems + index) System(this, systems[index], time, rate);
}

// PC 0x00645958 | original __nw__Q214EventSequencer6EngineUi
void* Engine::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

// PC 0x0064551F | PS2 __dl__Q214EventSequencer6EnginePvUi
void Engine::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

// PC 0x00627590 | original Context__CQ214EventSequencer6Engine
IContext* Engine::Context() const
{
    return mContext;
}

// PC 0x00627569 | original GetSystems__CQ214EventSequencer6Engine
System* Engine::GetSystems() const
{
    return mSystems;
}

// PC 0x006341B1 | original IsVerbose__CQ214EventSequencer6Engine
bool Engine::IsVerbose() const
{
    return mVerbose;
}

}
// PC 0x00634030 | PS2 StimulusFilterLookup__FUiUiPCvPCQ24CARP11ExprValType
template unsigned int SearchPackedBinaryTree<const CARP::QueryDesc, unsigned int>(unsigned int, const CARP::QueryDesc*, unsigned int);

static CARP::ExprValType StimulusFilterLookup(unsigned int name, unsigned int subindex, const void* context, const CARP::ExprValType* values)
{
    const CARP::StimulusFilter* filter = static_cast<const CARP::StimulusFilter*>(context);
    CARP::ExprValType result;
    result.u = 0;
    const CARP::QueryDesc* qDesc = filter->GetQueries();
    unsigned int index = 0;
    while (index < filter->mNumQueries)
    {
        if (qDesc[index].mInputName == name)
            break;
        index = index * 2 + 1 + (qDesc[index].mInputName < name ? 1u : 0u);
    }
    if (index < filter->mNumQueries)
    {
        qDesc += index;
        if (subindex < qDesc->mCount)
            result = values[qDesc->mIndex + subindex];
    }
    return result;
}

// PC 0x00648210 | PS2 LoaderEventSequence__FP6bChunk
int LoaderEventSequence(bChunk* chunk)
{
    if (chunk->GetID() == 0x0003B811)
    {
        bChunkCarpHeader* chunkHeader = reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16));
        if (!chunkHeader->IsResolved())
            chunkHeader->PlatformEndianSwap();
        const UGroup* group = EventSequencer::PrepareBinary(chunkHeader + 1);
        EventSequencer::RegisterEngines(group);
        chunkHeader->SetResolved();
        return 1;
    }
    if (chunk->GetID() != 0x8003B810)
        return 0;
    bChunk* last_chunk = chunk->GetLastChunk();
    chunk = chunk->GetFirstChunk();
    while (chunk < last_chunk)
    {
        bChunkCarpHeader* chunkHeader = reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16));
        if (!chunkHeader->IsResolved())
            chunkHeader->PlatformEndianSwap();
        const UGroup* group = EventSequencer::PrepareBinary(chunkHeader + 1);
        EventSequencer::RegisterEngines(group);
        chunkHeader->SetResolved();
        chunk = chunk->GetNext();
    }
    return 1;
}

// PC 0x00647D10 | PS2 UnloaderEventSequence__FP6bChunk
int UnloaderEventSequence(bChunk* chunk)
{
    const unsigned int id = chunk->GetID();
    if (id == 0x0003B811)
    {
        const bChunkCarpHeader* header = reinterpret_cast<const bChunkCarpHeader*>(chunk->GetAlignedData(16));
        EventSequencer::UnregisterEngines(UGroup::Deserialize(header + 1, false, 0));
        return 1;
    }
    if (id != 0x8003B810)
        return 0;
    bChunk* last_chunk = chunk->GetLastChunk();
    for (chunk = chunk->GetFirstChunk(); chunk < last_chunk; chunk = chunk->GetNext())
    {
        const bChunkCarpHeader* header = reinterpret_cast<const bChunkCarpHeader*>(chunk->GetAlignedData(16));
        EventSequencer::UnregisterEngines(UGroup::Deserialize(header + 1, false, 0));
    }
    return 1;
}

#pragma bss_seg(push, ".bss$BS1")
bChunkLoader bChunkLoaderEventSequence(0x8003B810u, LoaderEventSequence, UnloaderEventSequence);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BS2")
bChunkLoader bChunkLoaderEventSequenceTemp(0x0003B811u, LoaderEventSequence, UnloaderEventSequence);
#pragma bss_seg(pop)
