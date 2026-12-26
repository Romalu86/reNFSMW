#include "../../../../Identifiers/Menus.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../online/LobbyCore.hpp"
#include "../../../../online/LobbyUsers.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
unsigned int FEngHashString(const char* fmt,...);
extern BuddySettings gBuddySettings;
int kFEEDBACK_DESCRIPTIONS[8]={
    0,static_cast<int>(FE_TEXT_POSITIVE_FEEDBACK_SPORTSMANSHIP),static_cast<int>(FE_TEXT_POSITIVE_FEEDBACK_HELPFUL),static_cast<int>(FE_TEXT_REPORT_OFFENSIVE_NAME),
    static_cast<int>(FE_TEXT_REPORT_CHEATING),static_cast<int>(FE_TEXT_REPORT_VOICE_DISRUPTION),static_cast<int>(FE_TEXT_REPORT_HARASSMENT),static_cast<int>(FE_TEXT_REPORT_ABUSIVE_LANGUAGE)
};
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



class UIOnlineEAM_Feedback : public MenuScreen
{
public:
    UIOnlineEAM_Feedback(ScreenConstructorData* sd);
    ~UIOnlineEAM_Feedback() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();
    void ScrollOptions(int direction);
    void OptionAction();
    void UpdateMousePC();
    void SubmitComplaintCB(LobbyApiMsgT* msg);
    int msgHandle;
    bool m_waitcomplete;
    Scrollerina m_optionScroller;
    bool m_exitToParent;
    FEImage* backImage;
    int m_returnCode;
};

UIOnlineEAM_Feedback::UIOnlineEAM_Feedback(ScreenConstructorData* sd)
    : MenuScreen(sd),msgHandle(0),m_waitcomplete(false),
      m_optionScroller(GetPackageName(),"ScrollBar","ScrollBar",true,false,false,true),
      m_exitToParent(false),m_returnCode(0)
{
    FEngSetLanguageHash(GetPackageName(),FE_MESSENGER_TERMS_LABEL,FE_TEXT_TERMS_REPORT_GUIDANCE);
    Setup();
    FEPrintf(GetPackageName(),static_cast<int>(FE_KEY_HEADER_NAME),"%s",gBuddySettings.buddyName);
    ScrollOptions(0);
    m_optionScroller.GetScrollBarPointer()->SetArrow1Visibility(true);
    m_optionScroller.GetScrollBarPointer()->SetArrow2Visibility(true);
    m_optionScroller.SetMouseDownMsg(FE_KEY_BUTTON_PRESSED);
    const char* currentPackageName=GetPackageName();
    backImage=FEngResolvePackageImage(currentPackageName,static_cast<int>(FEHashUpper("UI_PC_BACK")));
}

UIOnlineEAM_Feedback::~UIOnlineEAM_Feedback()
{
    if (msgHandle) {
        DialogInterface::DismissDialog(msgHandle);
        msgHandle=0;
    }
}

void UIOnlineEAM_Feedback::ScrollOptions(int direction)
{
    if (direction<0) m_optionScroller.ScrollPrev();
    else if (direction>0) m_optionScroller.ScrollNext();
    unsigned int selectedEntry=m_optionScroller.GetSelectedNodeIndex();
    unsigned int hash=static_cast<unsigned int>(kFEEDBACK_DESCRIPTIONS[selectedEntry]);
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(FE_MESSENGER_REPORT_LABEL),GetLocalizedString(hash));
    m_optionScroller.HighlightSelected();
    m_optionScroller.Update(true);
    m_optionScroller.GetScrollBarPointer()->Update(7,7,static_cast<int>(selectedEntry),-1);
}

void UIOnlineEAM_Feedback::Setup()
{
    char sztemp[32];
    const char* currentPackageName;
    for (int i=1;i<=7;++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot();
        FEngSNPrintf(sztemp,32,"option_name_%d",i);
        currentPackageName=GetPackageName();
        FEString* feString=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(feString);
        FEngSNPrintf(sztemp,32,"option_mouse_%d",i);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_optionScroller.AddSlot(slot);
    }
    ScrollerDatum* datum;
    const char* text;
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_GOOD_ATTITUDE),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_GOOD_ATTITUDE);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_1")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_GREAT_SESSION),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_GREAT_SESSION);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_2")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_BAD_NAME),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_BAD_NAME);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_3")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_CHEATING),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_CHEATING);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_4")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_SCREAMING),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_SCREAMING);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_5")),"%s",text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_THREATS_HARASSMENT),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_THREATS_HARASSMENT);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_6")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(FE_TEXT_CURSING_LEWDNESS),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(FE_TEXT_CURSING_LEWDNESS);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_6")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    m_optionScroller.HighlightSelected();
    m_optionScroller.Update(true);
    m_optionScroller.GetScrollBarPointer()->Update(7,7,1,-1);
}

void UIOnlineEAM_Feedback::SubmitComplaintCB(LobbyApiMsgT* msg)
{
    m_returnCode=msg->code;
    cFEng::Get()->SendGameNotification(FE_MESSENGER_SEND_FEEDBACK,GetPackageName(),FE_MSG_ALL_PLAYERS_UINT);
}

MenuScreen* CreateUIOnlineEAM_Feedback(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineEAM_Feedback", 0) UIOnlineEAM_Feedback(sd);
}



template<void (UIOnlineEAM_Feedback::*method)(LobbyApiMsgT*)>
struct EAMLobbyCmd_callback
{
    static void call(LobbyApiMsgT* msg,void* context)
    {
        (static_cast<UIOnlineEAM_Feedback*>(context)->*method)(msg);
    }
};


void UIOnlineEAM_Feedback::UpdateMousePC()
{
    unsigned int previous=m_optionScroller.GetSelectedDatumIndex();
    m_optionScroller.UpdateMousePC();
    const unsigned int current=m_optionScroller.GetSelectedDatumIndex();
    if (previous!=current)
    {
        unsigned int selected=m_optionScroller.GetSelectedDatumIndex();
        const char* package=GetPackageName();
        FEPrintf(package,static_cast<int>(FE_MESSENGER_REPORT_LABEL),GetLocalizedString(static_cast<unsigned int>(kFEEDBACK_DESCRIPTIONS[selected])));
        m_optionScroller.HighlightSelected();
        m_optionScroller.Update(true);
        m_optionScroller.GetScrollBarPointer()->Update(7,7,static_cast<int>(selected),-1);
    }
    FEImage* back=backImage;
    if (pcFrontendMouse.GetPrimaryPressed() && FEngTestForIntersection(
        static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f,
        static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f,back))
        cFEng::Get()->SendGameNotification(FE_KEY_PAD_BACK,GetPackageName(),255);
}



void UIOnlineEAM_Feedback::OptionAction()
{
    unsigned int selected=m_optionScroller.GetSelectedDatumIndex();
    unsigned int feedback=0;
    switch (selected)
    {
    case 1: feedback=FE_FEEDBACK_RESPONSE1; break;
    case 2: feedback=FE_FEEDBACK_RESPONSE2; break;
    case 3: feedback=FE_FEEDBACK_RESPONSE3; break;
    case 4: feedback=FE_FEEDBACK_RESPONSE4; break;
    case 5: feedback=FE_FEEDBACK_RESPONSE5; break;
    case 6: feedback=FE_FEEDBACK_RESPONSE6; break;
    case 7: feedback=FE_FEEDBACK_RESPONSE7; break;
    }
    LobbyUsers::Instance().SubmitFeedbackCodePC(gBuddySettings.buddyName,feedback,
        EAMLobbyCmd_callback<&UIOnlineEAM_Feedback::SubmitComplaintCB>::call,this);
    char message[128]={0};
    FEngSNPrintf(message,128,GetLocalizedString(FE_TEXT_SUBMITTING_FEEDBACK_ABOUT),gBuddySettings.buddyName);
}


extern char pcFeedbackReturnName[];


void UIOnlineEAM_Feedback::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if (m_waitcomplete) {
        switch (msg) {
        case FE_KEY_INPUT_NOTIFICATION: case dialog_message_ok: case FE_KEY_INIT_COMPLETE: case FE_KEY_EXIT_COMPLETE:
            break;
        default: return;
        }
    }
    switch (msg)
    {
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        OptionAction();
        return;
    case FE_MESSENGER_CONFIRM_FEEDBACK:
    {
        if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; }
        if (m_returnCode)
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,
                dialog_message_ok,dialog_message_ok,GetLocalizedString(FE_TEXT_UNABLE_SUBMIT_FEEDBACK));
        else
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,
                dialog_message_ok,dialog_message_ok,GetLocalizedString(FE_TEXT_FEEDBACK_SUBMITTED));
        return;
    }
    case dialog_message_ok:
        FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        return;
    case FE_MESSENGER_SEND_FEEDBACK:
        cFEng::Get()->SendGameNotification(FE_MESSENGER_CONFIRM_FEEDBACK,GetPackageName(),255);
        return;
    case FE_KEY_PAD_UP: ScrollOptions(-1); break;
    case FE_KEY_PAD_DOWN: ScrollOptions(1); break;
    case FE_KEY_PAD_BACK:
    {
        const char* package=GetPackageName();
        m_waitcomplete=true;
        FEngSetScript(package,FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        return;
    }
    case FE_KEY_UPDATE_MOUSE_SELECTION: UpdateMousePC(); break;
    case FE_KEY_EXIT_COMPLETE: m_exitToParent=true; break;
    case FE_KEY_INPUT_NOTIFICATION:
        if (m_exitToParent)
        {
            cFEng::Get()->QueuePackagePop(1);
            m_exitToParent=false;
            if (bStrCmp(pcFeedbackReturnName,"")) bStrCpy(pcFeedbackReturnName,"");
            cFEng::Get()->SendGameNotification(FE_MESSENGER_CLOSE_FRIEND_DIALOG,"OL_FriendDialogue.fng",255);
        }
        return;
    }
}



char pcFeedbackReturnName[sizeof("OLX_Message.fng")];
