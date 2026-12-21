#pragma once
#include "../interfaces/ITaskable.h"
#include "../../libs/support/utility/UCrc.h"

// Original namespace enum FDR20 0x012D41B0; value2 is not declared.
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
void SetWorkspace(void*,void*);
float GetFrameTimeElapsed();
float GetTimeStep();
float GetSpeed();
eUserMode GetUserMode();
float GetProfile();
int GetCallCount();
void ProfileTask(HSIMTASK,const char*);
unsigned int GetTick();
void StartProfile();
IEntity* FindEntity(HSIMABLE);
}

class SimRandom;
namespace Sim { SimRandom& GetRandom(); }

// Original Simulation.h:217/234; independently traced native registration
// and vtables 008B03EC/008B03F4 in QuickGame and OnlineGame constructors.
namespace Sim {
class ITimeManager : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual float OnManageTime(float, float) = 0;
protected:
    ITimeManager(UTL::COM::Object*);
    virtual ~ITimeManager();
private:
    ITimeManager(const ITimeManager&);
    ITimeManager& operator=(const ITimeManager&);
};
class IStateManager : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual State OnManageState(State) = 0;
    virtual bool ShouldPauseInput() = 0;
protected:
    IStateManager(UTL::COM::Object*);
    virtual ~IStateManager();
private:
    IStateManager(const IStateManager&);
    IStateManager& operator=(const IStateManager&);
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
namespace Sim { float DistanceToCamera(const UMath::Vector3&); }

// PC collision registration preserves the explicit debug-name argument.
namespace Sim { namespace Collision {
class IListener;
struct Info;
void Respond(const Info& info);
void AddParticipant(HSIMABLE);
void RemoveParticipant(HSIMABLE);
void AddListener(IListener*,HSIMABLE,const char*);
void AddListener(IListener*,const UTL::COM::IUnknown*,const char*);
void RemoveListener(IListener*,HSIMABLE);
void RemoveListener(IListener*,const UTL::COM::IUnknown*);
void RemoveListener(IListener*);
} }

namespace Sim { bool CanSpawnRigidBody(const UMath::Vector3& position,bool highPriority); }

namespace Sim {
bool CanSpawnSimpleRigidBody(const UMath::Vector3& position,bool highPriority);
bool IsCameraTarget(const UTL::COM::IUnknown* pUnk);
}

// Native006F1150 direct main-loop dependency; full body in Simulation.cpp.
namespace Sim { void PcPauseInputForLoading(); }
