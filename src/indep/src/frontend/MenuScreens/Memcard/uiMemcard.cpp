#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "uiMemcard.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../menuscreens/loading/FEBootFlowManager.hpp"
#include "../../../../bware/inc/bware.hpp"
#include <new>
extern int IsMemcardEnabled;

UIMemcardBoot::UIMemcardBoot(ScreenConstructorData* sd):UIMemcardBase(sd) {}

UIMemcardBoot::~UIMemcardBoot() {}

UIMemcardMain::UIMemcardMain(ScreenConstructorData* sd):UIMemcardBase(sd) {}

MenuScreen* CreateMemCardBootScreen(ScreenConstructorData* data)
{
    void* memory=::operator new[](sizeof(UIMemcardBoot));
    UIMemcardBoot* screen=0;
    try
    {
        if (memory)
            screen=::new (memory) UIMemcardBoot(data);
    }
    catch (...)
    {
        ::operator delete[](memory);
        throw;
    }
    screen->Setup();
    return screen;
}

MenuScreen* CreateMemcardMainMenu(ScreenConstructorData* data)
{
    void* memory=::operator new[](sizeof(UIMemcardMain));
    UIMemcardMain* screen=0;
    try
    {
        if (memory)
            screen=::new (memory) UIMemcardMain(data);
    }
    catch (...)
    {
        ::operator delete[](memory);
        throw;
    }
    screen->Setup();
    return screen;
}

void UIMemcardMain::DoSelect(const char* pName)
{
    bStrCpy(m_FileName,pName);
    switch(m_pChild->GetListOp()) {
    case UIMemcardList::MCLO_Load:MemoryCard::GetInstance()->RequestTask(MemoryCard::MO_Load,m_FileName);break;
    case UIMemcardList::MCLO_Delete:MemoryCard::GetInstance()->RequestTask(MemoryCard::MO_Delete,m_FileName);break;
    default:break;
    }
    PopChild();
}

#pragma optimize("s", on)
#pragma inline_depth(1)
void UIMemcardMain::ListDone()
{
    MemoryCard::GetInstance()->ShowMessages(true);
    int nSize=m_Items.CountElements();unsigned int op=gMemcardSetup.mOp;
    switch(op&FE_CARD_COMMAND_MASK) {
    case MCO_LoadList:case MCO_DeleteList:case MCO_CarLotLoad:
        if(nSize==0) ShowOK(FE_TEXT_NO_ALIASES_WERE_FOUND,MCP_DismissMe_UINT);else ActivateChild();
        return;
    case MCO_BootList:
        gMemcardSetup.mInBootFlow=true;
        if(nSize>1) ActivateChild();
        else if(nSize==1) {
            MemoryCard* card=MemoryCard::GetInstance();Item* item=m_Items.GetHead();
            int prefix=card->GetPrefixLength();bStrCpy(m_FileName,item->m_Name+prefix);
            MemoryCard::GetInstance()->Load(m_FileName);
        } else if(MemoryCard::GetSpecialError()==11) cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT,GetPackageName(),FE_MSG_ALL_PLAYERS);
        else DoSaveFlow(2);
        return;
    case MCO_SaveCreate:
        if(FEDatabase->bProfileLoaded) {
            const char* pName=FEDatabase->CurrentUserProfiles[0]->GetProfileName();bStrCpy(m_FileName,pName);DoSaveFlow(4);
        } else DoSaveFlow(2);
        return;
    case MCO_CreateNew:
        if(FEDatabase->bProfileLoaded && !(op&MCE_NewCareer)) DoSaveFlow(1);else DoSaveFlow(2);
        return;
    default:return;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

#pragma inline_depth(0)
void UIMemcardBoot::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    UIMemcardBase::NotificationMessage(msg,obj,param1,param2);
    switch(msg) {
    case FE_MSG_MEMORY_CARD_UPDATE_UINT:MemoryCard::GetInstance()->StartBootSequence();

    case FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT:
        BootFlowManager::Get()->ChangeToNextBootFlowScreen(FE_MSG_ALL_PLAYERS);
        MemoryCard::GetInstance()->SetMemcardScreenInitialized(false);return;
    case FE_KEY_INIT_COMPLETE:
        HideAllButtons();MemoryCard::GetInstance()->ShowMessages(true);
        if(!IsMemcardEnabled) { cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE_UINT,GetPackageName(),FE_MSG_ALL_PLAYERS);return; }
        MemoryCard::GetInstance()->BootupCheck(0);SetScreenVisible(true,0);m_bVisible=true;return;
    default:return;
    }
}
#pragma inline_depth()

void UIMemcardMain::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    UIMemcardBase::NotificationMessage(msg,obj,param1,param2);
    switch(msg) {
    case FE_MSG_MEMORY_CARD_UPDATE_UINT:FEDatabase->DeallocBackupDB();MemcardExit(msg);return;
    case FE_MSG_POP_MEMORY_CARD_SCREEN:PopChild();return;
    case FE_MSG_MEMORY_CARD_STATUS_CHANGED:ListDone();return;
    case FE_MSG_MEMORY_CARD_COMMAND_FINISHED_UINT:FEngEnqueueGameMessage(cFEng::Get(), FE_MSG_MEMORY_CARD_UPDATE_UINT,0,FE_MSG_ALL_PLAYERS);return;
    case FE_MSG_MEMORY_CARD_LIST_REFRESH:DoSaveFlow(8);return;
    case FE_MSG_MEMORY_CARD_REMOVED_UINT:ShowOK(FE_TEXT_NO_MEMORY_CARD_FOR_AUTOSAVE,MCP_ConfirmAutoSaveEnableFailed_UINT);return;
    case FE_MSG_MEMORY_CARD_CONFIRMATION:DoSaveFlow(4);return;
    case FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT:case FE_MSG_MEMORY_CARD_RETURN: {
        PopChild();unsigned int op=gMemcardSetup.mOp;
        if(op&MCE_ProfileOnly) {
            if(FEDatabase->CurrentUserProfiles[0]->IsProfileNamed()) {
                cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE_UINT,GetPackageName(),FE_MSG_ALL_PLAYERS);return;
            }
            op=gMemcardSetup.mOp;
        }
        cFrontendDatabase* database=FEDatabase;
        if(database->IsCareerManagerMode() && database->bProfileLoaded && database->GetGameplaySettings()->AutoSaveOn && (op&FE_CARD_COMMAND_MASK)!=MCO_LoadList && msg!=FE_MSG_MEMORY_CARD_RETURN)
            MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
        else if((op&FE_CARD_COMMAND_MASK)==MCO_CreateNew && msg==FE_MSG_MEMORY_CARD_RETURN) {
            database->GetGameplaySettings()->AutoSaveOn=false;ShowOK(FE_TEXT_AUTOSAVE_DISABLED,MCP_OK_UINT);
        } else MemcardExit(msg);
        MemoryCard* card=MemoryCard::GetInstance();
        if(card->IsCheckingCardForAutoSave() || card->IsAutoSaving()) card->EndAutoSave();
        FEDatabase->DeallocBackupDB();return;
    }
    default:return;
    }
}
