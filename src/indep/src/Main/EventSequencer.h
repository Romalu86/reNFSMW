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

// Original declaration 0x011F48A8, FDR19; PC IUnknown interface prefix.
class IContext : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool SetDynamicData(const System*, EventDynamicData*) = 0;
protected:
    explicit IContext(UTL::COM::Object*);
    virtual ~IContext();
private:
    IContext(const IContext&);
    IContext& operator=(const IContext&);
};

// Original declaration 0x011F4908 + 0x011F4914, FDR19.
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
    virtual void SetContext(IContext*) = 0;
    virtual unsigned int NumSystems() const = 0;
    virtual unsigned int GetSystemID(unsigned int) const = 0;
    virtual System* GetSystemByIndex(unsigned int) const = 0;
    virtual System* FindSystem(unsigned int) const = 0;
    virtual bool AnySystemInAction() const = 0;
    virtual void SetAllSystemsState(float, unsigned int) = 0;
    virtual bool ProcessStimulus(unsigned int, unsigned int, float, IContext*, QueueMode) = 0;
    virtual bool ProcessStimulus(unsigned int, float, IContext*, QueueMode) = 0;
    virtual bool Trigger(float, IContext*, QueueMode) = 0;
    virtual bool FireEventTag(unsigned int, IContext*) = 0;
    virtual void Flush() = 0;
    virtual void Stop(float, bool, IContext*) = 0;
    virtual void Complete(float, bool, IContext*) = 0;
    virtual void Pause(float, IContext*) = 0;
    virtual void Resume(float, IContext*) = 0;
    virtual void Reset(float) = 0;
    virtual void SetVerbose(bool) = 0;
protected:
    explicit IEngine(UTL::COM::Object*);
    virtual ~IEngine();
private:
    IEngine(const IEngine&);
    IEngine& operator=(const IEngine&);
};

void Init(float);
void Reset(float);
void Shutdown(float);
void Update(float);
void UpdateDelta(float);
void RegisterEngines(const UGroup*);
void UnregisterEngines(const UGroup*);
const UData* FindEngineData(UCrc32);
IEngine* Create(UTL::COM::Object*, IContext*, const UData*, float, float);
IEngine* Create(UTL::COM::Object*, IContext*, UCrc32, float, float);
const UGroup* PrepareBinary(const void*);
unsigned int StringToID(const char*);
const char* IDToString(unsigned int);


// Original declaration 0x011F4920 + 0x011F492C; PC constructors and
// Engine indexing establish this 64-byte layout, including four queued IDs.
class System
{
    friend class Engine;
    friend void Update(float);
public:
    unsigned int ID() const;
    IEngine* GetEngine() const;
    IContext* GetContext() const;
    unsigned int GetState() const;
    void SetState(float, unsigned int);
    bool IsInAction() const;
    bool IsPaused() const;
    float GetActionRate() const;
    float GetActionTime() const;
    float GetActionDuration() const;
    float GetQueuedDuration() const;
    void SetActionRate(float);
    void Flush();
    void Stop(float, bool, IContext*);
    void Complete(float, bool, IContext*);
    void Pause(float, IContext*);
    void Resume(float, IContext*);
    void Reset(float, float, IContext*);
    bool ProcessStimulus(unsigned int, float, IContext*, QueueMode);
    bool Trigger(float, IContext*, QueueMode);
    bool FireEventTag(unsigned int, IContext*) const;
private:
    System(Engine*, const CARP::EventSeqSystem*, float, float);
    ~System();
    bool Update(unsigned int, float);
    bool TerminateAction(unsigned int, unsigned int, float, bool, IContext*);
    bool InvokeStimulus(unsigned int, float, IContext*);
    void FireActionEventList(bool, unsigned int, IContext*) const;
    void FireTimedEvents(float, float) const;
    void Relocate(unsigned int);
    void Unload();
    void InternalReset(float, float);
    unsigned int GetActiveIndex() const;
    unsigned int ExecuteFilter(const CARP::EventSeqState*, unsigned int, IContext*) const;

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

// PC 0x00643BE0 | original __Q214EventSequencer7IEnginePQ33UTL3COM6Object
inline EventSequencer::IEngine::IEngine(UTL::COM::Object* object) : UTL::COM::IUnknown(object, _IHandle())
{

}

// PC 0x00620FC0 | PS2 _IHandle__Q214EventSequencer7IEngine
inline void* EventSequencer::IEngine::_IHandle()
{
    return reinterpret_cast<void*>(&_IHandle);
}

// PC 0x00643B60 | PS2 _$_Q214EventSequencer7IEngine
inline EventSequencer::IEngine::~IEngine()
{

}


inline void* EventSequencer::IContext::_IHandle() { return reinterpret_cast<void*>(&EventSequencer::IContext::_IHandle); }


inline EventSequencer::IContext::IContext(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline EventSequencer::IContext::~IContext() {}
