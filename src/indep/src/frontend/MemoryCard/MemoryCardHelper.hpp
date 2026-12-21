#pragma once
#include "../../../bware/inc/bware.hpp"
#include "../../misc/Joylog.hpp"
#include "MemoryCard.hpp"
enum MemoryCardJoyLoggableEvents { MJ_None = 0, MJ_ShowMesssage = 1, MJ_ClearMessage = 2, MJ_BootupCheckDone = 3, MJ_SaveCheckDone = 4, MJ_SaveDone = 5, MJ_CheckLoadedData = 6, MJ_LoadDone = 7, MJ_DeleteDone = 8, MJ_ClearEntries = 9, MJ_FoundEntry = 10, MJ_FindEntriesDone = 11, MJ_Retry = 12, MJ_Failed = 13, MJ_CardChecked = 14, MJ_CardRemoved = 15, MJ_SetAutosaveDone = 16, MJ_LoadReady = 17 };

class IJoyHelper
{
public:
    void JLog(const wchar_t*);
    void JLog(unsigned int&);
    void JLog(const char*);
    void JLog(RealmcIface::CardId&);
    void JLog(RealmcIface::CardStatus&);
    void JLog(bool&);
    void JLog(const RealmcIface::CardInfo*);
    void JLog(RealmcIface::TaskResult&);
    void JLog(MemoryCardJoyLoggableEvents);
    void JLog(const RealmcIface::EntryInfo*);
    void JLog(void*,int);
    static void EmulateMemoryCardLibrary(int);
};

class MemcardCallbacks : public RealmcIface::IGameInterface,public IJoyHelper
{
public:
    MemoryCard* GetMemcard(); UIMemcardBase* GetScreen();
private:
    void ShowMessage(const wchar_t*,unsigned int,const wchar_t**) ;
    void ClearMessage() ;
    void BootupCheckDone(RealmcIface::CardStatus,RealmcIface::BootupCheckResults) ;
    void SaveCheckDone(RealmcIface::TaskResult,RealmcIface::CardStatus) ;
    void SaveDone(const char*) ;
    RealmcIface::TaskStatus LoadReady(const char*,unsigned int,unsigned int,char*&,char*&) ;
    RealmcIface::DataStatus CheckLoadedData(const char*) ;
    void LoadDone(const char*) ;
    void DeleteDone(const char*) ;
    void ClearEntries() ;
    void FoundEntry(const RealmcIface::EntryInfo*) ;
    void FindEntriesDone(RealmcIface::CardStatus) ;
    void Retry(RealmcIface::CardStatus) ;
    void Failed(RealmcIface::TaskResult,RealmcIface::CardStatus) ;
    void CardChecked(const RealmcIface::CardInfo*) ;
    void SetAutosaveDone(RealmcIface::TaskResult,RealmcIface::CardStatus,RealmcIface::AutosaveState) ;
    void CardRemoved() ;
    void SetMonitorDone(RealmcIface::CardStatus,RealmcIface::MonitorState) ;
    void CardChanged(RealmcIface::TaskResult,RealmcIface::CardStatus) ;
};

extern MemcardCallbacks gMemcardCallbacks;

// R18 PC-derived definitions. Original own header scopes retained in manifest.
// PC 00517CE0.
inline void IJoyHelper::JLog(const wchar_t* text)
{
    Joylog::AddOrGetData(reinterpret_cast<unsigned short*>(const_cast<wchar_t*>(text)),JOYLOG_CHANNEL_MEMORY_CARD);
}

// PC 00517D00.
inline void IJoyHelper::JLog(unsigned int& value)
{
    value=Joylog::AddOrGetData(value,32,JOYLOG_CHANNEL_MEMORY_CARD);
}

// PC 00517D20.
inline void IJoyHelper::JLog(const char* text)
{
    Joylog::AddOrGetData(const_cast<char*>(text),JOYLOG_CHANNEL_MEMORY_CARD);
}

// PC 00517D40.
inline void IJoyHelper::JLog(RealmcIface::CardId& value)
{
    value=static_cast<RealmcIface::CardId>(Joylog::AddOrGetData(static_cast<unsigned int>(value),32,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 00517D60.
inline void IJoyHelper::JLog(RealmcIface::CardStatus& value)
{
    value=static_cast<RealmcIface::CardStatus>(Joylog::AddOrGetData(static_cast<unsigned int>(value),16,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 00517DA0.
inline void IJoyHelper::JLog(bool& value)
{
    value=Joylog::AddOrGetData(static_cast<unsigned int>(value),1,JOYLOG_CHANNEL_MEMORY_CARD)!=0;
}

inline void IJoyHelper::JLog(const RealmcIface::CardInfo* info)
{
    RealmcIface::CardInfo* card=const_cast<RealmcIface::CardInfo*>(info);
    JLog(card->mCardId);
    JLog(card->mStatus);
    JLog(card->mFreeSpace);
    JLog(card->mFreeFiles);
    JLog(card->mTotalSpace);
    JLog(card->mFreeSpaceOverLimit);
    JLog(card->mTotalSpaceOverLimit);
}

// PC 00517E50.
inline void IJoyHelper::JLog(RealmcIface::TaskResult& value)
{
    value=static_cast<RealmcIface::TaskResult>(Joylog::AddOrGetData(static_cast<unsigned int>(value),8,JOYLOG_CHANNEL_MEMORY_CARD));
}

// PC 00517E70.
inline void IJoyHelper::JLog(MemoryCardJoyLoggableEvents event)
{
    if(Joylog::IsCapturing()) Joylog::AddData(static_cast<int>(event),8,JOYLOG_CHANNEL_MEMORY_CARD);
}

// PC 00517E90.
inline void IJoyHelper::JLog(const RealmcIface::EntryInfo* info)
{
    RealmcIface::EntryInfo* entry=const_cast<RealmcIface::EntryInfo*>(info);
    JLog(entry->mName);
    JLog(entry->mStatus);
    JLog(entry->mEntryBlocks);
    JLog(entry->mUserDataSize);
    JLog(entry->mTime.mCreated);
    JLog(entry->mTime.mLastAccessed);
    JLog(entry->mTime.mLastModified);
    JLog(entry->mCompanyCode);
    JLog(entry->mGameCode);
}

// PC 00517F20.
inline void IJoyHelper::JLog(void* data,int bytes)
{
    if(Joylog::IsReplaying()) Joylog::GetData(data,bytes,JOYLOG_CHANNEL_MEMORY_CARD);
    if(Joylog::IsCapturing()) Joylog::AddData(data,bytes,JOYLOG_CHANNEL_MEMORY_CARD);
}

// PC 00517F60.
inline void CaptureJoyOp(MemoryCardJoyLoggableEvents event)
{
    Joylog::AddData(static_cast<int>(event),8,JOYLOG_CHANNEL_MEMORY_CARD);
}

// R18 complete native inline operations, Tick563D60..563D74.
inline MemoryCardJoyLoggableEvents ReplayJoyOp()
{
    MemoryCardJoyLoggableEvents event=static_cast<MemoryCardJoyLoggableEvents>(Joylog::GetData(8,JOYLOG_CHANNEL_MEMORY_CARD));
    IJoyHelper::EmulateMemoryCardLibrary(event);
    return event;
}

#include "../../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include "../../../libs/realmemcard/3.04.00-layer2/include/common/realmemcard/memcard_system.h"
// Complete original named PC layouts: MyMutex36 and MyThread40. SDK reserved
// arrays have native extents; no compiler/source factories are substituted.
class MyMutex : public Realmc::IMutex
{
    MUTEX mMutex;int mRefcount;
public:
    MyMutex();virtual ~MyMutex();
    Realmc::IMutex* CreateInstance() ;
    int AddRef() ;int Release() ;
    void Lock() ;void Unlock() ;
};
class MyThread : public Realmc::IThread
{
    int mRefcount;Realmc::ThreadEntryFunc mEntryFunc;unsigned int mStackSize;
    void* mStackBuffer;THREAD mThreadData;int mPriority;bool mActive;
public:
    MyThread();virtual ~MyThread();
    Realmc::IThread* CreateInstance() ;
    int AddRef() ;int Release() ;
    void SetStackSize(unsigned int) ;
    static int EntryProc(void*);
    void Begin(Realmc::ThreadEntryFunc) ;
    void WaitForEnd(int) ;void Sleep(int) ;void SetPriority(int) ;
    Realmc::ThreadEntryFunc GetEntryFunc();bool IsActive();
};


inline int MyMutex::AddRef() { mRefcount=static_cast<int>(static_cast<unsigned int>(mRefcount)+1u);return mRefcount; }


inline int MyMutex::Release() { mRefcount=static_cast<int>(static_cast<unsigned int>(mRefcount)-1u);if(mRefcount<=0){delete this;return 0;}return mRefcount; }


inline void MyMutex::Lock() { reinterpret_cast<RealSystem::Mutex*>(&mMutex)->Lock(); }


inline void MyMutex::Unlock() { reinterpret_cast<RealSystem::Mutex*>(&mMutex)->Unlock(); }


inline int MyThread::AddRef() { mRefcount=static_cast<int>(static_cast<unsigned int>(mRefcount)+1u);return mRefcount; }


inline int MyThread::Release() { mRefcount=static_cast<int>(static_cast<unsigned int>(mRefcount)-1u);if(mRefcount<=0){delete this;return 0;}return mRefcount; }


inline void MyThread::SetStackSize(unsigned int stacksize) { mStackSize=stacksize; }


inline void MyThread::Sleep(int ticks) { THREAD_yield(ticks); }


inline void MyThread::SetPriority(int priority) { mPriority=priority;THREAD_setpriority(&mThreadData,priority); }


inline int MyThread::EntryProc(void* pContext)
{
    MyThread* pThread=static_cast<MyThread*>(pContext);
    while(!pThread->IsActive()) THREAD_yield(1);
    pThread->GetEntryFunc()(pContext);return 0;
}


inline MyMutex::~MyMutex() { reinterpret_cast<RealSystem::Mutex*>(&mMutex)->Destroy(); }


inline MyThread::~MyThread() { if(mActive){WaitForEnd(0);THREAD_destroy(&mThreadData);} }


inline bool MyThread::IsActive() { return mActive; }

inline Realmc::ThreadEntryFunc MyThread::GetEntryFunc() { return mEntryFunc; }


inline MyMutex::MyMutex():mMutex(),mRefcount(1) { reinterpret_cast<RealSystem::Mutex*>(&mMutex)->Create(); }


inline MyThread::MyThread():mRefcount(1),mStackSize(0x1000),mStackBuffer(0),mThreadData(),mPriority(0),mActive(false) {}

#include <new>

// R25: complete original game-owned factories; SDK implementations add0.
inline Realmc::IMutex* MyMutex::CreateInstance()
{ return ::new ("MemoryCardHelper.hpp",__LINE__) MyMutex; }

inline Realmc::IThread* MyThread::CreateInstance()
{ return ::new ("MemoryCardHelper.hpp",__LINE__) MyThread; }

// Native ignores its duration parameter and passes constant0 to waitexit.
inline void MyThread::WaitForEnd(int duration )
{
    THREAD_waitexit(&mThreadData,0);
    ::operator delete[](mStackBuffer);
    mActive=false;
}

inline void MyThread::Begin(Realmc::ThreadEntryFunc entry)
{
    mEntryFunc=entry;
    mStackBuffer=::new ("MemoryCardHelper.hpp",__LINE__) char[mStackSize];
    THREAD_create(&mThreadData,EntryProc,this,mStackBuffer,static_cast<int>(mStackSize),mPriority);
    mActive=true;
}
