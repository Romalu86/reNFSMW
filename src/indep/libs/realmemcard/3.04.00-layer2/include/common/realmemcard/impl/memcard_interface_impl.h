#pragma once
#include "memcard_interface_types.h"
#include "../../../../source/lib/cmn/interfaceimp.h"
#include <cstddef>
namespace RealmcIface {
class TaskManager;
enum MemcardSubtask { SUBTASK_NONE=0,SUBTASK_WRITE_FILE_HEADER=1,SUBTASK_WRITE_USER_HEADER=2,SUBTASK_WRITE_USER_BODY=3,SUBTASK_READ_FILE_HEADER=4,SUBTASK_READ_USER_HEADER=5,SUBTASK_READ_USER_BODY=6,SUBTASK_FIND_DIRECTORIES=7,SUBTASK_FIND_FILES=8,SUBTASK_SAVE_OVERWRITE_CONFIRM=9,SUBTASK_SAVE_WAIT_FOR_OVERWRITE_CONFIRMATION=10,SUBTASK_SAVE_SAVE=11,SUBTASK_SAVE_SHOW_TASK_RESULT=12,SUBTASK_SAVE_WAIT_FOR_RESULT_DISMISSAL=13,SUBTASK_SAVE_DONE=14,SUBTASK_LOAD_LOAD=15,SUBTASK_LOAD_SHOW_TASK_RESULT=16,SUBTASK_LOAD_WAIT_FOR_RESULT_DISMISSAL=17,SUBTASK_LOAD_DONE=18,SUBTASK_DELETE_CONFIRM=19,SUBTASK_DELETE_WAIT_FOR_DELETE_CONFIRMATION=20,SUBTASK_DELETE_DELETE=21,SUBTASK_DELETE_SHOW_TASK_RESULT=22,SUBTASK_DELETE_WAIT_FOR_RESULT_DISMISSAL=23,SUBTASK_DELETE_DONE=24,SUBTASK_DELETE_SINGLE=25,SUBTASK_DELETE_MULTIPLE=26 };
class MemcardInterfaceImpl
{
    Realmc::SystemInterface mISystem;
    IGameInterface* mIGame;
    Realmc::InterfaceImp* mIMemcard;
    TaskManager* mTaskManager;
    GameInfo mGameInfo;
    // Native+68 is passed as an opaque CardID view; the two-byte owner region
    // ends at the independently proven bool+6A. Inner PC card fields are unknown.
    unsigned char cardSelection_[2];
    bool mAutosaveEnabled;
    MemcardTask mActiveTask;
    MemcardSubtask mActiveSubtask;
    MessageChoices mUserChoice;
    bool mMessageShowing;
    unsigned int mHiddenMessages,mForceMessages;
    bool mIsResettable;
    MonitorState mMonitorState;
    CardInfo mCardInfo;
    Realmc::StartGameInfo mStartGameInfo;
    char mEntryName[32];
    unsigned int mFileSize;
    EntryInfo mEntryInfo;
    unsigned int mBlockSize;
    Realmc::FileInfo mFileInfo;
    int mFilehandle;
    FileHeader mFileHeader;
    char* mUserHeader;
    char* mUserBody;
    bool mEntryFound;
    DataFormat mDataFormat;
    TaskStatus mTaskStatus;
    unsigned int mBlocksNeeded;
    const char** mEntryList;
    unsigned int mNumEntries,mCurEntry;
    char mDirName[32],mFileName[32];
    char rootPath_[260];
    FindResult directoryFind_,fileFind_;
    bool mFileFound;
    TaskResult taskResult_;
    CardStatus cardStatus_;
    NameType mNameType;
    unsigned int saveWritesData_;
    void _ProcessCheckCard(const Realmc::Message*);
    void _ProcessSave(const Realmc::Message*);
    void _ProcessLoad(const Realmc::Message*);
    void _ProcessDelete(const Realmc::Message*);
    void _ProcessFindEntries(const Realmc::Message*);
    void _ProcessBootupCheck(const Realmc::Message*);
    void _ProcessSetAutosave(const Realmc::Message*);
    void _ProcessGuidelinesMessage(const Realmc::Message*);
    void _CheckForCardRemoval();
    void _ShowGuidelinesMessage(const Realmc::Message::DetailInfo::Trc*);
    void _ClearMessage();
    unsigned int _CalcSignature(const void*,unsigned int);
    TaskResult _TranslateTaskResult(Realmc::TaskResult);
    CardStatus _TranslateCardStatus(Realmc::CardStatus);
public:
    MemcardInterfaceImpl(Realmc::SystemInterface*,IGameInterface*,GameInfo*);
    ~MemcardInterfaceImpl();
    void BootupCheck(const BootupCheckParams*);
    void SaveCheck(const char*,unsigned int,SaveReq**);
    void Save(const char*,const char*,const char*,const SaveInfo*);
    void Load(const char*,char*,char*,const wchar_t*);
    void LoadAlternate(const char*,char*,char*,const wchar_t*,const TitleInfo*);
    void Delete(const char*,const wchar_t*);
    void DeleteMultiple(unsigned int,const char**,const wchar_t*);
    void FindEntries(const char*);
    void FindEntriesAlternate(const char*,const TitleInfo*);
    void CheckCard(CardId);
    void SetAutosave(AutosaveState,unsigned int,SaveReq**,const char*,CardId);
    void SetMessage(MessageState,unsigned int);
    void SetActiveCard(CardId);
    void ClearTask();
    void MessageDone(MessageChoices);
    MemcardTask Update(unsigned int);
    unsigned int CalcSaveSize(const SaveInfo*,DataFormat);
    void ConvertAsciiToSjisString(const char*,wchar_t*);
    const wchar_t* GetCardName();
    const wchar_t* GetCardName(CardId);
    Realmc::Interface* GetLowlevelInterface();
    bool IsResettable();
    bool IsActiveTaskNone();
    void SetMaxCardNameLength(unsigned int);
    void SetRootPath(const char*);
    void TaskManagerBootupCheck(const BootupCheckParams*,unsigned int,const char**,wchar_t*);
    void TaskManagerBootupCheck(const BootupCheckParams*,unsigned int,const AutoloadEntry*);
    void TaskManagerFindEntries(const char*,const TitleInfo*);
    void TaskManagerSaveCheck(const char*,const SaveInfo*,const TitleInfo*);
    void TaskManagerSave(const char*,const char*,const char*,const SaveInfo*,const TitleInfo*);
    void TaskManagerLoad(const char*,char*,char*,const wchar_t*,const TitleInfo*);
    void TaskManagerDelete(const char*,const wchar_t*);
    void TaskManagerDeleteMultiple(unsigned int,const char**,const wchar_t*);
    void TaskManagerCheckCard(CardId);
    void TaskManagerSetAutosave(AutosaveState,unsigned int,SaveReq**,const char*,CardId);
    void TaskManagerSetMonitor(MonitorState);
    static void* operator new(std::size_t n) { return Realmc::AllocateMemSize(0,static_cast<int>(n),0,0,0); }
    static void operator delete(void* p,std::size_t n) { Realmc::FreeMemSize(p,static_cast<int>(n)); }
};
}
namespace RealmcUtils {
void Unicode2Ascii(char*,const wchar_t*);
void Ascii2Unicode(wchar_t*,const char*);
unsigned int Crc32(const void*,int);
int Wildcard(char*,char*);
}
