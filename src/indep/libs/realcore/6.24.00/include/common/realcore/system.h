#pragma once

namespace RealSystem {
class Mutex {
    char mBuf[28];
public:
    Mutex();
    void Create();
    void Destroy();
    void Lock();
    void Unlock();
};
}
struct MUTEX { int reserved[7]; };
void SYNCTASK_run();
void THREAD_yield(int duration);

struct THREAD { int reserved[3]; };
bool MUTEX_create(MUTEX* mutex);
void MUTEX_destroy(MUTEX* m);
void MUTEX_lock(MUTEX* m);
void MUTEX_unlock(MUTEX* m);
bool THREAD_setpriority(THREAD* thread,int priority);
void THREAD_destroy(THREAD* thread);
bool THREAD_waitexit(THREAD* thread,int ticks);
bool THREAD_create(THREAD* hThread,int (*callback)(void*),void* param,void* stack_addr,int stack_size,int priority);

struct SIGNAL { int reserved[2]; };
bool SIGNAL_create(SIGNAL* signal);
void SIGNAL_destroy(SIGNAL* signal);
void SIGNAL_set(SIGNAL* signal);
void SIGNAL_wait(SIGNAL* signal);
bool SIGNAL_test(SIGNAL* signal);
bool SIGNAL_time(SIGNAL* signal, int ticks);

void THREAD_init();
void ReleaseMainThreadHandle();
void THREAD_yieldticks(int ticks);
bool THREAD_iscurrent(THREAD* thread);
int THREAD_getpriority(THREAD* thread);
bool HasThreadExited(THREAD* thread);
void THREAD_exit();

int TIMER_init(int frequency);
void TIMER_restore();
void TIMER_addtask(void (*function)());
void TIMER_removetask(void (*function)());
int TIMER_gettick();
int TIMER_getfrequency();
extern volatile int TimerFrequency;
int TIMER_elapsedticks();
void TIMER_reset();
void TIMER_settimeout(int ticks);
int TIMER_testtimeout();
void TIMER_waitticks(int ticks);
void TIMER_waittimeout();
void SYNCTASK_add(void (*function)(void*, int), int interval, int delay, void* context);
void SYNCTASK_del(void (*function)(void*, int));
void MEM_clear(void* dest, int count);
void MEM_fill(void* dest, unsigned int pattern, int count);
void SYSTEM_restore();
void SYSTEM_addexit(void (*exitfunc)());
void SYSTEM_removeexit(void (*exitfunc)());
