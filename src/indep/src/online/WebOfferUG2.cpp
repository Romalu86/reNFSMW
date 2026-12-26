#include "../Identifiers/AsciiCodes.hpp"
#include "../Identifiers/Menus.hpp"
#include "../Identifiers/Network.hpp"
#include "WebOfferUG2.hpp"
#include "LobbyCore.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "../frontend/fenginterfaces/FEngInterfaceFEButtons.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../misc/BuildRegion.hpp"
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include "../frontend/FEngFont.hpp"
enum eLanguages;
eLanguages GetCurrentLanguage();
bool ConvertUTF8ToUCS2(unsigned short* ucs2_data,int ucs2_data_len,const unsigned char* utf8_data);
const char* OLGetProductName();
const char* OLGetPlatform();

#pragma bss_seg(push, ".bss$W70")
char CUIWebOfferStart::m_WebOfferScript[512];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X27")
char CUIWebOfferStart::m_NextPackageFail[32];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$X26")
char CUIWebOfferStart::m_NextPackageSuccess[32];
#pragma bss_seg(pop)

void CUIWebOfferStart::MakeURLScript(const char* url,int message,int title,int failureMessage,int button)
{
    char fallback[32];
    const int urlLength=static_cast<int>(std::strlen(url));
    if(urlLength==0) {
        std::strcpy(fallback,"http://1mdi71");
        url=fallback;
    }
    const char* format="%%{ CMD=http\nTIME=%d\nMESG=0x%x\nURL-GET=%s\nSUCCESS-GOTO=$http\nBTN1-GOTO=$exit=-1\n%%}\n%%{FAILURE CMD=alrt\nTITLE=0x%x\nMESG=0x%x\nBTN1=0x%x\nBTN1-GOTO=$exit=%d\n%%}";
    if(static_cast<int>(std::strlen(format))+36<512)
        bSPrintf(m_WebOfferScript,format,30,message,url,title,failureMessage,button,-1);
}

extern "C" const char* TagFieldFind(const char* record,const char* name);
extern "C" int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);

extern "C" void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind);

void ConfigureWebOfferForTOS()
{
    LobbyApiRefT* lobby=LobbyCore::Instance().GetLobbyApiRef();
    const void* config=lobby;
    if (config) config=LobbyApiInfoPtr(lobby,NET_TAG_CONFIGURATION);
    char TOSURLFromServerConfig[256];
    TOSURLFromServerConfig[0]=0;
    if (config)
        TagFieldGetString(TagFieldFind(static_cast<const char*>(config),"TOSAC_URL"),TOSURLFromServerConfig,255,"");
    CUIWebOfferStart::MakeURLScript(TOSURLFromServerConfig,FE_KEY_TEXT_DOWNLOADING_TERMS_CONDITIONS,0,
        static_cast<int>(FE_KEY_TEXT_TERMS_DOWNLOAD_FAILED_UINT),text_hash_ok_INT);
}

enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig; class feDialogScreen;
class DialogInterface {
private:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,va_list arg_list);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,bool dismissable,const char* fmt,va_list arg_list);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,bool dismissable,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,va_list arg_list);
public:
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowMessage(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOk(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,const char* fmt,...);
    static int ShowOkCancel(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int message_hash,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int cancel_message,unsigned int blurb_fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,const char* fmt,...);
    static int ShowOneButton(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button_text_hash,unsigned int button_pressed_message,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowTwoButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,const char* fmt,...);
    static int ShowThreeButtons(const char* from_pkg,const char* dlg_pkg,eDialogTitle title,unsigned int button1_text_hash,unsigned int button2_text_hash,unsigned int button3_text_hash,unsigned int button1_pressed_message,unsigned int button2_pressed_message,unsigned int button3_pressed_message,unsigned int cancel_message,eDialogFirstButtons first_button,unsigned int blurb_fmt,...);
    static int ShowDialog(feDialogConfig* conf);
    static void DismissDialog(int handle); static feDialogScreen* FindDialogBox(int handle);
    static bool SetButtonText(int ButtonNum,const char* pText,bool bTextIsUTF8);
    static void SetBlurbIsUTF8(); static void SetDismissedByAnotherDialogMsg(unsigned int Msg);
};

void CWebOfferUG2::DismissDialog()
{
    if (m_Dialog) { DialogInterface::DismissDialog(m_Dialog);m_Dialog=0; }
}

void CWebOfferUG2::StartHTTP(const WebOfferBusyT& BusyData)
{
    if (m_Dialog) DialogInterface::DismissDialog(m_Dialog);
    bool localized; const char* text=DecodeString(BusyData.strMessage,&localized);
    m_Dialog=DialogInterface::ShowOneButton(m_pOwner->GetPackageName(),"",dialog_alert,text_hash_cancel,FE_KEY_OFFER_FIRST_BUTTON,text);
    if (!localized) DialogInterface::SetBlurbIsUTF8();
}

CWebOffer::EProcessAction CWebOfferUG2::ProcessHTTP()
{
    EProcessAction action=m_PendingAction;m_PendingAction=eProcessAction_Nothing;return action;
}

CWebOffer::EProcessAction CWebOfferUG2::ProcessNews()
{
    EProcessAction action=m_PendingAction;m_PendingAction=eProcessAction_Nothing;return action;
}

void CWebOfferUG2::StartNews(const char* pNewsText, const WebOfferNewsT& NewsData)
{
    m_NewsData.pParentScreen=m_pOwner;
    m_NewsData.pNewsText=pNewsText;
    m_NewsData.WebOfferNews=NewsData;
    cFEng::Get()->QueuePackagePush("OL_News_and_Terms.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(&m_NewsData)),0,false);
}

void CWebOfferUG2::EndAlert()
{
    DialogInterface::DismissDialog(m_Dialog);m_Dialog=0;
}

void CWebOfferUG2::EndHTTP()
{
    DialogInterface::DismissDialog(m_Dialog);m_Dialog=0;
}

void CWebOfferUG2::EndNews()
{
    m_pOwner->NotificationMessage(FE_KEY_OFFER_CLOSE_NEWS,0,0,0);
}

extern "C" int WebOfferDestroy(WebOfferT* offer);

void CWebOfferUG2::Finished(int ResultCode)
{
    if (m_Dialog) {
        DialogInterface::DismissDialog(m_Dialog);
        m_Dialog=0;
    }
    if (m_pWebOfferAPI) {
        WebOfferDestroy(m_pWebOfferAPI);
        m_pWebOfferAPI=0;
    }
    m_pOwner->NotificationMessage(FE_KEY_OFFER_FINISHED,0,static_cast<unsigned int>(ResultCode),0);
}

void CWebOfferUG2::PopulateAlertDialog()
{
    if (!m_Dialog || !DialogInterface::FindDialogBox(m_Dialog)) return;
    const char* text[4]; bool localized[4]; int count=0;
    for (int i=0;i<4;++i) {
        if (m_AlertData.Button[i].strText[0]) { text[count]=DecodeString(m_AlertData.Button[i].strText,&localized[count]);++count; }
    }
    if (count>3) count=3;
    for (int i=0;i<count;++i) DialogInterface::SetButtonText(i,text[i],!localized[i]);
    m_bAlertDialogPopulated=true;
}

void CWebOfferUG2::StartAlert(const WebOfferAlertT& AlertData)
{
    m_bAlertDialogPopulated=false;
    m_AlertData=AlertData;
    unsigned int messages[4]; unsigned int count=0;
    if (m_Dialog) DialogInterface::DismissDialog(m_Dialog);
    for (unsigned int i=0;i<4;++i) if (AlertData.Button[i].strText[0]) { messages[count]=FE_KEY_OFFER_BUTTON_BASE|(count+1);++count; }
    bool localized; const char* text=DecodeString(AlertData.strMessage,&localized);
    switch(count) {
    case 0:m_Dialog=DialogInterface::ShowMessage(m_pOwner->GetPackageName(),"",dialog_alert,text);break;
    case 1:m_Dialog=DialogInterface::ShowOneButton(m_pOwner->GetPackageName(),"",dialog_alert,0,messages[0],text);break;
    case 2:m_Dialog=DialogInterface::ShowTwoButtons(m_pOwner->GetPackageName(),"",dialog_alert,0,0,messages[0],messages[1],messages[1],first_dialog_button1,text);break;
    case 3:m_Dialog=DialogInterface::ShowThreeButtons(m_pOwner->GetPackageName(),"",dialog_alert,0,0,0,messages[0],messages[1],messages[2],0,first_dialog_button1,text);break;
    }
    if (m_Dialog && !localized) DialogInterface::SetBlurbIsUTF8();
    PopulateAlertDialog();
}

CWebOffer::EProcessAction CWebOfferUG2::ProcessAlert()
{
    EProcessAction action=m_PendingAction;
    if (!m_bAlertDialogPopulated) PopulateAlertDialog();
    m_PendingAction=eProcessAction_Nothing;return action;
}

#include "../frontend/menuscreens/Common/feWidget.hpp"
#include "../feng/FEString.h"
CUIWebOfferScreen::CUIWebOfferScreen(ScreenConstructorData* sd) : MenuScreen(sd),m_NumButtons(0)
{

}

void CUIWebOfferScreen::InitialiseButtons(int num, SButtonInit* init, int first)
{
    m_NumButtons=static_cast<unsigned char>(num);
    if (first<0) first=num-1;
    char name[32];
    for (int i=0;i<3;++i) {
        bSPrintf(name,"Button%d",i+1);
        FEObject* button=FEngFindObject(GetPackageName(),FEHashUpper(name));
        FEngSetInvisible(button);FEngSetButtonState(GetPackageName(),button->NameHash,false);
        bSPrintf(name,"Button%d_Text",i+1);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FEHashUpper(name)));
    }
    if (num==1) {
        m_Buttons[0].Action=static_cast<CWebOffer::EProcessAction>(1);
        bSPrintf(name,"Button%d",1);m_Buttons[0].NameHash=FEHashUpper(name);
        FEngSetVisible(FEngFindObject(GetPackageName(),m_Buttons[0].NameHash));
        FEngSetButtonState(GetPackageName(),m_Buttons[0].NameHash,true);
        FEngSetScript(GetPackageName(),m_Buttons[0].NameHash,FE_KEY_HIGHLIGHT,true);
        bSPrintf(name,"Button%d_Text",1);
        FEString* text=FEngFindString(GetPackageName(),FEHashUpper(name));
        FEObject* object=FEngFindObject(GetPackageName(),FEHashUpper(name));
        text->SetStringFromUTF8(init[0].pButtonText);FEngSetVisible(object);
        FEngSetScript(GetPackageName(),FEHashUpper(name),FE_KEY_HIGHLIGHT,true);
        FEngSetCurrentButton(GetPackageName(),m_Buttons[0].NameHash);
        FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_OFFER_BUTTON_GROUP));
    } else if (num==2) {
        for (int i=0;i<2;++i) {
            m_Buttons[i].Action=static_cast<CWebOffer::EProcessAction>(i+1);
            bSPrintf(name,"Button%d",i+2);m_Buttons[i].NameHash=FEHashUpper(name);
            FEngSetVisible(FEngFindObject(GetPackageName(),m_Buttons[i].NameHash));
            FEngSetButtonState(GetPackageName(),m_Buttons[i].NameHash,true);
            if (first==i) FEngSetScript(GetPackageName(),m_Buttons[i].NameHash,FE_KEY_HIGHLIGHT,true);
            else FEngSetScript(GetPackageName(),m_Buttons[i].NameHash,FE_KEY_UNHIGHLIGHT,true);
            bSPrintf(name,"Button%d_Text",i+2);
            FEObject* object=FEngFindObject(GetPackageName(),FEHashUpper(name));
            FEString* text=FEngFindString(GetPackageName(),FEHashUpper(name));
            text->SetStringFromUTF8(init[i].pButtonText);FEngSetVisible(object);
            if (first==i) FEngSetScript(GetPackageName(),FEHashUpper(name),FE_KEY_HIGHLIGHT,true);
            else FEngSetScript(GetPackageName(),FEHashUpper(name),FE_KEY_UNHIGHLIGHT,true);
        }
        FEngSetCurrentButton(GetPackageName(),m_Buttons[first].NameHash);
    }
}

CWebOffer::EProcessAction CUIWebOfferScreen::TestButtonMessage(unsigned int msg, FEObject* object)
{
    CWebOffer::EProcessAction action=CWebOffer::eProcessAction_Nothing;
    if (msg==FE_KEY_BUTTON_PRESSED) {
        for (int i=0;i<m_NumButtons && action==CWebOffer::eProcessAction_Nothing;++i)
            if (object->NameHash==m_Buttons[i].NameHash) action=m_Buttons[i].Action;
    }
    return action;
}

CUIWebOfferNews::~CUIWebOfferNews()
{

}

void CUIWebOfferNews::NotificationMessage(unsigned int msg, FEObject* object, unsigned int param1, unsigned int param2)
{
    CWebOffer::EProcessAction action=TestButtonMessage(msg,object);
    if (action!=CWebOffer::eProcessAction_Nothing) {
        m_pOwner->NotificationMessage(FE_KEY_OFFER_SET_PENDING_ACTION,0,static_cast<unsigned int>(action),0);return;
    }
    m_TextScroller.HandleNotificationMessage(msg);
    switch(msg) {
    case FE_KEY_PAD_BACK:m_pOwner->NotificationMessage(FE_KEY_OFFER_SET_PENDING_ACTION,0,1,0);return;
    case FE_KEY_PAD_LTRIGGER:for (int i=0;i<10;++i) m_TextScroller.HandleNotificationMessage(FE_KEY_PAD_UP);return;
    case FE_KEY_OFFER_FINISHED:m_pOwner->NotificationMessage(FE_KEY_OFFER_SCREEN_CLOSED,0,0,0);cFEng::Get()->QueuePackagePop(1);return;
    case FE_KEY_PAD_RTRIGGER:for (int i=0;i<10;++i) m_TextScroller.HandleNotificationMessage(FE_KEY_PAD_DOWN);return;
    }

}

eMenuSoundTriggers CUIWebOfferNews::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    switch (msg) {
    case FE_KEY_SCROLL_DOWN_SOUND:
        if (m_TextScroller.GetNumVisibleLines()+m_TextScroller.GetTopLine()>=m_TextScroller.GetNumLines())
            return static_cast<eMenuSoundTriggers>(-1);
        break;
    case FE_KEY_SCROLL_UP_SOUND:
        if (m_TextScroller.GetTopLine()<=0) return static_cast<eMenuSoundTriggers>(-1);
        break;
    }
    return maybe;
}

CUIWebOfferNews::CUIWebOfferNews(ScreenConstructorData* data)
    :CUIWebOfferScreen(data),m_ScrollBar(GetPackageName(),"Scrollbar",true,false,false),m_TextScroller()
{
    CWebOfferUG2::SFEngNewsScreenData* news=reinterpret_cast<CWebOfferUG2::SFEngNewsScreenData*>(static_cast<std::uintptr_t>(data->Arg));
    const int language=static_cast<int>(GetCurrentLanguage());
    if(language!=2 && language!=13)
        for(char* character=news->WebOfferNews.strTitle;*character;++character)
            if(*character>='A' && *character<='Z') *character=static_cast<char>(*character|ASCII_LOWERCASE_BIT);
    m_pOwner=news->pParentScreen;
    m_pOwner->NotificationMessage(FE_KEY_OFFER_SCREEN_CLOSED,0,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
    SButtonInit buttons[2];
    int count=0;
    if(news->WebOfferNews.Button[0].strText[0]) buttons[count++].pButtonText=news->WebOfferNews.Button[0].strText;
    if(news->WebOfferNews.Button[1].strText[0]) buttons[count++].pButtonText=news->WebOfferNews.Button[1].strText;
    InitialiseButtons(count,buttons,0);
    FEngFindString(GetPackageName(),FEHashUpper("Header_text_shadow"))->SetStringFromUTF8(news->WebOfferNews.strTitle);
    FEngFindString(GetPackageName(),FEHashUpper("Header_text_inner"))->SetStringFromUTF8(news->WebOfferNews.strTitle);
    FEngSetScript(GetPackageName(),FEHashUpper("Help"),FE_KEY_HIDE,true);
    FEngSetScript(GetPackageName(),FE_KEY_OFFER_HELP_LEFT,FE_KEY_HIDE,true);
    FEngSetScript(GetPackageName(),FE_KEY_OFFER_HELP_RIGHT,FE_KEY_HIDE,true);
    FEString* rank=FEngFindString(GetPackageName(),FEHashUpper("RankMode_Type"));
    rank->string="";
    rank->Flags|=FE_STRING_FLAG_REFRESH_TEXT;
    FEString* line=FEngFindString(GetPackageName(),FEHashUpper("Scroll_Text_1"));
    FEngFont* font=FindFont(line->Handle);
    m_TextScroller.Initialise(this,static_cast<int>(line->MaxWidth),11,const_cast<char*>("Scroll_Text_%d"),font);
    m_TextScroller.UseScrollBar(&m_ScrollBar);
    if(news->pNewsText)
    {
        const int length=static_cast<int>(std::strlen(news->pNewsText))+1;
        if(length>0)
        {
            short* text=new short[length];
            ConvertUTF8ToUCS2(reinterpret_cast<unsigned short*>(text),length,reinterpret_cast<const unsigned char*>(news->pNewsText));
            m_TextScroller.SetText(text);
            delete[] text;
            return;
        }
    }
    m_TextScroller.SetText(0);
}

CUIWebOfferForeignReg::CUIWebOfferForeignReg(ScreenConstructorData* data)
    :CUIWebOfferScreen(data),m_ScrollBar(GetPackageName(),"Scrollbar",true,false,false),m_TextScroller()
{
    SButtonInit button={GetLocalizedString(text_hash_ok)};
    InitialiseButtons(1,&button,0);
    FEngSetLanguageHash(GetPackageName(),FE_KEY_HEADER_TEXT,FE_KEY_TEXT_FOREIGN_REGISTRATION_TITLE);
    FEngSetScript(GetPackageName(),FEHashUpper("HELP GROUP"),FE_KEY_HIDE,true);
    FEngSetScript(GetPackageName(),FE_KEY_OFFER_HELP_LEFT,FE_KEY_HIDE,true);
    FEngSetScript(GetPackageName(),FE_KEY_OFFER_HELP_RIGHT,FE_KEY_HIDE,true);
    FEString* rank=FEngFindString(GetPackageName(),FEHashUpper("RankMode_Type"));
    rank->string="";
    rank->Flags|=FE_STRING_FLAG_REFRESH_TEXT;
    FEngSetInvisible(FEngFindObject(GetPackageName(),FE_KEY_FOREIGN_REGISTRATION_DECORATION));
    FEString* line=FEngFindString(GetPackageName(),FEHashUpper("Scroll_Text_1"));
    FEngFont* font=FindFont(line->Handle);
    m_TextScroller.Initialise(this,static_cast<int>(line->MaxWidth),11,const_cast<char*>("Scroll_Text_%d"),font);
    m_TextScroller.UseScrollBar(&m_ScrollBar);
    m_TextScroller.SetTextHash(FE_KEY_TEXT_FOREIGN_REGISTRATION_BODY);
}

CUIWebOfferForeignReg::~CUIWebOfferForeignReg() {}

void CUIWebOfferForeignReg::NotificationMessage(unsigned int message,FEObject* obj,unsigned int param1,unsigned int param2)
{
    m_TextScroller.HandleNotificationMessage(message);
    switch(message)
    {
    case FE_KEY_PAD_LTRIGGER:
        for(int index=0;index<10;++index) m_TextScroller.HandleNotificationMessage(FE_KEY_PAD_UP);
        break;
    case FE_KEY_PAD_RTRIGGER:
        for(int index=0;index<10;++index) m_TextScroller.HandleNotificationMessage(FE_KEY_PAD_DOWN);
        break;
    case FE_KEY_EXIT_COMPLETE:
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->QueueGameMessage(FE_KEY_FOREIGN_REGISTRATION_CLOSED,0,FE_MSG_ALL_PLAYERS_UINT);
        break;
    default:break;
    }
}
