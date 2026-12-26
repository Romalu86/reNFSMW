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
    void _ProcessCheckCard(const Realmc::Message* message);
    void _ProcessSave(const Realmc::Message* message);
    void _ProcessLoad(const Realmc::Message* message);
    void _ProcessDelete(const Realmc::Message* message);
    void _ProcessFindEntries(const Realmc::Message* message);
    void _ProcessBootupCheck(const Realmc::Message* message);
    void _ProcessSetAutosave(const Realmc::Message* message);
    void _ProcessGuidelinesMessage(const Realmc::Message* message);
    void _CheckForCardRemoval();
    void _ShowGuidelinesMessage(const Realmc::Message::DetailInfo::Trc* message);
    void _ClearMessage();
    unsigned int _CalcSignature(const void* data,unsigned int size);
    TaskResult _TranslateTaskResult(Realmc::TaskResult result);
    CardStatus _TranslateCardStatus(Realmc::CardStatus status);
public:
    MemcardInterfaceImpl(Realmc::SystemInterface* iSystem,IGameInterface* iGame,GameInfo* gameInfo);
    ~MemcardInterfaceImpl();
    void BootupCheck(const BootupCheckParams* params);
    void SaveCheck(const char* entryName,unsigned int nSaveReqs,SaveReq** saveReqs);
    void Save(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo);
    void Load(const char* entryName,char* header,char* body,const wchar_t* contentName);
    void LoadAlternate(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo);
    void Delete(const char* entryName,const wchar_t* contentName);
    void DeleteMultiple(unsigned int nEntryNames,const char** entryNames,const wchar_t* contentName);
    void FindEntries(const char* entryNamePattern);
    void FindEntriesAlternate(const char* entryNamePattern,const TitleInfo* titleInfo);
    void CheckCard(CardId cardId);
    void SetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId);
    void SetMessage(MessageState state,unsigned int message);
    void SetActiveCard(CardId cardId);
    void ClearTask();
    void MessageDone(MessageChoices choice);
    MemcardTask Update(unsigned int elapsedTime);
    unsigned int CalcSaveSize(const SaveInfo* saveInfo,DataFormat dataFormat);
    void ConvertAsciiToSjisString(const char* asciiStr,wchar_t* sjisStr);
    const wchar_t* GetCardName();
    const wchar_t* GetCardName(CardId cardId);
    Realmc::Interface* GetLowlevelInterface();
    bool IsResettable();
    bool IsActiveTaskNone();
    void SetMaxCardNameLength(unsigned int maxCardNameLength);
    void SetRootPath(const char* path);
    void TaskManagerBootupCheck(const BootupCheckParams* params,unsigned int nEntries,const char** entryNames,wchar_t* content);
    void TaskManagerBootupCheck(const BootupCheckParams* params,unsigned int nEntries,const AutoloadEntry* autoloadEntries);
    void TaskManagerFindEntries(const char* entryNamePattern,const TitleInfo* titleInfo);
    void TaskManagerSaveCheck(const char* entryName,const SaveInfo* saveInfo,const TitleInfo* titleInfo);
    void TaskManagerSave(const char* entryName,const char* header,const char* body,const SaveInfo* saveInfo,const TitleInfo* titleInfo);
    void TaskManagerLoad(const char* entryName,char* header,char* body,const wchar_t* contentName,const TitleInfo* titleInfo);
    void TaskManagerDelete(const char* entryName,const wchar_t* contentName);
    void TaskManagerDeleteMultiple(unsigned int nEntryNames,const char** entryNames,const wchar_t* contentName);
    void TaskManagerCheckCard(CardId cardId);
    void TaskManagerSetAutosave(AutosaveState state,unsigned int nSaveReqs,SaveReq** saveReqs,const char* entryName,CardId cardId);
    void TaskManagerSetMonitor(MonitorState state);
    static void* operator new(std::size_t n) { return Realmc::AllocateMemSize(0,static_cast<int>(n),0,0,0); }
    static void operator delete(void* p,std::size_t n) { Realmc::FreeMemSize(p,static_cast<int>(n)); }
};
}
namespace RealmcUtils {
void Unicode2Ascii(char* destination,const wchar_t* source);
void Ascii2Unicode(wchar_t* destination,const char* source);
unsigned int Crc32(const void* memory,int bufsize);
int Wildcard(char* nam,char* pattern);
}
