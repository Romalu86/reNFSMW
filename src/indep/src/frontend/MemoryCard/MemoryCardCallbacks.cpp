#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "MemoryCardHelper.hpp"
#include "MemoryCardImp.hpp"
#include "../database/FEDatabase.hpp"
#include "../MenuScreens/Memcard/uiMemcardBase.hpp"
#include "../menuscreens/Memcard/uiMemcardInterface.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "../../../bware/inc/bware.hpp"
void MemcardCallbacks::ClearMessage()
{
    if(!GetMemcard()->m_bInAutoSave) JLog(MJ_ClearMessage);
}
void MemcardCallbacks::SaveCheckDone(RealmcIface::TaskResult result ,RealmcIface::CardStatus status )
{
    JLog(MJ_SaveCheckDone);
}

RealmcIface::DataStatus MemcardCallbacks::CheckLoadedData(const char* data )
{
    JLog(MJ_CheckLoadedData);return RealmcIface::DATA_OK;
}

void MemcardCallbacks::ClearEntries()
{
    JLog(MJ_ClearEntries);
}

void MemcardCallbacks::Retry(RealmcIface::CardStatus status)
{
    JLog(MJ_Retry);JLog(status);
}

void MemcardCallbacks::DeleteDone(const char* filename)
{
    JLog(MJ_DeleteDone);JLog(filename);
    int prefixLength=bStrLen(GetMemcard()->m_pImp->GetPrefix());
    if(bStrCmp(filename+prefixLength,FEDatabase->CurrentUserProfiles[0]->GetProfileName())==0)
    {
        FEDatabase->DefaultProfile();FEDatabase->bProfileLoaded=false;
    }
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
}

RealmcIface::TaskStatus MemcardCallbacks::LoadReady(const char* entryName,unsigned int headerSize,unsigned int bodySize,char*& headerData,char*& bodyData)
{
    JLog(MJ_LoadReady);JLog(entryName);JLog(headerSize);JLog(bodySize);
    RealmcIface::TaskStatus res=RealmcIface::TASK_CANCEL;
    if(headerSize==8 && bodySize==GetMemcard()->m_DataSize) {
        bodyData=GetMemcard()->m_pBuffer;
        headerData=reinterpret_cast<char*>(GetMemcard()->m_Header);
        res=RealmcIface::TASK_CONTINUE;
    }
    return res;
}

void MemcardCallbacks::FoundEntry(const RealmcIface::EntryInfo* info)
{
    JLog(MJ_FoundEntry);JLog(info);
    if(GetMemcard()->m_bListingOldSaveFiles) { GetMemcard()->m_bOldSaveFileExists=true;return; }
    if(GetMemcard()->m_bCheckingCardForOverwrite) { GetMemcard()->m_bFoundAutoSaveFile=true;return; }
    if(GetMemcard()->m_Type==MemoryCard::ST_PROFILE)
    {
        GetScreen()->AddItem(info->mName,"",static_cast<int>(info->mUserDataSize),info->mStatus==RealmcIface::STATUS_OK?0:2);
        ++GetMemcard()->m_EntryCount;
    }
    else if(info->mStatus==RealmcIface::STATUS_OK)
    {
        bStrNCpy(GetMemcard()->m_pBuffer+GetMemcard()->m_EntryCount*16,info->mName,16);
        ++GetMemcard()->m_EntryCount;
    }
}

void MemcardCallbacks::FindEntriesDone(RealmcIface::CardStatus status)
{
    JLog(MJ_FindEntriesDone);JLog(status);
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    GetMemcard()->m_bListingForCreate=false;
    if(GetMemcard()->m_bListingOldSaveFiles) GetMemcard()->EndListingOldSaveFiles();
    else if(GetMemcard()->m_bCheckingCardForOverwrite)
    {
        GetMemcard()->m_bCheckingCardForOverwrite=false;
        if(GetMemcard()->m_bFoundAutoSaveFile) GetMemcard()->HandleAutoSaveOverwriteMessage();
        else GetMemcard()->DoAutoSave();
    }
    else cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_STATUS_CHANGED_INT,GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
}

void MemcardCallbacks::BootupCheckDone(RealmcIface::CardStatus status,RealmcIface::BootupCheckResults res)
{
    JLog(MJ_BootupCheckDone);JLog(status);JLog(res.mEntryFound);
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    GetMemcard()->m_pImp->DestructSaveInfo();
    GetMemcard()->m_LastError=static_cast<unsigned short>(status);
    GetMemcard()->m_SpecialError=static_cast<unsigned short>(status);
    GetMemcard()->m_pImp->BootupCheckDone(status,&res);
    GetMemcard()->m_bBootFoundFile=res.mEntryFound;
    if(GetMemcard()->m_bRetryBootCheck) GetScreen()->SetStringCheckingCard();
    else cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
}

void MemcardCallbacks::CardChecked(const RealmcIface::CardInfo* info)
{
    JLog(MJ_CardChecked);JLog(info);
    unsigned int message=FE_KEY_MEMORY_CARD_OPERATION_CANCELLED;
    if(GetMemcard()->m_bCheckingCardForAutoSave)
    {
        GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
        GetMemcard()->m_LastError=static_cast<unsigned short>(info->mStatus);
        switch(info->mStatus)
        {
        case RealmcIface::STATUS_OK:
        case RealmcIface::STATUS_CARD_CHANGED:
        case RealmcIface::STATUS_CARD_UNFORMATTED:
        case RealmcIface::STATUS_CARD_DAMAGED:
        case RealmcIface::STATUS_WRONG_DEVICE:
        case RealmcIface::STATUS_CARD_ERROR: GetMemcard()->DoAutoSave();return;
        case RealmcIface::STATUS_NO_CARD: GetMemcard()->HandleAutoSaveError();return;
        default:return;
        }
    }
    GetMemcard()->m_pIMemcard->SetMessage(RealmcIface::MESSAGE_SHOW,1);
    if(info->mStatus==RealmcIface::STATUS_OK) message=FE_MSG_MEMORY_CARD_UPDATE;
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    GetMemcard()->m_LastError=static_cast<unsigned short>(info->mStatus);
    UIMemcardBase* screen=GetScreen();
    if(message && screen) cFEng::Get()->SendGameNotification(message,screen->GetPackageName(),FE_MSG_ALL_PLAYERS);
}

void MemcardCallbacks::CardChanged(RealmcIface::TaskResult result, RealmcIface::CardStatus status)
{
    if (result == RealmcIface::RESULT_RETRY)
    {
        if (status == RealmcIface::STATUS_NO_CARD || status == RealmcIface::STATUS_CARD_UNFORMATTED)
            return;
        if (status == RealmcIface::STATUS_CARD_CHANGED)
        {
            cFEng* frontend = cFEng::Get();
            FEPackageList* packages = frontend->GetEngine()->GetPackageList();
            if (packages)
            {
                for (FEPackage* package = packages->GetFirstPackage(); package; package = package->GetNext())
                    frontend->GetEngine()->QueueMessage(FE_MSG_PROFILE_OPERATION_COMPLETE, 0, package, MsgTarget_Game, 0);
            }
            return;
        }
    }
    if (status != RealmcIface::STATUS_OK)
    {
        cFEng* frontend = cFEng::Get();
        FEPackageList* packages = frontend->GetEngine()->GetPackageList();
        if (packages)
        {
            for (FEPackage* package = packages->GetFirstPackage(); package; package = package->GetNext())
                frontend->GetEngine()->QueueMessage(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT, 0, package, MsgTarget_Game, 0);
        }
    }
}

void MemcardCallbacks::CardRemoved()
{
    JLog(MJ_CardRemoved);
    GetMemcard()->m_bAutoSaveCardPulled=true;
    if(GetMemcard()->m_MemOp==MemoryCard::MO_Save) GetMemcard()->m_bAutoSaveCardPulledDuringSave=true;
    if(GetMemcard()->m_bCheckingCardForOverwrite)
    {
        UIMemcardBase* screen=GetScreen();
        if(gMemcardSetup.GetCommand()!=MCO_AutoSave && !screen)
            MemcardEnter(0,0,FE_CARD_OPERATION_SHOW_AUTO_SAVE_ERROR,0,0,0,0);
        else screen->HandleAutoSaveError();
        return;
    }
    if(FEDatabase->GetGameplaySettings()->AutoSaveOn) GetMemcard()->m_bCardRemoved=true;
    FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
    if(FEDatabase->IsOptionsMode()) FEngEnqueueGameMessage(cFEng::Get(), FE_KEY_MEMORY_CARD_OPERATION_COMPLETE_INT,0,FE_MSG_ALL_PLAYERS);
}

void MemcardCallbacks::SetAutosaveDone(RealmcIface::TaskResult res,RealmcIface::CardStatus status,RealmcIface::AutosaveState flag)
{
    JLog(MJ_SetAutosaveDone);JLog(res);JLog(status);
    flag=static_cast<RealmcIface::AutosaveState>(Joylog::AddOrGetData(static_cast<unsigned int>(flag),32,JOYLOG_CHANNEL_MEMORY_CARD));
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    GetMemcard()->m_bAutoSave=flag==RealmcIface::AUTOSAVE_ENABLE;
    GetMemcard()->m_bAutoSaveCardPulled=false;
    GetMemcard()->m_bAutoSaveCardPulledDuringSave=false;
    if(GetMemcard()->m_bDisablingAutoSaveForSave)
    {
        GetMemcard()->m_bDisablingAutoSaveForSave=false;
        GetMemcard()->ShowMessages(true);
        const char* name=GetMemcard()->m_bMemcardScreenShowing?gMemcardSetup.mMemScreen:0;
        cFEng::Get()->QueueGameMessage(FE_MSG_MEMORY_CARD_LIST_REFRESH_NATIVE,name,FE_MSG_ALL_PLAYERS);return;
    }
    unsigned int message=FE_MSG_MEMORY_CARD_UPDATE;
    if(status!=RealmcIface::STATUS_OK && flag!=RealmcIface::AUTOSAVE_ENABLE)
    {
        if(status==RealmcIface::STATUS_NO_CARD || status==RealmcIface::STATUS_CARD_REMOVED) message=FE_MSG_MEMORY_CARD_REMOVED;
        FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
    }
    if(gMemcardSetup.mPreviousCommand==MCO_BootList) message=FE_MSG_MEMORY_CARD_COMMAND_FINISHED;
    if(GetMemcard()->m_bInAutoSave)
    {
        if(flag!=RealmcIface::AUTOSAVE_ENABLE && FEDatabase->GetGameplaySettings()->AutoSaveOn)
        {
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            GetMemcard()->m_bCardRemoved=true;
        }
        GetMemcard()->EndAutoSave();
    }
    else FEngEnqueueGameMessage(cFEng::Get(), message,0,FE_MSG_ALL_PLAYERS);
    if(flag==RealmcIface::AUTOSAVE_ENABLE)
    {
        FEDatabase->GetGameplaySettings()->AutoSaveOn=true;
        GetMemcard()->m_bCardRemoved=false;
    }
}

void MemcardCallbacks::SetMonitorDone(RealmcIface::CardStatus status,RealmcIface::MonitorState state)
{
    JLog(static_cast<MemoryCardJoyLoggableEvents>(18));
    unsigned int message=static_cast<unsigned int>(status);
    RealmcIface::CardStatus checkedStatus=static_cast<RealmcIface::CardStatus>(Joylog::AddOrGetData(static_cast<unsigned int>(status),16,JOYLOG_CHANNEL_MEMORY_CARD));
    state=static_cast<RealmcIface::MonitorState>(Joylog::AddOrGetData(static_cast<unsigned int>(state),16,JOYLOG_CHANNEL_MEMORY_CARD));
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    GetMemcard()->monitoringEnabled_=state==RealmcIface::MONITOR_ON || state==RealmcIface::MONITOR_ON_USER_CANCELLED;
    if(state==RealmcIface::MONITOR_ON) message=checkedStatus==RealmcIface::STATUS_OK?FE_MSG_MEMORY_CARD_CHECK_READY:FE_KEY_MEMORY_CARD_OPERATION_CANCELLED;
    else if(FEngPackageIsPushed(cFEng::Get(), "MC_List.fng")) message=FE_MSG_MEMORY_CARD_LIST_RESPONSE;
    else if(GetMemcard()->m_bMemcardScreenShowing) message=FE_KEY_MEMORY_CARD_OPERATION_CANCELLED;
    FEngEnqueueGameMessage(cFEng::Get(), message,0,FE_MSG_ALL_PLAYERS);
}

void MemcardCallbacks::LoadDone(const char* filename)
{
    JLog(MJ_LoadDone);JLog(filename);
    JLog(GetMemcard()->m_Header,8);
    char* data=GetMemcard()->m_pBuffer;int size=static_cast<int>(GetMemcard()->m_DataSize);
    JLog(data,size);
    unsigned int iStoredVersion=GetMemcard()->m_Header[0],iStoredSize=GetMemcard()->m_Header[1];
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    if(iStoredVersion==FE_PROFILE_SAVE_VERSION && iStoredSize==GetMemcard()->m_DataSize && GetMemcard()->m_Type==MemoryCard::ST_PROFILE)
    {
        if(FEDatabase->LoadUserProfileFromBuffer(GetMemcard()->m_pBuffer,static_cast<int>(GetMemcard()->m_DataSize),GetMemcard()->m_nPlayer))
        {
            FEDatabase->DeallocBackupDB();
            if(GetMemcard()->m_nPlayer!=0)
            {
                if(GetMemcard()->m_pBuffer) { bFree(GetMemcard()->m_pBuffer);GetMemcard()->m_pBuffer=0; }
                FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_UPDATE,0,FE_MSG_ALL_PLAYERS);return;
            }
            FEDatabase->bProfileLoaded=true;GetMemcard()->m_bCardRemoved=false;
            if(FEDatabase->GetGameplaySettings()->AutoSaveOn)
            {
                if(GetMemcard()->m_pBuffer) { bFree(GetMemcard()->m_pBuffer);GetMemcard()->m_pBuffer=0; }
                GetMemcard()->SetAutoSaveEnabled(true);
            }
            else
            {
                const unsigned int message=gMemcardSetup.GetCommand()==MCO_BootList?FE_MSG_MEMORY_CARD_COMMAND_FINISHED:FE_MSG_MEMORY_CARD_UPDATE;
                cFEng* frontend=cFEng::Get();
                FEPackageList* list=frontend->GetEngine()->GetPackageList();
                if (list)
                    for (FEPackage* package=list->GetFirstPackage(); package; package=package->GetNext())
                        frontend->GetEngine()->QueueMessage(message,0,package,MsgTarget_Game,0);
            }
        }
        else
        {
            GetMemcard()->ShowMessages(false);FEDatabase->RestoreFromBackupDB();
            FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_BUSY,0,FE_MSG_ALL_PLAYERS);
        }
    }
    else
    {
        FEDatabase->RestoreFromBackupDB();FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_BUSY,0,FE_MSG_ALL_PLAYERS);
    }
    if(GetMemcard()->m_pBuffer) { bFree(GetMemcard()->m_pBuffer);GetMemcard()->m_pBuffer=0; }
    FEDatabase->DeallocBackupDB();
}

MemoryCard* MemcardCallbacks::GetMemcard()
{
    return MemoryCard::GetInstance();
}

UIMemcardBase* MemcardCallbacks::GetScreen()
{
    return GetMemcard()->m_pFEScreen;
}


void DisplayUnicode(const wchar_t* str)
{
    const wchar_t* pWChar=str;
    while(*pWChar) ++pWChar;
}


void DisplayMessage(const wchar_t* msg,unsigned int count,const wchar_t** str)
{
    DisplayUnicode(msg);
    if (count) for(unsigned int i=0;i<count;++i) DisplayUnicode(str[i]);
}


void MemcardCallbacks::ShowMessage(const wchar_t* message,unsigned int nOptions,const wchar_t** options)
{
    JLog(MJ_ShowMesssage);
    JLog(message);
    JLog(nOptions);
    for(unsigned int i=0;i<nOptions;++i) JLog(options[i]);
    DisplayMessage(message,nOptions,options);
    GetMemcard()->m_bWaitingForResponse=true;
    if(GetMemcard()->m_bInAutoSave && gMemcardSetup.GetCommand()!=MCO_AutoSave) {
        if(!nOptions) {
            GetMemcard()->m_bWaitingForResponse=false;
            return;
        }
        GetMemcard()->m_PendingMessage=::new (__FILE__,__LINE__) MemoryCardMessage(message,nOptions,options);
        GetMemcard()->HandleAutoSaveError();
        return;
    }
    if(GetMemcard()->m_MemOp>=MemoryCard::MO_FakeLoad && GetMemcard()->m_MemOp<=MemoryCard::MO_LoadYNCF && !nOptions) return;
    UIMemcardBase* screen=GetScreen();
    if(!screen) return;
    if(screen->IsInButtonAnimation()) {
        GetMemcard()->ReleasePendingMessage();
        GetMemcard()->m_PendingMessage=::new ("Memcard Msg", 0) MemoryCardMessage(message,nOptions,options);
    } else
        screen->ShowMessage(message,nOptions,options[0],options[1],options[2]);
}


void MemcardCallbacks::SaveDone(const char* filename)
{
    JLog(MJ_SaveDone);
    JLog(filename);
    if(GetMemcard()->m_Type==MemoryCard::ST_PROFILE) bFree(GetMemcard()->m_pBuffer);
    GetMemcard()->m_pImp->DestructSaveInfo();
    GetMemcard()->m_pBuffer=0;
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    FEDatabase->bProfileLoaded=true;
    FEDatabase->SetOptionsDirty(false);
    GetMemcard()->m_bCardRemoved=false;
    unsigned int command=gMemcardSetup.GetCommand();
    if(GetMemcard()->m_bManualSave && command!=MCO_AutoSave) {
        if(FEDatabase->GetGameplaySettings()->AutoSaveOn) {
            GetMemcard()->m_bRetryAutoSave=false;
            GetMemcard()->SetAutoSaveEnabled(true);
            return;
        }
        FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_UPDATE_UINT,0,0);
        return;
    }
    if(!GetMemcard()->m_bInAutoSave && command!=MCO_AutoSave) return;
    GetMemcard()->m_bAutoSaveCardPulled=false;
    if(GetMemcard()->m_bRetryAutoSave) {
        GetMemcard()->ShowMessages(false);
        GetMemcard()->m_bRetryAutoSave=false;
        GetMemcard()->SetAutoSaveEnabled(true);
    }
    GetMemcard()->EndAutoSave();
    if(gMemcardSetup.GetCommand()==MCO_AutoSave)
        FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_UPDATE_UINT,0,0);
}


void MemcardCallbacks::Failed(RealmcIface::TaskResult result,RealmcIface::CardStatus status)
{
    JLog(MJ_Failed);
    JLog(status);
    JLog(result);
    unsigned int message=FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT;
    if(GetMemcard()->m_pBuffer) {
        bFree(GetMemcard()->m_pBuffer);
        GetMemcard()->m_pBuffer=0;
    }
    if(GetMemcard()->m_pImp->GetSaveInfo()) GetMemcard()->m_pImp->DestructSaveInfo();
    if(GetMemcard()->m_bInAutoSave || GetMemcard()->m_bCheckingCardForAutoSave) {
        GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
        GetMemcard()->EndAutoSave();
        if(gMemcardSetup.GetCommand()==MCO_AutoSave)
            cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT,0,0);
        FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
        return;
    }
    if(GetMemcard()->m_bListingOldSaveFiles) {
        GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
        GetMemcard()->EndListingOldSaveFiles();
        return;
    }
    if(GetMemcard()->m_bRetryAutoSave) {
        GetMemcard()->m_bRetryAutoSave=false;
        FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
        if(result==RealmcIface::RESULT_CANCELLED || status==RealmcIface::STATUS_CARD_UNFORMATTED)
            message=FE_MSG_MEMORY_CARD_CONFIRMATION;
    }
    unsigned int command=gMemcardSetup.GetCommand();
    if(command==MCO_CreateNew && GetMemcard()->m_MemOp==MemoryCard::MO_List) {
        GetMemcard()->m_bListingForCreate=false;
        GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
        cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_STATUS_CHANGED,GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    }
    switch(GetMemcard()->m_MemOp) {
    case MemoryCard::MO_BootUp:
        GetMemcard()->m_pImp->DestructSaveInfo();
        break;
    case MemoryCard::MO_Save:
        if((status==RealmcIface::STATUS_NO_CARD || (static_cast<int>(status)>4 && static_cast<int>(status)<=6)) && command==MCO_CreateNew)
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
        message=FE_MSG_MEMORY_CARD_RETURN;


    case MemoryCard::MO_Load:
        if(GetMemcard()->m_Type==MemoryCard::ST_PROFILE) bFree(GetMemcard()->m_pBuffer);
        GetMemcard()->m_pBuffer=0;
        GetMemcard()->m_SpecialError=static_cast<unsigned short>(status);
        break;
    case MemoryCard::MO_List:
        if(status==RealmcIface::STATUS_CARD_UNFORMATTED) message=FE_MSG_MEMORY_CARD_STATUS_CHANGED;
        break;
    default: break;
    }
    GetMemcard()->m_LastError=static_cast<unsigned short>(status);
    GetMemcard()->m_MemOp=MemoryCard::MO_NONE;
    cFEng::Get()->SendGameNotification(message,GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
}


MemcardCallbacks gMemcardCallbacks;


#pragma optimize("s", on)
#pragma inline_depth(0)
void IJoyHelper::EmulateMemoryCardLibrary(int aJoyOp)
{
    char* pBuf=::new (__FILE__,__LINE__) char[1024];
    const wchar_t* pOptions[4]={
        reinterpret_cast<const wchar_t*>(pBuf+MEMCARD_FIRST_OPTION_OFFSET),
        reinterpret_cast<const wchar_t*>(pBuf+MEMCARD_SECOND_OPTION_OFFSET),
        reinterpret_cast<const wchar_t*>(pBuf+MEMCARD_THIRD_OPTION_OFFSET),
        reinterpret_cast<const wchar_t*>(pBuf+MEMCARD_FOURTH_OPTION_OFFSET)
    };
    RealmcIface::CardInfo lCardInfo;
    RealmcIface::EntryInfo lEntryInfo;
    lEntryInfo.mName=pBuf;


    RealmcIface::IGameInterface& callbacks=gMemcardCallbacks;
    switch(aJoyOp) {
    case MJ_ShowMesssage: callbacks.ShowMessage(reinterpret_cast<const wchar_t*>(pBuf),0,pOptions); break;
    case MJ_ClearMessage: callbacks.ClearMessage(); break;
    case MJ_BootupCheckDone: {
        RealmcIface::BootupCheckResults lBootRes;
        lBootRes.Clear();
        callbacks.BootupCheckDone(RealmcIface::STATUS_OK,lBootRes);
        break;
    }
    case MJ_SaveCheckDone:
        callbacks.SaveCheckDone(RealmcIface::RESULT_SUCCESS,RealmcIface::STATUS_OK);
        break;
    case MJ_SaveDone: callbacks.SaveDone(pBuf); break;
    case MJ_CheckLoadedData: callbacks.CheckLoadedData(pBuf); break;
    case MJ_LoadDone: callbacks.LoadDone(pBuf); break;
    case MJ_DeleteDone: callbacks.DeleteDone(pBuf); break;
    case MJ_ClearEntries: callbacks.ClearEntries(); break;
    case MJ_FoundEntry: callbacks.FoundEntry(&lEntryInfo); break;
    case MJ_FindEntriesDone: callbacks.FindEntriesDone(RealmcIface::STATUS_OK); break;
    case MJ_Retry: callbacks.Retry(RealmcIface::STATUS_OK); break;
    case MJ_Failed: callbacks.Failed(RealmcIface::RESULT_SUCCESS,RealmcIface::STATUS_OK); break;
    case MJ_CardChecked: callbacks.CardChecked(&lCardInfo); break;
    case MJ_CardRemoved: callbacks.CardRemoved(); break;
    case MJ_SetAutosaveDone:
        callbacks.SetAutosaveDone(RealmcIface::RESULT_SUCCESS,RealmcIface::STATUS_OK,RealmcIface::AUTOSAVE_DISABLE);
        break;
    case MJ_LoadReady: {
        char* pBuf1;

        callbacks.LoadReady(pBuf,0,0,pBuf1,pBuf1);
        break;
    }
    case 18: callbacks.SetMonitorDone(RealmcIface::STATUS_OK,RealmcIface::MONITOR_ON); break;
    default: break;
    }
    ::delete[] pBuf;
}
#pragma inline_depth()
#pragma optimize("", on)
