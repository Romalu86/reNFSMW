#include "../Simulation.h"
#include "../SimTypes.h"
#include "../SimSubSystem.h"
#include "../SimActivity.h"
#include "../SimModel.h"
#include "../../Physics/PhysicsObject.h"
#include "../../Main/Scheduler.h"
#include "../../Main/EventSequencer.h"
#include "../../../bware/inc/bware.hpp"
#include "../../Input/ActionQueue.h"
#include "../../generated/attribsys/classes/controller.h"
#include "../../world/TrackStreamer.hpp"
#include "../../interfaces/simables/IINput.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../Math/SimRandom.h"
#include "../SimEntity.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../generated/attribsys/classes/system.h"
#include "../../Main/Event.h"
#include "../../../libs/support/utility/FastMem.h"
#include "../../../tools/attribsys/runtime/attribhash.h"
#include <cstddef>
struct HSIMPROFILE__;
typedef HSIMPROFILE__* HSIMPROFILE;
class SimSystem;
namespace Sim { class IActivity; }
class ESimulate : public Event
{
public:
    // Original nested type record 0x0122E730.
    struct StaticData : public Event::StaticData
    {
        UTL::COM::IUnknown* fSim;
    };
    ESimulate(UTL::COM::IUnknown* pSim);
    virtual ~ESimulate();
    virtual const char* GetEventName() const;
private:
    UTL::COM::IUnknown* fSim;
};


class SimTask : public UTL::Collections::Countable<SimTask> {
public:
    enum eFlags { ModeFlags=15, DirtyFlag=16 };
    SimTask(unsigned int,float,Sim::ITaskable*,float,Sim::TaskMode);
    ~SimTask();
    static void* operator new(std::size_t);
    static void operator delete(void*,std::size_t);
    static SimTask* FindInstance(HSIMTASK);
    static void Shutdown();
    static void Collect();
    HSIMTASK GetInstanceHandle() const;
    void SetProfile(const char*);
    bool IsDirty() const;
    void Release();
    void SetRate(float);
    Sim::TaskMode GetMode() const;
    Sim::ITaskable* GetHandler() const;
    void Run(float,float);
    static void UpdateAll(float,float);
private:
    void Link();
    void UnLink();
    static unsigned int mNextHandle;
    static SimTask* mRoot;
    float mRate;
    Sim::ITaskable* mHandler;
    float mUpdate;
    unsigned int mPriority;
    SimTask* mHead;
    SimTask* mTail;
    unsigned int mFlags;
    float mTimeBank;
    HSIMTASK mHandle;
    HSIMPROFILE mProfile;
};
unsigned int SimTask::mNextHandle=1;
#pragma bss_seg(".bss$486")
SimTask* SimTask::mRoot;
#pragma bss_seg(MW_ZERO_SECTION)
// Complete native 0x90-byte object; the PC base and member geometry is recorded
// alongside the constructor, deleting destructor and scheduled event stores.
class SimSystem : public UTL::COM::Object, public Sim::ITaskable {
public:
    SimSystem();
    virtual ~SimSystem();
    static void* operator new(std::size_t);
    static void operator delete(void*,std::size_t);
    HSIMTASK AddTask(const UCrc32&,float,Sim::ITaskable*,float,Sim::TaskMode);
    void RemoveTask(HSIMTASK,Sim::ITaskable*);
    void ModifyTask(HSIMTASK,float);
    void UpdateFrame();
    void RunAllTasks(float);
    float GetSpeed() const;
    void ChangeSpeed(float);
    float GetTimeStep() const;
    float GetFrequency() const;
    void Start(UCrc32);
    void Reset();
    Sim::State GetState() const;
    void SetState(Sim::State);
    void PauseInput(bool);
    float DistanceToCamera(const UMath::Vector3&) const;
    bool IsCameraTarget(unsigned int) const;
    virtual bool OnTask(HSIMTASK,float);
private:
    static void DoFetchInput(IInputPlayer*);
    void CollectGarbage();
    void FetchCameras();
    void ChangeState(Sim::State);
    const float mScheduleStep;
    float mTimeStep;
    float mTargetSpeed;
    float mSpeed;
    int mEvent;
    Sim::State mState;
    ESimulate::StaticData mEventData;
    Sim::IActivity* mKernel;
    bool mInputPaused;
    HSIMTASK mWorldUpdate;
    HSIMTASK mSimStart;
    HSIMTASK mSimEnd;
    HSIMTASK mSimFrameEnd;
    Attrib::Gen::system mAttribs;
    UMath::Vector4 mCameras[2];
    unsigned int mCameraTargets[2];
    HSIMPROFILE mTasksProfile;
};
namespace Sim { namespace Internal {
#pragma bss_seg(push, ".bss$A21")
static float mProfileTime;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A22")
static int mCallCount;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$A23")
static unsigned int mTick;
#pragma bss_seg(pop)
static unsigned int mRenderFrame=0;
static float mFrameTime=0.0f;
#pragma bss_seg(push, ".bss$A24")
static float mTime;
#pragma bss_seg(pop)
static void* mWorkspace=0;
static void* mStackFrame=0;
#pragma bss_seg(push, ".bss$A25")
static SimSystem* mSystem;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$B31")
eUserMode mUserMode;
#pragma bss_seg(pop)
void InitTimers();
void Update();
void CheckHeap();
} }

// Original static015C9878; one head is shared by every subsystem registration.
#pragma bss_seg(push, ".bss$B32")
Sim::SubSystem* Sim::SubSystem::mHead;
#pragma bss_seg(pop)
extern unsigned int eFrameCounter;

// Native006E88C0..006E88E9.
void Sim::Internal::InitTimers()
{
    const unsigned int frame = eFrameCounter;
    mFrameTime = 0.0f;
    mRenderFrame = frame;
    mTime = 0.0f;
    mTick = 0;
}

// Native006F0C80..006F0EAA.
SimSystem::SimSystem()
    : UTL::COM::Object(3), Sim::ITaskable(this),
      mScheduleStep(Scheduler::Get().GetTimeStep()),
      mTargetSpeed(1.0f), mSpeed(1.0f), mEvent(-1),
      mState(Sim::STATE_NONE), mKernel(0), mInputPaused(false),
      mAttribs(0xEEC2271Au, 0, 0), mTasksProfile(0)
{
    mCameras[1] = UMath::Vector4::kZero;
    mCameras[0] = mCameras[1];
    mCameraTargets[1] = 0;
    mCameraTargets[0] = 0;
    mTimeStep = mScheduleStep;
    mEventData.fEventID = 0x522D67DBu;
    mEventData.fSim = this;
    mEvent = Scheduler::Get().fSchedule_SimRate->AddTask(
        0x522D67DBu, &mEventData, 0, true, 0, 0);
    const unsigned int count = mAttribs.Num_SimSubSystems();
    for (unsigned int index = 0; index < count; ++index)
        Sim::SubSystem::Init(UCrc32(mAttribs.SimSubSystems(index).GetHash32()));
    mSimStart = AddTask(UCrc32("SimStart"), 1.0f, this, 0.0f, Sim::TASK_FRAME_FIXED);
    mWorldUpdate = AddTask(UCrc32("WorldUpdate"), 1.0f, this, 0.0f, Sim::TASK_FRAME_FIXED);
    mSimFrameEnd = AddTask(UCrc32("SimEnd"), 1.0f, this, 0.0f, Sim::TASK_FRAME_VARIABLE);
    mSimEnd = AddTask(UCrc32("SimEnd"), 1.0f, this, 0.0f, Sim::TASK_FRAME_FIXED);
}

// Native006F6CC0..006F6CED.
void SimSystem::CollectGarbage()
{
    PhysicsObject::GetGC().Collect();
    Sim::Activity::GetGC().Collect();
    Sim::Model::GetGC().Collect();
    Sim::Entity::GetGC().Collect();
    SimTask::Collect();
}

// Native006F7DA0..006F7F66. Member and base destructors run after this body.
SimSystem::~SimSystem()
{
    if (mKernel)
    {
        mKernel->Release();
        mKernel = 0;
    }
    RemoveTask(mSimStart, this);
    RemoveTask(mWorldUpdate, this);
    RemoveTask(mSimEnd, this);
    RemoveTask(mSimFrameEnd, this);
    CollectGarbage();
    Sim::Activity::GetGC().Shutdown();
    Sim::Entity::GetGC().Shutdown();
    PhysicsObject::GetGC().Shutdown();
    Sim::Model::GetGC().Shutdown();
    SimTask::Shutdown();
    for (int index = static_cast<int>(mAttribs.Num_SimSubSystems() - 1u); index >= 0; --index)
        Sim::SubSystem::Shutdown(UCrc32(mAttribs.SimSubSystems(index).GetHash32()));
    Scheduler::Get().fSchedule_SimRate->RemoveTask(mEvent);
}

// Native006F10A0..006F10E0 includes the factory branch after006F10C6.
void SimSystem::Start(UCrc32 kernel)
{
    mKernel = Sim::IActivity::CreateInstance(kernel, Sim::Param());
}

// Native006F6CF0..006F6E62. Native FST stores the float step but retains the
// unrounded product for its comparison; a double exactly holds this product
// of two binary32 values. The unordered comparison follows the native branch.
void SimSystem::UpdateFrame()
{
    CollectGarbage();
    if (mKernel)
    {
        Sim::ITimeManager* timeManager;
        mKernel->PcQueryInterface(&timeManager);
        if (timeManager)
            mSpeed = timeManager->OnManageTime(mScheduleStep, mSpeed);
        Sim::IStateManager* stateManager;
        mKernel->PcQueryInterface(&stateManager);
        if (stateManager)
        {
            SetState(stateManager->OnManageState(mState));
            PauseInput(stateManager->ShouldPauseInput());
        }
    }
    else
    {
        mSpeed = 1.0f;
        mState = Sim::STATE_NONE;
    }
    const float step = static_cast<float>(mSpeed) * static_cast<float>(mScheduleStep);
    const unsigned int frame = eFrameCounter;
    mTimeStep = static_cast<float>(step);
    if (mState == Sim::STATE_ACTIVE && !(step <= static_cast<float>(0.000001f)))
    {
        const unsigned int ticker = bGetTicker();
        Sim::Internal::mTime += mTimeStep;
        ++Sim::Internal::mTick;
        float frameTime = 0.0f;
        if (Sim::Internal::mRenderFrame != frame)
        {
            frameTime = Sim::Internal::mFrameTime;
            Sim::Internal::mRenderFrame = frame;
            Sim::Internal::mFrameTime = 0.0f;
        }
        Sim::Internal::mFrameTime += mTimeStep;
        RunAllTasks(frameTime);
        Sim::Internal::mProfileTime += bGetTickerDifference(ticker);
        ++Sim::Internal::mCallCount;
    }
    else
    {
        Sim::Internal::mRenderFrame = frame;
        Sim::Internal::mFrameTime = 0.0f;
    }
}


SimTask::SimTask(unsigned int priority, float rate, Sim::ITaskable* handler, float offset, Sim::TaskMode mode)
    : mRate(rate < 1.0f ? rate : 1.0f), mHandler(handler), mUpdate(-offset),
      mPriority(priority), mHead(0), mTail(0), mFlags(mode & ModeFlags),
      mTimeBank(0.0f), mHandle(reinterpret_cast<HSIMTASK>(mNextHandle)), mProfile(0)
{
    ++mNextHandle;
    Link();
}


void SimTask::Link()
{
    if (!mRoot) { mRoot=this; return; }
    SimTask* node=mRoot;
    while (node)
    {
        if (node->mPriority > mPriority)
        {
            mTail=node;
            mHead=node->mHead;
            if (node==mRoot) mRoot=this;
            if (mHead) mHead->mTail=this;
            if (mTail) mTail->mHead=this;
            return;
        }
        if (!node->mTail) { mHead=node; node->mTail=this; return; }
        node=node->mTail;
    }
}


void SimTask::UnLink()
{
    if (mRoot==this) mRoot=mTail;
    if (mHead) mHead->mTail=mTail;
    if (mTail) mTail->mHead=mHead;
}


SimTask::~SimTask() { UnLink(); }


void SimTask::Run(float sim, float render)
{
    if (IsDirty() || mRate <= 0.0f) return;
    const Sim::TaskMode mode=GetMode();
    if (mode==Sim::TASK_FRAME_FIXED)
    {
        mUpdate+=mRate;
        if (!(mUpdate>=1.0f)) return;
        mHandler->OnTask(GetInstanceHandle(),sim/mRate);
        mUpdate-=1.0f;
    }
    else if (mode==Sim::TASK_FRAME_VARIABLE && render>0.0f)
    {
        mUpdate+=mRate;
        mTimeBank+=render;
        if (!(mUpdate>=1.0f)) return;
        mHandler->OnTask(GetInstanceHandle(),mTimeBank);
        mTimeBank=0.0f;
        mUpdate-=1.0f;
    }
}


void SimTask::UpdateAll(float sim, float render)
{
    for (SimTask* node=mRoot; node; node=node->mTail) node->Run(sim,render);
}


bool SimTask::IsDirty() const { return (mFlags & DirtyFlag)!=0; }


void SimTask::operator delete(void* memory, std::size_t size)
{
    if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0);
}


void* SimTask::operator new(std::size_t size)
{
    return gFastMem.Alloc(static_cast<unsigned int>(size),0);
}


SimTask* SimTask::FindInstance(HSIMTASK handle)
{
    for (SimTask* node=mRoot; node; node=node->mTail)
        if (node->mHandle==handle) return node;
    return 0;
}


void SimTask::Release()
{
    mFlags |= DirtyFlag;
}


void SimTask::SetRate(float rate)
{
    mRate=rate;
}


Sim::TaskMode SimTask::GetMode() const
{
    return static_cast<Sim::TaskMode>(mFlags & ModeFlags);
}


void SimTask::Shutdown()
{
    SimTask* node=mRoot;
    while (node) { SimTask* next=node->mTail; delete node; node=next; }
}


void SimTask::Collect()
{
    SimTask* node=mRoot;
    while (node) { SimTask* next=node->mTail; if (node->IsDirty()) delete node; node=next; }
}


float SimSystem::GetSpeed() const
{
    return mSpeed;
}


float SimSystem::GetTimeStep() const
{
    return mTimeStep;
}


float SimSystem::GetFrequency() const
{
    const float timeStep = mTimeStep;
    if (timeStep > 0.0f) return 1.0f / timeStep;
    return 0.0f;
}


Sim::State SimSystem::GetState() const
{
    return mState;
}


void SimSystem::ChangeSpeed(float target)
{
    if (target>0.0f) mTargetSpeed=target;
}


bool SimSystem::IsCameraTarget(unsigned int wuid) const
{
    return mCameraTargets[0]==wuid || mCameraTargets[1]==wuid;
}


void SimSystem::SetState(Sim::State newstate)
{
    if (newstate!=mState) mState=newstate;
}


void SimSystem::ModifyTask(HSIMTASK hTask, float rate)
{
    SimTask::FindInstance(hTask)->SetRate(rate);
}


void SimSystem::RemoveTask(HSIMTASK task, Sim::ITaskable* handler )
{
    SimTask::FindInstance(task)->Release();
}


void SimSystem::RunAllTasks(float frameTime)
{
    SimTask::UpdateAll(mTimeStep,frameTime);
}


HSIMTASK SimSystem::AddTask(const UCrc32& schedule, float rate, Sim::ITaskable* handler, float offset, Sim::TaskMode mode)
{
    const float taskRate=rate<1.0f ? rate : 1.0f;
    const float startOffset=offset>0.0f ? offset : 0.0f;
    if (static_cast<unsigned int>(SimTask::Count())>=1000u) return 0;
    const unsigned int count=mAttribs.Num_SimTasks();
    for (unsigned int priority=0; priority<count; ++priority)
    {
        const volatile Attrib::StringKey& name=mAttribs.SimTasks(priority);
        const unsigned int hash = name.mHash32;
        const char* text = name.mString;
        if (schedule.GetValue()==hash && text)
        {
            SimTask* task=new SimTask(priority,taskRate,handler,startOffset,mode);
            return task->GetInstanceHandle();
        }
    }
    return 0;
}

HSIMTASK Sim::AddTask(const UCrc32& schedule, float rate, ITaskable* handler,
    float start_offset, TaskMode mode)
{
    return Internal::mSystem->AddTask(schedule, rate, handler, start_offset, mode);
}

HSIMTASK SimTask::GetInstanceHandle() const
{
    return mHandle;
}


bool Sim::Exists()
{
    return Internal::mSystem!=0;
}


Sim::State Sim::GetState()
{ if (!Internal::mSystem) return static_cast<State>(reinterpret_cast<unsigned int>(Internal::mSystem)); return Internal::mSystem->GetState(); }


float Sim::GetFrequency()
{
    if (Internal::mSystem) {
        const float step=Internal::mSystem->GetTimeStep();
        return step>0.0f ? 1.0f/step : 0.0f;
    }
    return 0.0f;
}


void Sim::SetWorkspace(void* data_buffer, void* stack)
{
    Internal::mWorkspace=data_buffer;
    Internal::mStackFrame=stack;
}


float Sim::GetFrameTimeElapsed()
{
    return Internal::mSystem ? Internal::mFrameTime : 0.0f;
}


float Sim::GetTimeStep()
{
    return Internal::mSystem ? Internal::mSystem->GetTimeStep() : 0.0f;
}


float Sim::GetSpeed()
{
    return Internal::mSystem ? Internal::mSystem->GetSpeed() : 0.0f;
}


float Sim::GetTime()
{
    return Internal::mTime;
}


Sim::eUserMode Sim::GetUserMode()
{
    return Internal::mUserMode;
}


void Sim::Internal::CheckHeap()
{
    
}


float Sim::GetProfile()
{
    return Internal::mProfileTime;
}


int Sim::GetCallCount()
{
    return Internal::mCallCount;
}


void Sim::RemoveTask(HSIMTASK hTask, ITaskable* handler)
{
    Internal::mSystem->RemoveTask(hTask,handler);
}


void Sim::ModifyTask(HSIMTASK hTask, float rate)
{
    Internal::mSystem->ModifyTask(hTask,rate);
}


void Sim::ProfileTask(HSIMTASK task , const char* name )
{
    
}


unsigned int Sim::GetTick()
{
    return Internal::mTick;
}


void Sim::StartProfile()
{
    Internal::mProfileTime=0.0f;
    Internal::mCallCount=0;
}


void Sim::Internal::Update()
{
    mSystem->UpdateFrame();
}


Sim::IEntity* Sim::FindEntity(HSIMABLE hsimable)
{
    const IEntity::List& entities=IEntity::GetList(ENTITY_ALL);
    for (IEntity* const* it=entities.begin(); it!=entities.end(); ++it)
    {
        IEntity* entity=*it;
        if (entity->GetSimable() && entity->GetSimable()->GetInstanceHandle()==hsimable)
            return entity;
    }
    return 0;
}


SimRandom& Sim::GetRandom()
{
    static SimRandom r;
    return r;
}

#include "../../Physics/behaviors/SimpleRigidBody.h"
#include "../../Physics/behaviors/RigidBody.h"


IRigidBody* SimCollisionMap::GetRB(int rbIndex) const
{
    return RigidBody::Get(static_cast<unsigned int>(rbIndex));
}


IRigidBody* SimCollisionMap::GetSRB(int srbIndex) const
{
    return SimpleRigidBody::Get(static_cast<unsigned int>(srbIndex));
}


IRigidBody* SimCollisionMap::GetOrderedBody(int index) const
{
    const unsigned int ordered=static_cast<unsigned int>(index);
    return ordered<64?RigidBody::Get(ordered):SimpleRigidBody::Get(ordered-64);
}


void SimSystem::DoFetchInput(IInputPlayer* player) { player->FetchInput(); }


void Sim::SetStream(const UMath::Vector3& location, bool blocking)
{
    if (Internal::mSystem)
    {
        __declspec(align(16)) bVector3 streamLoc;
        streamLoc.x=location.z;
        streamLoc.y=-location.x;
        streamLoc.z=location.y;
        TheTrackStreamer.ClearStreamingPositions();
        TheTrackStreamer.SetStreamingPosition(0,&streamLoc);
        if (blocking)
        {
            Internal::mSystem->PauseInput(true);
            TheTrackStreamer.ServiceNonGameState();
            TheTrackStreamer.BlockUntilLoadingComplete();
            TheTrackStreamer.SetStreamingPosition(0,&streamLoc);
            TheTrackStreamer.ServiceGameState();
        }
        else
        {
            TheTrackStreamer.ServiceGameState();
            TheTrackStreamer.ServiceNonGameState();
        }
    }
}

extern "C" float rsqrt(float);


float SimSystem::DistanceToCamera(const UMath::Vector3& v) const
{
    const float dx0=(v.x)-mCameras[0].x;
    const float dy0=(v.y)-mCameras[0].y;
    const float dz0=(v.z)-mCameras[0].z;
    const float dist1=static_cast<float>((rsqrt(static_cast<float>((dz0*dz0+dx0*dx0)+dy0*dy0)))*mCameras[0].w);
    const float dx1=(v.x)-mCameras[1].x;
    const float dy1=(v.y)-mCameras[1].y;
    const float dz1=(v.z)-mCameras[1].z;
    const float currentSecond=rsqrt(static_cast<float>((dz1*dz1+dy1*dy1)+dx1*dx1));
    return dist1<currentSecond?dist1:static_cast<float>(currentSecond);
}


float Sim::DistanceToCamera(const UMath::Vector3& v)
{ return Internal::mSystem?Internal::mSystem->DistanceToCamera(v):0.0f; }


void* SimSystem::operator new(std::size_t size) { return gFastMem.Alloc(static_cast<unsigned int>(size),0); }


void SimSystem::operator delete(void* mem,std::size_t size) { if(mem)gFastMem.Free(mem,static_cast<unsigned int>(size),0); }

#include "../../AI/AITarget.h"
#include "../../world/WTrigger.h"
#include "../../World/WGridManagedDynamicElem.h"
#include "../../interfaces/simmodels/IModel.h"
#include <algorithm>

// PC 006F0EB0. Native task comparisons retain their order. The input-player
// loop is the original standard for_each dependency, with its captured end;
// the model loop re-reads the live end after every callback.
bool SimSystem::OnTask(HSIMTASK htask,float dT)
{
    if(htask==mSimStart) {
        FetchCameras();
        SimpleRigidBody::Update(dT,Sim::Internal::mWorkspace);
        RigidBody::PushSP(Sim::Internal::mWorkspace);
        RigidBody::Update(dT);
        AITarget::TrackAll();
        return true;
    }
    if(htask==mWorldUpdate) {
        WTriggerManager::Get().Update(dT);
        WGridManagedDynamicElem::UpdateElems();
        EventSequencer::UpdateDelta(dT);
        std::for_each(IInputPlayer::GetList().begin(),IInputPlayer::GetList().end(),DoFetchInput);
        return true;
    }
    if(htask==mSimFrameEnd) {
        for(IModel** iter=IModel::GetList().begin();iter!=IModel::GetList().end();++iter) {
            IModel* model=*iter;
            model->OnProcessFrame(dT);
        }
        return true;
    }
    if(htask==mSimEnd) {
        RigidBody::PopSP();
        return true;
    }
    return false;
}

#include "../../ecstasy/Ecstasy.hpp"
#include "../../camera/CameraMover.hpp"
extern eView eViews[24];

// PC 006ECF20. A missing second mover copies the first camera vector;
// a missing anchor only leaves its already-cleared target ID at zero.
void SimSystem::FetchCameras()
{
    mCameras[0]=UMath::Vector4::kZero;
    mCameraTargets[0]=0;
    mCameraTargets[1]=0;
    eView* view=&eViews[EVIEW_PLAYER1];
    if(view->GetCameraMover()) {
        const bVector3& outVec=*view->GetCameraMover()->GetCamera()->GetPosition();
        const float z=outVec.z,x=outVec.x,y=outVec.y;
        UMath::Vector4& dest=mCameras[0];
        dest.x=-y;dest.y=z;dest.z=x;
        mCameras[0].w=1.0f;
        CameraAnchor* anchor=view->GetCameraMover()->GetAnchor();
        if(anchor) mCameraTargets[0]=anchor->GetWorldID();
    }
    view=&eViews[EVIEW_PLAYER2];
    if(view->GetCameraMover()) {
        const bVector3& outVec=*view->GetCameraMover()->GetCamera()->GetPosition();
        const float z=outVec.z,x=outVec.x,y=outVec.y;
        UMath::Vector4& dest=mCameras[1];
        dest.x=-y;dest.y=z;dest.z=x;
        mCameras[1].w=1.0f;
        CameraAnchor* anchor=view->GetCameraMover()->GetAnchor();
        if(anchor) mCameraTargets[1]=anchor->GetWorldID();
    } else mCameras[1]=mCameras[0];
}

#include "../../input/IFeedBack.h"
#include "../../interfaces/simentities/IPlayer.h"

// PC 006E8B20; original PauseInput callback and interface dispatch.
void PauseFFB(IPlayer* player)
{
    IFeedback* ffb=player->GetFFB();
    if(ffb) {
        ffb->PauseEffects();
        ffb->ResetEffects();
    }
}

#include "../../interfaces/simables/IAI.h"
#include <algorithm>
struct _type_CollisionParticipant;
struct _type_CollisionListener;
// Original type015DC688. PC Node adds its supplied debug name and a DWORD
// debug value; both vectors and the singleton have one shared native identity.
namespace Sim { namespace Internal {
class CDispatcher : public UTL::Collections::Singleton<CDispatcher>
{
public:
    struct Node
    {
        HSIMABLE Participant;
        Collision::IListener* Listener;
        const char* DebugName;
        unsigned int DebugValue;
        Node(HSIMABLE participant, Collision::IListener* listener, const char* debugName)
            : Participant(participant), Listener(listener), DebugName(debugName), DebugValue(0) {}
        bool operator<(const Node& other) const { return Participant < other.Participant; }
    };
    struct Finder
    {
        HSIMABLE Participant;
        Collision::IListener* Listener;
        Finder(HSIMABLE participant, Collision::IListener* listener)
            : Participant(participant), Listener(listener) {}
        bool operator()(const Node& node) const
        {
            return (!Listener || Listener == node.Listener)
                && (!Participant || Participant == node.Participant);
        }
    };
    UTL::Std::vector<HSIMABLE, _type_CollisionParticipant> mParticpants;
    UTL::Std::vector<Node, _type_CollisionListener> mList;
    CDispatcher();
    
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    void Respond(HSIMABLE who, const Collision::Info& info) const;
    bool FindListener(Collision::IListener* listener, HSIMABLE who) const;
    void AddListener(Collision::IListener* listener, HSIMABLE who, const char* debugName);
    void RemoveListener(Collision::IListener* listener, HSIMABLE who);
    void RemoveParticipant(HSIMABLE who);
    void AddParticipant(HSIMABLE who);
};

// Native006FC330..006FC39D; singleton registration precedes both vector ctors.
CDispatcher::CDispatcher()
{
    mParticpants.reserve(160);
    mList.reserve(256);
}

bool CDispatcher::FindListener(Collision::IListener* listener, HSIMABLE who) const
{
    return std::find_if(mList.begin(), mList.end(), Finder(who, listener)) != mList.end();
}

// Native006FBDA0..006FBE20. Equal participants retain their insertion order.
void CDispatcher::AddListener(Collision::IListener* listener, HSIMABLE who, const char* debugName)
{
    if (!FindListener(listener, who))
    {
        Node node(who, listener, debugName);
        mList.insert(std::upper_bound(mList.begin(), mList.end(), node), node);
    }
}

// Native006F7FE0..006F8047; either zero finder field acts as a wildcard.
void CDispatcher::RemoveListener(Collision::IListener* listener, HSIMABLE who)
{
    UTL::Std::vector<Node, _type_CollisionListener>::iterator removed =
        std::remove_if(mList.begin(), mList.end(), Finder(who, listener));
    mList.erase(removed, mList.end());
}

// Native inline006FBED1..006FBF0F.
void CDispatcher::AddParticipant(HSIMABLE who)
{
    mParticpants.insert(std::upper_bound(mParticpants.begin(), mParticpants.end(), who), who);
}

// Native006F8050..006F80F0 requires an existing participant; no absence guard.
void CDispatcher::RemoveParticipant(HSIMABLE who)
{
    mParticpants.erase(std::lower_bound(mParticpants.begin(), mParticpants.end(), who));
    UTL::Std::vector<Node, _type_CollisionListener>::iterator removed =
        std::remove_if(mList.begin(), mList.end(), Finder(who, 0));
    mList.erase(removed, mList.end());
}

// Native006F7F70..006F7FD6 rereads the list end after each listener callback.
void CDispatcher::Respond(HSIMABLE who, const Collision::Info& info) const
{
    UTL::Std::vector<Node, _type_CollisionListener>::const_iterator iter = std::lower_bound(mList.begin(), mList.end(), Node(who, 0, 0));
    if (iter == mList.end())
        return;
    do
    {
        if (iter->Participant != who)
            return;
        iter->Listener->OnCollision(info);
        ++iter;
    } while (iter != mList.end());
}
} }

void Sim::Collision::AddListener(IListener* listener,HSIMABLE object,const char* debugName)
{
    Internal::CDispatcher::Get()->AddListener(listener,object,debugName);
}

void Sim::Collision::AddListener(IListener* listener,const UTL::COM::IUnknown* object,const char* debugName)
{
    ISimable* simable=object->PcQueryInterface<ISimable>();
    Internal::CDispatcher::Get()->AddListener(listener,simable->GetInstanceHandle(),debugName);
}

void Sim::Collision::RemoveListener(IListener* listener,HSIMABLE object)
{
    Internal::CDispatcher::Get()->RemoveListener(listener,object);
}

void Sim::Collision::RemoveListener(IListener* listener,const UTL::COM::IUnknown* object)
{
    ISimable* simable=object->PcQueryInterface<ISimable>();
    Internal::CDispatcher::Get()->RemoveListener(listener,simable->GetInstanceHandle());
}

void Sim::Collision::RemoveListener(IListener* listener)
{
    Internal::CDispatcher::Get()->RemoveListener(listener,0);
}

void Sim::Collision::AddParticipant(HSIMABLE participant)
{
    Internal::CDispatcher::Get()->AddParticipant(participant);
}

void Sim::Collision::RemoveParticipant(HSIMABLE participant)
{
    Internal::CDispatcher::Get()->RemoveParticipant(participant);
}

#include "../../Physics/behaviors/RigidBody.h"
#include "../../interfaces/simables/IDisposable.h"
#include "../../interfaces/simables/ICollisionBody.h"

bool Sim::CanSpawnRigidBody(const UMath::Vector3& position,bool highPriority)
{
    const unsigned int spawnLimit=highPriority?64u:52u;
    if(RigidBody::GetCount()>spawnLimit)
    {
        float closestDist=0.0f;
        ISimable* result=0;
        for(IDisposable** iter=IDisposable::GetList().begin();iter!=IDisposable::GetList().end();++iter)
        {
            IDisposable* idispose=*iter;
            if(idispose->IsRequired()) continue;
            ISimable* simable=idispose->PcQueryInterface<ISimable>();
            if(!simable) continue;
            ICollisionBody* collision=simable->PcQueryInterface<ICollisionBody>();
            if(!collision) continue;
            const IRigidBody* rigidBody=simable->GetRigidBody();
            if(!collision->IsSleeping()) continue;
            const UMath::Vector3& point=rigidBody->GetPosition();
            const float dx=(point.x)-position.x;
            const float dy=(point.y)-position.y;
            const float dz=(point.z)-position.z;
            const float distance=(dz*dz+dy*dy)+dx*dx;
            if(distance>closestDist)
            {
                closestDist=static_cast<float>(distance);
                result=simable;
            }
        }
        if(result) result->Kill();
    }
    return RigidBody::GetCount()<spawnLimit;
}

#include "../../Physics/behaviors/SimpleRigidBody.h"
#include "../../interfaces/simmodels/IModel.h"

#pragma optimize("y", off)
bool Sim::CanSpawnSimpleRigidBody(const UMath::Vector3& position ,bool highPriority)
{
    const unsigned int spawnLimit=highPriority?96u:72u;
    int overflow=static_cast<int>(SimpleRigidBody::GetCount()-72u);
    if(overflow>=0)
    {
        for(IDisposable** iter=IDisposable::GetList().begin();iter!=IDisposable::GetList().end()&&overflow>=0;++iter)
        {
            IDisposable* idispose=*iter;
            if(idispose->IsRequired())
            {
                ISimable* simable=idispose->PcQueryInterface<ISimable>();
                if(simable&&simable->IsRigidBodySimple())
                {
                    simable->Kill();
                    --overflow;
                }
            }
        }
    }
    return SimpleRigidBody::GetCount()<spawnLimit;
}
#pragma optimize("", on)

bool Sim::IsCameraTarget(const UTL::COM::IUnknown* pUnk)
{
    if(!Internal::mSystem||!pUnk) return false;
    unsigned int wuid;
    ISimable* simable=pUnk->PcQueryInterface<ISimable>();
    if(simable) wuid=simable->GetWorldID();
    else
    {
        IModel* model=pUnk->PcQueryInterface<IModel>();
        if(!model) return false;
        wuid=model->GetWorldID();
    }
    if(!wuid) return false;
    return Internal::mSystem->IsCameraTarget(wuid);
}

// R26 complete native006F1150..006F1162. Original namespace name is provisional.
void Sim::PcPauseInputForLoading()
{
    if (Internal::mSystem)
        Internal::mSystem->PauseInput(true);
}


void (*PcForEachPlayer(ePlayerList list, void (*callback)(IPlayer*)))(IPlayer*)
{
    const IPlayer::List& players=IPlayer::GetList(list);
    IPlayer* const* iter=players.begin();
    IPlayer* const* const end=players.end();
    for (;iter!=end;++iter)
        callback(*iter);
    return callback;
}


void SimSystem::PauseInput(bool bPaused)
{
    if (mInputPaused==bPaused)
        return;
    mInputPaused=bPaused;
    if (bPaused)
        PcForEachPlayer(PLAYER_LOCAL,PauseFFB);
    for (ActionQueue** iter=ActionQueue::GetList().begin();iter!=ActionQueue::GetList().end();++iter)
    {
        ActionQueue* aq=*iter;
        if (bPaused==aq->IsEnabled())
        {
            Attrib::Gen::controller attribs(aq->GetConfig(),0,0);
            if (attribs.Pauseable())
                aq->Enable(!bPaused);
        }
    }
    const IPlayer::List& players=IPlayer::GetList(PLAYER_LOCAL);
    IPlayer* const* const end=players.end();
    for (IPlayer* const* iter=players.begin();iter!=end;++iter)
    {
        IPlayer* player=*iter;
        if (player&&player->PcIsLocalPlayer())
        {
            IInput* input;
            player->GetSimable()->PcQueryInterface(&input);
            if (input)
                input->ClearInput();
        }
    }
}


// Native006F81C0..006F81FA keeps the same dispatcher for both callbacks.
void Sim::Collision::Respond(const Info& cinfo)
{
    Internal::CDispatcher* dispatcher = Internal::CDispatcher::Get();
    if (dispatcher)
    {
        dispatcher->Respond(cinfo.objA, cinfo);
        if (cinfo.type == Info::OBJECT && cinfo.objB)
            dispatcher->Respond(cinfo.objB, cinfo);
    }
}

// Native006FC3A0..006FC4A9, including the factory branch after006FC494.
void Sim::Init(UCrc32 kernel, eUserMode mode)
{
    Internal::InitTimers();
    new Internal::CDispatcher;
    Internal::mUserMode = mode;
    GetRandom().Reset();
    Internal::mSystem = new SimSystem;
    Internal::mSystem->Start(kernel);
    EventSequencer::Reset(Internal::mTime);
}

// Native006FABB0..006FAC03.
void Sim::Shutdown()
{
    if (Internal::mSystem)
    {
        delete Internal::mSystem;
        Internal::mSystem = 0;
    }
    GetRandom().Reset();
    delete Internal::CDispatcher::Get();
    Internal::mTime = 0.0f;
}

// Native006F6EC0..006F6EEB. The alternate-stack platform callee006CB560
// is exactly XOR EAX,EAX; RET in this PC image: it never invokes the callback.
// Its unused result and empty call are folded here without inventing a stack
// switch, callback execution or platform-function identity.
void Sim::Update()
{
    if (Internal::mSystem && !Internal::mStackFrame)
        Internal::mSystem->UpdateFrame();
}
