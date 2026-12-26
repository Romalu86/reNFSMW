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
    bool _HasStatusChanged(CardStatus status);
public:
    TaskManager(MemcardInterfaceImpl* impl,IGameInterface* iGame);
    ~TaskManager();
    void BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const char** entryNames,wchar_t* content);
    void BootupCheck(const BootupCheckParams* params,unsigned int nEntries,const AutoloadEntry* autoloadEntries);
    void Load(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo);
    void FindEntries(const char* entryNamePattern,const TitleInfo* titleInfo);
    void SaveCheck(const char* entryName,const SaveInfo* saveInfo,const TitleInfo* titleInfo);
    void Save(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* titleInfo);
    void Delete(unsigned int nEntries,const char** entryNames,const wchar_t* contentName);
    void CheckCard(CardId cardId);
    void SetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId);
    void SetMonitor(MonitorState state);
    void FoundEntry(EntryInfo* entryInfo);
    void ClearEntries();
    void CompleteTask(TaskResult result,CardStatus status,void* other);
    unsigned int FilterGuidelinesMessage(const Realmc::Message* message);
    static void* operator new(std::size_t n) { return Realmc::AllocateMemSize(0,static_cast<int>(n),0,0,0); }
    static void operator delete(void* p,std::size_t n) { Realmc::FreeMemSize(p,static_cast<int>(n)); }
};
}
