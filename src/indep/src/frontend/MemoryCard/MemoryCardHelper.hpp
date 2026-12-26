#pragma once
#include "../../Identifiers/FrontEnd.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../misc/Joylog.hpp"
#include "MemoryCard.hpp"
enum MemoryCardJoyLoggableEvents { MJ_None = 0, MJ_ShowMesssage = 1, MJ_ClearMessage = 2, MJ_BootupCheckDone = 3, MJ_SaveCheckDone = 4, MJ_SaveDone = 5, MJ_CheckLoadedData = 6, MJ_LoadDone = 7, MJ_DeleteDone = 8, MJ_ClearEntries = 9, MJ_FoundEntry = 10, MJ_FindEntriesDone = 11, MJ_Retry = 12, MJ_Failed = 13, MJ_CardChecked = 14, MJ_CardRemoved = 15, MJ_SetAutosaveDone = 16, MJ_LoadReady = 17 };
class IJoyHelper
{
public:
    void JLog(const wchar_t* text);
    void JLog(unsigned int& value);
    void JLog(const char* text);
    void JLog(RealmcIface::CardId& value);
    void JLog(RealmcIface::CardStatus& value);
    void JLog(bool& value);
    void JLog(const RealmcIface::CardInfo* info);
    void JLog(RealmcIface::TaskResult& value);
    void JLog(MemoryCardJoyLoggableEvents event);
    void JLog(const RealmcIface::EntryInfo* info);
    void JLog(void* data,int data_size_bytes);
    static void EmulateMemoryCardLibrary(int aJoyOp);
};

class MemcardCallbacks : public RealmcIface::IGameInterface,public IJoyHelper
{
public:
    MemoryCard* GetMemcard(); UIMemcardBase* GetScreen();
private:
    void ShowMessage(const wchar_t* message,unsigned int nOptions,const wchar_t** options) ;
    void ClearMessage() ;
    void BootupCheckDone(RealmcIface::CardStatus status,RealmcIface::BootupCheckResults res) ;
    void SaveCheckDone(RealmcIface::TaskResult result,RealmcIface::CardStatus status) ;
    void SaveDone(const char* filename) ;
    RealmcIface::TaskStatus LoadReady(const char* entryName,unsigned int headerSize,unsigned int bodySize,char*& headerData,char*& bodyData) ;
    RealmcIface::DataStatus CheckLoadedData(const char* data) ;
    void LoadDone(const char* filename) ;
    void DeleteDone(const char* filename) ;
    void ClearEntries() ;
    void FoundEntry(const RealmcIface::EntryInfo* info) ;
    void FindEntriesDone(RealmcIface::CardStatus status) ;
    void Retry(RealmcIface::CardStatus status) ;
    void Failed(RealmcIface::TaskResult result,RealmcIface::CardStatus status) ;
    void CardChecked(const RealmcIface::CardInfo* info) ;
    void SetAutosaveDone(RealmcIface::TaskResult res,RealmcIface::CardStatus status,RealmcIface::AutosaveState flag) ;
    void CardRemoved() ;
    void SetMonitorDone(RealmcIface::CardStatus status,RealmcIface::MonitorState state) ;
    void CardChanged(RealmcIface::TaskResult result,RealmcIface::CardStatus status) ;
};

extern MemcardCallbacks gMemcardCallbacks;



inline void IJoyHelper::JLog(const wchar_t* text)
{
    Joylog::AddOrGetData(reinterpret_cast<unsigned short*>(const_cast<wchar_t*>(text)),JOYLOG_CHANNEL_MEMORY_CARD);
}


inline void IJoyHelper::JLog(unsigned int& value)
{
    value=Joylog::AddOrGetData(value,32,JOYLOG_CHANNEL_MEMORY_CARD);
}


inline void IJoyHelper::JLog(const char* text)
{
    Joylog::AddOrGetData(const_cast<char*>(text),JOYLOG_CHANNEL_MEMORY_CARD);
}


inline void IJoyHelper::JLog(RealmcIface::CardId& value)
{
    value=static_cast<RealmcIface::CardId>(Joylog::AddOrGetData(static_cast<unsigned int>(value),32,JOYLOG_CHANNEL_MEMORY_CARD));
}


inline void IJoyHelper::JLog(RealmcIface::CardStatus& value)
{
    value=static_cast<RealmcIface::CardStatus>(Joylog::AddOrGetData(static_cast<unsigned int>(value),16,JOYLOG_CHANNEL_MEMORY_CARD));
}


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


inline void IJoyHelper::JLog(RealmcIface::TaskResult& value)
{
    value=static_cast<RealmcIface::TaskResult>(Joylog::AddOrGetData(static_cast<unsigned int>(value),8,JOYLOG_CHANNEL_MEMORY_CARD));
}


inline void IJoyHelper::JLog(MemoryCardJoyLoggableEvents event)
{
    if(Joylog::IsCapturing()) Joylog::AddData(static_cast<int>(event),8,JOYLOG_CHANNEL_MEMORY_CARD);
}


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


inline void IJoyHelper::JLog(void* data,int data_size_bytes)
{
    if(Joylog::IsReplaying()) Joylog::GetData(data,data_size_bytes,JOYLOG_CHANNEL_MEMORY_CARD);
    if(Joylog::IsCapturing()) Joylog::AddData(data,data_size_bytes,JOYLOG_CHANNEL_MEMORY_CARD);
}


inline void CaptureJoyOp(MemoryCardJoyLoggableEvents event)
{
    Joylog::AddData(static_cast<int>(event),8,JOYLOG_CHANNEL_MEMORY_CARD);
}


inline MemoryCardJoyLoggableEvents ReplayJoyOp()
{
    MemoryCardJoyLoggableEvents event=static_cast<MemoryCardJoyLoggableEvents>(Joylog::GetData(8,JOYLOG_CHANNEL_MEMORY_CARD));
    IJoyHelper::EmulateMemoryCardLibrary(event);
    return event;
}

#include "../../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include "../../../libs/realmemcard/3.04.00-layer2/include/common/realmemcard/memcard_system.h"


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
    void SetStackSize(unsigned int stacksize) ;
    static int EntryProc(void* pContext);
    void Begin(Realmc::ThreadEntryFunc func) ;
    void WaitForEnd(int duration) ;void Sleep(int ticks) ;void SetPriority(int priority) ;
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


inline MyThread::MyThread():mRefcount(1),mStackSize(MCE_PostOnDestroy),mStackBuffer(0),mThreadData(),mPriority(0),mActive(false) {}

#include <new>


inline Realmc::IMutex* MyMutex::CreateInstance()
{ return ::new ("MemoryCardHelper.hpp",__LINE__) MyMutex; }

inline Realmc::IThread* MyThread::CreateInstance()
{ return ::new ("MemoryCardHelper.hpp",__LINE__) MyThread; }


inline void MyThread::WaitForEnd(int duration )
{
    THREAD_waitexit(&mThreadData,0);
    ::operator delete[](mStackBuffer);
    mActive=false;
}

inline void MyThread::Begin(Realmc::ThreadEntryFunc func)
{
    mEntryFunc=func;
    mStackBuffer=::new ("MemoryCardHelper.hpp",__LINE__) char[mStackSize];
    THREAD_create(&mThreadData,EntryProc,this,mStackBuffer,static_cast<int>(mStackSize),mPriority);
    mActive=true;
}
