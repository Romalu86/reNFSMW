#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UCollections.h"
#include "../../libs/support/utility/UCrc.h"

class UGroup;
class UData;
struct EventDynamicData;
namespace CARP { struct EventSeqEngine; struct EventSeqSystem; struct EventSeqState; struct EventSeqAction; }

namespace EventSequencer
{
class Engine;
class System;
struct HENGINE__;
typedef HENGINE__* HENGINE;
enum QueueMode { QUEUE_DISABLE, QUEUE_SHALLOW, QUEUE_ALLOW, QUEUE_FLUSH, QUEUE_ABORT };

class IContext : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool SetDynamicData(const System* system, EventDynamicData* data) = 0;
protected:
    explicit IContext(UTL::COM::Object* object);
    virtual ~IContext();
private:
    IContext(const IContext& context);
    IContext& operator=(const IContext& other);
};

class IEngine : public UTL::COM::IUnknown,
                public UTL::Collections::Instanceable<HENGINE, IEngine, 434>
{
public:
    static void* _IHandle();
    virtual void Release() = 0;
    virtual const char* Name() const = 0;
    virtual void Relocate(unsigned int delta) = 0;
    virtual void Unload() = 0;
    virtual IContext* GetContext() const = 0;
    virtual void SetContext(IContext* context) = 0;
    virtual unsigned int NumSystems() const = 0;
    virtual unsigned int GetSystemID(unsigned int index) const = 0;
    virtual System* GetSystemByIndex(unsigned int index) const = 0;
    virtual System* FindSystem(unsigned int systemID) const = 0;
    virtual bool AnySystemInAction() const = 0;
    virtual void SetAllSystemsState(float externalTime, unsigned int state) = 0;
    virtual bool ProcessStimulus(unsigned int systemID, unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode) = 0;
    virtual bool ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode) = 0;
    virtual bool Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode) = 0;
    virtual bool FireEventTag(unsigned int tag, IContext* ifiringcontext) = 0;
    virtual void Flush() = 0;
    virtual void Stop(float externalTime, bool flush, IContext* ifiringcontext) = 0;
    virtual void Complete(float externalTime, bool flush, IContext* ifiringcontext) = 0;
    virtual void Pause(float externalTime, IContext* ifiringcontext) = 0;
    virtual void Resume(float externalTime, IContext* ifiringcontext) = 0;
    virtual void Reset(float startTime) = 0;
    virtual void SetVerbose(bool verbose) = 0;
protected:
    explicit IEngine(UTL::COM::Object* object);
    virtual ~IEngine();
private:
    IEngine(const IEngine& engine);
    IEngine& operator=(const IEngine& other);
};

void Init(float externalTime);
void Reset(float externalTime);
void Shutdown(float externalTime);
void Update(float externalTime);
void UpdateDelta(float deltaTime);
void RegisterEngines(const UGroup* group);
void UnregisterEngines(const UGroup* group);
const UData* FindEngineData(UCrc32 name);
IEngine* Create(UTL::COM::Object* baseObject, IContext* context, const UData* data, float externalTime, float rate);
IEngine* Create(UTL::COM::Object* object, IContext* context, UCrc32 name, float startTime, float rate);
const UGroup* PrepareBinary(const void* binData);
unsigned int StringToID(const char* str);
const char* IDToString(unsigned int id);

class System
{
    friend class Engine;
    friend void Update(float deltaTime);
public:
    unsigned int ID() const;
    IEngine* GetEngine() const;
    IContext* GetContext() const;
    unsigned int GetState() const;
    void SetState(float externalTime, unsigned int state);
    bool IsInAction() const;
    bool IsPaused() const;
    float GetActionRate() const;
    float GetActionTime() const;
    float GetActionDuration() const;
    float GetQueuedDuration() const;
    void SetActionRate(float rate);
    void Flush();
    void Stop(float externalTime, bool flush, IContext* ifiringcontext);
    void Complete(float externalTime, bool flush, IContext* ifiringcontext);
    void Pause(float externalTime, IContext* ifiringcontext);
    void Resume(float externalTime, IContext* ifiringcontext);
    void Reset(float externalTime, float rate, IContext* ifiringcontext);
    bool ProcessStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext, QueueMode mode);
    bool Trigger(float externalTime, IContext* ifiringcontext, QueueMode mode);
    bool FireEventTag(unsigned int tag, IContext* ifiringcontext) const;
private:
    System(Engine* engine, const CARP::EventSeqSystem* system, float externalTime, float rate);
    ~System();
    bool Update(unsigned int index, float externalTime);
    bool TerminateAction(unsigned int tag, unsigned int index, float externalTime, bool flushQueue, IContext* ifiringcontext);
    bool InvokeStimulus(unsigned int stimulus, float externalTime, IContext* ifiringcontext);
    void FireActionEventList(bool tagIndex, unsigned int index, IContext* ifiringcontext) const;
    void FireTimedEvents(float startActionTime, float endActionTime) const;
    void Relocate(unsigned int deltaAddress);
    void Unload();
    void InternalReset(float externalTime, float rate);
    unsigned int GetActiveIndex() const;
    unsigned int ExecuteFilter(const CARP::EventSeqState* state, unsigned int stimulus, IContext* ifiringcontext) const;

    Engine* mEngine;
    const CARP::EventSeqSystem* mSystem;
    const CARP::EventSeqState* mState;
    const CARP::EventSeqAction* mAction;
    float mActionRate;
    float mActionTime;
    float mActionLast;
    float mPausedAt;
    unsigned int mCurrentState;
    unsigned int mEndState;
    unsigned int mQueueEndState;
    float mQueueDuration;
    unsigned int mQueuedStimuli[4];
};
}

inline EventSequencer::IEngine::IEngine(UTL::COM::Object* object) : UTL::COM::IUnknown(object, _IHandle())
{

}

inline void* EventSequencer::IEngine::_IHandle()
{
    return reinterpret_cast<void*>(&_IHandle);
}

inline EventSequencer::IEngine::~IEngine()
{

}

inline void* EventSequencer::IContext::_IHandle() { return reinterpret_cast<void*>(&EventSequencer::IContext::_IHandle); }

inline EventSequencer::IContext::IContext(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline EventSequencer::IContext::~IContext() {}
