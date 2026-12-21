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

// Complete PC00559C20..00559CB7. Base initialization and the final derived
// vptr are the existing complete constructor559BA0. Setup is invoked through
// the resulting virtual table even if the native allocation returned null.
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

// Complete PC00561090..00561127, including the inherited virtual Setup call.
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

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(UIMemcardBoot)==0x88,"Native boot memcard factory allocation");
static_assert(sizeof(UIMemcardMain)==0x88,"Native main memcard factory allocation");
#endif


void UIMemcardMain::DoSelect(const char* name)
{
    bStrCpy(m_FileName,name);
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
    switch(op&0xF0) {
    case 0x10:case 0x30:case 0x70:
        if(nSize==0) ShowOK(0xBA373453u,0x03000000u);else ActivateChild();
        return;
    case 0x20:
        gMemcardSetup.mInBootFlow=true;
        if(nSize>1) ActivateChild();
        else if(nSize==1) {
            MemoryCard* card=MemoryCard::GetInstance();Item* item=m_Items.GetHead();
            int prefix=card->GetPrefixLength();bStrCpy(m_FileName,item->m_Name+prefix);
            MemoryCard::GetInstance()->Load(m_FileName);
        } else if(MemoryCard::GetSpecialError()==11) cFEng::Get()->SendGameNotification(0x8867412Du,GetPackageName(),0xFF);
        else DoSaveFlow(2);
        return;
    case 0x40:
        if(FEDatabase->bProfileLoaded) {
            const char* pName=FEDatabase->CurrentUserProfiles[0]->GetProfileName();bStrCpy(m_FileName,pName);DoSaveFlow(4);
        } else DoSaveFlow(2);
        return;
    case 0x60:
        if(FEDatabase->bProfileLoaded && !(op&0x80000)) DoSaveFlow(1);else DoSaveFlow(2);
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
    case 0x461A18EEu:MemoryCard::GetInstance()->StartBootSequence();
        
    case 0x8867412Du:
        BootFlowManager::Get()->ChangeToNextBootFlowScreen(0xFF);
        MemoryCard::GetInstance()->SetMemcardScreenInitialized(false);return;
    case 0x35F8620Bu:
        HideAllButtons();MemoryCard::GetInstance()->ShowMessages(true);
        if(!IsMemcardEnabled) { cFEng::Get()->SendGameNotification(0x461A18EEu,GetPackageName(),0xFF);return; }
        MemoryCard::GetInstance()->BootupCheck(0);SetScreenVisible(true,0);m_bVisible=true;return;
    default:return;
    }
}
#pragma inline_depth()


void UIMemcardMain::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    UIMemcardBase::NotificationMessage(msg,obj,param1,param2);
    switch(msg) {
    case 0x461A18EEu:FEDatabase->DeallocBackupDB();MemcardExit(msg);return;
    case 0x15457DE1u:PopChild();return;
    case 0x5A051729u:ListDone();return;
    case 0xA4BB7AE1u:FEngEnqueueGameMessage(cFEng::Get(), 0x461A18EEu,0,0xFF);return;
    case 0xC6C6B68Fu:DoSaveFlow(8);return;
    case 0xB57FDB17u:ShowOK(0x9E85BBA8u,0x0B000000u);return;
    case 0xFE202E3Bu:DoSaveFlow(4);return;
    case 0x8867412Du:case 0xDC12AF2Eu: {
        PopChild();unsigned int op=gMemcardSetup.mOp;
        if(op&0x800) {
            if(FEDatabase->CurrentUserProfiles[0]->IsProfileNamed()) {
                cFEng::Get()->SendGameNotification(0x461A18EEu,GetPackageName(),0xFF);return;
            }
            op=gMemcardSetup.mOp;
        }
        cFrontendDatabase* database=FEDatabase;
        if(database->IsCareerManagerMode() && database->bProfileLoaded && database->GetGameplaySettings()->AutoSaveOn && (op&0xF0)!=0x10 && msg!=0xDC12AF2Eu)
            MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
        else if((op&0xF0)==0x60 && msg==0xDC12AF2Eu) {
            database->GetGameplaySettings()->AutoSaveOn=false;ShowOK(0xB04DA4ADu,0x07000000u);
        } else MemcardExit(msg);
        MemoryCard* card=MemoryCard::GetInstance();
        if(card->IsCheckingCardForAutoSave() || card->IsAutoSaving()) card->EndAutoSave();
        FEDatabase->DeallocBackupDB();return;
    }
    default:return;
    }
}
