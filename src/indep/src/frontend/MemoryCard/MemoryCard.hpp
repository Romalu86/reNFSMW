#pragma once
#include "../../Identifiers/FrontEnd.hpp"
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
    MemoryCardMessage(const wchar_t* message,unsigned int nOptions,const wchar_t** options);
};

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
    static void SetExtraParam(SaveType t,const char* filename,void* buf,unsigned int size);
    static int GetEntryCount();
    static int GetSpecialError();
    static bool FoundInBoot();
    static int GetImageIndex(const char* name);
    static int GetImageFileProfileNameLength(const char* name);
    static void LoadLocale(eLanguages eLang);
    static const char* GetLocaleString(int strID);
    static unsigned short* GetCheckCardString();
    static void SetMessageMode(unsigned int mode,bool flag);
    void FEngLinkObjects(UIMemcardBase* screen);
    void SetMemcardScreenInitialized(bool initialized);
    bool IsMemcardScreenInitialized();
    void SetMemcardScreenShowing(bool showing);
    void SetPlayerNum(int player);
    void SetMonitor(bool bEnabled);
    void SetWaitingForResponse(bool waiting);
    void EndAutoSave();
    bool ShouldDoAutoSave(bool bForce);
    bool IsAutoSaving();
    bool AutoSaveRequested();
    void RequestAutoSave();
    void SetHUDLoaded();
    void StartAutoSave(bool bForce);
    int GetOp();
    bool IsCheckingCardForAutoSave();
    bool IsCheckingCardForOverwrite();
    bool WasCardRemovedWithAutoSaveEnabled();
    void SetCardRemovedWithAutoSaveEnabled(bool removed);
    void SetRetryAutoSave(bool retry);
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
    void SetActiveCard(RealmcIface::CardId cardId);
    void MessageDone(RealmcIface::MessageChoices nInput);
    void BootupCheck(const char* entry);
    void ShowOnlyAutoSaveMessages();
    void ShowOnlyCreateListMessages();
    void ShowMessages(bool bShow);
    void CheckCard(int iSlot);
    void FakeLoad(int iSlot);
    void LoadYNCF(int iSlot);
    void Save(const char* entryName);
    void Load(const char* filename);
    void Delete(const char* filename);
    void List(const char* filter,RealmcIface::TitleInfo* titleInfo);
    void DoAutoSave();
    void StartListingOldSaveFiles();
    void EndListingOldSaveFiles();
    void SetAutoSaveEnabled(bool bEnabled);
    void RequestTask(int operation,const char* filename);
    void ProcessTask();
    void Tick(int TickCount);
    void BuildImageDisplayName();
    void ReleasePendingMessage();
private:
    MemoryCard();
    ~MemoryCard();
    void Init();
    void InitCommand(int op);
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

    bool skipNextAutoSave_;

    bool monitoringEnabled_;

    unsigned char pcAutoSaveOverlay,controllerErrorsSuppressedForSave,preserveControllerErrorSuppression;
    MemoryCardMessage* m_PendingMessage;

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

inline MemoryCard* MemoryCard::GetInstance()
{
    return s_pThis;
}

inline void MemoryCard::FEngLinkObjects(UIMemcardBase* screen)
{
    m_pFEScreen=screen;
}

inline int MemoryCard::GetOp()
{
    return m_MemOp;
}

inline void MemoryCard::SetMemcardScreenInitialized(bool initialized)
{
    m_bInitialized=initialized;
}

inline bool MemoryCard::IsCheckingCardForAutoSave()
{
    return m_bCheckingCardForAutoSave;
}

inline bool MemoryCard::IsCheckingCardForOverwrite()
{
    return m_bCheckingCardForOverwrite;
}

inline bool MemoryCard::WasCardRemovedWithAutoSaveEnabled()
{
    return m_bCardRemoved;
}

inline MemoryCardMessage* MemoryCard::GetPendingMessage()
{
    return m_PendingMessage;
}

inline bool MemoryCard::AutoSaveRequested()
{
    return m_bAutoSaveRequested;
}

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

inline UIMemcardBase* MemoryCard::GetScreen() { return m_pFEScreen; }

inline void MemoryCard::RequestTask(int operation,const char* filename)
{
    m_ReqFilename=filename;
    m_ReqOp=operation;
}

inline void MemoryCard::ShowMessages(bool show)
{
    m_bManualSave=show;
    m_pIMemcard->SetMessage(show ? RealmcIface::MESSAGE_SHOW : RealmcIface::MESSAGE_HIDE,DIALOG_MESSAGE_NOTHING);
}

inline void MemoryCard::EndBootSequence()
{
    m_bInBootSequence=false;
    m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,ID_LOAD_COMPLETE);
}
