#pragma once
#include <stddef.h>
namespace Realmc { struct SystemInterface;class Interface; }
// Original RealmcIface callable/POD declarations used by the frontend.
// SDK providers are separate translation units; no fabricated virtual slots.
namespace Realmc { struct GCIconDataInfo; struct GCBannerDataInfo; }
namespace RealmcIface {
enum CardId { PORT1_SLOT1 = 1, PORT1_SLOT2 = 2, PORT1_SLOT3 = 4, PORT1_SLOT4 = 8, PORT1_ALL = 15, PORT1_DEFAULT = 1, PORT2_SLOT1 = 16, PORT2_SLOT2 = 32, PORT2_SLOT3 = 64, PORT2_SLOT4 = 128, PORT2_ALL = 240, PORT2_DEFAULT = 16, PORT3_SLOT1 = 256, PORT3_SLOT2 = 512, PORT3_SLOT3 = 1024, PORT3_SLOT4 = 2048, PORT3_ALL = 3840, PORT3_DEFAULT = 256, PORT4_SLOT1 = 4096, PORT4_SLOT2 = 8192, PORT4_SLOT3 = 16384, PORT4_SLOT4 = 32768, PORT4_ALL = 61440, PORT4_DEFAULT = 4096, PORT5_SLOT1 = 65536, PORT5_DEFAULT = 65536, MAX_CARDID = 65536, CARD_UNKNOWN = 4294967295 };
enum MessageState { MESSAGE_SHOW = 0, MESSAGE_HIDE = 1, MESSAGE_FORCE = 2 };
enum MessageChoices { CHOICE_NONE = 0, CHOICE_OPTION1 = 1, CHOICE_OPTION2 = 2, CHOICE_OPTION3 = 3, CHOICE_OPTION4 = 4 };
enum AutosaveState { AUTOSAVE_DISABLE = 0, AUTOSAVE_ENABLE = 1 };
enum MonitorState { MONITOR_OFF = 0, MONITOR_ON = 1, MONITOR_ON_USER_CANCELLED = 2 };
enum DataStatus { DATA_OK=0,DATA_CORRUPT=1 };
enum TaskStatus { TASK_CONTINUE=0,TASK_CANCEL=1 };
enum TaskResult { RESULT_SUCCESS = 0, RESULT_FAILED = 1, RESULT_CANCELLED = 2, RESULT_RETRY = 3, RESULT_UNKNOWN = 4 };
enum CardStatus { STATUS_OK=0,STATUS_NO_CARD=1,STATUS_CARD_CHANGED=2,STATUS_CARD_REMOVED=3,STATUS_CARD_UNFORMATTED=4,STATUS_CARD_DAMAGED=5,STATUS_WRONG_DEVICE=6,STATUS_CARD_ERROR=7,STATUS_ENTRY_CORRUPTED=8,STATUS_ENTRY_NOT_FOUND=9,STATUS_ENTRY_DELETED=10,STATUS_INSUFFICIENT_SPACE=11,STATUS_CANNOTMOUNT=12,STATUS_RETRY_BOOT_FLOW=13,STATUS_EXIT_TO_CARD_MANAGER=14,STATUS_UNKNOWN=4294967295 };
enum DataFormat { FORMAT_LAYER2=0,FORMAT_RAW=1 };
enum TitleType { TITLE_DEFAULT=0,TITLE_ALTERNATE=1 };
enum NameType { NAME_ENTRY=0,NAME_PATH=1,NAME_FILE=2 };

struct Ps2SaveInfo
{
    const char* mIconSysData;
    unsigned int mIconSysDataSize;
    const char* mStaticIconData;
    unsigned int mStaticIconDataSize;
    const char* mStaticIconFilename;
    const char* mCopyIconData;
    unsigned int mCopyIconDataSize;
    const char* mCopyIconFilename;
    const char* mDeleteIconData;
    unsigned int mDeleteIconDataSize;
    const char* mDeleteIconFilename;
    Ps2SaveInfo();
    void Clear();
};
struct XboxSaveInfo
{
    const char* mImageData;
    unsigned int mImageDataSize;
    XboxSaveInfo();
    void Clear();
};
struct GcSaveInfo
{
    const char* mComment1;
    unsigned int mComment1Size;
    const char* mComment2;
    unsigned int mComment2Size;
    Realmc::GCIconDataInfo* mIconDataInfo;
    Realmc::GCBannerDataInfo* mBannerDataInfo;
    GcSaveInfo();
    void Clear();
};
// Original complete92-byte named storage, independently confirmed by the PC
// allocation, SDK constructor/Clear boundaries and the game field accesses.
// SDK method declarations carry no reconstructed engine-source credit.
struct SaveInfo
{
    Ps2SaveInfo mPs2Info;
    XboxSaveInfo mXboxInfo;
    GcSaveInfo mGcInfo;
    unsigned int mHeaderSize;
    unsigned int mBodySize;
    wchar_t* mTypeName;
    wchar_t* mContentName;
    SaveInfo();
    void Clear();
};
struct TitleInfo
{
    TitleType mTitleType;
    const char* mTitleId;
    NameType mNameType;
    DataFormat mDataFormat;
    void Clear();
    void Init(TitleType,const char*,NameType,DataFormat);
};
struct GameInfo
{
    wchar_t mGameTitle[33];
    const char* mTitleId;
    bool mMultipleSaveTypesUsed;
    bool mMultitapSupported;
    GameInfo(const wchar_t*,const char*,bool,bool);
    void Clear();
};
class IGameInterface;
class MemcardInterfaceImpl;
struct TimeInfo {
    TimeInfo();
    unsigned int mCreated,mLastModified,mLastAccessed;
    void Clear();
};
struct EntryInfo {
    EntryInfo();
    char* mName;
    CardStatus mStatus;
    unsigned int mEntryBlocks,mUserDataSize;
    TimeInfo mTime;
    char mCompanyCode[2],mGameCode[4];
    void Clear();
};
struct CardInfo {
    CardInfo();
    CardId mCardId;
    CardStatus mStatus;
    unsigned int mFreeSpace,mFreeFiles,mTotalSpace;
    bool mFreeSpaceOverLimit,mTotalSpaceOverLimit;
    void Clear();
};
struct AutoloadEntry { const char* entryName;const wchar_t* content; };
struct SaveReq { unsigned int mNumSaves; SaveInfo* mSaveInfo; SaveReq(); void Clear(); };
struct BootupCheckParams {
    char* mEntryNamePattern;
    unsigned int mNumSaveTypes;
    SaveReq** mSaveReqs;
    unsigned int mValidCardIds;
    void Clear();
};
struct BootupCheckResults { CardId mFirstGoodCard; bool mEntryFound; unsigned int mNumBlocksNeeded; void Clear(); };
enum MemcardTask { TASK_NONE=0,TASK_CHECKCARD=1,TASK_BOOTUPCHECK=2,TASK_SAVECHECK=4,TASK_SAVE=8,TASK_LOAD=16,TASK_DELETE=32,TASK_FINDENTRIES=64,TASK_SETAUTOSAVE=128,TASK_MONITOR=256 };
class MemcardInterface
{
    MemcardInterfaceImpl* mImpl;
    MemcardInterface(Realmc::SystemInterface*,IGameInterface*,GameInfo*);
public:
    ~MemcardInterface();
    static MemcardInterface* CreateInstance(Realmc::SystemInterface*,IGameInterface*,GameInfo*);
    static const char* GetFilterForAllEntries();
    void Release();
    MemcardTask Update(unsigned int);
    void BootupCheck(const BootupCheckParams*,unsigned int,const char**,wchar_t*);
    void BootupCheck(const BootupCheckParams*,unsigned int,const AutoloadEntry*);
    void SaveCheck(const char*,const SaveInfo*,const TitleInfo*);
    void Save(const char*,const char*,const char*,const SaveInfo*,const TitleInfo*);
    void Load(const char*,char*,char*,const wchar_t*,const TitleInfo*);
    void Delete(const char*,const wchar_t*);
    void DeleteMultiple(unsigned int,const char**,const wchar_t*);
    void FindEntries(const char*,const TitleInfo*);
    void MessageDone(MessageChoices);
    void CheckCard(CardId);
    void SetActiveCard(CardId);
    void SetAutosave(AutosaveState,unsigned int,SaveReq**,const char*,CardId);
    void SetMonitor(MonitorState);
    void SetRootPath(const char*);
    void SetMessage(MessageState,unsigned int);
    const wchar_t* GetCardName();
    const wchar_t* GetCardName(CardId);
    unsigned int CalcSaveSize(const SaveInfo*,DataFormat);
    void SetMaxCardNameLength(unsigned int);
    void ConvertAsciiToSjisString(const char*,wchar_t*);
    Realmc::Interface* GetLowlevelInterface();
    bool IsResettable();
};
}

// Native MemcardCallbacks table89CD78 confirms this complete virtual sequence.
// PC groups CardChanged(TaskResult,CardStatus) before CardChanged(CardStatus).
// SDK implementations add no recovered game-source credit.
namespace RealmcIface {
class IGameInterface
{
public:
    virtual void ShowMessage(const wchar_t*,unsigned int,const wchar_t**) = 0;
    virtual void ClearMessage() = 0;
    virtual void BootupCheckDone(CardStatus,BootupCheckResults) = 0;
    virtual void SaveCheckDone(TaskResult,CardStatus) = 0;
    virtual void SaveDone(const char*) = 0;
    virtual TaskStatus LoadReady(const char*,unsigned int,unsigned int,char*&,char*&) = 0;
    virtual DataStatus CheckLoadedData(const char*) = 0;
    virtual void LoadDone(const char*) = 0;
    virtual void DeleteDone(const char*) = 0;
    virtual void ClearEntries() = 0;
    virtual void FoundEntry(const EntryInfo*) = 0;
    virtual void FindEntriesDone(CardStatus) = 0;
    virtual void Retry(CardStatus) = 0;
    virtual void Failed(TaskResult,CardStatus) = 0;
    virtual void CardChecked(const CardInfo*) = 0;
    virtual void SetAutosaveDone(TaskResult,CardStatus,AutosaveState) = 0;
    virtual void CardRemoved() = 0;
    virtual void SetMonitorDone(CardStatus,MonitorState) = 0;
    virtual void CardChanged(CardStatus);
    virtual void CardChanged(TaskResult,CardStatus) = 0;
};
}
