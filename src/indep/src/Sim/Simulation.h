#pragma once
#include "../interfaces/ITaskable.h"
#include "../../libs/support/utility/UCrc.h"

namespace Sim
{
    enum eUserMode { USER_SINGLE=0, USER_SPLIT_SCREEN=1, USER_ONLINE=2 };
    enum State { STATE_NONE=0,STATE_INITIALIZING=1,STATE_ACTIVE=3,STATE_IDLE=4 };
    State GetState();
}

namespace Sim {
void Init(UCrc32 kernel, eUserMode mode);
void Shutdown();
void Update();
float GetTime();
HSIMTASK AddTask(const UCrc32& schedule, float rate, ITaskable* handler, float start_offset, TaskMode mode);
void RemoveTask(HSIMTASK task, ITaskable* handler);
void ModifyTask(HSIMTASK task, float rate);
}

struct HSIMABLE__; typedef HSIMABLE__* HSIMABLE;
namespace Sim {
class IEntity;
bool Exists();
float GetFrequency();
void SetWorkspace(void* data_buffer,void* stack);
float GetFrameTimeElapsed();
float GetTimeStep();
float GetSpeed();
eUserMode GetUserMode();
float GetProfile();
int GetCallCount();
void ProfileTask(HSIMTASK htask,const char* name);
unsigned int GetTick();
void StartProfile();
IEntity* FindEntity(HSIMABLE hsimable);
}

class SimRandom;
namespace Sim { SimRandom& GetRandom(); }

namespace Sim {
class ITimeManager : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual float OnManageTime(float real_time_delta, float sim_speed) = 0;
protected:
    ITimeManager(UTL::COM::Object* object);
    virtual ~ITimeManager();
private:
    ITimeManager(const ITimeManager& timeManager);
    ITimeManager& operator=(const ITimeManager& other);
};
class IStateManager : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual State OnManageState(State state) = 0;
    virtual bool ShouldPauseInput() = 0;
protected:
    IStateManager(UTL::COM::Object* object);
    virtual ~IStateManager();
private:
    IStateManager(const IStateManager& stateManager);
    IStateManager& operator=(const IStateManager& other);
};
}

inline void* Sim::ITimeManager::_IHandle() { return reinterpret_cast<void*>(&Sim::ITimeManager::_IHandle); }

inline Sim::ITimeManager::ITimeManager(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline Sim::ITimeManager::~ITimeManager() {}

inline void* Sim::IStateManager::_IHandle() { return reinterpret_cast<void*>(&Sim::IStateManager::_IHandle); }

inline Sim::IStateManager::IStateManager(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline Sim::IStateManager::~IStateManager() {}

namespace UMath { struct Vector3; }
namespace Sim { void SetStream(const UMath::Vector3& location,bool blocking); }

namespace UMath { struct Vector3; }
namespace Sim { float DistanceToCamera(const UMath::Vector3& v); }

namespace Sim { namespace Collision {
class IListener;
struct Info;
void Respond(const Info& info);
void AddParticipant(HSIMABLE participant);
void RemoveParticipant(HSIMABLE participant);
void AddListener(IListener* listener,HSIMABLE object,const char* debugName);
void AddListener(IListener* listener,const UTL::COM::IUnknown* object,const char* debugName);
void RemoveListener(IListener* listener,HSIMABLE object);
void RemoveListener(IListener* listener,const UTL::COM::IUnknown* object);
void RemoveListener(IListener* listener);
} }

namespace Sim { bool CanSpawnRigidBody(const UMath::Vector3& position,bool highPriority); }

namespace Sim {
bool CanSpawnSimpleRigidBody(const UMath::Vector3& position,bool highPriority);
bool IsCameraTarget(const UTL::COM::IUnknown* pUnk);
}

namespace Sim { void PcPauseInputForLoading(); }
