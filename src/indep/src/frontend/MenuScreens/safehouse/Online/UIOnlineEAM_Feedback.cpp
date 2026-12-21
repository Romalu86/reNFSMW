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
char* GetLocalizedString(unsigned int);
unsigned int FEngHashString(const char*,...);
extern BuddySettings gBuddySettings;
int kFEEDBACK_DESCRIPTIONS[8]={
    0,static_cast<int>(0xC33D7AE7u),static_cast<int>(0xDC764D91u),static_cast<int>(0xA403C822u),
    static_cast<int>(0xC4C7EDBEu),static_cast<int>(0xBAC0F186u),static_cast<int>(0x10811591u),static_cast<int>(0xD152ED92u)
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


// Complete native244-byte receiver. The observed PC-only image atEC has
// a separately recorded temporary member name; it is real storage.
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
    FEngSetLanguageHash(GetPackageName(),0xB2980BB0u,0x3E10EAB2u);
    Setup();
    FEPrintf(GetPackageName(),static_cast<int>(0x42AA5788u),"%s",gBuddySettings.buddyName);
    ScrollOptions(0);
    m_optionScroller.GetScrollBarPointer()->SetArrow1Visibility(true);
    m_optionScroller.GetScrollBarPointer()->SetArrow2Visibility(true);
    m_optionScroller.SetMouseDownMsg(0x0C407210u);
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
    FEPrintf(currentPackageName,static_cast<int>(0xB2980BAFu),GetLocalizedString(hash));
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
        FEString* str=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(str);
        FEngSNPrintf(sztemp,32,"option_mouse_%d",i);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_optionScroller.AddSlot(slot);
    }
    ScrollerDatum* datum;
    const char* text;
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0xC91D620Fu),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0xC91D620Fu);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_1")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0xA5B53F2Bu),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0xA5B53F2Bu);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_2")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0x0A276384u),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0x0A276384u);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_3")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0xA0C5D893u),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0xA0C5D893u);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_4")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0xDBFF7776u),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0xDBFF7776u);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_5")),"%s",text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0x1C775494u),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0x1C775494u);
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("option_name_6")),text);
    m_optionScroller.AddData(datum);
    m_optionScroller.Enable(datum);
    datum=::new (__FILE__,__LINE__) ScrollerDatum();
    datum->AddData(GetLocalizedString(0x017B2522u),0);
    currentPackageName=GetPackageName();
    text=GetLocalizedString(0x017B2522u);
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
    cFEng::Get()->SendGameNotification(0x4B52B8A1u,GetPackageName(),0xFFu);
}

MenuScreen* CreateUIOnlineEAM_Feedback(ScreenConstructorData* sd)
{
    return ::new ("UIOnlineEAM_Feedback", 0) UIOnlineEAM_Feedback(sd);
}

// One original authored callback template. Other instantiations and native
// argument adaptation do not add source definitions.
template<void (UIOnlineEAM_Feedback::*method)(LobbyApiMsgT*)>
struct EAMLobbyCmd_callback
{
    static void call(LobbyApiMsgT* msg,void* context)
    {
        (static_cast<UIOnlineEAM_Feedback*>(context)->*method)(msg);
    }
};

// R25, PC005582F0. Provisional original spelling; full screen mouse boundary.
void UIOnlineEAM_Feedback::UpdateMousePC()
{
    unsigned int previous=m_optionScroller.GetSelectedDatumIndex();
    m_optionScroller.UpdateMousePC();
    const unsigned int current=m_optionScroller.GetSelectedDatumIndex();
    if (previous!=current)
    {
        unsigned int selected=m_optionScroller.GetSelectedDatumIndex();
        const char* package=GetPackageName();
        FEPrintf(package,static_cast<int>(0xB2980BAFu),GetLocalizedString(static_cast<unsigned int>(kFEEDBACK_DESCRIPTIONS[selected])));
        m_optionScroller.HighlightSelected();
        m_optionScroller.Update(true);
        m_optionScroller.GetScrollBarPointer()->Update(7,7,static_cast<int>(selected),-1);
    }
    FEImage* back=backImage;
    if (pcFrontendMouse.GetPrimaryPressed() && FEngTestForIntersection(
        static_cast<float>(pcFrontendMouse.GetXPosition())-320.0f,
        static_cast<float>(pcFrontendMouse.GetYPosition())-240.0f,back))
        cFEng::Get()->SendGameNotification(0x911AB364u,GetPackageName(),255);
}

// PC00541740, original OptionAction own scope. The native numeric API is
// deliberately separate from the independently named string-feedback method.
void UIOnlineEAM_Feedback::OptionAction()
{
    unsigned int selected=m_optionScroller.GetSelectedDatumIndex();
    unsigned int feedback=0;
    switch (selected)
    {
    case 1: feedback=0x100; break;
    case 2: feedback=0x200; break;
    case 3: feedback=0x300; break;
    case 4: feedback=0x400; break;
    case 5: feedback=0x500; break;
    case 6: feedback=0x600; break;
    case 7: feedback=0x700; break;
    }
    LobbyUsers::Instance().SubmitFeedbackCodePC(gBuddySettings.buddyName,feedback,
        EAMLobbyCmd_callback<&UIOnlineEAM_Feedback::SubmitComplaintCB>::call,this);
    char message[128]={0};
    FEngSNPrintf(message,128,GetLocalizedString(0x5566D903u),gBuddySettings.buddyName);
}

// Declaration-only provisional PC character storage. No size/initializer claim.
extern char pcFeedbackReturnName[];

// PC0055FEF0, complete original notification method with its mouse chain closed.
void UIOnlineEAM_Feedback::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if (m_waitcomplete) {
        switch (msg) {
        case 0xC98356BAu: case 0x34DC1BECu: case 0x35F8620Bu: case 0xE1FDE1D1u:
            break;
        default: return;
        }
    }
    switch (msg)
    {
    case 0x0C407210u:
    case 0x406415E3u:
        OptionAction();
        return;
    case 0x0226EC1Fu:
    {
        if (msgHandle) { DialogInterface::DismissDialog(msgHandle); msgHandle=0; }
        if (m_returnCode)
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,
                0x34DC1BECu,0x34DC1BECu,GetLocalizedString(0x04984589u));
        else
            DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,
                0x34DC1BECu,0x34DC1BECu,GetLocalizedString(0xA19617BDu));
        return;
    }
    case 0x34DC1BECu:
        FEngSetScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        return;
    case 0x4B52B8A1u:
        cFEng::Get()->SendGameNotification(0x0226EC1Fu,GetPackageName(),255);
        return;
    case 0x72619778u: ScrollOptions(-1); break;
    case 0x911C0A4Bu: ScrollOptions(1); break;
    case 0x911AB364u:
    {
        const char* package=GetPackageName();
        m_waitcomplete=true;
        FEngSetScript(package,0x47FF4E7Cu,0xDE6EFF34u,true);
        return;
    }
    case 0x9803F6E2u: UpdateMousePC(); break;
    case 0xE1FDE1D1u: m_exitToParent=true; break;
    case 0xC98356BAu:
        if (m_exitToParent)
        {
            cFEng::Get()->QueuePackagePop(1);
            m_exitToParent=false;
            if (bStrCmp(pcFeedbackReturnName,"")) bStrCpy(pcFeedbackReturnName,"");
            cFEng::Get()->SendGameNotification(0x7C42D6DBu,"OL_FriendDialogue.fng",255);
        }
        return;
    }
}

// Native557FAC..557FB6 copies the complete16-byte string including NUL.
// This is the required footprint; the original declared capacity is unknown.
char pcFeedbackReturnName[sizeof("OLX_Message.fng")];
