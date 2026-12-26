#include "../../../Identifiers/MenuFlags.hpp"
#include "../../../Identifiers/Menus.hpp"
#include "uiSMS.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
static SMSMessage* the_msg=0;
void SMSDatum::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg==FE_KEY_BUTTON_PRESSED) the_msg=my_msg;
}
void SMSSlot::Update(ArrayDatum* datum,bool isSelected)
{
    ArraySlot::Update(datum,isSelected);
    if(datum)
    {
        FEngAssignStringLanguage(text,static_cast<SMSDatum*>(datum)->my_msg->GetSubjectHash());
        if(datum->IsChecked()) FEngSetVisible(icon);
        else FEngSetInvisible(icon);
    }
}

#include <cstdint>
#include "../../MemoryCard/MemoryCard.hpp"
#include <cstdarg>
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;class feDialogScreen;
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

#include "../../../../bware/inc/bware.hpp"
void FEngSetScript(const char* pkg_name,unsigned int obj_hash,unsigned int script_hash,bool start_at_beginning);

uiSMS::uiSMS(ScreenConstructorData* sd) : ArrayScrollerMenu(sd,1,6,true),button_pressed(0),bVoiceMsg(true),autoOpenMessage_(false),modalScreenPresent_(true),deferredOpenPending_(false)
{
    SetClickToSelectMode(true);last_msg[0]=FE_NO_PREVIOUS_MESSAGE;last_msg[1]=FE_NO_PREVIOUS_MESSAGE;
    for(int i=0;i<GetWidth()*GetHeight();++i) AddSMSSlot(static_cast<unsigned int>(i+1));
    Setup();
    the_msg=reinterpret_cast<SMSMessage*>(static_cast<unsigned int>(sd->Arg));
    if(!the_msg)
    {
        SMSDatum* datum=static_cast<SMSDatum*>(GetCurrentDatum());
        the_msg=datum?datum->my_msg:0;
        FEngSetScript(GetPackageName(),FE_KEY_SMS_PANEL,FE_KEY_APPEAR_INT,true);
    }
    else autoOpenMessage_=true;
    if(the_msg)
    {
        bVoiceMsg=the_msg->IsVoice();
        if(the_msg->IsVoice()) last_msg[0]=the_msg->Handle;
        else last_msg[1]=the_msg->Handle;
    }
    if(MemoryCard::GetInstance()->IsAutoSaving() || MemoryCard::GetInstance()->AutoSaveRequested())
    {
        cFEng::Get()->SendPackageNotification(FEHashUpper("HIDE_INCOMING"),GetPackageName(),0);
        cFEng::Get()->SendPackageNotification(FEHashUpper("SMS_MAILBOX"),0,0);
    }
}

void uiSMS::ScrollBoxes(eScrollDir dir )
{
    bVoiceMsg=!bVoiceMsg;Setup();
}

void uiSMS::RefreshHeader()
{
    ArrayScrollerMenu::RefreshHeader();
    if(bVoiceMsg)
    {
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SMS_POSITION), FE_KEY_POS1_INT, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SMS_HIGHLIGHT), FE_KEY_HIGHLIGHT_INT, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_TEXT_GROUP), FE_KEY_UNHIGHLIGHT_INT, true);
    }
    else
    {
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SMS_POSITION), FE_KEY_POS2_INT, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SMS_HIGHLIGHT), FE_KEY_UNHIGHLIGHT_INT, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_TEXT_GROUP), FE_KEY_HIGHLIGHT_INT, true);
    }
    if(GetNumDatum()<=0) FEngApplyScript(FEngResolvePackageObject(GetPackageName(), FE_KEY_SMS_HIDDEN_PANEL), FE_KEY_HIDE_INT, true);
}

void uiSMS::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch(msg)
    {
    case dialog_message_cancel_INT:case dialog_message_no_INT:
        cFEng::Get()->SendPackageNotification(FE_MSG_EMPTY_KEYBOARD_TEXT_NATIVE,GetPackageName(),0);return;
    case FE_KEY_BUTTON_PRESSED_INT:
        if(!GetCurrentDatum()) { cFEng::Get()->SendPackageNotification(FE_MSG_EMPTY_KEYBOARD_TEXT_NATIVE,GetPackageName(),0);return; }
        button_pressed=static_cast<int>(FE_KEY_BUTTON_PRESSED);
        FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET_INT,bStringHash("READ"),true);return;
    case FE_KEY_INIT_COMPLETE_INT:deferredOpenPending_=true;return;
    case FE_KEY_PAD_BACK_NATIVE:
        button_pressed=static_cast<int>(msg);cFEng::Get()->QueuePackagePop(0);return;
    case FE_KEY_RETURN:
        if(the_msg->Handle==FE_RECORD_INVALID_HANDLE) { last_msg[0]=FE_RECORD_INVALID_HANDLE;last_msg[1]=FE_RECORD_INVALID_HANDLE; }
        Setup();return;
    case FE_KEY_PAD_UP_INT:case FE_KEY_PAD_DOWN_NATIVE:
    {
        SMSDatum* datum=static_cast<SMSDatum*>(GetCurrentDatum());
        if(datum) last_msg[bVoiceMsg?0:1]=datum->my_msg->Handle;
        return;
    }
    case FE_MSG_PAD_BUTTON5_NATIVE:
        if(!the_msg || the_msg->Handle==FE_RECORD_INVALID_HANDLE)
            cFEng::Get()->SendPackageNotification(FE_MSG_EMPTY_KEYBOARD_TEXT_NATIVE,GetPackageName(),0);
        else DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_alert,FE_KEY_COMMON_YES_INT,FE_KEY_COMMON_NO_INT,dialog_message_yes_NATIVE,dialog_message_no_INT,dialog_message_no_INT,first_dialog_button2,FE_TEXT_CONFIRM_DELETE_SMS);
        return;
    case FE_MSG_PAD_RIGHT_NATIVE:ScrollBoxes(eSD_NEXT);return;
    case FE_MSG_PAD_LEFT_NATIVE:bVoiceMsg=!bVoiceMsg;Setup();return;
    case FE_KEY_INPUT_NOTIFICATION_NATIVE:
        modalScreenPresent_=cFEng::Get()->IsPackagePushed("InGame_MC_Main.fng");
        if(!modalScreenPresent_ && deferredOpenPending_)
        {
            if(the_msg && autoOpenMessage_)
            {
                FEngSetScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET_INT,bStringHash("READ"),true);
                cFEng::Get()->QueuePackagePush("SMS_Message.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(the_msg)),0,false);
            }
            deferredOpenPending_=false;
        }
        return;
    case FE_KEY_EXIT_COMPLETE_NATIVE:
        if(button_pressed==static_cast<int>(FE_KEY_BUTTON_PRESSED) && GetCurrentDatum())
            cFEng::Get()->QueuePackagePush("SMS_Message.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(the_msg)),0,false);
        return;
    case dialog_message_yes_NATIVE:
        cFEng::Get()->SendPackageNotification(FE_MSG_EMPTY_KEYBOARD_TEXT_NATIVE,GetPackageName(),0);
        if(GetCurrentDatum()) { static_cast<SMSDatum*>(GetCurrentDatum())->my_msg->Flags=0;Setup(); }
        return;
    }
}

#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"


struct PcSMSOrderNode : bTNode<PcSMSOrderNode>
{
    SMSMessage* message;
};

static int PcCompareSMSOrder(bNode* left,bNode* right)
{ return static_cast<PcSMSOrderNode*>(left)->message->receivedOrder_ > static_cast<PcSMSOrderNode*>(right)->message->receivedOrder_ ? 1 : 0; }

void uiSMS::AddSMSDatum(SMSMessage* msg)
{
    if (bVoiceMsg)
    {
        if (last_msg[0]==FE_RECORD_INVALID_HANDLE) last_msg[0]=msg->Handle;
    }
    else if (last_msg[1]==FE_RECORD_INVALID_HANDLE) last_msg[1]=msg->Handle;
    AddDatum(::new ("SMSDatum", 0) SMSDatum(msg));
    if (msg->IsUnRead()) GetDatumAt(GetNumDatum()-1)->SetChecked(true);
}

void uiSMS::AddSMSSlot(unsigned int index)
{
    unsigned int grp_hash=FEngHashString("MESSAGE_GROUP_%d",index);
    unsigned int img_hash=FEngHashString("NEW_MESSAGE_ICON_%d",index);
    unsigned int txt_hash=FEngHashString("MESSAGE_TEXT_%d",index);
    FEObject* groupObject=FEngResolvePackageObject(GetPackageName(),grp_hash);
    FEGroup* grp=groupObject && groupObject->Type==FE_Group ? static_cast<FEGroup*>(groupObject) : 0;
    FEImage* img=FEngResolvePackageImage(GetPackageName(),img_hash);
    FEString* txt=FEngResolvePackageString(GetPackageName(),txt_hash);
    AddSlot(::new ("SMSSlot", 0) SMSSlot(grp,img,txt));
}

void uiSMS::Setup()
{
    ClearData();
    bool unread_voice=false,unread_text=false;
    bTList<PcSMSOrderNode> sorted;
    for (int i=149;i>=0;--i)
    {
        SMSMessage* msg=FEDatabase->GetCareerSettings()->GetSMSMessage(static_cast<unsigned int>(i));
        if (msg->Handle!=FE_RECORD_INVALID_HANDLE && (msg->Flags&6)!=0)
        {
            PcSMSOrderNode* node=::new (__FILE__,__LINE__) PcSMSOrderNode;
            if (node) node->message=msg;
            sorted.AddTail(node);
        }
    }
    sorted.Sort(PcCompareSMSOrder);
    for (int i=0;i<sorted.CountElements();++i)
    {
        SMSMessage* msg=static_cast<PcSMSOrderNode*>(sorted.GetNode(i))->message;
        if (msg->IsUnRead())
        {
            if (msg->IsVoice()) unread_voice=true;
            else unread_text=true;
        }
        if (bVoiceMsg)
        {
            if (msg->IsVoice()) AddSMSDatum(msg);
        }
        else if (!msg->IsVoice()) AddSMSDatum(msg);
    }
    if (bVoiceMsg)
    {
        if (unread_voice)
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_FOCUSED_MESSAGE), FE_KEY_HIGHLIGHT, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_FOCUSED_MESSAGE), FE_KEY_HIDE, true);
        if (unread_text)
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_DETAILS), FE_KEY_SHOW, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_DETAILS), FE_KEY_HIDE, true);
    }
    else
    {
        if (unread_voice)
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_FOCUSED_MESSAGE), FE_KEY_SHOW, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_FOCUSED_MESSAGE), FE_KEY_HIDE, true);
        if (unread_text)
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_DETAILS), FE_KEY_HIGHLIGHT, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), FE_KEY_SMS_DETAILS), FE_KEY_HIDE, true);
    }
    int index=0;
    for (int i=0;i<GetNumDatum();++i)
    {
        SMSDatum* datum=static_cast<SMSDatum*>(GetDatumAt(i));
        if (datum->my_msg->Handle==last_msg[bVoiceMsg?0:1]) index=i;
    }
    SetInitialPosition(index);
    SMSDatum* datum=static_cast<SMSDatum*>(GetCurrentDatum());
    the_msg=datum?datum->my_msg:0;
    static_cast<ArrayScroller*>(this)->RefreshHeader();
}

#if UINTPTR_MAX == 0xffffffffu



#endif
