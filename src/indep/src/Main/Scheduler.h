#pragma once
#include "../misc/Timer.hpp"
#include "../../libs/support/utility/FastMem.h"

#include "Event.h"
class TaskList;

class Schedule
{
public:

    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    explicit Schedule(int numBuckets);
    virtual ~Schedule();
    int AddTask(int tag,Event::StaticData* staticData,unsigned short priority,bool deterministic,int tickDelay,int repeat);
    bool RemoveTask(int handle);
    void RemoveAllTasks();
    virtual void Process(int time,unsigned short priority) = 0;
protected:
    void RunTasks(int bankIndex,unsigned short priority);
private:
    int fNumBuckets;
    TaskList* fTaskList[8];
    int fAllocationHandle;
    int EmptiestBucket();
};
class Schedule_OncePerGameLoop : public Schedule
{
public:
    Schedule_OncePerGameLoop();
    virtual ~Schedule_OncePerGameLoop();
    virtual void Process(int time,unsigned short priority);
};
class Schedule_SimRate : public Schedule
{
public:
    Schedule_SimRate();
    virtual ~Schedule_SimRate();
    virtual void Process(int time,unsigned short priority);
};
class Schedule_HalfSimRate : public Schedule
{
public:
    Schedule_HalfSimRate();
    virtual ~Schedule_HalfSimRate();
    virtual void Process(int time,unsigned short priority);
};
class Schedule_QuarterSimRate : public Schedule
{
public:
    Schedule_QuarterSimRate();
    virtual ~Schedule_QuarterSimRate();
    virtual void Process(int time,unsigned short priority);
};
class ScheduleList;

class Scheduler
{
public:
    Schedule* fSchedule_OncePerGameLoop;
    Schedule* fSchedule_SimRate;
    Schedule* fSchedule_HalfSimRate;
    Schedule* fSchedule_QuarterSimRate;
    static void Init(float timestep);
    static void Shutdown();
    float GetTime();
    float GetTimeStep() const;
    void AddSchedule(Schedule* schedule);
    float Run(bool full_speed);
    static Scheduler& Get() { return *fgScheduler; }
    void Synchronize(Timer to);
    void SetSingleStepMode();
    void ClearSingleStepMode();
    void SetFullSpeedMode();
    void ClearFullSpeedMode();
private:
    static Scheduler* fgScheduler;
    ScheduleList* fScheduleList;
    Timer mTimer;
    float mTime;
    float mTickBank;
    float fTimeStep;
    bool fSingleStepMode;
    bool fFullSpeedMode;
    unsigned int mEventTick;
    Timer GetTargetTimer();
    void RunNormalSpeed(unsigned int delta_tick);
    explicit Scheduler(float timestep);
    ~Scheduler();
    static void InterruptHandler();
};

inline Schedule_OncePerGameLoop::Schedule_OncePerGameLoop() : Schedule(1) {}
inline Schedule_SimRate::Schedule_SimRate() : Schedule(1) {}
inline Schedule_HalfSimRate::Schedule_HalfSimRate() : Schedule(2) {}
inline Schedule_QuarterSimRate::Schedule_QuarterSimRate() : Schedule(4) {}

inline float Scheduler::GetTimeStep() const
{
    return fTimeStep;
}
