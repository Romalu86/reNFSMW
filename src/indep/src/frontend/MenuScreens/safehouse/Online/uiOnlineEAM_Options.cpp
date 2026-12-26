#include "../../../../Identifiers/Menus.hpp"
#include "../../../../Identifiers/Network.hpp"
#include "../../common/FEMenuScreen.hpp"
#include "../../common/feScrollerina.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../online/LobbyGames.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../database/OnlineDB.hpp"
#include "../../../FEPackageManager.hpp"
#include "../../../../feng/FEString.h"
#include "../../../../../bware/inc/bware.hpp"
#include "../../../../misc/Timer.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);
extern BuddySettings gBuddySettings;
extern int gBuddyListHasChanged;
extern const char* const g_GameRoomName;
extern Timer KBCreationTimer;
extern float g_KBDelaySeconds;
extern char gOtherPlayerName[16];
extern bool bShowPersonalStatsForOtherPlayerOverlay;
extern "C" int HLBListInviteBuddy(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListUnFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
extern "C" int HLBListAnswerInvite(HLBApiRefT* api,const char* name,int response,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
void DisplayHLBerrorType(const char* pkgName,int errorNum);
enum eDialogTitle { dialog_none=0,dialog_alert=1,dialog_info=2,dialog_confirmation=3 };
enum eDialogFirstButtons { first_dialog_button1=0,first_dialog_button2=1,first_dialog_button3=2 };
struct feDialogConfig;
class feDialogScreen;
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
enum eCHALLENGE_STATE { eCHALLENGE_STATE_NONE=0,eCHALLENGE_STATE_CAN_SEND=1,
    eCHALLENGE_STATE_SENT=2,eCHALLENGE_STATE_RECIEVED=3 };
class UIOnlineEAM_Options : public MenuScreen
{
public:
    UIOnlineEAM_Options(ScreenConstructorData* sd);
    ~UIOnlineEAM_Options() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    class OptionScrollerData : public ScrollerDatum {
    public:
        OptionScrollerData();
        ~OptionScrollerData() ;
        int m_index;
    };
    void Setup();
    void ScrollOptions(int direction);
    void OptionAction();
    void PopulateOptions();
    void BlockCB(int op,int status);
    void UnBlockCB(int op,int status);
    void InviteBuddy(char* pName);
    void InviteBuddyCB(int op,int status);
    void AnswerFriendRequest();
    void RemoveFriend();
    void RemoveFriendCB(int op,int status);
    void CancelFriendRequest();
    void AnswerInviteCB(int op,int status);
    void EvaluateGameInviteStatus();
    bool EvaluateGameInviteDisplayStatus(char* sztemp);
    void SendInviteCB(int op,int status);
    void CancelInviteCB(int op,int status);
    void AnswerChallenge();
    void ShowWaitingForCallbackDialog(unsigned int StringHash,char* pString);
    void CloseWaitingDialog(bool bCancelBuddyOp);
    void DisplayError(int ErrorCode);
    int msgHandle;
    bool m_complete;
    Scrollerina m_optionScroller;
    bool m_exitToParent;
    eCHALLENGE_STATE m_challengeState;
    HLBApiRefT* m_HLB_ApiRef;
    bool m_enteringChallenge,m_viewingModalDialog,m_bDontDisplayCancelledCallbacks,
         m_removingFriend,m_showingXTitleInvite,m_acceptedInvite,m_declinedInvite;
};
void UIOnlineEAM_Options::AnswerFriendRequest()
{
    DialogInterface::ShowThreeButtons(GetPackageName(),"3button",dialog_none,FE_KEY_OL_BLOCK,FE_KEY_DECLINE,FE_KEY_ACCEPT,10,3,2,DIALOG_MESSAGE_NOTHING,first_dialog_button3,FE_KEY_OL_ANSWER_FRIEND_REQUEST);
}

UIOnlineEAM_Options::UIOnlineEAM_Options(ScreenConstructorData* sd)
    : MenuScreen(sd),msgHandle(0),m_complete(false),
      m_optionScroller(GetPackageName(),0,0,true,true,false,false),
      m_exitToParent(false),m_challengeState(eCHALLENGE_STATE_NONE),
      m_enteringChallenge(false),m_viewingModalDialog(false),m_bDontDisplayCancelledCallbacks(false),
      m_removingFriend(false),m_showingXTitleInvite(false),m_acceptedInvite(false),m_declinedInvite(false)
{
    m_HLB_ApiRef=BuddyCore::instance()->getApiRef();
    Setup();
    const char* currentPackageName=GetPackageName();
    FEPrintf(currentPackageName,static_cast<int>(FEngHashString("OPTION_NAME_1")),"%s",gBuddySettings.buddyName);
    m_optionScroller.Update(true);
    m_optionScroller.SetClickToSelectMode(true);
}

UIOnlineEAM_Options::~UIOnlineEAM_Options()
{
    m_bDontDisplayCancelledCallbacks=true;
    CloseWaitingDialog(true);
}

void UIOnlineEAM_Options::ShowWaitingForCallbackDialog(unsigned int StringHash,char* pString)
{
    char Msg[256];
    bSPrintf(Msg,GetLocalizedString(StringHash),pString);
    msgHandle=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_cancel,FE_MESSENGER_CANCEL_PENDING_REQUEST,FE_MESSENGER_CANCEL_PENDING_REQUEST,Msg);
}

void UIOnlineEAM_Options::DisplayError(int ErrorCode)
{
    if (m_bDontDisplayCancelledCallbacks && ErrorCode==-108) return;
    DisplayHLBerrorType(GetPackageName(),ErrorCode);
}

void UIOnlineEAM_Options::ScrollOptions(int direction)
{
    if (direction<0) m_optionScroller.ScrollPrev();
    else if (direction>0) m_optionScroller.ScrollNext();
    m_optionScroller.HighlightSelected();
    m_optionScroller.Update(true);
}

void UIOnlineEAM_Options::Setup()
{
    char sztemp[32];
    for (int i=0;i<7;++i) {
        ScrollerSlot* slot=::new (__FILE__,__LINE__) ScrollerSlot;
        FEngSNPrintf(sztemp,32,"option_%d",i+1);
        const char* currentPackageName=GetPackageName();
        FEString* feString=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(feString);
        FEngSNPrintf(sztemp,32,"Button%d",i+1);
        currentPackageName=GetPackageName();
        slot->SetBacking(FEngLookupObject(currentPackageName,FEHashUpper(sztemp)));
        m_optionScroller.AddSlot(slot);
    }
    PopulateOptions();
}

void UIOnlineEAM_Options::PopulateOptions()
{
    OptionScrollerData* thisDatum=static_cast<OptionScrollerData*>(m_optionScroller.GetSelectedDatum());
    int lastSelectedIndex=-1;
    if (thisDatum) lastSelectedIndex=thisDatum->m_index;
    char sztemp[64]={0};
    FEngSNPrintf(sztemp,64," ");
    m_optionScroller.UnHighlightSelected();
    m_optionScroller.DeleteScrollerData();
    int numOptions=0;
    unsigned int optionHash;
    for (int i=0;i<7;) {
        const int nextIndex=i+1;
        optionHash=FEngHashString("OPTION_%d",nextIndex);
        bool addData=false;
        const char* currentPackageName;
        switch (i) {
        case 1:addData=EvaluateGameInviteDisplayStatus(sztemp);break;
        case 0:
            if (!gBuddySettings.unreadMsgCount && (gBuddySettings.isBlocked || !gBuddySettings.isRealBuddy)) {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"-BLOCKED-");
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_TEXT_BLOCKED));
                break;
            }
            if (gBuddySettings.unreadMsgCount) {
                currentPackageName=GetPackageName();
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_READ_MESSAGE));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_READ_MESSAGE));
                addData=true;
            } else if (gBuddySettings.isInGroup) {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"Send Group Message");
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_SEND_GROUP_MESSAGE));
                addData=true;
            } else {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"Send Message");
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_TEXT_SEND_MESSAGE));
                addData=true;
            }
            break;
        case 2:break;
        case 3:
            if (gBuddySettings.isBlocked) break;
            currentPackageName=GetPackageName();
            if (gBuddySettings.isRealBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_REMOVE_FRIEND));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_REMOVE_FRIEND));
            } else if (gBuddySettings.IsIWannaBeHisBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_CANCEL_FRIEND_REQUEST));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_CANCEL_FRIEND_REQUEST));
            } else if (gBuddySettings.IsWannaBeMyBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_ANSWER_FRIEND_REQUEST));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_ANSWER_FRIEND_REQUEST));
            } else {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_SEND_FRIEND_REQUEST));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_SEND_FRIEND_REQUEST));
            }
            addData=true;
            break;
        case 4:
            FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_VIEW_STATS));
            addData=true;
            break;
        case 5:
            currentPackageName=GetPackageName();
            if (gBuddySettings.isBlocked) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_UNBLOCK));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_UNBLOCK));
            } else {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_BLOCK));
                FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_BLOCK));
            }
            addData=true;
            break;
        case 6:
            currentPackageName=GetPackageName();
            FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(FE_KEY_OL_FEEDBACK));
            FEngSNPrintf(sztemp,64,GetLocalizedString(FE_KEY_OL_FEEDBACK));
            addData=true;
            break;
        }
        if (addData) {
            thisDatum=::new (__FILE__,__LINE__) OptionScrollerData;
            thisDatum->AddData(sztemp,0);
            thisDatum->m_index=i;
            m_optionScroller.AddData(thisDatum);
            m_optionScroller.Enable(thisDatum);
            ++numOptions;
        }
        i=nextIndex;
    }
    for (int i=numOptions;i<7;++i) {
        optionHash=FEngHashString("OPTION_%d",i+1);
        FEPrintf(GetPackageName(),static_cast<int>(optionHash)," ");
    }
    m_optionScroller.Reset(true);
    if (lastSelectedIndex!=-1) {
        thisDatum=static_cast<OptionScrollerData*>(m_optionScroller.GetFirstDatum());
        unsigned int dataCount=m_optionScroller.GetNumData();
        for (unsigned int x=0;x<dataCount;++x) {
            if (thisDatum->m_index==lastSelectedIndex) {
                m_optionScroller.SetSelectedDatum(thisDatum);
                break;
            }
            thisDatum=static_cast<OptionScrollerData*>(thisDatum->GetNext());
        }
    }
    m_optionScroller.HighlightSelected();
    m_optionScroller.Update(true);
}

MenuScreen* CreateUIOnlineEAM_Options(ScreenConstructorData* sd)
{ return ::new ("UIOnlineEAM_Options", 0) UIOnlineEAM_Options(sd); }


template<void (UIOnlineEAM_Options::*method)(int,int)>
class options_hlb_op_callback {
public:
    static void call(HLBApiRefT* buddyRef,int op,int status,void* context)
    { (static_cast<UIOnlineEAM_Options*>(context)->*method)(op,status); }
};

void UIOnlineEAM_Options::UnBlockCB(int op ,int status)
{
    CloseWaitingDialog(false);
    char message[128]="";
    if (!status) {
        FEngSNPrintf(message,128,GetLocalizedString(FE_TEXT_BEEN_UNBLOCKED),gBuddySettings.buddyName);
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_ok,dialog_message_ok,message);
        gBuddyListHasChanged=1;
    } else DisplayError(status);
}

void UIOnlineEAM_Options::InviteBuddy(char* pName)
{
    int numBuddys=BuddyCore::instance()->GetNumRealBuddys();
    numBuddys+=BuddyCore::instance()->GetNumFriendRequests();
    if (numBuddys>=100) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,text_hash_ok,dialog_message_ok,dialog_message_ok,FE_TEXT_FRIEND_LIST_LIMIT);
        return;
    }
    int result=HLBListInviteBuddy(BuddyCore::instance()->getApiRef(),pName,
        &options_hlb_op_callback<&UIOnlineEAM_Options::InviteBuddyCB>::call,this);
    if (result) DisplayError(result);
    else ShowWaitingForCallbackDialog(FE_TEXT_SENDING_FRIEND_REQUEST,gBuddySettings.buddyName);
}

void UIOnlineEAM_Options::InviteBuddyCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (!status) {
        FEngApplyScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
        gBuddyListHasChanged=1;
        const char* currentPackageName=GetPackageName();
        DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,
            GetLocalizedString(FE_TEXT_FRIEND_REQUEST_SENT),gBuddySettings.buddyName);
    } else DisplayError(status);
    HLBListUnFlagTempBuddy(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,1);
}

void UIOnlineEAM_Options::RemoveFriendCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (status) { DisplayError(status);return; }
    gBuddyListHasChanged=1;
    FEObject* feObject=FEngResolvePackageObject(GetPackageName(),FE_MESSENGER_OPTIONS_PANEL);
    const char* package=GetPackageName();
    if (feObject) {
        cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,package,feObject);
        return;
    }
    cFEng::Get()->SendPackageNotification(FE_KEY_LEAVE_SCREEN,package,0);
}

void UIOnlineEAM_Options::AnswerInviteCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (!status) FEngApplyScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
    else DisplayError(status);
    gBuddyListHasChanged=1;
}

void UIOnlineEAM_Options::CancelInviteCB(int op ,int status )
{
    CloseWaitingDialog(false);
    cFEng::Get()->SendGameNotification(FE_CHALLENGE_INVITATION_COMPLETE,g_GameRoomName,FE_MSG_ALL_PLAYERS_UINT);
    m_challengeState=eCHALLENGE_STATE_CAN_SEND;
    gBuddyListHasChanged=1;
    FEngApplyScript(GetPackageName(),FE_KEY_SCREEN_ANIMATION_TARGET,FE_KEY_FORWARD,true);
}


void UIOnlineEAM_Options::CancelFriendRequest()
{
    int result=HLBListAnswerInvite(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,2,
        &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call,this);
    if (result) DisplayError(result);
    else {
        gBuddyListHasChanged=1;
        ShowWaitingForCallbackDialog(FE_TEXT_CANCELING_FRIEND_REQUEST,gBuddySettings.buddyName);
    }
}

void UIOnlineEAM_Options::OptionAction()
{
    switch (static_cast<OptionScrollerData*>(m_optionScroller.GetSelectedDatum())->m_index) {
    case 1:
        if (!(gBuddySettings.gameInviteFlags&BUDDY_NOTICE_RECEIVED) && !gBuddySettings.BuddyWantsToPlay)
            AnswerChallenge();
        else if (gBuddySettings.isRealBuddy) EvaluateGameInviteStatus();
        else gBuddyListHasChanged=1;
        break;
    case 0:
        if (!(static_cast<float>(static_cast<int>(static_cast<unsigned int>(RealTimer.GetPackedTime())-
                static_cast<unsigned int>(KBCreationTimer.GetPackedTime())))*static_cast<float>(0.00025f)
                <static_cast<float>(g_KBDelaySeconds)))
            cFEng::Get()->QueuePackagePush("OLX_Message.fng",0,0,false);
        break;
    case 2:break;
    case 3:
        if (gBuddySettings.isRealBuddy) {
            if (BuddyCore::instance()->InVoiceChat() && !cFEng::Get()->FindPackage(g_GameRoomName)) {
                const char* currentPackageName=GetPackageName();
                DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,
                    GetLocalizedString(FE_TEXT_END_VOICE_CHAT_BEFORE_REMOVAL));
            } else {
                const char* currentPackageName=GetPackageName();
                DialogInterface::ShowTwoButtons(currentPackageName,"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                    5,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,first_dialog_button2,GetLocalizedString(FE_TEXT_CONFIRM_REMOVE_FRIEND));
            }
        } else if (gBuddySettings.IsIWannaBeHisBuddy) CancelFriendRequest();
        else if (gBuddySettings.IsWannaBeMyBuddy) AnswerFriendRequest();
        else if (!gBuddySettings.isBlocked) InviteBuddy(gBuddySettings.buddyName);
        break;
    case 4:
        bStrCpy(gOtherPlayerName,gBuddySettings.buddyName);
        bShowPersonalStatsForOtherPlayerOverlay=true;
        cFEng::Get()->QueuePackagePush("OL_Rankings_Personal_Overlay.fng",0,0,false);
        break;
    case 5:
        if (!gBuddySettings.isBlocked) {
            if (gBuddySettings.IsWannaBeMyBuddy) {
                const char* package=GetPackageName();
                cFEng::Get()->QueueGameMessagePkg(10,cFEng::Get()->FindPackage(package));
            } else {
                char msg[512]={0};
                FEngSNPrintf(msg,512,GetLocalizedString(FE_TEXT_CONFIRM_BLOCK_PLAYER),gBuddySettings.buddyName);
                DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                    8,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,first_dialog_button2,msg);
            }
        } else {
            char msg[512]={0};
            FEngSNPrintf(msg,512,GetLocalizedString(FE_TEXT_CONFIRM_UNBLOCK_PLAYER),gBuddySettings.buddyName);
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,FE_KEY_COMMON_YES,FE_KEY_COMMON_NO,
                9,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,first_dialog_button2,msg);
        }
        break;
    case 6:
        cFEng::Get()->QueuePackagePush("OL_Feedback.fng",0,0,false);
        m_viewingModalDialog=true;
        break;
    }
}


bool UIOnlineEAM_Options::EvaluateGameInviteDisplayStatus(char* sztemp)
{
    bool bAlreadyInRoom=false;
    if (FEDatabase->GetOnlineSettings()->AppearOffline==true && !gBuddySettings.buddyState)
        return false;
    if (gBuddySettings.isBlocked && !(gBuddySettings.gameInviteFlags&BUDDY_NOTICE_RECEIVED) && !gBuddySettings.BuddyWantsToPlay)
        return false;
    if (!gBuddySettings.isRealBuddy) return false;
    bool inGameRoom=false;
    if (gBuddySettings.isInGroup) return false;
    if (FEngFindScreen(g_GameRoomName)) inGameRoom=true;
    RichPresenceMsg rpMsg=BuddyCore::instance()->GetRichPresence(&gBuddySettings);
    if (rpMsg.session[0]) bAlreadyInRoom=true;
    bool bOpenSlots=true;
    if (LobbyGames::Instance().GetMyGame()) {
        LobbyApiPlayT* myGame=LobbyGames::Instance().GetMyGame();
        if (myGame->iCount==myGame->iMaxsize) bOpenSlots=false;
    }
    FEngApplyScript(GetPackageName(),FE_GAME_ROOM_OPTION2,FE_KEY_UNHIGHLIGHT,true);
    if (inGameRoom && !bAlreadyInRoom) {
        if ((gBuddySettings.gameInviteFlags&ROSTER_FLAG_GAME_INVITE_SENT) || gBuddySettings.IWannaPlayBuddy) {
            FEngSetLanguageHash(GetPackageName(),FE_GAME_ROOM_OPTION2,FE_KEY_OL_CANCEL_INVITE);
            FEngSNPrintf(sztemp,32,GetLocalizedString(FE_KEY_OL_CANCEL_INVITE));
            return true;
        }
        if (!gBuddySettings.IsSameProduct || gBuddySettings.BuddyWantsToPlay || !bOpenSlots) return false;
        FEngSetLanguageHash(GetPackageName(),FE_GAME_ROOM_OPTION2,FE_KEY_OL_SEND_INVITE);
        FEngSNPrintf(sztemp,32,GetLocalizedString(FE_KEY_OL_SEND_INVITE));
        return true;
    }
    if ((gBuddySettings.gameInviteFlags&BUDDY_NOTICE_RECEIVED) || gBuddySettings.BuddyWantsToPlay) {
        FEngSetLanguageHash(GetPackageName(),FE_GAME_ROOM_OPTION2,FE_TEXT_VIEW_INVITE);
        FEngSNPrintf(sztemp,32,GetLocalizedString(FE_TEXT_VIEW_INVITE));
        return true;
    }
    if (gBuddySettings.isRealBuddy && bAlreadyInRoom && !rpMsg.isSessionPrivate && !inGameRoom) {
        FEngSetLanguageHash(GetPackageName(),FE_GAME_ROOM_OPTION2,FE_TEXT_JOIN_SESSION);
        FEngSNPrintf(sztemp,32,GetLocalizedString(FE_TEXT_JOIN_SESSION));
        return true;
    }
    FEngSNPrintf(sztemp,32,GetLocalizedString(FE_TEXT_INVITE));
    return false;
}

#include "../../../../online/OnlineMenuRuntime.hpp"
#include "../../../../online/OnlineMenuRuntime.hpp"
#include "../../../../online/OnlineMenuRuntime.hpp"
#include "../../../../online/OnlineMenuRuntime.hpp"
#include "../../../../online/OnlineMenuRuntime.hpp"
#include "../../../../online/OnlineMenuRuntime.hpp"
UIOnlineEAM_Options::OptionScrollerData::OptionScrollerData()
    : ScrollerDatum(),m_index(-1) {}

UIOnlineEAM_Options::OptionScrollerData::~OptionScrollerData() {}

#include "../../../../online/NetworkCore.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
extern "C" void HLBApiCancelOp(HLBApiRefT* api);

void UIOnlineEAM_Options::CloseWaitingDialog(bool bCancelBuddyOp)
{
    if (msgHandle && !NetworkCore::Instance().GetConnectionStatusPC())
    {
        MenuScreen* pDialogScreen = reinterpret_cast<MenuScreen*>(DialogInterface::FindDialogBox(msgHandle));
        if (pDialogScreen && cFEng::Get()->IsPackageInControl(pDialogScreen->GetPackageName()))
            DialogInterface::DismissDialog(msgHandle);
        else
        {
            DialogInterface::DismissDialog(msgHandle);
            cFEng::Get()->QueuePackagePop(1);
        }
        msgHandle = 0;
        cFEng* engine = cFEng::Get();
        FEPackage* package = cFEng::Get()->FindPackage(GetPackageName());
        engine->GetEngine()->SetProcessInput(package, true);
    }
    if (bCancelBuddyOp && BuddyCore::instance()->GetConnectedState() == connected
        && BuddyCore::instance()->getApiRef())
        HLBApiCancelOp(BuddyCore::instance()->getApiRef());
}

#include "../../../../online/LobbyGameSessions.hpp"
extern int onlineInvitationResult;
BuddySettings EA_Messenger_GetBuddySettings(HLBBudT* pBuddy);
int FEngMapJoyportToJoyParam(int joyport);

#include <cstring>
#include <cstddef>
struct ChallengeInfo
{
    bool isActive;
    int gameIdent,gameMode,ranked,numPlayers,collisionDetection;
    int performanceMatchingLevel,gameBreaker,numLaps;
    unsigned int eventHash;
    int trackDirection;
    char hostName[32],challengeName[32],gameRoomName[128],password[32];
    int privateSession;
    std::uint8_t challengeInvitationState;
};
extern ChallengeInfo* gSelfChallengeInfo;

void UIOnlineEAM_Options::EvaluateGameInviteStatus()
{
    BuddySettings current = EA_Messenger_GetBuddySettings(gBuddySettings.pBuddy);
    for (int i = 0; i < LobbyChat::Instance().GetNumReceivedInvites(); ++i)
    {
        Invite* invite = LobbyChat::Instance().GetReceivedInvite(i);
        if (!invite)
            break;
        bStrCmp(invite->player, current.buddyName);
    }

    if (!LobbyChat::Instance().GetReceivedInvite(gBuddySettings.buddyName, gBuddySettings.gameIdent))
    {
        RichPresenceMsg presence = BuddyCore::instance()->GetRichPresence(&gBuddySettings);
        if (gBuddySettings.isRealBuddy && presence.session[0])
        {
            FilterGameSessionParamsT filter(1, presence.session);
            filter.ignoreSessionFlags = true;
            LobbyGameSessions::Instance().FindSessions(filter, 0, 0);
            ChallengeInfo* challenge=::new (__FILE__,__LINE__) ChallengeInfo;
            if (challenge) {
                std::memset(challenge,0,offsetof(ChallengeInfo,gameIdent));
                gSelfChallengeInfo=challenge;
            } else gSelfChallengeInfo=0;
            bStrCpy(gSelfChallengeInfo->hostName, gBuddySettings.buddyName);
            bStrCpy(gSelfChallengeInfo->challengeName, presence.session);
            bStrCpy(gSelfChallengeInfo->password, presence.password);
            gSelfChallengeInfo->challengeInvitationState = 1;
        }
    }
    const int joyParam=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
    cFEng::Get()->QueuePackagePush("OL_Challenge.fng", 0, joyParam, false);
    onlineInvitationResult = 0;
}

struct InvitationList
{
    int numberOfInvitedPlayers;
    char* pInvitedPlayerNames[32];
    bool isXGameInvite[32];
    bool isInRoom[32];
};

extern InvitationList g_inviteList;
extern "C" int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response,void (*callback)(HLBApiRefT*,int,int,void*),void* context);

void UIOnlineEAM_Options::AnswerChallenge()
{
    char name[16] = {0};
    bStrNCpy(name, gBuddySettings.buddyName, sizeof(name));
    gBuddySettings = EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName));
    bStrNCpy(gBuddySettings.buddyName, name, sizeof(name));

    if (FEngFindScreen(g_GameRoomName))
    {
        if (!gBuddySettings.IWannaPlayBuddy && !(gBuddySettings.gameInviteFlags & ROSTER_FLAG_GAME_INVITE_SENT))
        {
            if (gBuddySettings.buddyState && gBuddySettings.IsSameProduct)
            {
                if (gBuddySettings.isPassive)
                {
                    char message[128] = {0};
                    FEngSNPrintf(message, sizeof(message), GetLocalizedString(FE_KEY_OL_IS_PLAYING), gBuddySettings.buddyName);
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                        dialog_message_ok, dialog_message_ok, message);
                    return;
                }
                int result = LobbyChat::Instance().SendGameInvite(gBuddySettings.buddyName);
                if (result == -13) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                        dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_ALREADY_IN_SESSION), gBuddySettings.buddyName);
                    return;
                }
                if (result == -16) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                        dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_INVITE_LIMIT));
                    return;
                }
                if (result == -14) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                        dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_DUPLICATE_PLAYER_INVITE));
                    return;
                }
                FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
            }
            else
            {
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                    dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_FRIEND_GAME_MISMATCH));
            }
            gBuddyListHasChanged = 1;
        }
        else if (gBuddySettings.IsSameProduct)
        {
            LobbyChat::Instance().CancelInvite(gBuddySettings.buddyName);
            cFEng::Get()->SendGameNotification(FE_CHALLENGE_INVITATION_COMPLETE, g_GameRoomName, FE_MSG_ALL_PLAYERS_UINT);
            gBuddyListHasChanged = 1;
            FEngApplyScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        }
        else
        {
            cFEng::Get()->SendGameNotification(FE_CHALLENGE_INVITATION_COMPLETE, g_GameRoomName, FE_MSG_ALL_PLAYERS_UINT);
            int result = HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
                2, &options_hlb_op_callback<&UIOnlineEAM_Options::CancelInviteCB>::call, this);
            if (!result)
            {
                ShowWaitingForCallbackDialog(FE_TEXT_CANCELING_GAME_INVITE, gBuddySettings.buddyName);
                for (int i = 0; i < g_inviteList.numberOfInvitedPlayers; ++i)
                {
                    if (g_inviteList.isXGameInvite[i] && !bStrCmp(g_inviteList.pInvitedPlayerNames[i], gBuddySettings.buddyName))
                        g_inviteList.isXGameInvite[i] = false;
                }
            }
            else DisplayError(result);
        }
    }
    else
    {
        RichPresenceMsg presence = BuddyCore::instance()->GetRichPresence(&gBuddySettings);
        if (gBuddySettings.isRealBuddy && presence.session[0] && !presence.isSessionPrivate)
        {
            FilterGameSessionParamsT filter(1, presence.session);
            LobbyGameSessions::Instance().FindSessions(filter, 0, 0);
            ChallengeInfo* challenge=::new (__FILE__,__LINE__) ChallengeInfo;
            if (challenge) {
                std::memset(challenge,0,offsetof(ChallengeInfo,gameIdent));
                gSelfChallengeInfo=challenge;
            } else gSelfChallengeInfo=0;
            bStrCpy(gSelfChallengeInfo->hostName, gBuddySettings.buddyName);
            bStrCpy(gSelfChallengeInfo->challengeName, presence.session);
            bStrCpy(gSelfChallengeInfo->password, presence.password);
            const int joyParam=FEngMapJoyportToJoyParam(FEDatabase->GetPlayersJoystickPort(0));
            cFEng::Get()->QueuePackagePush("OL_Challenge.fng", 0, joyParam, false);
        }
        else
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, text_hash_ok,
                DIALOG_MESSAGE_NOTHING, DIALOG_MESSAGE_NOTHING, GetLocalizedString(FE_TEXT_GAME_ROOM_REQUIRED_FOR_INVITE));
    }
}

extern unsigned char uIOnlineByte;
extern int gVOIP_InviteState;
extern "C" int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
extern "C" void HLBMsgListDeleteAll(HLBBudT* buddy,int readOnly);
extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT* challenge,int reason);
extern "C" int HLBListBlockBuddy(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
extern "C" int HLBListUnBlockBuddy(HLBApiRefT* api,const char* name,void (*callback)(HLBApiRefT*,int,int,void*),void* context);

void UIOnlineEAM_Options::BlockCB(int op , int status)
{
    CloseWaitingDialog(false);
    char text[256] = {0};
    if (!status)
    {
        for (int i = LobbyChat::Instance().GetNumReceivedInvites() - 1; i >= 0; --i)
        {
            Invite* invite = LobbyChat::Instance().GetReceivedInvite(i);
            if (!bStrCmp(invite->player, gBuddySettings.buddyName))
                LobbyChat::Instance().RespondToInvite(invite->player, invite->gameIdent, LobbyChatN::RESPONSE_DECLINE);
        }
        if (!LobbyChat::Instance().GetNumReceivedInvites())
            UpdateStatusIcons(1, false);
        if (BuddyCore::instance()->DoIHaveAVOIPInviteFromThisBuddy(gBuddySettings.buddyName))
        {
            gVOIP_InviteState = 0;
            LobbyChalDeclineChallenge(BuddyCore::instance()->GetLobbyChallengeApiRef(), 0);
            UpdateStatusIcons(2, false);
        }
        HLBMsgListDeleteAll(gBuddySettings.pBuddy, 0);
        FEngSNPrintf(text, sizeof(text), GetLocalizedString(FE_TEXT_PLAYER_BLOCKED),
            gBuddySettings.buddyName, gBuddySettings.buddyName);
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
            text_hash_ok, dialog_message_ok, dialog_message_ok, text);
        UpdateStatusIcons(0, false);
        gBuddyListHasChanged = 1;
    }
    else if (status == -5)
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
            text_hash_ok, dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_BLOCK_LIST_FULL));
    else
        DisplayError(status);

    if (FEngPackageIsPushed(cFEng::Get(), "OLX_Message.fng"))
    {
        cFEng::Get()->QueueGameMessagePkg(FE_KEY_EXIT_COMPLETE, cFEng::Get()->FindPackage("OLX_Message.fng"));
    }
}

void UIOnlineEAM_Options::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1, unsigned int param2)
{
    if (msg == FE_MSG_CANCEL_KEYBOARD_ENTRY)
    {
        cFEng::Get()->QueuePackagePop(1);
        return;
    }
    if (uIOnlineByte)
        m_viewingModalDialog = true;
    if (msg != FE_KEY_INPUT_NOTIFICATION && msg != FE_KEY_EXIT_COMPLETE &&
        msg != FE_CHALLENGE_INVITE_RESULT && msg != FE_MESSENGER_CLOSE_FRIEND_DIALOG && m_viewingModalDialog)
        return;

    switch (msg)
    {
    case 10:
    {
        char text[512] = {0};
        FEngSNPrintf(text, sizeof(text), GetLocalizedString(FE_TEXT_CONFIRM_BLOCK_PLAYER), gBuddySettings.buddyName);
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, FE_KEY_COMMON_YES,
            FE_KEY_COMMON_NO, 4, DIALOG_MESSAGE_NOTHING, DIALOG_MESSAGE_NOTHING, first_dialog_button2, text);
        break;
    }
    case 11:
        gVOIP_InviteState = gVOIP_InviteState ? 2 : 1;

    case 7:
        cFEng::Get()->QueuePackagePush("OL_VoiceChat.fng", 0, 0, false);
        break;
    case 6:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle = 0;
        }
        break;
    case 2:
        if (gBuddySettings.IsWannaBeMyBuddy)
        {
            if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 0,
            &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call, this))
                ShowWaitingForCallbackDialog(FE_TEXT_ACCEPTING_INVITE, gBuddySettings.buddyName);
        }
        else
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                text_hash_ok, dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_FRIEND_REQUEST_WITHDRAWN));
        break;
    case 3:
        if (gBuddySettings.IsWannaBeMyBuddy)
        {
            if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1,
            &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call, this))
                ShowWaitingForCallbackDialog(FE_TEXT_DECLINING_FRIEND_REQUEST, gBuddySettings.buddyName);
        }
        else
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                text_hash_ok, dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_FRIEND_REQUEST_WITHDRAWN));
        break;
    case 4:
        if (gBuddySettings.IsWannaBeMyBuddy)
        {
            if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 3,
                &options_hlb_op_callback<&UIOnlineEAM_Options::BlockCB>::call, this))
                ShowWaitingForCallbackDialog(FE_TEXT_BLOCKING_FRIEND_REQUEST, gBuddySettings.buddyName);
        }
        else
        {
            cFEng::Get()->QueueGameMessagePkg(8, cFEng::Get()->FindPackage(GetPackageName()));
        }
        break;
    case 5:
        RemoveFriend();
        break;
    case 8:
    {
        int result = HLBListBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
            &options_hlb_op_callback<&UIOnlineEAM_Options::BlockCB>::call, this);
        if (!result)
            ShowWaitingForCallbackDialog(FE_TEXT_BLOCKING, gBuddySettings.buddyName);
        else if (result == -5)
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                text_hash_ok, dialog_message_ok, dialog_message_ok, GetLocalizedString(FE_TEXT_BLOCKED_PLAYER_LIMIT));
        break;
    }
    case 9:
        if (!HLBListUnBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
            &options_hlb_op_callback<&UIOnlineEAM_Options::UnBlockCB>::call, this))
            ShowWaitingForCallbackDialog(FE_TEXT_UNBLOCKING, gBuddySettings.buddyName);
        break;
    case FE_KEY_BUTTON_PRESSED:
    case FE_MSG_PAD_ACCEPT:
        OptionAction();
        break;
    case FE_KEY_INIT_COMPLETE:
        PopulateOptions();
        break;
    case dialog_message_ok:
        FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        break;
    case FE_MESSENGER_INVITE_EXPIRED:
        if (m_showingXTitleInvite && !m_acceptedInvite && !m_declinedInvite)
        {
            if (msgHandle)
            {
                DialogInterface::DismissDialog(msgHandle);
                msgHandle = 0;
            }
            m_showingXTitleInvite = false;
            BuddyCore::instance()->DisplayRevokedInvite(gBuddySettings.buddyName);
        }
        break;
    case FE_MESSENGER_CLOSE_FRIEND_DIALOG:
        if (m_viewingModalDialog)
        {
            m_viewingModalDialog = false;
            m_optionScroller.HighlightSelected();
        }
        break;
    case FE_KEY_PAD_DOWN:
        ScrollOptions(1);
        break;
    case FE_KEY_PAD_UP:
        ScrollOptions(-1);
        break;
    case FE_CHALLENGE_INVITE_RESULT:
        if (!gSelfChallengeInfo)
        {
            for (int i = 0; i < LobbyChat::Instance().GetNumReceivedInvites(); ++i)
            {
                Invite* invite = LobbyChat::Instance().GetReceivedInvite(i);
                if (!invite) break;
                bStrCmp(invite->player, gBuddySettings.buddyName);
            }
        }
        m_exitToParent = true;
        m_enteringChallenge = true;
        break;
    case FE_KEY_PAD_BACK:
        FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        break;
    case FE_KEY_UPDATE_MOUSE_SELECTION:
        m_optionScroller.UpdateMousePC();
        break;
    case FE_CHALLENGE_EXPIRED:
        m_declinedInvite = true;
        msgHandle = 0;
        HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1, 0, 0);
        FEngSetScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        break;
    case FE_KEY_INPUT_NOTIFICATION:
        BuddyCore::instance()->UpdatePC();
        if (gBuddyListHasChanged && FEDatabase->GetOnlineSettings()->GetState() >= cOnlineSettings::OLS_LOBBY_LOGGED_IN)
        {
            HLBBudT* buddy = BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName);
            if (buddy)
                gBuddySettings = EA_Messenger_GetBuddySettings(buddy);
            else if (!m_removingFriend)
            {
                HLBListFlagTempBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1);
                gBuddySettings = EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName));
            }
            PopulateOptions();
        }
        if (m_exitToParent)
        {
            if (m_enteringChallenge)
                cFEng::Get()->SendGameNotification(FE_CHALLENGE_INVITE_RESULT, "OL_EAMessenger.fng", FE_MSG_ALL_PLAYERS_UINT);
            else
                cFEng::Get()->QueuePackagePop(1);
            m_exitToParent = false;
        }
        break;
    case FE_KEY_EXIT_COMPLETE:
        cFEng::Get()->SendGameNotification(FE_MESSENGER_USER_SELECTED, "OL_EAMessenger.fng", FE_MSG_ALL_PLAYERS_UINT);
        m_exitToParent = true;
        break;
    case FE_MESSENGER_CANCEL_PENDING_REQUEST:
        CloseWaitingDialog(true);
        break;
    }
}

void UIOnlineEAM_Options::RemoveFriend()
{
    m_removingFriend = true;
    LobbyChat::Instance().CancelInvite(gBuddySettings.buddyName);
    for (int i = LobbyChat::Instance().GetNumReceivedInvites() - 1; i >= 0; --i)
    {
        Invite* invite = LobbyChat::Instance().GetReceivedInvite(i);
        if (!bStrCmp(invite->player, gBuddySettings.buddyName))
            LobbyChat::Instance().RespondToInvite(invite->player, invite->gameIdent, LobbyChatN::RESPONSE_DECLINE);
    }
    if (!LobbyChat::Instance().GetNumReceivedInvites())
        UpdateStatusIcons(1, false);
    if (BuddyCore::instance()->DoIHaveAVOIPInviteFromThisBuddy(gBuddySettings.buddyName))
    {
        gVOIP_InviteState = 0;
        LobbyChalDeclineChallenge(BuddyCore::instance()->GetLobbyChallengeApiRef(), 0);
        UpdateStatusIcons(2, false);
    }
    HLBMsgListDeleteAll(gBuddySettings.pBuddy, 0);
    if (!BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName))
    {
        m_removingFriend = false;
        gBuddyListHasChanged = 1;
        FEngApplyScript(GetPackageName(), FE_KEY_SCREEN_ANIMATION_TARGET, FE_KEY_FORWARD, true);
        return;
    }
    int result = BuddyCore::instance()->RemoveBuddyPC(gBuddySettings.buddyName, 4,
        &options_hlb_op_callback<&UIOnlineEAM_Options::RemoveFriendCB>::call, this);
    if (result)
        DisplayError(result);
    else
        ShowWaitingForCallbackDialog(FE_TEXT_REMOVING_FRIEND_LIST, gBuddySettings.buddyName);
    gBuddyListHasChanged = 1;
}
