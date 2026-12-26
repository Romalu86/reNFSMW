#include "../../../Identifiers/FrontEndFlags.hpp"
#include "../../../Identifiers/MenuFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "uiMemcardBase.hpp"
#include "../../MemoryCard/MemoryCard.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../FEngFont.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../../../feng/FEString.h"
#include "../../../../bware/inc/bware.hpp"
#include "../../../feng/FEPackage.h"
#include "../../../feng/FEScript.h"
#include "../../../misc/GameFlow.hpp"
#include "../../../Main/Event.h"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../FEManager.hpp"
#include "../loading/FEBootFlowManager.hpp"
#include "../safehouse/career/uiRepSheetRivalFlow.hpp"
#include "../../MemoryCard/MemoryCardImp.hpp"
#include <new>
int FEngMapJoyParamToJoyport(int feng_param);
void InitializeEATrax(bool breset);


class FEMemWidget : public ScrollerDatum
{
public:
    FEMemWidget();
    ~FEMemWidget() ;
    void Act(const char* packageName,unsigned int message);
    bool IsCorrupt();
    int GetSize() const;
    const char* GetFileName();
    MemCardFileFlag m_Flag;
    int m_Size;
    UIMemcardList* m_pParent;
};

char* GetLocalizedString(unsigned int string_label);
void GetLocalizedString(char* buffer,unsigned int bufsize,unsigned int string_label);
static unsigned int gButtonIDs[3]={FE_KEY_BUTTON1_NATIVE,FE_KEY_BUTTON2_NATIVE,FE_KEY_BUTTON3_NATIVE};
static unsigned int gButtonTextIDs[3]={FE_KEY_PRIMARY_BUTTON_LABEL_NATIVE,FE_KEY_SECONDARY_BUTTON_LABEL_NATIVE,FE_KEY_THIRD_BUTTON_LABEL_NATIVE};


UIMemcardKeyboard::UIMemcardKeyboard(ScreenConstructorData* sd) : MenuScreen(sd)
{
    m_pDisplayMsg=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FE_KEY_MESSAGE_BLURB_INT));
    m_pDisplayMsgShadow=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FEHashUpper("message_blurb_shadow")));
    m_pTitleMaster=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FE_KEY_TITLE_MASTER_LABEL));
    m_pOK=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FE_KEY_BUTTON1));
    m_pCancel=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FE_KEY_BUTTON2));
}


void UIMemcardKeyboard::ShowKeyboard()
{
    FEngSetInvisible(m_pDisplayMsg);
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_PC_NAME_ENTRY), FE_KEY_SHOW_INT, true);
    FEngBeginTextInput(FE_TEXT_ENTRY,6,GetLocalizedString(FE_TEXT_NAME_UPPER),GetLocalizedString(FE_TEXT_CREATE_USER_NAME),7);
    FEDatabase->GetFEKeyboardSettings()->Mode=5;
}


void UIMemcardKeyboard::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    if(message==FE_KEY_BUTTON_PRESSED_INT) {
        cFEng::Get()->SendGameNotification(FE_KEY_CONFIRM_TEXT_ENTRY_NATIVE,GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    }
    if(message==FE_KEY_CANCEL_TEXT_ENTRY_NATIVE || message==FE_KEY_CONFIRM_TEXT_ENTRY_NATIVE) {
        FEngSetVisible(m_pDisplayMsg);
        FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_PC_NAME_ENTRY), FE_KEY_HIDE_INT, true);
    }
}


void UIMemcardKeyboard::Setup()
{
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_BUTTON1), FE_KEY_FADEIN, true);
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_BUTTON2), FE_KEY_FADEIN, true);
    FEngSetVisible(GetPackageName(),FE_KEY_BUTTON1);
    FEngSetVisible(GetPackageName(),FE_KEY_BUTTON2);
    FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
}


UIMemcardBase::UIMemcardBase(ScreenConstructorData* data) : UIMemcardKeyboard(data)
{
    m_ExpectingInput=false;
    m_LoadedNetConfig=0;
    m_nMsgOptions=0;
    m_bVisible=false;
    m_bDelayedFailed=false;
    m_bInButtonAnimation=false;
    m_pChild=0;
    mIndex=1;
    m_SimPausedForMemcard=false;
}


UIMemcardBase::~UIMemcardBase()
{
    m_pDisplayMsg=0;
    MemoryCard::GetInstance()->FEngLinkObjects(0);
    if(gMemcardSetup.mOp&MCE_PostOnDestroy) gMemcardSetup.Complete(gMemcardSetup.mLastMessage);


}


void UIMemcardBase::Abort()
{
    cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
}


bool UIMemcardBase::IsProfile(const char* pName)
{
    if(bStrLen(pName)>=8) return false;
    if (bStrChr(pName,' ') == 0) return true;
    return false;
}


eMenuSoundTriggers UIMemcardBase::NotifySoundMessage(unsigned int message,eMenuSoundTriggers trigger)
{
    if(!m_bAnyButtonVisible && (message==FE_SOUND_LEFT_INT || message==FE_SOUND_RIGHT_INT)) return static_cast<eMenuSoundTriggers>(-1);
    return trigger;
}


void UIMemcardBase::AddJoySelect(FEObject* object)
{
    FEString* text=static_cast<FEString*>(object);
    if(text->Flags&2) {
        const short* old=text->string.mpsString;
        if(old[0]!='$') {
            unsigned short buffer[128];
            bStrCpy(buffer,"$JOY_EVENT_FENG_SELECT$ ");
            bStrCat(buffer,buffer,reinterpret_cast<const unsigned short*>(old));
            text->string=reinterpret_cast<short*>(buffer);
            text->Flags|=FE_DIRTY_CUSTOM_STRING_INT;
        }
    } else FEPrintf(text,"$JOY_EVENT_FENG_SELECT$ %s",GetLocalizedString(text->GetLabelHash()));
}


void UIMemcardBase::RemoveJoySelect(FEObject* object)
{
    FEString* text=static_cast<FEString*>(object);
    if(text->Flags&2) {
        short* first=text->string.mpsString;
        if(first[0]=='$') {
            do { ++first; } while(*first!=' ');
            ++first;
            if(first) {
                text->SetString(first);
                text->Flags|=FE_DIRTY_CUSTOM_STRING;
            }
        }
    }
}


void UIMemcardBase::SetScreenVisible(bool visible,int nButtons)
{
    if(m_bVisible==visible) return;
    m_bVisible=visible;
    cFEng::Get()->SendPackageNotification(visible ? FE_MSG_SHOW_MEMORY_CARD_PROMPT : FE_MSG_HIDE_MEMORY_CARD_PROMPT,GetPackageName(),0);
    if(visible) cFEng::Get()->SendPackageNotification(FEHashUpper("INITIALIZE_SCREEN"),GetPackageName(),0);
    MemoryCard::GetInstance()->SetMemcardScreenInitialized(m_bVisible);
}


void UIMemcardBase::TranslateButton(FEObject* object)
{
    if(object->Flags&1) return;
    if(object->NameHash==FE_KEY_BUTTON1) MemoryCard::GetInstance()->MessageDone(RealmcIface::CHOICE_OPTION1);
    else if(object->NameHash==FE_KEY_BUTTON2) MemoryCard::GetInstance()->MessageDone(m_nMsgOptions==1 ? RealmcIface::CHOICE_OPTION1 : RealmcIface::CHOICE_OPTION2);
    else if(object->NameHash==FE_KEY_BUTTON3) MemoryCard::GetInstance()->MessageDone(RealmcIface::CHOICE_OPTION3);
    m_ExpectingInput=false;
}


void UIMemcardBase::FindScreenSize(const wchar_t* message)
{
    FEngFont* font=FindFont(FE_KEY_EUROPEAN_BODY_FONT_INT);
    float length=static_cast<float>(bStrLen(reinterpret_cast<const unsigned short*>(message)));
    float size=static_cast<float>(font->GetHeight())*length;
    unsigned int event=size<2200.0f ? FE_KEY_DIALOG_SMALL_INT : size<4400.0f ? FE_KEY_DIALOG_MEDIUM_NATIVE : FE_KEY_DIALOG_LARGE_INT;
    cFEng::Get()->SendPackageNotification(event,GetPackageName(),0);
}


unsigned int UIMemcardBase::GetAutoSaveWarning()
{
    return FE_TEXT_AUTOSAVE_EXPLANATION;
}


unsigned int UIMemcardBase::GetAutoSaveWarning2()
{
    return FE_TEXT_AUTOSAVE_SHUTDOWN_WARNING;
}


int UIMemcardBase::BuildDeleteList(const char* pName,const char** pList)
{
    char prefix[32];
    bStrCpy(prefix,pName);
    int length=bStrLen(prefix);
    prefix[length]=' ';
    prefix[++length]=0;
    int count=0;
    for(Item* item=m_Items.GetHead();item!=m_Items.EndOfList();item=item->GetNext()) {
        if(bStrNCmp(item->m_Name,prefix,length)==0) {
            *pList++=item->m_Name;
            ++count;
        }
    }
    return count;
}


UIMemcardBase::Item* UIMemcardBase::FindItem(const char* pName)
{
    for(Item* item=m_Items.GetHead();item!=m_Items.EndOfList();item=item->GetNext())
        if(bStrCmp(item->m_Name,pName)==0) return item;
    return 0;
}


void UIMemcardBase::SetMessageBlurbText(short* text)
{
    FEString* message=m_pDisplayMsg;
    if(text && message) {
        message->SetString(text);
        message->Flags|=FE_DIRTY_CUSTOM_STRING;
    }
    FEString* shadow=m_pDisplayMsgShadow;
    if(shadow && text) {
        shadow->SetString(text);
        shadow->Flags|=FE_DIRTY_CUSTOM_STRING;
    }
    FindScreenSize(reinterpret_cast<const wchar_t*>(text));
}


void UIMemcardBase::SetMessageBlurbText(char* text)
{
    FEPrintf(m_pDisplayMsg,text);
    if(m_pDisplayMsgShadow) FEPrintf(m_pDisplayMsgShadow,text);
    unsigned short wide[1024];
    bStrCpy(wide,text);
    FindScreenSize(reinterpret_cast<const wchar_t*>(wide));
}


void UIMemcardBase::SetMessageBlurbText(unsigned int hash)
{
    FEngSetLanguageHash(m_pDisplayMsg,hash);
    if(m_pDisplayMsgShadow) FEngSetLanguageHash(m_pDisplayMsgShadow,hash);
    unsigned short wide[1024];
    bStrCpy(wide,GetLocalizedString(hash));
    FindScreenSize(reinterpret_cast<const wchar_t*>(wide));
}






void UIMemcardBase::ShowButton(int index,bool bShow,short* pText)
{
    if(bShow) {
        m_bAnyButtonVisible=true;
        if(pText) {
            FEString* button=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),gButtonTextIDs[index]));
            if(button) {
                button->SetString(pText);
                button->Flags|=FE_DIRTY_CUSTOM_STRING;
            }
        }
        FEngEnableButton(GetPackageName(),gButtonIDs[index]);
        FEngSetVisible(GetPackageName(),gButtonIDs[index]);
        FEngSetVisible(GetPackageName(),gButtonTextIDs[index]);
        FEngApplyScript(GetPackageName(),FE_KEY_HANDLER,FE_KEY_FORWARD_NATIVE,true);
    } else {
        FEngDisableButton(GetPackageName(),gButtonIDs[index]);
        FEngSetInvisible(GetPackageName(),gButtonIDs[index]);
        FEngSetInvisible(GetPackageName(),gButtonTextIDs[index]);
    }
}


void UIMemcardBase::SetButtonText(short* first,short* second,short* third)
{
    int active=0;
    if(third) {
        m_nMsgOptions=3;
        ShowButton(0,true,first); ShowButton(1,true,second); ShowButton(2,true,third);
    } else if(second) {
        m_nMsgOptions=2;
        ShowButton(0,true,first); ShowButton(1,true,second); ShowButton(2,false,0);
    } else if(first) {
        m_nMsgOptions=1;
        ShowButton(0,false,0); ShowButton(1,true,first); ShowButton(2,false,0);
        active=1;
    }
    FEngSetCurrentButton(GetPackageName(),gButtonIDs[active]);
    m_ExpectingInput=true;
    gMemcardSetup.mPreviousPrompt=gMemcardSetup.mOp&FE_CARD_PROMPT_MASK;
    gMemcardSetup.mOp&=FE_CARD_CLEAR_PROMPT_MASK;

}


void UIMemcardBase::ShowOK(unsigned int language_main,unsigned int flag)
{
    SetMessageBlurbText(language_main);
    gMemcardSetup.mOp|=flag&FE_CARD_PROMPT_MASK;
    ShowButton(0,false,0);
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,text_hash_ok_INT);
    FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
    ShowButton(2,false,0);
    m_ExpectingInput=true;
    SetScreenVisible(true,1);
}


void UIMemcardBase::ShowYesNo(unsigned int language_main,unsigned int flag)
{
    SetMessageBlurbText(language_main);
    gMemcardSetup.mOp|=flag&FE_CARD_PROMPT_MASK;
    ShowButton(0,true,0);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL,FE_KEY_COMMON_NO_INT);
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,FE_KEY_COMMON_YES_INT);
    FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON1);
    ShowButton(2,false,0);
    m_ExpectingInput=true;
    SetScreenVisible(true,2);
}


void UIMemcardBase::SetIcon(unsigned int icon)
{
    FEngAssignTextureHash(GetPackageName(),FE_KEY_TITLE_ICON_INT,icon);
    FEngAssignTextureHash(GetPackageName(),FE_KEY_TITLE_ICON_SHADOW_NATIVE,icon);
}


void UIMemcardBase::SetupPromptBootloadOK()
{
    ShowOK(FE_TEXT_LOAD_SUCCESSFUL,MCP_OK);
    char format[512],message[512];
    GetLocalizedString(format,512,FE_TEXT_LOAD_SUCCESSFUL);
    bSPrintf(message,format,m_FileName);
    SetMessageBlurbText(message);
}


void UIMemcardBase::SetupPromptNoProfileFound()
{
    ShowOK(FE_TEXT_NO_ALIASES_WERE_FOUND_NATIVE,MCP_DismissMe);
}


void UIMemcardBase::SetupPromptSaveConfirm()
{
    char* format;
    if(gMemcardSetup.mOp&MCE_Online) format=GetLocalizedString(FE_TEXT_CONFIRM_SAVE_EA_LOGIN);
    else {
        unsigned int hash;
        if(gMemcardSetup.mOp&MCE_PromptSaveOptions) hash=FE_TEXT_CONFIRM_SAVE_CHANGES;
        else hash=(gMemcardSetup.mOp&MCE_PromptSaveStable) ? FE_TEXT_CONFIRM_ALIAS_OVERWRITE : FE_TEXT_CONFIRM_SAVE_ALIAS;
        format=GetLocalizedString(hash);
    }
    ShowYesNo(FE_TEXT_CONFIRM_SAVE_ALIAS,MCP_ConfirmSave);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}


void UIMemcardBase::SetupAutoSaveOverwritePrompt()
{
    char* format=GetLocalizedString(FE_TEXT_CONFIRM_AUTOSAVE_OVERWRITE);
    ShowYesNo(FE_TEXT_CONFIRM_AUTOSAVE_OVERWRITE,MCP_AutoSaveOverwrite);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}


void UIMemcardBase::SetupAutoSaveConfirmPrompt()
{
    gMemcardSetup.mOp|=MCP_ConfirmAutoSave;
    SetMessageBlurbText(GetLocalizedString(FE_TEXT_CONTINUE_WITHOUT_AUTOSAVE));
    FEngEnableButton(GetPackageName(),FE_KEY_BUTTON1);
    FEngSetVisible(GetPackageName(),FE_KEY_BUTTON1);
    FEngSetVisible(GetPackageName(),FE_KEY_PRIMARY_BUTTON_LABEL);
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_PRIMARY_BUTTON_LABEL),GetLocalizedString(FE_KEY_COMMON_NO_INT));
    FEngEnableButton(GetPackageName(),FE_KEY_BUTTON2);
    FEngSetVisible(GetPackageName(),FE_KEY_BUTTON2);
    FEngSetVisible(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL);
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_SECONDARY_BUTTON_LABEL),GetLocalizedString(FE_TEXT_YES_CONTINUE_WITHOUT_SAVING));
    FEngDisableButton(GetPackageName(),FE_KEY_BUTTON3);
    FEngSetInvisible(GetPackageName(),FE_KEY_BUTTON3);
    FEngSetInvisible(GetPackageName(),FE_KEY_THIRD_BUTTON_LABEL);
    FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON1);
    const char* package=GetPackageName();
    unsigned int script=FEHashUpper("FORWARD");
    unsigned int object=FEHashUpper("HANDLER");
    FEngApplyScript(FEngResolvePackageObject(package, object), script, true);
    SetScreenVisible(true,2);
}


void UIMemcardBase::SetupPromptForSave()
{
    ShowYesNo(FE_TEXT_SAVE_ALIAS,MCP_ConfirmSave);
    char* format=GetLocalizedString((gMemcardSetup.mOp&MCE_PromptSaveStable) ? FE_TEXT_CONFIRM_ALIAS_OVERWRITE : FE_TEXT_SAVE_ALIAS);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}


void UIMemcardBase::SetupPromptCorruptProfile()
{
    ShowOK(FE_TEXT_DAMAGED_SAVE,MCP_CorruptProfile);
    char* format=GetLocalizedString(FE_TEXT_DAMAGED_SAVE);
    char message[512];
    bSPrintf(message,format,m_FileName);
    SetMessageBlurbText(message);
}


void UIMemcardBase::SetupPromptAutoSaveEnableFailedNoCard()
{
    ShowOK(FE_TEXT_NO_MEMORY_CARD_FOR_AUTOSAVE_NATIVE,MCP_ConfirmAutoSaveEnableFailed);
}


void UIMemcardBase::Setup()
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT_INT,FE_TEXT_SAVE_LOAD);
    MemoryCard::GetInstance()->FEngLinkObjects(this);
    SetIcon(FE_KEY_DIALOG_ATTENTION_TEXTURE_INT);
}


void UIMemcardBase::ShowKeyboard()
{
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SECONDARY_BUTTON_LABEL,FE_KEY_ACCEPT_INT);
    FEngSetCurrentButton(GetPackageName(),FE_KEY_BUTTON2);
    ShowButton(0,false,0);
    ShowButton(2,false,0);
    UIMemcardKeyboard::ShowKeyboard();
}


void UIMemcardBase::EmptyFileList()
{
    m_Items.DeleteAllElements();
}


void UIMemcardBase::HideAllButtons()
{
    m_bAnyButtonVisible=false;
    for(int i=0;i<3;++i) ShowButton(i,false,0);
    FEngSetScript(GetPackageName(),FE_KEY_DIALOG_DECORATION_INT,FE_KEY_HIDE_INT,true);
}


void UIMemcardBase::SetMessage(short* text)
{
    if(!text) {
        SetMessageBlurbText(const_cast<char*>(""));
        HideAllButtons();
    } else {
        SetMessageBlurbText(text);
        m_pDisplayMsg->Flags|=2;
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET_INT), FE_KEY_MEMCARD, true);
    }
}


void UIMemcardBase::ShowMessage(const wchar_t* message,unsigned int nOptions,const wchar_t* option1,const wchar_t* option2,const wchar_t* option3)
{
    PopChild();
    HideAllButtons();
    SetMessage(reinterpret_cast<short*>(const_cast<wchar_t*>(message)));
    switch(nOptions) {
    case 1: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(option1)),0,0); break;
    case 2: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(option1)),reinterpret_cast<short*>(const_cast<wchar_t*>(option2)),0); break;
    case 3: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(option1)),reinterpret_cast<short*>(const_cast<wchar_t*>(option2)),reinterpret_cast<short*>(const_cast<wchar_t*>(option3))); break;
    default: MemoryCard::GetInstance()->SetWaitingForResponse(false); break;
    }
    SetScreenVisible(true,static_cast<int>(nOptions));
}




void UIMemcardBase::DoSaveFlow(int flow)
{
    if(flow) m_Flow=flow;
    else if(!FEDatabase->CurrentUserProfiles[0]->IsProfileNamed()) m_Flow=2;
    switch(m_Flow) {
    case 1: ShowYesNo(FE_TEXT_CONFIRM_NEW_ALIAS,MCP_ConfirmDestoryCreate); break;
    case 2: {
        unsigned int message;
        if(gMemcardSetup.mOp&MCE_NewCareer) message=FE_TEXT_ALIAS_REQUIRED_FOR_CAREER;
        else if(gMemcardSetup.mOp&MCE_ChallengeSeries) message=FE_TEXT_ALIAS_REQUIRED_FOR_CHALLENGE;
        else message=(gMemcardSetup.mOp&MCE_Online) ? FE_TEXT_LOGIN_SAVE_FAILED : FE_TEXT_PROMPT_NEW_ALIAS;
        ShowYesNo(message,MCP_Create);
        break;
    }
    case 3: ShowKeyboard(); break;
    case 4: SetupPromptForSave(); break;
    case 6: SetupPromptSaveConfirm(); break;
    case 8:
        FEDatabase->CurrentUserProfiles[0]->SetProfileName(m_FileName,true);
        MemoryCard::GetInstance()->Save(m_FileName);
        break;
    case 9: ShowOK(FE_TEXT_ALIAS_LIMIT,MCP_DismissMe); break;
    case 10:
        cFEng::Get()->SendPackageNotification(FE_KEY_SAVE_INT,GetPackageName(),0);
        ShowOK(GetAutoSaveWarning(),MCP_AutoSaveWarning);
        break;
    case 11: ShowOK(GetAutoSaveWarning2(),MCP_AutoSaveWarning2); break;
    case 12: MemoryCard::GetInstance()->SetAutoSaveEnabled(false); break;
    default: break;
    }
}


void UIMemcardBase::ShowMessage(MemoryCardMessage* message)
{
    ShowMessage(message->mMsg,message->mnOptions,message->mOptions[0],message->mOptions[1],message->mOptions[2]);
    MemoryCard::GetInstance()->ReleasePendingMessage();
}


void UIMemcardBase::HandleAutoSaveOverwriteMessage()
{
    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    MemoryCard::GetInstance()->EndAutoSave();
    gMemcardSetup.mPreviousCommand=gMemcardSetup.mOp&FE_CARD_COMMAND_MASK;
    gMemcardSetup.mOp=(gMemcardSetup.mOp&FE_CARD_SAVE_MASK)|MCO_Save;
    MemoryCard::GetInstance()->ShowMessages(true);
    DoSaveFlow(12);
}


void UIMemcardBase::HandleAutoSaveError()
{
    MemoryCard* card=MemoryCard::GetInstance();
    if(!card->IsCheckingCardForAutoSave() && !card->IsCheckingCardForOverwrite()) {
        unsigned int operation=gMemcardSetup.mOp;
        if((operation&FE_CARD_COMMAND_MASK)!=MCO_AutoSave) operation=(operation&FE_CARD_MODAL_MASK)|1;
        gMemcardSetup.mPreviousCommand=operation&FE_CARD_COMMAND_MASK;
        gMemcardSetup.mOp=(operation&FE_CARD_SAVE_MASK)|MCO_Save;
    }
    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    card=MemoryCard::GetInstance();
    if(!card->IsCheckingCardForAutoSave() && !card->IsCheckingCardForOverwrite() && !card->WasCardRemovedWithAutoSaveEnabled()) {
        card->SetRetryAutoSave(true);
        ShowMessage(MemoryCard::GetInstance()->GetPendingMessage());
    } else {
        card->ReleasePendingMessage();
        ShowYesNo(MemoryCard::GetInstance()->WasCardRemovedWithAutoSaveEnabled() ? FE_TEXT_MEMORY_CARD_REMOVED : FE_TEXT_MISSING_MEMORY_CARD,MCP_ConfirmAutoSave);
        MemoryCard::GetInstance()->SetCardRemovedWithAutoSaveEnabled(false);
    }
    MemoryCard::GetInstance()->EndAutoSave();
}


void UIMemcardBase::NotificationMessage(unsigned int message,FEObject* object,unsigned int parameter,unsigned int control)
{
    if(message!=FE_KEY_BUTTON_PRESSED_INT && MemoryCard::GetInstance()->GetOp()==MemoryCard::MO_NONE)
        UIMemcardKeyboard::NotificationMessage(message,object,parameter,control);
    switch(message) {
    case FE_KEY_INIT_COMPLETE_INT:
    case FE_MSG_PROFILE_OPERATION_COMPLETE_INT:
        InitComplete(); break;
    case FE_KEY_BUTTON_PRESSED_INT:
        m_bInButtonAnimation=false;
        gMemcardSetup.mLastController=parameter;
        HandleButtonPressed(message,object,parameter,control,false);
        break;
    case FE_MSG_BEGIN_BUTTON_ANIMATION:
        m_bInButtonAnimation=true;
        TranslateButton(object);
        break;
    case FE_MSG_MEMORY_CARD_CHECK_READY:
        SetScreenVisible(false,0);
        cFEng::Get()->QueuePackagePush("MC_List.fng",0,0,false);
        break;
    case FE_KEY_INPUT_NOTIFICATION_NATIVE:
        if(m_bDelayedFailed) {
            m_bDelayedFailed=false;
            cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        }
        break;
    case FE_KEY_CONFIRM_TEXT_ENTRY_NATIVE:
        bStrCpy(m_FileName,FEngGetEditedString());
        FEDatabase->CurrentUserProfiles[0]->SetProfileName(m_FileName,true);
        FEDatabase->DeallocBackupDB();
        FEDatabase->bProfileLoaded=true;
        DoSaveFlow(4);
        break;
    case FE_KEY_CANCEL_TEXT_ENTRY_NATIVE:
        if((gMemcardSetup.mOp&FE_CARD_COMMAND_MASK)==MCO_CreateNew && !FEDatabase->bProfileLoaded) DoSaveFlow(2);
        else if((gMemcardSetup.mOp&MCO_CreateNew) && FEDatabase->bProfileLoaded) DoSaveFlow(1);
        else {
            FEPrintf(m_pDisplayMsg,"");
            m_bDelayedFailed=true;
        }
        break;
    case FE_KEY_EXIT_COMPLETE_NATIVE: ExitComplete(); break;
    case FE_MSG_MEMORY_CARD_BUSY: SetupPromptCorruptProfile(); break;
    default: break;
    }
}



extern int IsMemcardEnabled;

void UIMemcardBase::InitCompleteDoList()
{
    m_Items.DeleteAllElements();
    HideAllButtons();
    m_ExpectingInput=false;
    MemoryCard::GetInstance()->RequestTask(MemoryCard::MO_List,0);
}


#pragma optimize("s", on)
void UIMemcardBase::InitComplete()
{
    for(;;) {
        if(!IsMemcardEnabled) {
            cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,GetPackageName(),FE_MSG_ALL_PLAYERS);
            return;
        }
        SetMessageBlurbText(const_cast<char*>(" "));
        m_pDisplayMsg->Flags|=FE_TEXT_NORMALIZE_NONBREAKING_SPACE_INT;
        if(gMemcardSetup.mOp&MCE_SendInitComplete) cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_SCREEN_RESPONSE,gMemcardSetup.mFromScreen,FE_MSG_ALL_PLAYERS);
        if((gMemcardSetup.mOp&MCE_RivalFlow) || ((gMemcardSetup.mOp&MCE_ChallengeSeries) && (gMemcardSetup.mOp&FE_CARD_COMMAND_MASK)==MCO_AutoSave))
            cFEng::Get()->SendPackageNotification(FEHashUpper("MEMCARD_ON"),GetPackageName(),0);
        switch(gMemcardSetup.mOp&FE_CARD_COMMAND_MASK) {
        case MCO_LoadList:
        case MCO_CarLotLoad:
            if(FEDatabase->bProfileLoaded && !(gMemcardSetup.mOp&MCE_Player2)) ShowYesNo(FE_TEXT_CONFIRM_LOAD_NEW_ALIAS,MCP_ConfirmDestoryLoad);
            else InitCompleteDoList();
            return;
        case MCO_BootList:
            if(MemoryCard::IsCardAvailable() && IsMemcardEnabled) InitCompleteDoList();
            else MemcardExit(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED);
            return;
        case MCO_DeleteList:
            HideAllButtons();
            m_ExpectingInput=false;
            InitCompleteDoList();
            return;
        case MCO_SaveCreate:
        case MCO_CreateNew:
            cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_STATUS_CHANGED_INT,0,FE_MSG_ALL_PLAYERS);
            return;
        case MCO_Save:
            bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
            DoSaveFlow(6);
            return;
        case MCO_CheckCard: MemoryCard::GetInstance()->CheckCard(0); return;
        case MCO_AutoSaveError:
            m_SimPausedForMemcard=true;
            HandleAutoSaveError();
            return;
        case MCO_EnableAutoSave:
            if(gMemcardSetup.mOp&MCE_Online) MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
            else {
                HideAllButtons();
                m_ExpectingInput=false;
                ShowYesNo(FE_TEXT_CONFIRM_ENABLE_AUTOSAVE,MCP_EnableAutoSave);
            }
            return;
        case MCO_AutoSave:
            if(FEDatabase->bProfileLoaded) {
                if(MemoryCard::GetInstance()->ShouldDoAutoSave(false)) {
                    const char* name=FEDatabase->CurrentUserProfiles[0]->GetProfileName();
                    FEPrintf(m_pDisplayMsg,GetLocalizedString(FE_TEXT_SAVING_DO_NOT_EXIT),name);
                    SetScreenVisible(true,0);
                    HideAllButtons();
                    m_ExpectingInput=false;
                    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
                    MemoryCard::GetInstance()->StartAutoSave(true);
                    return;
                }
                unsigned int operation=gMemcardSetup.mOp;
                gMemcardSetup.mOp=(operation&FE_CARD_SAVE_MASK)|MCO_Save;
                gMemcardSetup.mPreviousCommand=operation&FE_CARD_COMMAND_MASK;
            } else {
                unsigned int operation=gMemcardSetup.mOp;
                gMemcardSetup.mOp=(operation&FE_CARD_CREATE_NEW_MASK)|MCO_CreateNew;
                gMemcardSetup.mPreviousCommand=operation&FE_CARD_COMMAND_MASK;
            }
            continue;
        case MCO_AutoSaveOverwrite:
            m_SimPausedForMemcard=true;
            HandleAutoSaveOverwriteMessage();
            return;
        default: return;
        }
    }
}
#pragma optimize("", on)


void UIMemcardBase::HandleButtonPressed(unsigned int msg,FEObject* object,unsigned int param1,unsigned int param2,bool bPadBack)
{
    bool yes=object->NameHash==FE_KEY_BUTTON2 && !bPadBack;
    const int prompt=static_cast<int>(gMemcardSetup.mOp&FE_CARD_PROMPT_MASK);
    gMemcardSetup.mPreviousPrompt=prompt;
    gMemcardSetup.mOp&=FE_CARD_CLEAR_PROMPT_MASK;
    HideAllButtons();
    switch(prompt) {
    case MCP_Create:
        if(yes) {
            FEDatabase->AllocBackupDB(true);
            if(!(gMemcardSetup.mOp&FE_CARD_PROMPT_OPTIONS_OR_STABLE)) FEDatabase->DefaultProfile();
            if(gMemcardSetup.mOp&MCE_NewCareer) FEDatabase->GetCareerSettings()->StartNewCareer(false);
            if((gMemcardSetup.mOp&FE_CARD_COMMAND_MASK)==MCO_BootList) {
                gMemcardSetup.mPreviousCommand=MCO_BootList;
                gMemcardSetup.mOp=(gMemcardSetup.mOp&FE_CARD_CREATE_NEW_MASK)|MCO_CreateNew;
            }
            DoSaveFlow(10);
        } else {
            if(gMemcardSetup.mOp&MCE_NewCareer) FEDatabase->RestoreFromBackupDB();
            cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        }
        return;
    case MCP_DismissMe:
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    case MCP_ConfirmSave:
        if(yes) DoSaveFlow(12);
        else {
            if((gMemcardSetup.mOp&FE_CARD_COMMAND_MASK)==MCO_CreateNew) FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_RETURN_NATIVE,GetPackageName(),FE_MSG_ALL_PLAYERS);
        }
        return;
    case MCP_ConfirmDestoryCreate:
        if(yes) {
            FEDatabase->AllocBackupDB(true);
            if(!(gMemcardSetup.mOp&FE_CARD_PROMPT_OPTIONS_OR_STABLE)) FEDatabase->DefaultProfile();
            DoSaveFlow(10);
        } else {
            FEDatabase->RestoreFromBackupDB();
            MemcardExit(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED);
        }
        return;
    case MCP_ConfirmDestoryLoad:
        if(yes) InitCompleteDoList();
        else cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    case MCP_OK:
        cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    case MCP_AutoSaveWarning: DoSaveFlow(11); return;
    case MCP_AutoSaveWarning2:
        cFEng::Get()->SendPackageNotification(FE_KEY_SAVE_DONE,GetPackageName(),0);
        DoSaveFlow(3);
        return;
    case MCP_ConfirmAutoSave:
        if(yes) {
            MemoryCard::GetInstance()->SetRetryAutoSave(true);
            FEDatabase->GetGameplaySettings()->AutoSaveOn=true;
            gMemcardSetup.mPreviousCommand=gMemcardSetup.mOp&FE_CARD_COMMAND_MASK;
            gMemcardSetup.mOp=(gMemcardSetup.mOp&FE_CARD_AUTO_SAVE_MASK)|MCO_AutoSave;
            InitComplete();
        } else {
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        }
        return;
    case MCP_ConfirmAutoSaveEnableFailed:
        if((gMemcardSetup.mOp&FE_CARD_COMMAND_MASK)==MCO_EnableAutoSave && !(gMemcardSetup.mOp&MCE_Online))
            gMemcardSetup.mOp=(gMemcardSetup.mOp&FE_CARD_MODAL_MASK)|1;
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_COMPLETE_INT,0,FE_MSG_ALL_PLAYERS);
        cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,0,FE_MSG_ALL_PLAYERS);
        return;
    case MCP_EnableAutoSave:
        if(yes) MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
        else {
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_COMPLETE_INT,0,FE_MSG_ALL_PLAYERS);
            cFEng::Get()->SendGameNotification(FE_MSG_MEMORY_CARD_UPDATE,0,FE_MSG_ALL_PLAYERS);
        }
        return;
    case MCP_CorruptProfile:
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED,GetPackageName(),FE_MSG_ALL_PLAYERS);
        return;
    default:
        HideAllButtons();
        m_ExpectingInput=false;
        MemoryCardMessage* pending=MemoryCard::GetInstance()->GetPendingMessage();
        if(pending) ShowMessage(pending);
        return;
    }
}



void UIMemcardBase::ActivateChild() { MemoryCard::GetInstance()->SetMonitor(true); }


UIMemcardList::~UIMemcardList() {}


bool UIMemcardBase::AddItem(const char* pName,const char* pDate,int size,int flag)
{
    Item* item=::new (__FILE__,__LINE__) Item;
    bStrNCpy(item->m_Name,pName,31);
    item->m_Name[31]=0;
    bStrCpy(item->m_Data,pDate);
    item->m_Size=size;
    item->m_Flag=static_cast<MemCardFileFlag>(flag);
    m_Items.AddTail(item);
    return true;
}


FEMemWidget* UIMemcardList::AddItem(const char* pName,const char* pDate,int size,int flag)
{
    FEMemWidget* item=::new (__FILE__,__LINE__) FEMemWidget;
    item->m_Flag=static_cast<MemCardFileFlag>(flag);
    item->m_Size=size;
    item->AddData(pName,0);
    item->AddData(pDate,0);
    m_SaveGameList.AddData(item);
    m_SaveGameList.Enable(item);
    m_SaveGameList.Update(true);
    return item;
}



FEMemWidget::FEMemWidget() {}



FEMemWidget::~FEMemWidget() {}


void FEMemWidget::Act(const char* packageName,unsigned int message)
{
    UIMemcardBase* screen=MemoryCard::GetInstance()->GetScreen();
    screen->DoSelect(static_cast<ScrollerDatumNode*>(Strings.GetNode(0))->String);
}



const char* FEMemWidget::GetFileName()
{
    return static_cast<ScrollerDatumNode*>(Strings.GetNode(0))->String;
}


UIMemcardList::UIMemcardList(ScreenConstructorData* data)
    : MenuScreen(data),m_SaveGameList(GetPackageName(),"","Scrollbar",true,true,false,false)
{


    static unsigned int sOpName[2]={FE_TEXT_LOAD,FE_TEXT_DELETE_LOWER};
    m_Initialized=0;
    FEPrintf(GetPackageName(),FE_KEY_PLAYER_NAME,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    for(int i=1;i<=8;++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
        char objectName[32];
        FEngSNPrintf(objectName,32,"option_name_%d",i);
        slot->AddData(FEngLookupString(GetPackageName(),FEHashUpper(objectName)));
        FEngSNPrintf(objectName,32,"option_data_%d",i);
        slot->AddData(FEngLookupString(GetPackageName(),FEHashUpper(objectName)));
        FEngSNPrintf(objectName,32,"option_mouse_%d",i);
        slot->SetBacking(FEngLookupObject(GetPackageName(),FEHashUpper(objectName)));
        slot->Hide();
        m_SaveGameList.AddSlot(slot);
    }
    m_ListOp=gMemcardSetup.GetCommand()==MCO_DeleteList ? MCLO_Delete : MCLO_Load;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_CREATE_BUTTON,sOpName[m_ListOp]);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_TITLE_MASTER_LABEL_UINT,sOpName[m_ListOp]);
    m_SaveGameList.SetClickToSelectMode(true);
    m_SaveGameList.SetMouseDownMsg(FE_MSG_PAD_ACCEPT);
    m_SaveGameList.SetScrollRegionPC(FEngLookupObject(GetPackageName(),FE_KEY_ARRAY_SCROLL_REGION));
}



MenuScreen* CreateMemcardListFiles(ScreenConstructorData* data)
{
    UIMemcardList* screen=::new ("UIMemcardList",0) UIMemcardList(data);
    MemoryCard::GetInstance()->GetScreen()->m_pChild=screen;
    return screen;
}

void UIMemcardBase::SetStringCheckingCard()
{
    HideAllButtons();
    m_ExpectingInput=false;
}

void UIMemcardList::NotificationMessage(unsigned int message,FEObject* obj,unsigned int parameter,unsigned int param2)
{
    switch(message) {
    case FE_MSG_PAD_ACCEPT:
        gMemcardSetup.mLastController=parameter;
        if(!FEDatabase->IsSplitScreenMode()) {
            const int player=MemoryCard::GetInstance()->m_nPlayer;
            FEDatabase->SetPlayersJoystickPort(player,static_cast<signed char>(FEngMapJoyParamToJoyport(parameter)));
        }
        MemoryCard::GetInstance()->SetMonitor(false);
        break;
    case FE_KEY_INIT_COMPLETE:
        m_SaveGameList.SetSelected(m_SaveGameList.GetFirstSlot());
        m_SaveGameList.HighlightSelected();
        ++m_Initialized;
        if(MemoryCard::GetInstance()->m_bInBootSequence)
            FEngSetLanguageHash(GetPackageName(),FE_KEY_BUTTON2,text_hash_cancel);
        break;
    case FE_KEY_PAD_UP:
        gMemcardSetup.mLastController=parameter;
        m_SaveGameList.ScrollPrev();
        break;
    case FE_KEY_PAD_DOWN:
        gMemcardSetup.mLastController=parameter;
        m_SaveGameList.ScrollNext();
        break;
    case FE_KEY_PAD_BACK:
        cFEng::Get()->SendGameNotification(FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT,MemoryCard::GetInstance()->GetScreen()->GetPackageName(),FE_MSG_ALL_PLAYERS);
        gMemcardSetup.mLastController=parameter;
        break;
    case FE_MSG_MEMORY_CARD_LIST_RESPONSE_UINT:
        if(m_LastMsg==FE_MSG_PAD_ACCEPT)
            static_cast<FEMemWidget*>(m_SaveGameList.GetSelectedDatum())->Act(GetPackageName(),FE_MSG_PAD_ACCEPT);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        if(!m_Initialized) {
            m_Initialized=1;
            UIMemcardBase* screen=MemoryCard::GetInstance()->GetScreen();
            for(UIMemcardBase::Item* item=screen->m_Items.GetHead();item!=screen->m_Items.EndOfList();item=item->GetNext()) {
                const int prefix=bStrLen(MemoryCard::GetInstance()->m_pImp->GetPrefix());
                const char* name=item->m_Name+prefix;
                if(screen->IsProfile(name)) AddItem(name,item->m_Data,item->m_Size,item->m_Flag);
            }
            FEPackage* package=cFEng::Get()->FindPackage("MC_List.fng");
            if(package) {
                FEObject* feObject=package->FindObjectByHash(FE_KEY_SCREEN_ANIMATION_TARGET);
                if(feObject) {
                    FEScript* script=feObject->FindScript(FE_KEY_CALL);
                    if(script) {
                        feObject->SetScript(script,false);
                        script->CurTime=0;
                    }
                }
            }
        }
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        m_SaveGameList.UpdateMousePC();
        break;
    default: break;
    }
    m_LastMsg=message;
}

void UIMemcardBase::ExitComplete()
{
    gMemcardSetup.SendTermMessage(gMemcardSetup.mLastMessage);
    if(FEDatabase->IsCareerManagerMode() && TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) {
        FEDatabase->ResetGameMode();
        const unsigned int operation=gMemcardSetup.mOp;
        const unsigned int prompt=gMemcardSetup.mPreviousPrompt;
        if(!FEDatabase->bProfileLoaded ||
           ((operation&FE_CARD_COMMAND_MASK)==MCO_LoadList && gMemcardSetup.mLastMessage==FE_KEY_MEMORY_CARD_OPERATION_CANCELLED_UINT) ||
           prompt==MCP_Create_UINT || prompt==MCP_DismissMe_UINT || prompt==MCP_ConfirmDestoryCreate_UINT) {
            gMemcardSetup.mOp=(operation&FE_CARD_MODAL_MASK_UINT)|1u;
            FEDatabase->RestoreFromBackupDB();
            FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        } else {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if(career->HasCareerStarted()) career->ResumeCareer();
            else career->StartNewCareer(true);
        }
    }
    if(gMemcardSetup.mOp&MCE_RivalFlow_UINT) {
        uiRepSheetRivalFlow::Get()->Next();
    } else if(gMemcardSetup.mOp&MCE_ChallengeSeries_UINT) {
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) {
            cFEng::Get()->QueuePackagePop(1);
            if(FEDatabase->bProfileLoaded) {
                FEDatabase->ResetGameMode();
                FEDatabase->SetGameMode(eFE_GAME_MODE_CHALLENGE);
                cFEng::Get()->QueuePackageSwitch(gMemcardSetup.mToScreen,0,0,false);
            }
        } else new EQuitToFE(GARAGETYPE_MAIN_FE,0);
    } else {
        switch(gMemcardSetup.mOp&FE_CARD_METHOD_MASK) {
        case 3:
            cFEng::Get()->QueuePackagePop(1);
            cFEng::Get()->QueuePackageSwitch(gMemcardSetup.mToScreen,MemoryCard::GetInstance()->m_nPlayer,0,false);
            break;
        case 2:
            cFEng::Get()->QueuePackageSwitch(gMemcardSetup.mToScreen,MemoryCard::GetInstance()->m_nPlayer,0,false);
            break;
        case 1:
            if(m_SimPausedForMemcard) {
                m_SimPausedForMemcard=false;
                cFEng::Get()->QueuePackagePop(cFEng::Get()->IsPackagePushed("SMS_Mailboxes.fng") ? 1 : 0);
            } else cFEng::Get()->QueuePackagePop(1);
            break;
        default: break;
        }
    }
    if(m_SimPausedForMemcard) m_SimPausedForMemcard=false;
    const eSndAudioMode audioMode=g_pEAXSound->SetAudioModeFromMemoryCard(
        static_cast<eSndAudioMode>(FEDatabase->GetAudioSettings()->AudioMode));
    FEDatabase->GetAudioSettings()->AudioMode=static_cast<int>(audioMode);
    g_pEAXSound->UpdateVolumes(FEDatabase->GetAudioSettings(),-1.0f);
    InitializeEATrax(true);
    FEPackage* package=cFEng::Get()->FindPackage(gMemcardSetup.mMemScreen);
    if(package && package->GetParentPackage()) package->GetParentPackage()->SetInputEnabled(true);
    gMemcardSetup.Complete(gMemcardSetup.mLastMessage);
    if(MemoryCard::GetInstance()->m_bInBootSequence) {
        BootFlowManager::Get()->ChangeToNextBootFlowScreen(FE_MSG_ALL_PLAYERS);
        MemoryCard::GetInstance()->EndBootSequence();
    }
    FEngEnqueueGameMessage(cFEng::Get(), FE_KEY_MEMORY_CARD_OPERATION_COMPLETE,0,0);
    MemoryCard::GetInstance()->SetMemcardScreenShowing(false);
    if(MemoryCard::GetInstance()->monitoringEnabled_) MemoryCard::GetInstance()->SetMonitor(false);
}
