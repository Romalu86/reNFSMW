#include "../../../libs/support/utility/UStandard.h"
#include "../../world/OnlineManager.hpp"
#include "../Scheduler.h"
#include "../../misc/bFile.hpp"


void Scheduler::Synchronize(Timer to)
{
    mTime = 0.0f;
    mEventTick = 0;
    mTimer = to;
    mTickBank = 0.0f;
}


float Scheduler::Run(bool full_speed)
{
    Timer target_timer = GetTargetTimer();
    float time_delta_seconds = (target_timer - mTimer).GetSeconds();
    if (time_delta_seconds < 0.0f)
    {
        mTimer = target_timer;
        return 0.0f;
    }
    if (!full_speed && time_delta_seconds < fTimeStep)
        bThreadYield(static_cast<int>(static_cast<long long>(
            (fTimeStep - time_delta_seconds) * 1000.0f)));
    mTimer = target_timer;
    const float positiveDelta = time_delta_seconds > 0.0f ? time_delta_seconds : 0.0f;
    mTime += positiveDelta;
    float delta_tick = positiveDelta / fTimeStep + mTickBank;
    const unsigned int ticks = static_cast<unsigned int>(static_cast<long long>(delta_tick));
    mTickBank = delta_tick - static_cast<float>(ticks);
    unsigned int ticks_to_run = ticks;
    if (full_speed)
    {
        ticks_to_run = 4;
        mTickBank = 0.0f;
    }
    RunNormalSpeed(ticks_to_run);
    return static_cast<float>(ticks_to_run) * fTimeStep;
}


void Schedule_OncePerGameLoop::Process(int time ,unsigned short priority) { RunTasks(0,priority); }


void Schedule_SimRate::Process(int time ,unsigned short priority) { RunTasks(0,priority); }


void Schedule_HalfSimRate::Process(int time,unsigned short priority) { RunTasks(time & 1,priority); }


void Schedule_QuarterSimRate::Process(int time,unsigned short priority) { RunTasks(time & 3,priority); }

// Original declarations from FDR19 0125A9F8/0125AAA0/0125AB48.
// These list bases retain their original types and the recovered12-byte
// native list. Class allocation and node allocation both use FastMem.
struct TaskRecord
{
    int fTag;
    Event::StaticData* fStaticData;
    unsigned char fPriority;
    unsigned short fTickDelay, fRepeat;
    int fAllocationHandle;
    TaskRecord(int tag,Event::StaticData* staticData,int tickDelay,int repeat,
               unsigned short priority,int allocationHandle)
        : fTag(tag),fStaticData(staticData),fPriority(static_cast<unsigned char>(priority)),
          fTickDelay(static_cast<unsigned short>(tickDelay)),fRepeat(static_cast<unsigned short>(repeat)),
          fAllocationHandle(allocationHandle)
    {
    }
};
class TaskList : public UTL::Std::list<TaskRecord, _type_list>
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
};
class ScheduleList : public UTL::Std::list<Schedule*, _type_list>
{
public:
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
};
// Native zero-filled byte9203AC; all observed producer/consumer accesses are byte-wide.
#pragma bss_seg(push, ".bss$X12")
unsigned char schedulerTightCatchup;
#pragma bss_seg(pop)

#pragma bss_seg(".bss$290")
Scheduler* Scheduler::fgScheduler;
#pragma bss_seg(MW_ZERO_SECTION)

// PC006469C0..00646A81. All eight slots are cleared before allocating exactly
// fNumBuckets lists; the native constructor does not clamp numBuckets.
#pragma inline_depth(2)
Schedule::Schedule(int numBuckets) : fNumBuckets(numBuckets), fAllocationHandle(1000)
{
    for (int i = 0; i < 8; ++i)
        fTaskList[i] = 0;
    for (int i = 0; i < fNumBuckets; ++i)
        fTaskList[i] = new TaskList;
}
#pragma inline_depth()

// Complete inlined insertion006483B9..006483EF, repeated for half/quarter rate.
void Scheduler::AddSchedule(Schedule* schedule)
{
    fScheduleList->push_back(schedule);
}

// PC006482D0..006484D7. The once-per-loop schedule is deliberately kept
// outside fScheduleList; RunNormalSpeed processes it separately.
Scheduler::Scheduler(float timestep)
    : fSchedule_OncePerGameLoop(0), fSchedule_SimRate(0),
      fSchedule_HalfSimRate(0), fSchedule_QuarterSimRate(0),
      mTimer(), mTime(0.0f), mTickBank(0.0f), fTimeStep(timestep),
      fSingleStepMode(false), fFullSpeedMode(false), mEventTick(0)
{
    fScheduleList = new ScheduleList;
    fSchedule_OncePerGameLoop = new Schedule_OncePerGameLoop;
    fSchedule_SimRate = new Schedule_SimRate;
    AddSchedule(fSchedule_SimRate);
    fSchedule_HalfSimRate = new Schedule_HalfSimRate;
    AddSchedule(fSchedule_HalfSimRate);
    fSchedule_QuarterSimRate = new Schedule_QuarterSimRate;
    AddSchedule(fSchedule_QuarterSimRate);
}

// PC006484E0..0064854E. Scheduler itself uses the ordinary game new boundary.
void Scheduler::Init(float timestep)
{
    if (!fgScheduler)
        fgScheduler = new ("Scheduler", 0) Scheduler(timestep);
}


inline int Schedule::EmptiestBucket()
{
    unsigned long least=999999u;
    int leastInd=-1;
    for (int i=0;i<fNumBuckets;++i)
    {
        unsigned long current=static_cast<unsigned long>(fTaskList[i]->size());
        if (current<least) { least=current; leastInd=i; }
    }
    return leastInd;
}


bool Schedule::RemoveTask(int handle)
{
    for (int bankIndex=0;bankIndex<8;++bankIndex)
    {
        for (TaskList::iterator iter=fTaskList[bankIndex]->begin();
             iter!=fTaskList[bankIndex]->end();++iter)
        {
            if (iter->fAllocationHandle==handle)
            {
                if (iter!=fTaskList[bankIndex]->end()) fTaskList[bankIndex]->erase(iter);
                return true;
            }
        }
    }
    return false;
}


void Scheduler::RunNormalSpeed(unsigned int delta_tick)
{
    if (fSingleStepMode && delta_tick) delta_tick=1;
    unsigned int max_elapsed=schedulerTightCatchup ? 2u : 6u;
    if (TheOnlineManager.GetState()!=OLS_RACING && delta_tick>max_elapsed)
        delta_tick=max_elapsed;
    for (unsigned int i=0;i<delta_tick;++i)
    {
        for (int priority=0;priority<8;++priority)
            for (ScheduleList::iterator iter=fScheduleList->begin();iter!=fScheduleList->end();++iter)
                (*iter)->Process(static_cast<int>(mEventTick),static_cast<unsigned short>(priority));
        EventManager::RunEvents();
        ++mEventTick;
    }
    if (TheOnlineManager.GetState()==OLS_RACING) TheOnlineManager.UpdateOutgoing();
    for (int priority=0;priority<8;++priority)
        fSchedule_OncePerGameLoop->Process(0,static_cast<unsigned short>(priority));
    EventManager::RunEvents();
}


#include "../../Sim/Simulation.h"
#include <cstddef>

// Whole native646A90..646AD4: real TaskList destruction then sized FastMem release.
Schedule::~Schedule()
{
    for(int i=0;i<fNumBuckets;++i)delete fTaskList[i];
}
// These four derived destructors only invoke the base destructor in the native build.
Schedule_OncePerGameLoop::~Schedule_OncePerGameLoop() {}
Schedule_SimRate::~Schedule_SimRate() {}
Schedule_HalfSimRate::~Schedule_HalfSimRate() {}
Schedule_QuarterSimRate::~Schedule_QuarterSimRate() {}

// Whole native647DD0..647E76. The fourth argument has no native read/effect.
int Schedule::AddTask(int tag,Event::StaticData* data,unsigned short priority,
                      bool unused,int tickDelay,int repeat)
{
    (void)unused;
    TaskList* list=fTaskList[EmptiestBucket()];
    list->push_back(TaskRecord(tag,data,tickDelay,repeat,priority,fAllocationHandle));
    const int handle=fAllocationHandle;
    fAllocationHandle=static_cast<int>(static_cast<unsigned int>(fAllocationHandle)+1u);
    return handle;
}

// Whole native642FD0..643086; callback reuses the actual161-entry event registry.
void Schedule::RunTasks(int bucket,unsigned short priority)
{
    TaskList::iterator iter=fTaskList[bucket]->begin();
    while(iter!=fTaskList[bucket]->end()) {
        if(static_cast<unsigned short>(iter->fPriority)==priority) {
            if(iter->fTickDelay) --iter->fTickDelay;
            else {
                // Native code calls the returned pointer even if the tag is absent.
                RegisterEvent::LookupEvent(static_cast<unsigned int>(iter->fTag))(iter->fStaticData);
                if(iter->fRepeat) {
                    --iter->fRepeat;
                    if(!iter->fRepeat) {
                        const int handle=iter->fAllocationHandle;
                        TaskList::iterator next=iter;++next;
                        RemoveTask(handle);
                        iter=next;
                        continue;
                    }
                }
            }
        }
        ++iter;
    }
}

// Whole native646940..646999; next-list-node is captured before deleting each schedule.
Scheduler::~Scheduler()
{
    delete fSchedule_OncePerGameLoop;
    ScheduleList::iterator iter=fScheduleList->begin();
    while(iter!=fScheduleList->end()) {
        ScheduleList::iterator current = iter++;
        delete *current;
    }
    delete fScheduleList;
}
// Whole native647420..647447, ordinary game delete then clear the original singleton.
void Scheduler::Shutdown()
{
    delete fgScheduler;
    fgScheduler=0;
}

// Whole native6277D0..627858. Pack master and simulation time in timer ticks.
Timer Scheduler::GetTargetTimer()
{
    const float millisecondsToSeconds = 0.0010000000474974513f;
    const float packedTicksPerSecond = 4000.0f;
    const float roundingBias = 0.5f;
    if (TheOnlineManager.GetState() == OLS_RACING)
    {
        const unsigned int masterTime = TheOnlineManager.GetMasterTime();
        const float masterSeconds = masterTime * millisecondsToSeconds;
        Timer target(masterSeconds);
        if (!TheOnlineManager.GetLocalRacer()->IsFinishedRacing())
        {
            const float simTime = Sim::GetTime();
            const int simPacked = static_cast<int>(static_cast<long long>(
                simTime * packedTicksPerSecond + roundingBias));
            mTimer = Timer(simPacked);
        }
        return target;
    }
    return RealTimer;
}
static_assert(sizeof(Schedule)==44,"Native complete schedule extent");
static_assert(sizeof(TaskRecord)==20,"Native complete task-record extent");
static_assert(offsetof(TaskRecord,fPriority)==8,"Native priority byte");
static_assert(offsetof(TaskRecord,fTickDelay)==10,"Native delay word");
static_assert(offsetof(TaskRecord,fRepeat)==12,"Native repeat word");
static_assert(offsetof(TaskRecord,fAllocationHandle)==16,"Native task handle");
static_assert(sizeof(TaskList)==12,"Native task-list object extent");
static_assert(sizeof(ScheduleList)==12,"Native schedule-list object extent");
static_assert(sizeof(Scheduler)==44,"Native complete scheduler extent");
