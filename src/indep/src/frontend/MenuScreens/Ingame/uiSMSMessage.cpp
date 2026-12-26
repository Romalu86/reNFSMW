#include "../../../Identifiers/Menus.hpp"
#include "../common/FEMenuScreen.hpp"
#include "../Common/feWidget.hpp"
class SMSMessage;

class uiSMSMessage : public MenuScreen
{
public:
    uiSMSMessage(ScreenConstructorData* sd);~uiSMSMessage() ;
    void NotificationMessage(unsigned int msg,FEObject* pobj,unsigned int param1,unsigned int param2) ;
private:
    void Setup();void RefreshHeader();
    CTextScroller m_TextScroller;FEScrollBar messageScrollBar_;SMSMessage* the_msg;
};

#include <cstdint>
#include "../../database/FEDatabase.hpp"
#include "../../FEngFont.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../eaxsound/EAXSound.hpp"
#include "../../../eaxsound/Stream/SpeechManager.hpp"
#include "../../../eaxsound/Stream/SpeechModule.hpp"
#include "../../../speech/EAXCharacter.h"
#include "../../../Main/Event.h"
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
class ESndGameState : public Event
{
public:

    struct StaticData : public Event::StaticData
    {
        int fState;
        bool fTurningOn;
    };
    ESndGameState(int pState, bool pTurningOn);
    virtual ~ESndGameState();
    virtual const char* GetEventName() const;
private:
    int fState;
    bool fTurningOn;
};
void SoundPause(bool bpause,eSNDPAUSE_REASON esndpause);void SetSoundControlState(bool bON,eSNDCTLSTATE esndstate,char* Reason);

uiSMSMessage::uiSMSMessage(ScreenConstructorData* sd) : MenuScreen(sd),m_TextScroller(),messageScrollBar_(sd->PackageFilename,"scrollbar",true,true,false),the_msg(reinterpret_cast<SMSMessage*>(static_cast<unsigned int>(sd->Arg)))
{
    new ESndGameState(13,true);
    SoundPause(true,static_cast<eSNDPAUSE_REASON>(11));
    SetSoundControlState(false,SNDSTATE_FE_UPSCREEN,const_cast<char*>("SMSMesUnPause"));
    SetSoundControlState(true,SNDSTATE_FE_SMS_MESSAGE,const_cast<char*>("SMSMes"));
    Setup();
}

uiSMSMessage::~uiSMSMessage()
{
    new ESndGameState(13,false);
    SoundPause(false,static_cast<eSNDPAUSE_REASON>(11));
    SetSoundControlState(true,SNDSTATE_FE_UPSCREEN,const_cast<char*>("SMSMesPause"));
    SetSoundControlState(false,SNDSTATE_FE_SMS_MESSAGE,const_cast<char*>("SMSMes"));
}

void uiSMSMessage::Setup()
{
    FEString* text=FEngResolvePackageString(GetPackageName(),static_cast<int>(FEHashUpper("MESSAGE_TEXT_1")));
    FEngFont* font=FindFont(text->Handle);
    m_TextScroller.Initialise(this,static_cast<int>(text->MaxWidth),10,const_cast<char*>("MESSAGE_TEXT_%d"),font);
    m_TextScroller.UseScrollBar(&messageScrollBar_);
    m_TextScroller.SetTextHash(the_msg->GetMsgHash());
    if(!the_msg->IsVoice())
    {
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),FE_KEY_SMS_FIRST_LABEL));
        FEngSetInvisible(FEngResolvePackageObject(GetPackageName(),FE_KEY_SMS_SECOND_LABEL));
    }
    Speech::Module* module=Speech::Manager::GetSpeechModule(1);
    if(module) { module->ReleaseResource();Speech::Manager::ClearPlayback(); }
    RefreshHeader();
}

void uiSMSMessage::RefreshHeader()
{
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SMS_SENDER,the_msg->GetFromHash());
    FEngSetLanguageHash(GetPackageName(),FE_KEY_SMS_SUBJECT,the_msg->GetSubjectHash());
}

void uiSMSMessage::NotificationMessage(unsigned int msg,FEObject* obj ,unsigned int param1 ,unsigned int param2 )
{
    m_TextScroller.HandleNotificationMessage(msg);
    switch(msg)
    {
    case FE_MSG_PAD_BUTTON4_NATIVE:
        if(the_msg->IsVoice())
        {
            Speech::Module* module=Speech::Manager::GetSpeechModule(1);
            if(module) { module->ReleaseResource();Speech::Manager::ClearPlayback(); }
            MiscSpeech::SMSCellCall(the_msg->Handle);
        }
        return;
    case FE_KEY_INIT_COMPLETE_INT:
        if(the_msg->IsVoice() && the_msg->IsUnRead()) MiscSpeech::SMSCellCall(the_msg->Handle);
        the_msg->Flags=0;the_msg->Flags|=4;return;
    case FE_MSG_PAD_BUTTON5_NATIVE:
        DialogInterface::ShowTwoButtons(GetPackageName(),"InGameDialog.fng",dialog_alert,FE_KEY_COMMON_YES_INT,FE_KEY_COMMON_NO_INT,dialog_message_yes_NATIVE,dialog_message_no_INT,dialog_message_no_INT,first_dialog_button2,FE_TEXT_CONFIRM_DELETE_SMS);return;
    case FE_KEY_EXIT_COMPLETE_NATIVE:
    {
        Speech::Module* module=Speech::Manager::GetSpeechModule(1);
        if(module) { module->ReleaseResource();Speech::Manager::ClearPlayback(); }
        cFEng::Get()->QueuePackagePop(1);return;
    }
    case dialog_message_yes_NATIVE:
        the_msg->Flags=0;cFEng::Get()->SendPackageNotification(FE_KEY_PAD_BACK_NATIVE,GetPackageName(),0);return;
    }
}
