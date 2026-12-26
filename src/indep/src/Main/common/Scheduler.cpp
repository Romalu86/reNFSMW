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

#pragma bss_seg(push, ".bss$X12")
unsigned char schedulerTightCatchup;
#pragma bss_seg(pop)

#pragma bss_seg(".bss$290")
Scheduler* Scheduler::fgScheduler;
#pragma bss_seg(MW_ZERO_SECTION)

#pragma inline_depth(2)
Schedule::Schedule(int numBuckets) : fNumBuckets(numBuckets), fAllocationHandle(1000)
{
    for (int i = 0; i < 8; ++i)
        fTaskList[i] = 0;
    for (int i = 0; i < fNumBuckets; ++i)
        fTaskList[i] = new TaskList;
}
#pragma inline_depth()

void Scheduler::AddSchedule(Schedule* schedule)
{
    fScheduleList->push_back(schedule);
}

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

Schedule::~Schedule()
{
    for(int i=0;i<fNumBuckets;++i)delete fTaskList[i];
}

Schedule_OncePerGameLoop::~Schedule_OncePerGameLoop() {}
Schedule_SimRate::~Schedule_SimRate() {}
Schedule_HalfSimRate::~Schedule_HalfSimRate() {}
Schedule_QuarterSimRate::~Schedule_QuarterSimRate() {}

int Schedule::AddTask(int tag,Event::StaticData* staticData,unsigned short priority,
                      bool deterministic,int tickDelay,int repeat)
{
    (void)deterministic;
    TaskList* list=fTaskList[EmptiestBucket()];
    list->push_back(TaskRecord(tag,staticData,tickDelay,repeat,priority,fAllocationHandle));
    const int handle=fAllocationHandle;
    fAllocationHandle=static_cast<int>(static_cast<unsigned int>(fAllocationHandle)+1u);
    return handle;
}

void Schedule::RunTasks(int bankIndex,unsigned short priority)
{
    TaskList::iterator iter=fTaskList[bankIndex]->begin();
    while(iter!=fTaskList[bankIndex]->end()) {
        if(static_cast<unsigned short>(iter->fPriority)==priority) {
            if(iter->fTickDelay) --iter->fTickDelay;
            else {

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

void Scheduler::Shutdown()
{
    delete fgScheduler;
    fgScheduler=0;
}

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
