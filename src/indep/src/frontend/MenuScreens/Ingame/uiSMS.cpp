#include "uiSMS.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
static SMSMessage* the_msg=0;

void SMSDatum::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    if(msg==0x0C407210u) the_msg=my_msg;
}

void SMSSlot::Update(ArrayDatum* datum,bool selected)
{
    ArraySlot::Update(datum,selected);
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
void FEngSetScript(const char*,unsigned int,unsigned int,bool);

uiSMS::uiSMS(ScreenConstructorData* sd) : ArrayScrollerMenu(sd,1,6,true),button_pressed(0),bVoiceMsg(true),autoOpenMessage_(false),modalScreenPresent_(true),deferredOpenPending_(false)
{
    SetClickToSelectMode(true);last_msg[0]=0xFF;last_msg[1]=0xFF;
    for(int i=0;i<GetWidth()*GetHeight();++i) AddSMSSlot(static_cast<unsigned int>(i+1));
    Setup();
    the_msg=reinterpret_cast<SMSMessage*>(static_cast<unsigned int>(sd->Arg));
    if(!the_msg)
    {
        SMSDatum* datum=static_cast<SMSDatum*>(GetCurrentDatum());
        the_msg=datum?datum->my_msg:0;
        FEngSetScript(GetPackageName(),0x2CF801C2,0x5079C8F8,true);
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
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x4A2EEBC8), 0x001B20C2, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x8A6AD1C1), 0x249DB7B7, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x8F2FAD70), 0x7AB5521A, true);
    }
    else
    {
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x4A2EEBC8), 0x001B20C3, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x8A6AD1C1), 0x7AB5521A, true);
        FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x8F2FAD70), 0x249DB7B7, true);
    }
    if(GetNumDatum()<=0) FEngApplyScript(FEngResolvePackageObject(GetPackageName(), 0x07890734), 0x0016A259, true);
}

void uiSMS::NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2)
{
    ArrayScrollerMenu::NotificationMessage(msg,obj,param1,param2);
    switch(msg)
    {
    case 0x1FAB5998:case 0x34DC1BCF:
        cFEng::Get()->SendPackageNotification(0x8CB81F09,GetPackageName(),0);return;
    case 0x0C407210:
        if(!GetCurrentDatum()) { cFEng::Get()->SendPackageNotification(0x8CB81F09,GetPackageName(),0);return; }
        button_pressed=static_cast<int>(0x0C407210u);
        FEngSetScript(GetPackageName(),0x47FF4E7C,bStringHash("READ"),true);return;
    case 0x35F8620B:deferredOpenPending_=true;return;
    case 0x911AB364:
        button_pressed=static_cast<int>(msg);cFEng::Get()->QueuePackagePop(0);return;
    case 0x775CE5DF:
        if(the_msg->Handle==0xFF) { last_msg[0]=0xFF;last_msg[1]=0xFF; }
        Setup();return;
    case 0x72619778:case 0x911C0A4B:
    {
        SMSDatum* datum=static_cast<SMSDatum*>(GetCurrentDatum());
        if(datum) last_msg[bVoiceMsg?0:1]=datum->my_msg->Handle;
        return;
    }
    case 0xC519BFC4:
        if(!the_msg || the_msg->Handle==0xFF)
            cFEng::Get()->SendPackageNotification(0x8CB81F09,GetPackageName(),0);
        else DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_alert,0x70E01038,0x417B25E4,0xD05FC3A3,0x34DC1BCF,0x34DC1BCF,first_dialog_button2,0x8C3C2171u);
        return;
    case 0xB5971BF1:ScrollBoxes(eSD_NEXT);return;
    case 0x9120409E:bVoiceMsg=!bVoiceMsg;Setup();return;
    case 0xC98356BA:
        modalScreenPresent_=cFEng::Get()->IsPackagePushed("InGame_MC_Main.fng");
        if(!modalScreenPresent_ && deferredOpenPending_)
        {
            if(the_msg && autoOpenMessage_)
            {
                FEngSetScript(GetPackageName(),0x47FF4E7C,bStringHash("READ"),true);
                cFEng::Get()->QueuePackagePush("SMS_Message.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(the_msg)),0,false);
            }
            deferredOpenPending_=false;
        }
        return;
    case 0xE1FDE1D1:
        if(button_pressed==static_cast<int>(0x0C407210u) && GetCurrentDatum())
            cFEng::Get()->QueuePackagePush("SMS_Message.fng",static_cast<int>(reinterpret_cast<std::uintptr_t>(the_msg)),0,false);
        return;
    case 0xD05FC3A3:
        cFEng::Get()->SendPackageNotification(0x8CB81F09,GetPackageName(),0);
        if(GetCurrentDatum()) { static_cast<SMSDatum*>(GetCurrentDatum())->my_msg->Flags=0;Setup(); }
        return;
    }
}

#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"

// PC-only typed sorting node. Constructor/destructor are implicit and add no credit.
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
        if (last_msg[0]==0xFF) last_msg[0]=msg->Handle;
    }
    else if (last_msg[1]==0xFF) last_msg[1]=msg->Handle;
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
        if (msg->Handle!=0xFF && (msg->Flags&6)!=0)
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
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x19161CCCu), 0x249DB7B7u, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x19161CCCu), 0x0016A259u, true);
        if (unread_text)
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x0D6FD6F9u), 0x001CA7C0u, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x0D6FD6F9u), 0x0016A259u, true);
    }
    else
    {
        if (unread_voice)
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x19161CCCu), 0x001CA7C0u, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x19161CCCu), 0x0016A259u, true);
        if (unread_text)
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x0D6FD6F9u), 0x249DB7B7u, true);
        else
            FEngApplyScript(FEngLookupObject(GetPackageName(), 0x0D6FD6F9u), 0x0016A259u, true);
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
static_assert(sizeof(PcSMSOrderNode)==12,"PC SMS sorting node");
static_assert(sizeof(SMSDatum)==28,"SMS datum native allocation");
static_assert(sizeof(SMSSlot)==28,"SMS slot native allocation");
#endif
