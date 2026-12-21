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
bool ConvertUTF8ToUCS2(unsigned short*,int,const unsigned char*);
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
    if(bStrLen(url)==0) url="http://1mdi71";
    const char* format="%%{ CMD=http\nTIME=%d\nMESG=0x%x\nURL-GET=%s\nSUCCESS-GOTO=$http\nBTN1-GOTO=$exit=-1\n%%}\n%%{FAILURE CMD=alrt\nTITLE=0x%x\nMESG=0x%x\nBTN1=0x%x\nBTN1-GOTO=$exit=%d\n%%}";
    if(bStrLen(format)+36<512)
        bSPrintf(m_WebOfferScript,format,30,message,url,title,failureMessage,button,-1);
}

extern "C" const char* TagFieldFind(const char*,const char*);
extern "C" int TagFieldGetString(const char*,char*,int,const char*);

void ConfigureWebOfferForTOS()
{
    const char* config=LobbyCore::Instance().GetServerConfig();
    char TOSURLFromServerConfig[256];
    TOSURLFromServerConfig[0]=0;
    if (config)
        TagFieldGetString(TagFieldFind(config,"TOSAC_URL"),TOSURLFromServerConfig,255,"");
    CUIWebOfferStart::MakeURLScript(TOSURLFromServerConfig,0x780207CA,0,
        static_cast<int>(0x9016A670u),0x417B2601);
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

void CWebOfferUG2::StartHTTP(const WebOfferBusyT& data)
{
    if (m_Dialog) DialogInterface::DismissDialog(m_Dialog);
    bool localized; const char* text=DecodeString(data.strMessage,&localized);
    m_Dialog=DialogInterface::ShowOneButton(m_pOwner->GetPackageName(),"",dialog_alert,0x1A294DADu,0x0EB0FFE1u,text);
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

void CWebOfferUG2::StartNews(const char* text, const WebOfferNewsT& data)
{
    m_NewsData.pParentScreen=m_pOwner;
    m_NewsData.pNewsText=text;
    m_NewsData.WebOfferNews=data;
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
    m_pOwner->NotificationMessage(0xD09F00D5u,0,0,0);
}

extern "C" int WebOfferDestroy(WebOfferT*);

void CWebOfferUG2::Finished(int result)
{
    if (m_Dialog) {
        DialogInterface::DismissDialog(m_Dialog);
        m_Dialog=0;
    }
    if (m_pWebOfferAPI) {
        WebOfferDestroy(m_pWebOfferAPI);
        m_pWebOfferAPI=0;
    }
    m_pOwner->NotificationMessage(0xB19BA115u,0,static_cast<unsigned int>(result),0);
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

void CWebOfferUG2::StartAlert(const WebOfferAlertT& data)
{
    m_bAlertDialogPopulated=false;
    m_AlertData=data;
    unsigned int messages[4]; unsigned int count=0;
    if (m_Dialog) DialogInterface::DismissDialog(m_Dialog);
    for (unsigned int i=0;i<4;++i) if (data.Button[i].strText[0]) { messages[count]=0x0EB0FFE0u|(count+1);++count; }
    bool localized; const char* text=DecodeString(data.strMessage,&localized);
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
        FEngSetScript(GetPackageName(),m_Buttons[0].NameHash,0x249DB7B7u,true);
        bSPrintf(name,"Button%d_Text",1);
        FEString* text=FEngFindString(GetPackageName(),FEHashUpper(name));
        FEObject* object=FEngFindObject(GetPackageName(),FEHashUpper(name));
        text->SetStringFromUTF8(init[0].pButtonText);FEngSetVisible(object);
        FEngSetScript(GetPackageName(),FEHashUpper(name),0x249DB7B7u,true);
        FEngSetCurrentButton(GetPackageName(),m_Buttons[0].NameHash);
        FEngSetInvisible(FEngFindObject(GetPackageName(),0x7C64B811u));
    } else if (num==2) {
        for (int i=0;i<2;++i) {
            m_Buttons[i].Action=static_cast<CWebOffer::EProcessAction>(i+1);
            bSPrintf(name,"Button%d",i+2);m_Buttons[i].NameHash=FEHashUpper(name);
            FEngSetVisible(FEngFindObject(GetPackageName(),m_Buttons[i].NameHash));
            FEngSetButtonState(GetPackageName(),m_Buttons[i].NameHash,true);
            if (first==i) FEngSetScript(GetPackageName(),m_Buttons[i].NameHash,0x249DB7B7u,true);
            else FEngSetScript(GetPackageName(),m_Buttons[i].NameHash,0x7AB5521Au,true);
            bSPrintf(name,"Button%d_Text",i+2);
            FEObject* object=FEngFindObject(GetPackageName(),FEHashUpper(name));
            FEString* text=FEngFindString(GetPackageName(),FEHashUpper(name));
            text->SetStringFromUTF8(init[i].pButtonText);FEngSetVisible(object);
            if (first==i) FEngSetScript(GetPackageName(),FEHashUpper(name),0x249DB7B7u,true);
            else FEngSetScript(GetPackageName(),FEHashUpper(name),0x7AB5521Au,true);
        }
        FEngSetCurrentButton(GetPackageName(),m_Buttons[first].NameHash);
    }
}

CWebOffer::EProcessAction CUIWebOfferScreen::TestButtonMessage(unsigned int msg, FEObject* object)
{
    CWebOffer::EProcessAction action=CWebOffer::eProcessAction_Nothing;
    if (msg==0x0C407210u) {
        for (int i=0;i<m_NumButtons && action==CWebOffer::eProcessAction_Nothing;++i)
            if (object->NameHash==m_Buttons[i].NameHash) action=m_Buttons[i].Action;
    }
    return action;
}

CUIWebOfferNews::~CUIWebOfferNews()
{

}

void CUIWebOfferNews::NotificationMessage(unsigned int msg, FEObject* object, unsigned int, unsigned int)
{
    CWebOffer::EProcessAction action=TestButtonMessage(msg,object);
    if (action!=CWebOffer::eProcessAction_Nothing) {
        m_pOwner->NotificationMessage(0xDEAD900Du,0,static_cast<unsigned int>(action),0);return;
    }
    m_TextScroller.HandleNotificationMessage(msg);
    switch(msg) {
    case 0x911AB364u:m_pOwner->NotificationMessage(0xDEAD900Du,0,1,0);return;
    case 0x5073EF13u:for (int i=0;i<10;++i) m_TextScroller.HandleNotificationMessage(0x72619778u);return;
    case 0xB19BA115u:m_pOwner->NotificationMessage(0xB19B00B5u,0,0,0);cFEng::Get()->QueuePackagePop(1);return;
    case 0xD9FEEC59u:for (int i=0;i<10;++i) m_TextScroller.HandleNotificationMessage(0x911C0A4Bu);return;
    }

}

eMenuSoundTriggers CUIWebOfferNews::NotifySoundMessage(unsigned int msg, eMenuSoundTriggers maybe)
{
    switch (msg) {
    case 0x480DF13Fu:
        if (m_TextScroller.GetNumVisibleLines()+m_TextScroller.GetTopLine()>=m_TextScroller.GetNumLines())
            return static_cast<eMenuSoundTriggers>(-1);
        break;
    case 0xB205316Cu:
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
            if(*character>='A' && *character<='Z') *character=static_cast<char>(*character|0x20);
    m_pOwner=news->pParentScreen;
    m_pOwner->NotificationMessage(0xB19B00B5u,0,static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(this)),0);
    SButtonInit buttons[2];
    int count=0;
    if(news->WebOfferNews.Button[0].strText[0]) buttons[count++].pButtonText=news->WebOfferNews.Button[0].strText;
    if(news->WebOfferNews.Button[1].strText[0]) buttons[count++].pButtonText=news->WebOfferNews.Button[1].strText;
    InitialiseButtons(count,buttons,0);
    FEngFindString(GetPackageName(),FEHashUpper("Header_text_shadow"))->SetStringFromUTF8(news->WebOfferNews.strTitle);
    FEngFindString(GetPackageName(),FEHashUpper("Header_text_inner"))->SetStringFromUTF8(news->WebOfferNews.strTitle);
    FEngSetScript(GetPackageName(),FEHashUpper("Help"),0x0016A259u,true);
    FEngSetScript(GetPackageName(),0x3DF39A82u,0x0016A259u,true);
    FEngSetScript(GetPackageName(),0xFCD5B255u,0x0016A259u,true);
    FEString* rank=FEngFindString(GetPackageName(),FEHashUpper("RankMode_Type"));
    rank->string="";
    rank->Flags|=0x400000u;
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
    SButtonInit button={GetLocalizedString(0x417B2601u)};
    InitialiseButtons(1,&button,0);
    FEngSetLanguageHash(GetPackageName(),0x42ADB44Cu,0x18D812BEu);
    FEngSetScript(GetPackageName(),FEHashUpper("HELP GROUP"),0x0016A259u,true);
    FEngSetScript(GetPackageName(),0x3DF39A82u,0x0016A259u,true);
    FEngSetScript(GetPackageName(),0xFCD5B255u,0x0016A259u,true);
    FEString* rank=FEngFindString(GetPackageName(),FEHashUpper("RankMode_Type"));
    rank->string="";
    rank->Flags|=0x400000u;
    FEngSetInvisible(FEngFindObject(GetPackageName(),0xC0A32823u));
    FEString* line=FEngFindString(GetPackageName(),FEHashUpper("Scroll_Text_1"));
    FEngFont* font=FindFont(line->Handle);
    m_TextScroller.Initialise(this,static_cast<int>(line->MaxWidth),11,const_cast<char*>("Scroll_Text_%d"),font);
    m_TextScroller.UseScrollBar(&m_ScrollBar);
    m_TextScroller.SetTextHash(0x27B12668u);
}

CUIWebOfferForeignReg::~CUIWebOfferForeignReg() {}

void CUIWebOfferForeignReg::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    m_TextScroller.HandleNotificationMessage(message);
    switch(message)
    {
    case 0x5073EF13u:
        for(int index=0;index<10;++index) m_TextScroller.HandleNotificationMessage(0x72619778u);
        break;
    case 0xD9FEEC59u:
        for(int index=0;index<10;++index) m_TextScroller.HandleNotificationMessage(0x911C0A4Bu);
        break;
    case 0xE1FDE1D1u:
        cFEng::Get()->QueuePackagePop(1);
        cFEng::Get()->QueueGameMessage(0x24C7BE5Cu,0,0xFFu);
        break;
    default:break;
    }
}
