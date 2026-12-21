#pragma once
#include "../../../libs/realmemcard/3.04.00-layer2/include/common/realmemcard/memcard_interface.h"
enum eLanguages;
class UIMemcardBase;
class MemoryCardImp;
class MemcardCallbacks;
class MemoryCardMessage
{
public:
    wchar_t mMsg[1024];
    unsigned int mnOptions;
    wchar_t mOptions[4][128];
    MemoryCardMessage(const wchar_t*,unsigned int,const wchar_t**);
};
// Complete native0xD4 storage. The PC-only UTF16 game title occupies+7C..+BB;
// Init copies it into the SDK GameInfo. The original field spelling is unknown.
class MemoryCard
{
    friend class MemcardCallbacks;
    friend class MemoryCardImp;
    friend class CareerSettings;
    friend class CustomizeMain;
    friend class UIQRCarSelect;
    friend class PauseMenu;
    friend class UIMemcardBase;
    friend class UIMemcardList;
    friend void InitMemoryCard();
public:
enum SaveType { ST_PROFILE = 0, ST_THUMBNAIL = 1, ST_IMAGE = 2, ST_MAX = 3 };
enum _MemOp { MO_NONE = 0, MO_BootUp = 1, MO_CheckCard = 2, MO_Save = 3, MO_AutoSave = 4, MO_Load = 5, MO_Delete = 6, MO_List = 7, MO_FakeLoad = 8, MO_LoadYNCF = 9, MO_SetMonitor = 10 };

    static MemoryCard* GetInstance();
    static bool IsCardAvailable();
    static bool IsCardBusy();
    static void SetExtraParam(SaveType,const char*,void*,unsigned int);
    static int GetEntryCount();
    static int GetSpecialError();
    static bool FoundInBoot();
    static int GetImageIndex(const char*);
    static int GetImageFileProfileNameLength(const char*);
    static void LoadLocale(eLanguages);
    static const char* GetLocaleString(int);
    static unsigned short* GetCheckCardString();
    static void SetMessageMode(unsigned int,bool);
    void FEngLinkObjects(UIMemcardBase*);
    void SetMemcardScreenInitialized(bool);
    bool IsMemcardScreenInitialized();
    void SetMemcardScreenShowing(bool);
    void SetPlayerNum(int);
    void SetMonitor(bool);
    void SetWaitingForResponse(bool);
    void EndAutoSave();
    bool ShouldDoAutoSave(bool);
    bool IsAutoSaving();
    bool AutoSaveRequested();
    void RequestAutoSave();
    void SetHUDLoaded();
    void StartAutoSave(bool);
    int GetOp();
    bool IsCheckingCardForAutoSave();
    bool IsCheckingCardForOverwrite();
    bool WasCardRemovedWithAutoSaveEnabled();
    void SetCardRemovedWithAutoSaveEnabled(bool);
    void SetRetryAutoSave(bool);
    MemoryCardMessage* GetPendingMessage();
    UIMemcardBase* GetScreen();
    void HandleAutoSaveOverwriteMessage();
    void HandleAutoSaveError();
    void StartBootSequence();
    void EndBootSequence();
    bool CheckForOldSaveFile();
    int GetPrefixLength();
    const char* GetPrefix();
    void RefreshActiveCard();
    void SetActiveCard(RealmcIface::CardId);
    void MessageDone(RealmcIface::MessageChoices);
    void BootupCheck(const char*);
    void ShowOnlyAutoSaveMessages();
    void ShowOnlyCreateListMessages();
    void ShowMessages(bool);
    void CheckCard(int);
    void FakeLoad(int);
    void LoadYNCF(int);
    void Save(const char*);
    void Load(const char*);
    void Delete(const char*);
    void List(const char*,RealmcIface::TitleInfo*);
    void DoAutoSave();
    void StartListingOldSaveFiles();
    void EndListingOldSaveFiles();
    void SetAutoSaveEnabled(bool);
    void RequestTask(int,const char*);
    void ProcessTask();
    void Tick(int);
    void BuildImageDisplayName();
    void ReleasePendingMessage();
private:
    MemoryCard();
    ~MemoryCard();
    void Init();
    void InitCommand(int);
    void ListOldSaveFilesPC();
    void ShowSaveStatusPC();
    void HideSaveStatusPC();
    bool IsSaveStatusVisiblePC();
    static MemoryCard* s_pThis;
    RealmcIface::BootupCheckParams m_BootupParams;
    void* m_pLocaleFileHandler;
    bool m_bWaitingForResponse,m_bBootFoundFile,m_bAutoSave,m_bAutoSaveCardPulled,m_bInBootSequence,m_bRetryBootCheck;
    bool m_bManualSave,m_bAutoSaveCardPulledDuringSave,m_bOldSaveFileExists,m_bListingOldSaveFiles,m_bInAutoSave,m_bAutoSaveRequested;
    bool m_bCheckingCardForAutoSave,m_bFoundAutoSaveFile,m_bCheckingCardForOverwrite,m_bMemcardScreenShowing,m_bCardRemoved,m_bRetryAutoSave;
    bool m_bInitialized,m_bDisablingAutoSaveForSave,m_bAutoLoading,m_bListingForCreate,m_bHUDLoaded;
    // Proven native byte+2B; original variable spelling unconfirmed, registered R22.
    bool skipNextAutoSave_;
    // Existing R21 identity, corrected to its actual native byte+2C.
    bool monitoringEnabled_;
    // R25 observed native byte stores/loads, not padding.
    unsigned char pcAutoSaveOverlay,controllerErrorsSuppressedForSave,preserveControllerErrorSuppression;
    MemoryCardMessage* m_PendingMessage;
    // Native+34 is passed to the scalar deallocator; its pointee type is unknown.
    void* pcOwnedAllocation;
    int m_ReqOp;
    const char* m_ReqFilename;
    int m_MemOp;
    char* m_pBuffer;
    unsigned short m_LastError,m_SpecialError;
    int m_EntryCount,m_nPlayer;
    unsigned int m_Header[2];
    char m_Filename[32];
    wchar_t gameTitle_[32];
    SaveType m_Type;
    unsigned int m_DataSize,m_TimeOffsetSec;
    RealmcIface::MemcardInterface* m_pIMemcard;
    UIMemcardBase* m_pFEScreen;
    MemoryCardImp* m_pImp;

};

// R18 complete native inline operations.
inline MemoryCard* MemoryCard::GetInstance()
{
    return s_pThis;
}

// R18 complete native inline operations.
inline void MemoryCard::FEngLinkObjects(UIMemcardBase* screen)
{
    m_pFEScreen=screen;
}

// R18 complete native inline operations.
inline int MemoryCard::GetOp()
{
    return m_MemOp;
}

// R18 complete native inline operations.
inline void MemoryCard::SetMemcardScreenInitialized(bool initialized)
{
    m_bInitialized=initialized;
}

// R18 complete native inline operations.
inline bool MemoryCard::IsCheckingCardForAutoSave()
{
    return m_bCheckingCardForAutoSave;
}

// R18 complete native inline operations.
inline bool MemoryCard::IsCheckingCardForOverwrite()
{
    return m_bCheckingCardForOverwrite;
}

// R18 complete native inline operations.
inline bool MemoryCard::WasCardRemovedWithAutoSaveEnabled()
{
    return m_bCardRemoved;
}

// R18 complete native inline operations.
inline MemoryCardMessage* MemoryCard::GetPendingMessage()
{
    return m_PendingMessage;
}

inline bool MemoryCard::AutoSaveRequested()
{
    return m_bAutoSaveRequested;
}

// Original header line115, whole native inline store00620971..00620975.
inline void MemoryCard::RequestAutoSave()
{
    m_bAutoSaveRequested=true;
}

inline void MemoryCard::SetHUDLoaded()
{
    m_bHUDLoaded=true;
}


inline bool MemoryCard::IsAutoSaving() { return m_bInAutoSave; }


inline void MemoryCard::SetPlayerNum(int player) { m_nPlayer=player; }

inline void MemoryCard::SetWaitingForResponse(bool waiting) { m_bWaitingForResponse=waiting; }
inline void MemoryCard::SetCardRemovedWithAutoSaveEnabled(bool removed) { m_bCardRemoved=removed; }
inline void MemoryCard::SetRetryAutoSave(bool retry) { m_bRetryAutoSave=retry; }


inline void MemoryCard::SetMemcardScreenShowing(bool showing) { m_bMemcardScreenShowing=showing; }


inline bool MemoryCard::IsMemcardScreenInitialized() { return m_bInitialized; }


inline int MemoryCard::GetSpecialError() { return s_pThis->m_SpecialError; }

// Complete native inline accessor in FEMemWidget::Act, PC00527376..0052737C.
inline UIMemcardBase* MemoryCard::GetScreen() { return m_pFEScreen; }

// PC 00518130.
inline void MemoryCard::RequestTask(int operation,const char* filename)
{
    m_ReqFilename=filename;
    m_ReqOp=operation;
}

// PC 00518820.
inline void MemoryCard::ShowMessages(bool show)
{
    m_bManualSave=show;
    m_pIMemcard->SetMessage(show ? RealmcIface::MESSAGE_SHOW : RealmcIface::MESSAGE_HIDE,0xFFFFFFFFu);
}

// PC 00518230.
inline void MemoryCard::EndBootSequence()
{
    m_bInBootSequence=false;
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,0x4000);
}
