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

int FEngMapJoyParamToJoyport(int);
void InitializeEATrax(bool);

// Original CPP-owned FEMemWidget. Native full size36: ScrollerDatum24 +3words.
// Constructor declaration names the complete native base/vptr inline boundary;
// it adds no recovered authored-body credit.
class FEMemWidget : public ScrollerDatum
{
public:
    FEMemWidget();
    ~FEMemWidget() ;
    void Act(const char*,unsigned int);
    bool IsCorrupt();
    int GetSize() const;
    const char* GetFileName();
    MemCardFileFlag m_Flag;
    int m_Size;
    UIMemcardList* m_pParent;
};

char* GetLocalizedString(unsigned int);
void GetLocalizedString(char*,unsigned int,unsigned int);
static unsigned int gButtonIDs[3]={0xB8A7C6CC,0xB8A7C6CD,0xB8A7C6CE};
static unsigned int gButtonTextIDs[3]={0xF9363F30,0xFB8B67D1,0xFDE09072};

// PC 005273D0.
UIMemcardKeyboard::UIMemcardKeyboard(ScreenConstructorData* sd) : MenuScreen(sd)
{
    m_pDisplayMsg=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),0x1E2640FA));
    m_pDisplayMsgShadow=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),FEHashUpper("message_blurb_shadow")));
    m_pTitleMaster=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),0x426C7B4D));
    m_pOK=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),0xB8A7C6CCu));
    m_pCancel=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),0xB8A7C6CDu));
}

// PC 00527510.
void UIMemcardKeyboard::ShowKeyboard()
{
    FEngSetInvisible(m_pDisplayMsg);
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x6042A783), 0x001CA7C0, true);
    FEngBeginTextInput(0x8F095FD5,6,GetLocalizedString(0x70513BD4),GetLocalizedString(0x0D48D95F),7);
    FEDatabase->GetFEKeyboardSettings()->Mode=5;
}

// PC 005275B0.
void UIMemcardKeyboard::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    if(message==0x0C407210) {
        cFEng::Get()->SendGameNotification(0xDA5B8712,GetPackageName(),0xFF);
        return;
    }
    if(message==0xC9D30688 || message==0xDA5B8712) {
        FEngSetVisible(m_pDisplayMsg);
        FEngApplyScript(FEngLookupObject(GetPackageName(), 0x6042A783), 0x0016A259, true);
    }
}

// PC 005437A0.
void UIMemcardKeyboard::Setup()
{
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0xB8A7C6CCu), 0x5B0D9106, true);
    FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0xB8A7C6CDu), 0x5B0D9106, true);
    FEngSetVisible(GetPackageName(),0xB8A7C6CCu);
    FEngSetVisible(GetPackageName(),0xB8A7C6CDu);
    FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
}

// PC 0054F905.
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

// PC 0054F7D0.
UIMemcardBase::~UIMemcardBase()
{
    m_pDisplayMsg=0;
    MemoryCard::GetInstance()->FEngLinkObjects(0);
    if(gMemcardSetup.mOp&0x1000) gMemcardSetup.Complete(gMemcardSetup.mLastMessage);
    // The original bTList<Item> member destructor performs the observed unlink/delete loop.

}

// PC 00519400.
void UIMemcardBase::Abort()
{
    cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
}

// PC 00519420.
bool UIMemcardBase::IsProfile(const char* name)
{
    if(bStrLen(name)>=8) return false;
    if (bStrChr(name,' ') == 0) return true;
    return false;
}

// PC 00519450.
eMenuSoundTriggers UIMemcardBase::NotifySoundMessage(unsigned int message,eMenuSoundTriggers trigger)
{
    if(!m_bAnyButtonVisible && (message==0x48122792 || message==0x4AC5E165)) return static_cast<eMenuSoundTriggers>(-1);
    return trigger;
}

// PC 00519480.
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
            text->Flags|=0x00400002;
        }
    } else FEPrintf(text,"$JOY_EVENT_FENG_SELECT$ %s",GetLocalizedString(text->GetLabelHash()));
}

// PC 00519510.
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
                text->Flags|=0x00400002u;
            }
        }
    }
}

// PC 00519550.
void UIMemcardBase::SetScreenVisible(bool visible,int)
{
    if(m_bVisible==visible) return;
    m_bVisible=visible;
    cFEng::Get()->SendPackageNotification(visible ? 0xC0F2AE7C : 0x4F3559B5,GetPackageName(),0);
    if(visible) cFEng::Get()->SendPackageNotification(FEHashUpper("INITIALIZE_SCREEN"),GetPackageName(),0);
    MemoryCard::GetInstance()->SetMemcardScreenInitialized(m_bVisible);
}

// PC 005195D0.
void UIMemcardBase::TranslateButton(FEObject* object)
{
    if(object->Flags&1) return;
    if(object->NameHash==0xB8A7C6CCu) MemoryCard::GetInstance()->MessageDone(RealmcIface::CHOICE_OPTION1);
    else if(object->NameHash==0xB8A7C6CDu) MemoryCard::GetInstance()->MessageDone(m_nMsgOptions==1 ? RealmcIface::CHOICE_OPTION1 : RealmcIface::CHOICE_OPTION2);
    else if(object->NameHash==0xB8A7C6CEu) MemoryCard::GetInstance()->MessageDone(RealmcIface::CHOICE_OPTION3);
    m_ExpectingInput=false;
}

// PC 00519670.
void UIMemcardBase::FindScreenSize(const wchar_t* message)
{
    FEngFont* font=FindFont(0x545570C6);
    float length=static_cast<float>(bStrLen(reinterpret_cast<const unsigned short*>(message)));
    float size=static_cast<float>(font->GetHeight())*length;
    unsigned int event=size<2200.0f ? 0x79B0C1C7 : size<4400.0f ? 0xA13ADCAF : 0x792BC959;
    cFEng::Get()->SendPackageNotification(event,GetPackageName(),0);
}

// PC 00519710.
unsigned int UIMemcardBase::GetAutoSaveWarning()
{
    return 0xB01BE5DD;
}

// PC 00519720.
unsigned int UIMemcardBase::GetAutoSaveWarning2()
{
    return 0xB380362F;
}

// PC 00527670.
int UIMemcardBase::BuildDeleteList(const char* name,const char** list)
{
    char prefix[32];
    bStrCpy(prefix,name);
    int length=bStrLen(prefix);
    prefix[length]=' ';
    prefix[++length]=0;
    int count=0;
    for(Item* item=m_Items.GetHead();item!=m_Items.EndOfList();item=item->GetNext()) {
        if(bStrNCmp(item->m_Name,prefix,length)==0) {
            *list++=item->m_Name;
            ++count;
        }
    }
    return count;
}

// PC 00527700.
UIMemcardBase::Item* UIMemcardBase::FindItem(const char* name)
{
    for(Item* item=m_Items.GetHead();item!=m_Items.EndOfList();item=item->GetNext())
        if(bStrCmp(item->m_Name,name)==0) return item;
    return 0;
}

// PC 00527740.
void UIMemcardBase::SetMessageBlurbText(short* text)
{
    FEString* message=m_pDisplayMsg;
    if(text && message) {
        message->SetString(text);
        message->Flags|=0x00400002u;
    }
    FEString* shadow=m_pDisplayMsgShadow;
    if(shadow && text) {
        shadow->SetString(text);
        shadow->Flags|=0x00400002u;
    }
    FindScreenSize(reinterpret_cast<const wchar_t*>(text));
}

// PC 00527790.
void UIMemcardBase::SetMessageBlurbText(char* text)
{
    FEPrintf(m_pDisplayMsg,text);
    if(m_pDisplayMsgShadow) FEPrintf(m_pDisplayMsgShadow,text);
    unsigned short wide[1024];
    bStrCpy(wide,text);
    FindScreenSize(reinterpret_cast<const wchar_t*>(wide));
}

// PC 005277F0.
void UIMemcardBase::SetMessageBlurbText(unsigned int hash)
{
    FEngSetLanguageHash(m_pDisplayMsg,hash);
    if(m_pDisplayMsgShadow) FEngSetLanguageHash(m_pDisplayMsgShadow,hash);
    unsigned short wide[1024];
    bStrCpy(wide,GetLocalizedString(hash));
    FindScreenSize(reinterpret_cast<const wchar_t*>(wide));
}

// PC 00527890.
// Definition compiled in pc/src/FrontendAliasDefinitions.cpp with its isolated alias mode.


// PC 00543920.
void UIMemcardBase::ShowButton(int index,bool show,short* text)
{
    if(show) {
        m_bAnyButtonVisible=true;
        if(text) {
            FEString* button=static_cast<FEString*>(FEngResolvePackageObject(GetPackageName(),gButtonTextIDs[index]));
            if(button) {
                button->SetString(text);
                button->Flags|=0x00400002u;
            }
        }
        FEngEnableButton(GetPackageName(),gButtonIDs[index]);
        FEngSetVisible(GetPackageName(),gButtonIDs[index]);
        FEngSetVisible(GetPackageName(),gButtonTextIDs[index]);
        FEngApplyScript(GetPackageName(),0x57689FDD,0xDE6EFF34,true);
    } else {
        FEngDisableButton(GetPackageName(),gButtonIDs[index]);
        FEngSetInvisible(GetPackageName(),gButtonIDs[index]);
        FEngSetInvisible(GetPackageName(),gButtonTextIDs[index]);
    }
}

// PC 00543AF0.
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
    gMemcardSetup.mPreviousPrompt=gMemcardSetup.mOp&0x0F000000;
    gMemcardSetup.mOp&=0xF0FFFFFF;

}

// PC 00543BE0.
void UIMemcardBase::ShowOK(unsigned int language_main,unsigned int flag)
{
    SetMessageBlurbText(language_main);
    gMemcardSetup.mOp|=flag&0x0F000000;
    ShowButton(0,false,0);
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x417B2601);
    FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
    ShowButton(2,false,0);
    m_ExpectingInput=true;
    SetScreenVisible(true,1);
}

// PC 00543CC0.
void UIMemcardBase::ShowYesNo(unsigned int language_main,unsigned int flag)
{
    SetMessageBlurbText(language_main);
    gMemcardSetup.mOp|=flag&0x0F000000;
    ShowButton(0,true,0);
    FEngSetLanguageHash(GetPackageName(),0xF9363F30u,0x417B25E4);
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x70E01038);
    FEngSetCurrentButton(GetPackageName(),0xB8A7C6CCu);
    ShowButton(2,false,0);
    m_ExpectingInput=true;
    SetScreenVisible(true,2);
}

// PC 00543DB0.
void UIMemcardBase::SetIcon(unsigned int icon)
{
    FEngAssignTextureHash(GetPackageName(),0x0D4F4069,icon);
    FEngAssignTextureHash(GetPackageName(),0xFAC88427,icon);
}

// PC 00543E40.
void UIMemcardBase::SetupPromptBootloadOK()
{
    ShowOK(0x253FF67A,0x07000000);
    char format[512],message[512];
    GetLocalizedString(format,512,0x253FF67A);
    bSPrintf(message,format,m_FileName);
    SetMessageBlurbText(message);
}

// PC 00543EA0.
void UIMemcardBase::SetupPromptNoProfileFound()
{
    ShowOK(0xBA373453,0x03000000);
}

// PC 00543EB0.
void UIMemcardBase::SetupPromptSaveConfirm()
{
    char* format;
    if(gMemcardSetup.mOp&0x8000) format=GetLocalizedString(0x391A0AAC);
    else {
        unsigned int hash;
        if(gMemcardSetup.mOp&0x40000) hash=0xB0AF33A5;
        else hash=(gMemcardSetup.mOp&0x200000) ? 0xD80818F8 : 0x39B3CCBA;
        format=GetLocalizedString(hash);
    }
    ShowYesNo(0x39B3CCBA,0x04000000);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}

// PC 00543F30.
void UIMemcardBase::SetupAutoSaveOverwritePrompt()
{
    char* format=GetLocalizedString(0xBA7A8C09);
    ShowYesNo(0xBA7A8C09,0x02000000);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}

// PC 00543F90.
void UIMemcardBase::SetupAutoSaveConfirmPrompt()
{
    gMemcardSetup.mOp|=0x0A000000;
    SetMessageBlurbText(GetLocalizedString(0xA0B434A2));
    FEngEnableButton(GetPackageName(),0xB8A7C6CCu);
    FEngSetVisible(GetPackageName(),0xB8A7C6CCu);
    FEngSetVisible(GetPackageName(),0xF9363F30u);
    FEPrintf(GetPackageName(),static_cast<int>(0xF9363F30u),GetLocalizedString(0x417B25E4));
    FEngEnableButton(GetPackageName(),0xB8A7C6CDu);
    FEngSetVisible(GetPackageName(),0xB8A7C6CDu);
    FEngSetVisible(GetPackageName(),0xFB8B67D1u);
    FEPrintf(GetPackageName(),static_cast<int>(0xFB8B67D1u),GetLocalizedString(0x2B07A03D));
    FEngDisableButton(GetPackageName(),0xB8A7C6CEu);
    FEngSetInvisible(GetPackageName(),0xB8A7C6CEu);
    FEngSetInvisible(GetPackageName(),0xFDE09072u);
    FEngSetCurrentButton(GetPackageName(),0xB8A7C6CCu);
    const char* package=GetPackageName();
    unsigned int script=FEHashUpper("FORWARD");
    unsigned int object=FEHashUpper("HANDLER");
    FEngApplyScript(FEngResolvePackageObject(package, object), script, true);
    SetScreenVisible(true,2);
}

// PC 00544210.
void UIMemcardBase::SetupPromptForSave()
{
    ShowYesNo(0x83F4BB3E,0x04000000);
    char* format=GetLocalizedString((gMemcardSetup.mOp&0x200000) ? 0xD80818F8 : 0x83F4BB3E);
    char message[512];
    bSPrintf(message,format,m_FileName,m_FileName);
    SetMessageBlurbText(message);
}

// PC 00544270.
void UIMemcardBase::SetupPromptCorruptProfile()
{
    ShowOK(0xC5EC352D,0x0D000000);
    char* format=GetLocalizedString(0xC5EC352D);
    char message[512];
    bSPrintf(message,format,m_FileName);
    SetMessageBlurbText(message);
}

// PC 005442C0.
void UIMemcardBase::SetupPromptAutoSaveEnableFailedNoCard()
{
    ShowOK(0x9E85BBA8,0x0B000000);
}

// PC 005442D0.
void UIMemcardBase::Setup()
{
    FEngSetLanguageHash(GetPackageName(),0x42ADB44C,0x774E4F02);
    MemoryCard::GetInstance()->FEngLinkObjects(this);
    SetIcon(0x6948E2B3);
}

// PC 00544310.
void UIMemcardBase::ShowKeyboard()
{
    ShowButton(1,true,0);
    FEngSetLanguageHash(GetPackageName(),0xFB8B67D1u,0x4F876B6F);
    FEngSetCurrentButton(GetPackageName(),0xB8A7C6CDu);
    ShowButton(0,false,0);
    ShowButton(2,false,0);
    UIMemcardKeyboard::ShowKeyboard();
}

// PC 0054F970.
void UIMemcardBase::EmptyFileList()
{
    m_Items.DeleteAllElements();
}

// PC 0054F9A0.
void UIMemcardBase::HideAllButtons()
{
    m_bAnyButtonVisible=false;
    for(int i=0;i<3;++i) ShowButton(i,false,0);
    FEngSetScript(GetPackageName(),0x07F9DCA9,0x0016A259,true);
}

// PC 0054FA70.
void UIMemcardBase::SetMessage(short* text)
{
    if(!text) {
        SetMessageBlurbText(const_cast<char*>(""));
        HideAllButtons();
    } else {
        SetMessageBlurbText(text);
        m_pDisplayMsg->Flags|=2;
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x47FF4E7C), 0xE18DA018, true);
    }
}

// PC 0054FB00.
void UIMemcardBase::ShowMessage(const wchar_t* message,unsigned int count,const wchar_t* first,const wchar_t* second,const wchar_t* third)
{
    PopChild();
    HideAllButtons();
    SetMessage(reinterpret_cast<short*>(const_cast<wchar_t*>(message)));
    switch(count) {
    case 1: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(first)),0,0); break;
    case 2: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(first)),reinterpret_cast<short*>(const_cast<wchar_t*>(second)),0); break;
    case 3: SetButtonText(reinterpret_cast<short*>(const_cast<wchar_t*>(first)),reinterpret_cast<short*>(const_cast<wchar_t*>(second)),reinterpret_cast<short*>(const_cast<wchar_t*>(third))); break;
    default: MemoryCard::GetInstance()->SetWaitingForResponse(false); break;
    }
    SetScreenVisible(true,static_cast<int>(count));
}


// R18 continuation: complete named flow/callback bodies.
// PC 00544370.
void UIMemcardBase::DoSaveFlow(int flow)
{
    if(flow) m_Flow=flow;
    else if(!FEDatabase->CurrentUserProfiles[0]->IsProfileNamed()) m_Flow=2;
    switch(m_Flow) {
    case 1: ShowYesNo(0x7209349F,0x05000000); break;
    case 2: {
        unsigned int message;
        if(gMemcardSetup.mOp&0x80000) message=0xBADD522C;
        else if(gMemcardSetup.mOp&0x10000) message=0x93C25B3D;
        else message=(gMemcardSetup.mOp&0x8000) ? 0xF8448956 : 0xBE97590F;
        ShowYesNo(message,0x01000000);
        break;
    }
    case 3: ShowKeyboard(); break;
    case 4: SetupPromptForSave(); break;
    case 6: SetupPromptSaveConfirm(); break;
    case 8:
        FEDatabase->CurrentUserProfiles[0]->SetProfileName(m_FileName,true);
        MemoryCard::GetInstance()->Save(m_FileName);
        break;
    case 9: ShowOK(0xD9783C57,0x03000000); break;
    case 10:
        cFEng::Get()->SendPackageNotification(0x001C8ACE,GetPackageName(),0);
        ShowOK(GetAutoSaveWarning(),0x08000000);
        break;
    case 11: ShowOK(GetAutoSaveWarning2(),0x09000000); break;
    case 12: MemoryCard::GetInstance()->SetAutoSaveEnabled(false); break;
    default: break;
    }
}

// PC 00559E40.
void UIMemcardBase::ShowMessage(MemoryCardMessage* message)
{
    ShowMessage(message->mMsg,message->mnOptions,message->mOptions[0],message->mOptions[1],message->mOptions[2]);
    MemoryCard::GetInstance()->ReleasePendingMessage();
}

// PC 00544510.
void UIMemcardBase::HandleAutoSaveOverwriteMessage()
{
    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    MemoryCard::GetInstance()->EndAutoSave();
    gMemcardSetup.mPreviousCommand=gMemcardSetup.mOp&0xF0;
    gMemcardSetup.mOp=(gMemcardSetup.mOp&0xFFFFFF5F)|0x50;
    MemoryCard::GetInstance()->ShowMessages(true);
    DoSaveFlow(12);
}

// PC 00559E90.
void UIMemcardBase::HandleAutoSaveError()
{
    MemoryCard* card=MemoryCard::GetInstance();
    if(!card->IsCheckingCardForAutoSave() && !card->IsCheckingCardForOverwrite()) {
        unsigned int operation=gMemcardSetup.mOp;
        if((operation&0xF0)!=0xB0) operation=(operation&0xFFFFFFF1)|1;
        gMemcardSetup.mPreviousCommand=operation&0xF0;
        gMemcardSetup.mOp=(operation&0xFFFFFF5F)|0x50;
    }
    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
    card=MemoryCard::GetInstance();
    if(!card->IsCheckingCardForAutoSave() && !card->IsCheckingCardForOverwrite() && !card->WasCardRemovedWithAutoSaveEnabled()) {
        card->SetRetryAutoSave(true);
        ShowMessage(MemoryCard::GetInstance()->GetPendingMessage());
    } else {
        card->ReleasePendingMessage();
        ShowYesNo(MemoryCard::GetInstance()->WasCardRemovedWithAutoSaveEnabled() ? 0xA0B43E9F : 0xF1F3B4BA,0x0A000000);
        MemoryCard::GetInstance()->SetCardRemovedWithAutoSaveEnabled(false);
    }
    MemoryCard::GetInstance()->EndAutoSave();
}

// PC 00564070.
void UIMemcardBase::NotificationMessage(unsigned int message,FEObject* object,unsigned int parameter,unsigned int control)
{
    if(message!=0x0C407210 && MemoryCard::GetInstance()->GetOp()==MemoryCard::MO_NONE)
        UIMemcardKeyboard::NotificationMessage(message,object,parameter,control);
    switch(message) {
    case 0x35F8620B:
    case 0x3A2BE557:
        InitComplete(); break;
    case 0x0C407210:
        m_bInButtonAnimation=false;
        gMemcardSetup.mLastController=parameter;
        HandleButtonPressed(message,object,parameter,control,false);
        break;
    case 0xC502DF5D:
        m_bInButtonAnimation=true;
        TranslateButton(object);
        break;
    case 0x54B3AC6C:
        SetScreenVisible(false,0);
        cFEng::Get()->QueuePackagePush("MC_List.fng",0,0,false);
        break;
    case 0xC98356BA:
        if(m_bDelayedFailed) {
            m_bDelayedFailed=false;
            cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
        }
        break;
    case 0xDA5B8712:
        bStrCpy(m_FileName,FEngGetEditedString());
        FEDatabase->CurrentUserProfiles[0]->SetProfileName(m_FileName,true);
        FEDatabase->DeallocBackupDB();
        FEDatabase->bProfileLoaded=true;
        DoSaveFlow(4);
        break;
    case 0xC9D30688:
        if((gMemcardSetup.mOp&0xF0)==0x60 && !FEDatabase->bProfileLoaded) DoSaveFlow(2);
        else if((gMemcardSetup.mOp&0x60) && FEDatabase->bProfileLoaded) DoSaveFlow(1);
        else {
            FEPrintf(m_pDisplayMsg,"");
            m_bDelayedFailed=true;
        }
        break;
    case 0xE1FDE1D1: ExitComplete(); break;
    case 0xF35D144E: SetupPromptCorruptProfile(); break;
    default: break;
    }
}


// R18 control continuation.
extern int IsMemcardEnabled;
// PC 00559D60.
void UIMemcardBase::InitCompleteDoList()
{
    m_Items.DeleteAllElements();
    HideAllButtons();
    m_ExpectingInput=false;
    MemoryCard::GetInstance()->RequestTask(MemoryCard::MO_List,0);
}

// PC 00562C30.
#pragma optimize("s", on)
void UIMemcardBase::InitComplete()
{
    for(;;) {
        if(!IsMemcardEnabled) {
            cFEng::Get()->SendGameNotification(0x461A18EE,GetPackageName(),0xFF);
            return;
        }
        SetMessageBlurbText(const_cast<char*>(" "));
        m_pDisplayMsg->Flags|=0x80;
        if(gMemcardSetup.mOp&0x4000) cFEng::Get()->SendGameNotification(0x5AFE12F4,gMemcardSetup.mFromScreen,0xFF);
        if((gMemcardSetup.mOp&0x400000) || ((gMemcardSetup.mOp&0x10000) && (gMemcardSetup.mOp&0xF0)==0xB0))
            cFEng::Get()->SendPackageNotification(FEHashUpper("MEMCARD_ON"),GetPackageName(),0);
        switch(gMemcardSetup.mOp&0xF0) {
        case 0x10:
        case 0x70:
            if(FEDatabase->bProfileLoaded && !(gMemcardSetup.mOp&0x20000)) ShowYesNo(0x87C7577E,0x06000000);
            else InitCompleteDoList();
            return;
        case 0x20:
            if(MemoryCard::IsCardAvailable() && IsMemcardEnabled) InitCompleteDoList();
            else MemcardExit(0x8867412D);
            return;
        case 0x30:
            HideAllButtons();
            m_ExpectingInput=false;
            InitCompleteDoList();
            return;
        case 0x40:
        case 0x60:
            cFEng::Get()->SendGameNotification(0x5A051729,0,0xFF);
            return;
        case 0x50:
            bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
            DoSaveFlow(6);
            return;
        case 0x80: MemoryCard::GetInstance()->CheckCard(0); return;
        case 0x90:
            m_SimPausedForMemcard=true;
            HandleAutoSaveError();
            return;
        case 0xA0:
            if(gMemcardSetup.mOp&0x8000) MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
            else {
                HideAllButtons();
                m_ExpectingInput=false;
                ShowYesNo(0x750EB45C,0x0C000000);
            }
            return;
        case 0xB0:
            if(FEDatabase->bProfileLoaded) {
                if(MemoryCard::GetInstance()->ShouldDoAutoSave(false)) {
                    const char* name=FEDatabase->CurrentUserProfiles[0]->GetProfileName();
                    FEPrintf(m_pDisplayMsg,GetLocalizedString(0x50D23EBD),name);
                    SetScreenVisible(true,0);
                    HideAllButtons();
                    m_ExpectingInput=false;
                    bStrCpy(m_FileName,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
                    MemoryCard::GetInstance()->StartAutoSave(true);
                    return;
                }
                unsigned int operation=gMemcardSetup.mOp;
                gMemcardSetup.mOp=(operation&0xFFFFFF5F)|0x50;
                gMemcardSetup.mPreviousCommand=operation&0xF0;
            } else {
                unsigned int operation=gMemcardSetup.mOp;
                gMemcardSetup.mOp=(operation&0xFFFFFF6F)|0x60;
                gMemcardSetup.mPreviousCommand=operation&0xF0;
            }
            continue;
        case 0xD0:
            m_SimPausedForMemcard=true;
            HandleAutoSaveOverwriteMessage();
            return;
        default: return;
        }
    }
}
#pragma optimize("", on)

// PC 00563380.
void UIMemcardBase::HandleButtonPressed(unsigned int,FEObject* object,unsigned int,unsigned int,bool back)
{
    bool yes=object->NameHash==0xB8A7C6CDu && !back;
    const int prompt=static_cast<int>(gMemcardSetup.mOp&0x0F000000);
    gMemcardSetup.mPreviousPrompt=prompt;
    gMemcardSetup.mOp&=0xF0FFFFFF;
    HideAllButtons();
    switch(prompt) {
    case 0x01000000:
        if(yes) {
            FEDatabase->AllocBackupDB(true);
            if(!(gMemcardSetup.mOp&0x240000)) FEDatabase->DefaultProfile();
            if(gMemcardSetup.mOp&0x80000) FEDatabase->GetCareerSettings()->StartNewCareer(false);
            if((gMemcardSetup.mOp&0xF0)==0x20) {
                gMemcardSetup.mPreviousCommand=0x20;
                gMemcardSetup.mOp=(gMemcardSetup.mOp&0xFFFFFF6F)|0x60;
            }
            DoSaveFlow(10);
        } else {
            if(gMemcardSetup.mOp&0x80000) FEDatabase->RestoreFromBackupDB();
            cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
        }
        return;
    case 0x03000000:
        cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
        return;
    case 0x04000000:
        if(yes) DoSaveFlow(12);
        else {
            if((gMemcardSetup.mOp&0xF0)==0x60) FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(0xDC12AF2E,GetPackageName(),0xFF);
        }
        return;
    case 0x05000000:
        if(yes) {
            FEDatabase->AllocBackupDB(true);
            if(!(gMemcardSetup.mOp&0x240000)) FEDatabase->DefaultProfile();
            DoSaveFlow(10);
        } else {
            FEDatabase->RestoreFromBackupDB();
            MemcardExit(0x8867412D);
        }
        return;
    case 0x06000000:
        if(yes) InitCompleteDoList();
        else cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
        return;
    case 0x07000000:
        cFEng::Get()->SendGameNotification(0x461A18EE,GetPackageName(),0xFF);
        return;
    case 0x08000000: DoSaveFlow(11); return;
    case 0x09000000:
        cFEng::Get()->SendPackageNotification(0x40E73793,GetPackageName(),0);
        DoSaveFlow(3);
        return;
    case 0x0A000000:
        if(yes) {
            MemoryCard::GetInstance()->SetRetryAutoSave(true);
            FEDatabase->GetGameplaySettings()->AutoSaveOn=true;
            gMemcardSetup.mPreviousCommand=gMemcardSetup.mOp&0xF0;
            gMemcardSetup.mOp=(gMemcardSetup.mOp&0xFFFFFFBF)|0xB0;
            InitComplete();
        } else {
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
        }
        return;
    case 0x0B000000:
        if((gMemcardSetup.mOp&0xF0)==0xA0 && !(gMemcardSetup.mOp&0x8000))
            gMemcardSetup.mOp=(gMemcardSetup.mOp&0xFFFFFFF1)|1;
        cFEng::Get()->SendGameNotification(0x7E998E5E,0,0xFF);
        cFEng::Get()->SendGameNotification(0x461A18EE,0,0xFF);
        return;
    case 0x0C000000:
        if(yes) MemoryCard::GetInstance()->SetAutoSaveEnabled(true);
        else {
            FEDatabase->GetGameplaySettings()->AutoSaveOn=false;
            cFEng::Get()->SendGameNotification(0x7E998E5E,0,0xFF);
            cFEng::Get()->SendGameNotification(0x461A18EE,0,0xFF);
        }
        return;
    case 0x0D000000:
        cFEng::Get()->SendGameNotification(0x8867412D,GetPackageName(),0xFF);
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

// PC005438C0..00543917. Original Item allocation80; no default member writes.
bool UIMemcardBase::AddItem(const char* name,const char* data,int size,int flag)
{
    Item* item=::new (__FILE__,__LINE__) Item;
    bStrNCpy(item->m_Name,name,31);
    item->m_Name[31]=0;
    bStrCpy(item->m_Data,data);
    item->m_Size=size;
    item->m_Flag=static_cast<MemCardFileFlag>(flag);
    m_Items.AddTail(item);
    return true;
}

// PC00544A90..00544B07, whole original member including inherited inline ctor.
FEMemWidget* UIMemcardList::AddItem(const char* name,const char* data,int size,int flag)
{
    FEMemWidget* item=::new (__FILE__,__LINE__) FEMemWidget;
    item->m_Flag=static_cast<MemCardFileFlag>(flag);
    item->m_Size=size;
    item->AddData(name,0);
    item->AddData(data,0);
    m_SaveGameList.AddData(item);
    m_SaveGameList.Enable(item);
    m_SaveGameList.Update(true);
    return item;
}


// Native inlined implicit default construction0credit; no member initializers.
FEMemWidget::FEMemWidget() {}

// Original explicit destructor owns a PS2 CPP scope. Native543790 performs only
// its complete inherited ScrollerDatum cleanup; deleting adapter543770 adds0credit.
FEMemWidget::~FEMemWidget() {}

// Complete PC00527370..005273AF. Both formal arguments are unused.
void FEMemWidget::Act(const char*,unsigned int)
{
    UIMemcardBase* screen=MemoryCard::GetInstance()->GetScreen();
    screen->DoSelect(static_cast<ScrollerDatumNode*>(Strings.GetNode(0))->String);
}

// Complete PC005273B0..005273CA; the native empty-list null+12 result is retained
// by the same member expression. No synthetic empty-string/null guard is added.
const char* FEMemWidget::GetFileName()
{
    return static_cast<ScrollerDatumNode*>(Strings.GetNode(0))->String;
}

// PC005445B0..005449CB. Entire eight-slot construction and final region update.
UIMemcardList::UIMemcardList(ScreenConstructorData* data)
    : MenuScreen(data),m_SaveGameList(GetPackageName(),"","Scrollbar",true,true,false,false)
{
    // Original local static declaration12:E901E0 proves both the name and
    // two-element unsigned array. PC8F3A24 and PS2611EE0 have these same words.
    static unsigned int sOpName[2]={0x841C21AFu,0xE85326E2u};
    m_Initialized=0;
    FEPrintf(GetPackageName(),0xEB406FECu,FEDatabase->CurrentUserProfiles[0]->GetProfileName());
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
    m_ListOp=gMemcardSetup.GetCommand()==0x30 ? MCLO_Delete : MCLO_Load;
    FEngSetLanguageHash(GetPackageName(),0x48D4FCAEu,sOpName[m_ListOp]);
    FEngSetLanguageHash(GetPackageName(),0x426C7B4Du,sOpName[m_ListOp]);
    m_SaveGameList.SetClickToSelectMode(true);
    m_SaveGameList.SetMouseDownMsg(0x406415E3u);
    m_SaveGameList.SetScrollRegionPC(FEngLookupObject(GetPackageName(),0xD276BA2Fu));
}

// Complete PC00544A30..00544A90. The original factory attaches the resulting
// child (including a null allocation result) to the current native screen.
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

void UIMemcardList::NotificationMessage(unsigned int message,FEObject*,unsigned int parameter,unsigned int)
{
    switch(message) {
    case 0x406415E3u:
        gMemcardSetup.mLastController=parameter;
        if(!FEDatabase->IsSplitScreenMode()) {
            const int player=MemoryCard::GetInstance()->m_nPlayer;
            FEDatabase->SetPlayersJoystickPort(player,static_cast<signed char>(FEngMapJoyParamToJoyport(parameter)));
        }
        MemoryCard::GetInstance()->SetMonitor(false);
        break;
    case 0x35F8620Bu:
        m_SaveGameList.SetSelected(m_SaveGameList.GetFirstSlot());
        m_SaveGameList.HighlightSelected();
        ++m_Initialized;
        if(MemoryCard::GetInstance()->m_bInBootSequence)
            FEngSetLanguageHash(GetPackageName(),0xB8A7C6CDu,0x1A294DADu);
        break;
    case 0x72619778u:
        gMemcardSetup.mLastController=parameter;
        m_SaveGameList.ScrollPrev();
        break;
    case 0x911C0A4Bu:
        gMemcardSetup.mLastController=parameter;
        m_SaveGameList.ScrollNext();
        break;
    case 0x911AB364u:
        cFEng::Get()->SendGameNotification(0x8867412Du,MemoryCard::GetInstance()->GetScreen()->GetPackageName(),0xFF);
        gMemcardSetup.mLastController=parameter;
        break;
    case 0xEB29392Au:
        if(m_LastMsg==0x406415E3u)
            static_cast<FEMemWidget*>(m_SaveGameList.GetSelectedDatum())->Act(GetPackageName(),0x406415E3u);
        break;
    case 0xC98356BAu:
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
                FEObject* object=package->FindObjectByHash(0x47FF4E7Cu);
                if(object) {
                    FEScript* script=object->FindScript(0x0013C37Bu);
                    if(script) {
                        object->SetScript(script,false);
                        script->CurTime=0;
                    }
                }
            }
        }
        break;
    case 0x9803F6E2u:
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
           ((operation&0xF0)==0x10 && gMemcardSetup.mLastMessage==0x8867412Du) ||
           prompt==0x01000000u || prompt==0x03000000u || prompt==0x05000000u) {
            gMemcardSetup.mOp=(operation&0xFFFFFFF1u)|1u;
            FEDatabase->RestoreFromBackupDB();
            FEDatabase->SetGameMode(eFE_GAME_MODE_CAREER_MANAGER);
        } else {
            CareerSettings* career=FEDatabase->GetCareerSettings();
            if(career->HasCareerStarted()) career->ResumeCareer();
            else career->StartNewCareer(true);
        }
    }
    if(gMemcardSetup.mOp&0x400000u) {
        uiRepSheetRivalFlow::Get()->Next();
    } else if(gMemcardSetup.mOp&0x10000u) {
        if(TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND) {
            cFEng::Get()->QueuePackagePop(1);
            if(FEDatabase->bProfileLoaded) {
                FEDatabase->ResetGameMode();
                FEDatabase->SetGameMode(eFE_GAME_MODE_CHALLENGE);
                cFEng::Get()->QueuePackageSwitch(gMemcardSetup.mToScreen,0,0,false);
            }
        } else new EQuitToFE(GARAGETYPE_MAIN_FE,0);
    } else {
        switch(gMemcardSetup.mOp&0xFu) {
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
        BootFlowManager::Get()->ChangeToNextBootFlowScreen(0xFF);
        MemoryCard::GetInstance()->EndBootSequence();
    }
    FEngEnqueueGameMessage(cFEng::Get(), 0x7E998E5Eu,0,0);
    MemoryCard::GetInstance()->SetMemcardScreenShowing(false);
    if(MemoryCard::GetInstance()->monitoringEnabled_) MemoryCard::GetInstance()->SetMonitor(false);
}
