#pragma once
#include "../../../include/common/realmemcard/impl/memcard_interface_impl.h"
namespace RealmcIface {
class TaskManager
{
    MemcardInterfaceImpl* mMemcardImpl;
    IGameInterface* mIGame;
    McTask mTaskList[3];
    unsigned int mCurTask;
    MemcardTask mMainTask;
    MonitorState mMonitorState;
    bool mCheckingMsgShown,mWarningMsgShown;
    unsigned int mLastMessageId;
    bool mSetMonitorDoneCalled;
    CardInfo mRecentCardInfo;
    bool mCancelledCardChangedCalled;
    void _ClearOldMsgs();
    void _ClearTaskList();
    void _ClearMainTask();
    void _InitTaskList();
    void _StartTask();
    bool _HasStatusChanged(CardStatus);
public:
    TaskManager(MemcardInterfaceImpl*,IGameInterface*);
    ~TaskManager();
    void BootupCheck(const BootupCheckParams*,unsigned int,const char**,wchar_t*);
    void BootupCheck(const BootupCheckParams*,unsigned int,const AutoloadEntry*);
    void Load(const char*,char*,char*,const wchar_t*,const TitleInfo*);
    void FindEntries(const char*,const TitleInfo*);
    void SaveCheck(const char*,const SaveInfo*,const TitleInfo*);
    void Save(const char*,const char*,const char*,const SaveInfo*,const TitleInfo*);
    void Delete(unsigned int,const char**,const wchar_t*);
    void CheckCard(CardId);
    void SetAutosave(AutosaveState,unsigned int,SaveReq**,const char*,CardId);
    void SetMonitor(MonitorState);
    void FoundEntry(EntryInfo*);
    void ClearEntries();
    void CompleteTask(TaskResult,CardStatus,void*);
    unsigned int FilterGuidelinesMessage(const Realmc::Message*);
    static void* operator new(std::size_t n) { return Realmc::AllocateMemSize(0,static_cast<int>(n),0,0,0); }
    static void operator delete(void* p,std::size_t n) { Realmc::FreeMemSize(p,static_cast<int>(n)); }
};
}
