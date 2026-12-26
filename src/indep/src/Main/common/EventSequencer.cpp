#include "../../Identifiers/Resources.hpp"
#define UTL_COM_OUT_OF_LINE_DESTRUCTOR
#include "../EventSequencer.h"
#include "../Event.h"
#include "../EventDynamicData.h"
#include "../../../libs/support/miscellaneous/CARP.h"
#include "../../../libs/support/utility/FastMem.h"
#include <cstddef>

EventDynamicData gEventDynamicData;

#include <map>
#include <new>
#include "../../../bware/inc/bChunk.hpp"
#include "../../../libs/support/miscellaneous/PackedBinaryTree.h"
#include "../../../libs/support/utility/UGroup.h"
#include "../../../libs/support/miscellaneous/stringhash.h"

namespace Query
{
    bool Invoke(unsigned int funcName, const UTL::COM::IUnknown* acteeContext, const UTL::COM::IUnknown* actorContext,
                const void* params, unsigned int numResults, void* results);
}
static CARP::ExprValType StimulusFilterLookup(unsigned int name, unsigned int subindex, const void* context, const CARP::ExprValType* values);

namespace EventSequencer
{

static unsigned int gNumActiveSystems = 0;
static float gLastUpdateTime = 0.0f;
#pragma bss_seg(push, ".bss$757")
static System* gActiveSystemList[1024];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$769")
static std::map<UCrc32, const UData*> gEngineData;
#pragma bss_seg(pop)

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
static bool EraseActiveSystem(unsigned int index);

class Engine : public UTL::COM::Object, public IEngine
{
public:
    Engine(UTL::COM::Object* object, IContext* context, const CARP::EventSeqEngine* engine, float startTime, float rate);
    virtual ~Engine();
    static void* operator new(std::size_t size);
    static void operator delete(void* memory, std::size_t size);
    void Release();
    const char* Name() const;
    void Relocate(unsigned int deltaAddress);
    void Unload();
    IContext* GetContext() const;
    void SetContext(IContext* context);
    unsigned int NumSystems() const;
    unsigned int GetSystemID(unsigned int index) const;
    System* GetSystemByIndex(unsigned int index) const;
    System* FindSystem(unsigned int systemID) const;
    bool AnySystemInAction() const;
    void SetAllSystemsState(float externalTime, unsigned int state);
    bool ProcessStimulus(unsigned int systemID, unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode);
    bool ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode);
    bool Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode);
    bool FireEventTag(unsigned int tag, IContext* ifiringcontext);
    void Flush();
    void Stop(float externalTime, bool flush, IContext* ifiringcontext);
    void Complete(float externalTime, bool flush, IContext* ifiringcontext);
    void Pause(float externalTime, IContext* ifiringcontext);
    void Resume(float externalTime, IContext* ifiringcontext);
    void Reset(float externalTime);
    void SetVerbose(bool verbose);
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

void Engine::Release()
{
    delete this;
}

const char* Engine::Name() const
{
    return mEngine ? mEngine->mName : 0;
}

IContext* Engine::GetContext() const
{
    return mContext;
}

void Engine::SetContext(IContext* context)
{
    mContext = context;
}

unsigned int Engine::NumSystems() const
{
    return mNumSystems;
}

unsigned int Engine::GetSystemID(unsigned int index) const
{
    return mEngine && index < mNumSystems ? mEngine->GetSystemIDs()[index] : 0;
}

System* Engine::GetSystemByIndex(unsigned int index) const
{
    return index < mNumSystems ? mSystems + index : 0;
}

void Engine::SetVerbose(bool verbose)
{
    mVerbose = verbose;
}

void Engine::Relocate(unsigned int deltaAddress)
{
    if (mEngine)
        mEngine = reinterpret_cast<const CARP::EventSeqEngine*>(reinterpret_cast<const char*>(mEngine) + deltaAddress);
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Relocate(deltaAddress);
}

bool Engine::AnySystemInAction() const
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems && !result; ++index)
        result = mSystems[index].IsInAction();
    return result;
}

void Engine::Flush()
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Flush();
}

void Engine::Stop(float externalTime, bool flush, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Stop(externalTime, flush, ifiringcontext);
}

#pragma inline_depth(0)
System* Engine::FindSystem(unsigned int systemID) const
{
    return mEngine ? GetSystemByIndex(mEngine->FindSystemIndex(systemID)) : 0;
}
#pragma inline_depth()

void Engine::SetAllSystemsState(float externalTime, unsigned int state)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].SetState(externalTime, state);
}

bool Engine::FireEventTag(unsigned int tag, IContext* ifiringcontext)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].FireEventTag(tag, ifiringcontext))
            result = true;
    return result;
}

void Engine::Pause(float externalTime, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Pause(externalTime, ifiringcontext);
}

void Engine::Resume(float externalTime, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Resume(externalTime, ifiringcontext);
}

void Engine::Unload()
{
    if (mEngine)
    {
        mEngine = 0;
        for (unsigned int index = 0; index < mNumSystems; ++index)
            mSystems[index].Unload();
    }
}

bool Engine::ProcessStimulus(unsigned int systemID, unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    System* target = FindSystem(systemID);
    return target ? target->ProcessStimulus(stimulus, externalTime, ifiringcontext, mode) : false;
}

bool Engine::ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].ProcessStimulus(stimulus, externalTime, ifiringcontext, mode))
            result = true;
    return result;
}

bool Engine::Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    bool result = false;
    for (unsigned int index = 0; index < mNumSystems; ++index)
        if (mSystems[index].ProcessStimulus(gTriggerStimulus, externalTime, ifiringcontext, mode))
            result = true;
    return result;
}

void Engine::Complete(float externalTime, bool flush, IContext* ifiringcontext)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Complete(externalTime, flush, ifiringcontext);
}

void Engine::Reset(float externalTime)
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].Reset(externalTime, mSystems[index].GetActionRate(), 0);
    ProcessStimulus(gCreateStimulus, externalTime, 0, QUEUE_ALLOW);
}

Engine::~Engine()
{
    for (unsigned int index = 0; index < mNumSystems; ++index)
        mSystems[index].~System();
    gFastMem.Free(mSystems, mNumSystems * sizeof(System), "EventSequencerSystems");
}

void System::Stop(float externalTime, bool flush, IContext* ifiringcontext)
{
    TerminateAction(gStopAction, GetActiveIndex(), externalTime, flush, ifiringcontext);
}

System::~System()
{
    if (IsInAction())
        EraseActiveSystem(GetActiveIndex());
}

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

void System::Pause(float externalTime, IContext* ifiringcontext)
{
    if (!IsPaused())
    {
        mPausedAt = externalTime;
        FireEventTag(gPauseAction, ifiringcontext);
    }
}

void System::Resume(float externalTime, IContext* ifiringcontext)
{
    if (IsPaused())
    {
        mActionLast = (externalTime - mPausedAt) + mActionLast;
        mPausedAt = -1.0f;
        FireEventTag(gResumeAction, ifiringcontext);
    }
}

System::System(Engine* engine, const CARP::EventSeqSystem* system, float externalTime, float rate) : mEngine(engine), mSystem(system), mAction(0)
{
    InternalReset(externalTime, rate);
}

bool System::Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode)
{
    return ProcessStimulus(gTriggerStimulus, externalTime, ifiringcontext, mode);
}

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

void UpdateDelta(float deltaTime)
{
    if (!(deltaTime <= 0.0f))
        Update(gLastUpdateTime + deltaTime);
}

const UData* FindEngineData(UCrc32 name)
{
    const UCrc32 key(name);
    std::map<UCrc32, const UData*>::iterator found = gEngineData.find(key);
    if (found != gEngineData.end())
        return found->second;
    return 0;
}

void Init(float externalTime)
{
    gLastUpdateTime = externalTime;
    gNumActiveSystems = 0;
}

void Reset(float externalTime)
{
    gLastUpdateTime = externalTime;
}

const UGroup* PrepareBinary(const void* binData)
{
    const UGroup* group = UGroup::Deserialize(binData, true, 0);
    CARP::ResolveTagReferences(group, 0);
    return group;
}

unsigned int StringToID(const char* str)
{
    return stringhash32(str);
}

const char* IDToString(unsigned int id)
{
    return "<unknown>";
}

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

IEngine* System::GetEngine() const
{
    return mEngine;
}

IContext* System::GetContext() const
{
    return mEngine->Context();
}

unsigned int System::GetState() const
{
    return mCurrentState;
}

bool System::IsInAction() const
{
    return mAction != 0;
}

bool System::IsPaused() const
{
    return mPausedAt >= 0.0f;
}

float System::GetActionRate() const
{
    return mActionRate;
}

float System::GetActionTime() const
{
    return IsInAction() ? mActionTime * mActionRate : 0.0f;
}

float System::GetActionDuration() const
{
    if (IsInAction())
        return mAction->mDuration >= 0.0f ? mActionRate * mAction->mDuration : UMath::Infinity;
    return 0.0f;
}

float System::GetQueuedDuration() const
{
    return IsInAction() ? mQueueDuration * mActionRate : 0.0f;
}

void System::SetActionRate(float rate)
{
    mActionRate = rate;
}

void System::Flush()
{
    for (unsigned int i = 0; i < 4; ++i)
        mQueuedStimuli[i] = 0;
    mQueueEndState = mEndState;
    mQueueDuration = IsInAction() ? mAction->mDuration : 0.0f;
}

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

unsigned int System::GetActiveIndex() const
{
    for (unsigned int index = 0; index < gNumActiveSystems; ++index)
        if (gActiveSystemList[index] == this)
            return index;
    return ~0u;
}

void System::Unload()
{
    if (mEngine)
    {
        TerminateAction(gUnloadAction, GetActiveIndex(), mActionLast, true, 0);
        mEngine = 0;
    }
}

void System::Complete(float externalTime, bool flush, IContext* ifiringcontext)
{
    if (IsInAction())
        FireTimedEvents(mActionLast, mAction->mDuration);
    TerminateAction(gEndAction, GetActiveIndex(), externalTime, flush, ifiringcontext);
}

void System::Reset(float externalTime, float rate, IContext* ifiringcontext)
{
    InternalReset(externalTime, rate);
    ProcessStimulus(gCreateStimulus, externalTime, ifiringcontext, QUEUE_ALLOW);
}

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
            unsigned int queuedStimulus = mQueuedStimuli[--i];
            mQueuedStimuli[i] = prev;
            prev = queuedStimulus;
        } while (i);
        InvokeStimulus(prev, externalTime, ifiringcontext);
    }
    else
        mQueueDuration = 0.0f;
    return deleted;
}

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

void RegisterEngines(const UGroup* group)
{
    for (unsigned int index = 0; index < group->DataCountType(RESOLVER_TAG_EVENT_SEQUENCE_ENGINE); ++index)
    {
        const UData* data = group->DataLocateTag(index == ~0u ? RESOLVER_TAG_EVENT_SEQUENCE_ENGINE : RESOLVER_TAG_EVENT_ENGINE_PREFIX | index);
        const CARP::EventSeqEngine* engine = static_cast<const CARP::EventSeqEngine*>(data->GetDataConst());
        gEngineData[UCrc32(engine->mName)] = data;
    }
}

void UnregisterEngines(const UGroup* group)
{
    for (unsigned int index = 0; index < group->DataCountType(RESOLVER_TAG_EVENT_SEQUENCE_ENGINE); ++index)
    {
        const UData* data = group->DataLocateTag(index == ~0u ? RESOLVER_TAG_EVENT_SEQUENCE_ENGINE : RESOLVER_TAG_EVENT_ENGINE_PREFIX | index);
        const CARP::EventSeqEngine* engine = static_cast<const CARP::EventSeqEngine*>(data->GetDataConst());
        gEngineData.erase(UCrc32(engine->mName));
    }
}

IEngine* Create(UTL::COM::Object* baseObject, IContext* context, const UData* data, float externalTime, float rate)
{
    Engine* engine = new Engine(baseObject, context, static_cast<const CARP::EventSeqEngine*>(data->GetDataConst()), externalTime, rate);
    engine->ProcessStimulus(gCreateStimulus, externalTime, 0, QUEUE_ALLOW);
    return engine;
}

IEngine* Create(UTL::COM::Object* object, IContext* context, UCrc32 name, float time, float rate)
{
    const UData* data = FindEngineData(name);
    return data ? Create(object, context, data, time, rate) : 0;
}

Engine::Engine(UTL::COM::Object* object, IContext* context, const CARP::EventSeqEngine* engine, float time, float rate) : UTL::COM::Object(0), IEngine(object ? object : this), mEngine(engine), mContext(context), mNumSystems(engine->mNumSystems), mVerbose(false)
{
    const CARP::EventSeqSystem* const* systems = mEngine->GetSystems();
    mSystems = new (gFastMem.Alloc(mNumSystems * sizeof(System), "EventSequencerSystems")) System(this, systems[0], time, rate);
    for (unsigned int index = 1; index < mNumSystems; ++index)
        new (mSystems + index) System(this, systems[index], time, rate);
}

void* Engine::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size), 0);
}

void Engine::operator delete(void* memory, std::size_t size)
{
    if (memory)
        gFastMem.Free(memory, static_cast<unsigned int>(size), 0);
}

IContext* Engine::Context() const
{
    return mContext;
}

System* Engine::GetSystems() const
{
    return mSystems;
}

bool Engine::IsVerbose() const
{
    return mVerbose;
}

}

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

int LoaderEventSequence(bChunk* chunk)
{
    if (chunk->GetID() == CHUNK_EVENT_SEQUENCE_DATA)
    {
        bChunkCarpHeader* chunkHeader = reinterpret_cast<bChunkCarpHeader*>(chunk->GetAlignedData(16));
        if (!chunkHeader->IsResolved())
            chunkHeader->PlatformEndianSwap();
        const UGroup* group = EventSequencer::PrepareBinary(chunkHeader + 1);
        EventSequencer::RegisterEngines(group);
        chunkHeader->SetResolved();
        return 1;
    }
    if (chunk->GetID() != CHUNK_EVENT_SEQUENCE)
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

int UnloaderEventSequence(bChunk* chunk)
{
    const unsigned int id = chunk->GetID();
    if (id == CHUNK_EVENT_SEQUENCE_DATA)
    {
        const bChunkCarpHeader* header = reinterpret_cast<const bChunkCarpHeader*>(chunk->GetAlignedData(16));
        EventSequencer::UnregisterEngines(UGroup::Deserialize(header + 1, false, 0));
        return 1;
    }
    if (id != CHUNK_EVENT_SEQUENCE)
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
bChunkLoader bChunkLoaderEventSequence(CHUNK_EVENT_SEQUENCE_UINT, LoaderEventSequence, UnloaderEventSequence);
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$BS2")
bChunkLoader bChunkLoaderEventSequenceTemp(CHUNK_EVENT_SEQUENCE_DATA_UINT, LoaderEventSequence, UnloaderEventSequence);
#pragma bss_seg(pop)
