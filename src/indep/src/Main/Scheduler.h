#pragma once
#include "../misc/Timer.hpp"
#include "../../libs/support/utility/FastMem.h"

#include "Event.h"
class TaskList;
// Original Schedule fields; PC vptr0, bucket count4, array8..27, handle28.
class Schedule
{
public:
    // Original class allocation declarations; native callsites use FastMem
    // with the actual class size and a null allocation label.
    static void* operator new(std::size_t size)
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size)
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    explicit Schedule(int numBuckets);
    virtual ~Schedule();
    int AddTask(int,Event::StaticData*,unsigned short,bool,int,int);
    bool RemoveTask(int);
    void RemoveAllTasks();
    virtual void Process(int time,unsigned short priority) = 0;
protected:
    void RunTasks(int,unsigned short);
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

// Original declaration: PS2 FDR9 0x00A9FA30. Native ctor 0x006482D0
// establishes these PC fields (44 bytes, naturally packed bools).
// ScheduleList uses the restored native list, including its sentinel lifetime.
class Scheduler
{
public:
    Schedule* fSchedule_OncePerGameLoop;
    Schedule* fSchedule_SimRate;
    Schedule* fSchedule_HalfSimRate;
    Schedule* fSchedule_QuarterSimRate;
    static void Init(float);
    static void Shutdown();
    float GetTime();
    float GetTimeStep() const;
    void AddSchedule(Schedule*);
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
    explicit Scheduler(float);
    ~Scheduler();
    static void InterruptHandler();
};

// Original own header constructors012B243C/012B26E8/012B2604/012B2520.
// The installed PC tables distinguish all four inlined constructor bodies.
inline Schedule_OncePerGameLoop::Schedule_OncePerGameLoop() : Schedule(1) {}
inline Schedule_SimRate::Schedule_SimRate() : Schedule(1) {}
inline Schedule_HalfSimRate::Schedule_HalfSimRate() : Schedule(2) {}
inline Schedule_QuarterSimRate::Schedule_QuarterSimRate() : Schedule(4) {}

inline float Scheduler::GetTimeStep() const
{
    return fTimeStep;
}
