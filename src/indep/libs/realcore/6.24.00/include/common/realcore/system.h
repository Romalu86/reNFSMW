#pragma once
// Original RealCore SDK declarations. PC mutex storage is28bytes; PS2 uses16.
// The PC mutex/clear/fill dependencies are reconstructed in RealSystemMutex.cpp;
// other platform SDK operations remain explicit external dependencies.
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

// Original SDK storage/contract declarations. PC THREAD is12 bytes, independently
// witnessed by MyThread initialization and priority/destroy consumers.
struct THREAD { int reserved[3]; };
bool MUTEX_create(MUTEX*);
void MUTEX_destroy(MUTEX*);
void MUTEX_lock(MUTEX*);
void MUTEX_unlock(MUTEX*);
bool THREAD_setpriority(THREAD*,int);
void THREAD_destroy(THREAD*);
bool THREAD_waitexit(THREAD*,int);
bool THREAD_create(THREAD*,int (*)(void*),void*,void*,int,int);

// Original SDK opaque-storage convention, with the independently observed PC
// extent. PS2 SIGNAL is12bytes; the Windows event-backed form is8bytes.
struct SIGNAL { int reserved[2]; };
bool SIGNAL_create(SIGNAL*);
void SIGNAL_destroy(SIGNAL*);
void SIGNAL_set(SIGNAL*);
void SIGNAL_wait(SIGNAL*);
bool SIGNAL_test(SIGNAL*);
bool SIGNAL_time(SIGNAL*, int ticks);

void THREAD_init();
void ReleaseMainThreadHandle();
void THREAD_yieldticks(int ticks);
bool THREAD_iscurrent(THREAD*);
int THREAD_getpriority(THREAD*);
bool HasThreadExited(THREAD*);
void THREAD_exit();

int TIMER_init(int frequency);
void TIMER_restore();
void TIMER_addtask(void (*)());
void TIMER_removetask(void (*)());
int TIMER_gettick();
int TIMER_getfrequency();
extern volatile int TimerFrequency;
int TIMER_elapsedticks();
void TIMER_reset();
void TIMER_settimeout(int ticks);
int TIMER_testtimeout();
void TIMER_waitticks(int ticks);
void TIMER_waittimeout();
void SYNCTASK_add(void (*)(void*, int), int interval, int delay, void* context);
void SYNCTASK_del(void (*)(void*, int));
void MEM_clear(void*, int);
void MEM_fill(void*, unsigned int, int);
void SYSTEM_restore();
void SYSTEM_addexit(void (*)());
void SYSTEM_removeexit(void (*)());
