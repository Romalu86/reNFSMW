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
char* GetLocalizedString(unsigned int);
extern BuddySettings gBuddySettings;
extern int gBuddyListHasChanged;
extern const char* const g_GameRoomName;
extern Timer KBCreationTimer;
extern float g_KBDelaySeconds;
extern char gOtherPlayerName[16];
extern bool bShowPersonalStatsForOtherPlayerOverlay;
extern "C" int HLBListInviteBuddy(HLBApiRefT*,const char*,void (*)(HLBApiRefT*,int,int,void*),void*);
extern "C" int HLBListUnFlagTempBuddy(HLBApiRefT*,const char*,int);
extern "C" int HLBListAnswerInvite(HLBApiRefT*,const char*,int,void (*)(HLBApiRefT*,int,int,void*),void*);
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
    DialogInterface::ShowThreeButtons(GetPackageName(),"3button",dialog_none,0x308DB484u,0x2C119933u,0x4F876B6Fu,10,3,2,0xFFFFFFFFu,first_dialog_button3,0xF8BCEE28u);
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
    msgHandle=DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x1A294DADu,0xCA4CB0DDu,0xCA4CB0DDu,Msg);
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
        FEString* str=FEngLookupString(currentPackageName,static_cast<int>(FEHashUpper(sztemp)));
        slot->AddData(str);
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
    for (int i=0;i<7;++i) {
        optionHash=FEngHashString("OPTION_%d",i+1);
        bool addData=false;
        const char* currentPackageName;
        switch (i) {
        case 1:addData=EvaluateGameInviteDisplayStatus(sztemp);break;
        case 0:
            if (!gBuddySettings.unreadMsgCount && (gBuddySettings.isBlocked || !gBuddySettings.isRealBuddy)) {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"-BLOCKED-");
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x7087CE45u));
                break;
            }
            if (gBuddySettings.unreadMsgCount) {
                currentPackageName=GetPackageName();
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0x748BC8B9u));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x748BC8B9u));
                addData=true;
            } else if (gBuddySettings.isInGroup) {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"Send Group Message");
                FEngSNPrintf(sztemp,64,GetLocalizedString(0xB8ED90F3u));
                addData=true;
            } else {
                FEPrintf(GetPackageName(),static_cast<int>(optionHash),"Send Message");
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x12107FFEu));
                addData=true;
            }
            break;
        case 2:break;
        case 3:
            if (gBuddySettings.isBlocked) break;
            currentPackageName=GetPackageName();
            if (gBuddySettings.isRealBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0xAB6C5A1Eu));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0xAB6C5A1Eu));
            } else if (gBuddySettings.IsIWannaBeHisBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0xE59BFB1Eu));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0xE59BFB1Eu));
            } else if (gBuddySettings.IsWannaBeMyBuddy) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0xF8BCEE28u));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0xF8BCEE28u));
            } else {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0x333F7902u));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x333F7902u));
            }
            addData=true;
            break;
        case 4:
            FEngSNPrintf(sztemp,64,GetLocalizedString(0x9633E6C2u));
            addData=true;
            break;
        case 5:
            currentPackageName=GetPackageName();
            if (gBuddySettings.isBlocked) {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0x452383E7u));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x452383E7u));
            } else {
                FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0x308DB484u));
                FEngSNPrintf(sztemp,64,GetLocalizedString(0x308DB484u));
            }
            addData=true;
            break;
        case 6:
            currentPackageName=GetPackageName();
            FEPrintf(currentPackageName,static_cast<int>(optionHash),GetLocalizedString(0x6353F07Eu));
            FEngSNPrintf(sztemp,64,GetLocalizedString(0x6353F07Eu));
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
    static void call(HLBApiRefT*,int op,int status,void* context)
    { (static_cast<UIOnlineEAM_Options*>(context)->*method)(op,status); }
};

void UIOnlineEAM_Options::UnBlockCB(int op ,int status)
{
    CloseWaitingDialog(false);
    char message[128]="";
    if (!status) {
        FEngSNPrintf(message,128,GetLocalizedString(0xA4B092EEu),gBuddySettings.buddyName);
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x34DC1BECu,0x34DC1BECu,message);
        gBuddyListHasChanged=1;
    } else DisplayError(status);
}

void UIOnlineEAM_Options::InviteBuddy(char* pName)
{
    int numBuddys=BuddyCore::instance()->GetNumRealBuddys();
    numBuddys+=BuddyCore::instance()->GetNumFriendRequests();
    if (numBuddys>=100) {
        DialogInterface::ShowOneButton(GetPackageName(),"",dialog_alert,0x417B2601u,0x34DC1BECu,0x34DC1BECu,0x6AA4C280u);
        return;
    }
    int result=HLBListInviteBuddy(BuddyCore::instance()->getApiRef(),pName,
        &options_hlb_op_callback<&UIOnlineEAM_Options::InviteBuddyCB>::call,this);
    if (result) DisplayError(result);
    else ShowWaitingForCallbackDialog(0xA948A646u,gBuddySettings.buddyName);
}

void UIOnlineEAM_Options::InviteBuddyCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (!status) {
        FEngApplyScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
        gBuddyListHasChanged=1;
        const char* currentPackageName=GetPackageName();
        DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,
            GetLocalizedString(0x84706D98u),gBuddySettings.buddyName);
    } else DisplayError(status);
    HLBListUnFlagTempBuddy(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,1);
}

void UIOnlineEAM_Options::RemoveFriendCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (status) { DisplayError(status);return; }
    gBuddyListHasChanged=1;
    FEObject* object=FEngResolvePackageObject(GetPackageName(),0xF015108Au);
    const char* package=GetPackageName();
    if (object) {
        cFEng::Get()->SendPackageNotification(0x587C018Bu,package,object);
        return;
    }
    cFEng::Get()->SendPackageNotification(0x587C018Bu,package,0);
}

void UIOnlineEAM_Options::AnswerInviteCB(int op ,int status)
{
    CloseWaitingDialog(false);
    if (!status) FEngApplyScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
    else DisplayError(status);
    gBuddyListHasChanged=1;
}

void UIOnlineEAM_Options::CancelInviteCB(int op ,int status )
{
    CloseWaitingDialog(false);
    cFEng::Get()->SendGameNotification(0xF9E94D58u,g_GameRoomName,0xFFu);
    m_challengeState=eCHALLENGE_STATE_CAN_SEND;
    gBuddyListHasChanged=1;
    FEngApplyScript(GetPackageName(),0x47FF4E7Cu,0xDE6EFF34u,true);
}


void UIOnlineEAM_Options::CancelFriendRequest()
{
    int result=HLBListAnswerInvite(BuddyCore::instance()->getApiRef(),gBuddySettings.buddyName,2,
        &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call,this);
    if (result) DisplayError(result);
    else {
        gBuddyListHasChanged=1;
        ShowWaitingForCallbackDialog(0x4B14AF4Eu,gBuddySettings.buddyName);
    }
}

void UIOnlineEAM_Options::OptionAction()
{
    switch (static_cast<OptionScrollerData*>(m_optionScroller.GetSelectedDatum())->m_index) {
    case 1:
        if (!(gBuddySettings.gameInviteFlags&0x00400000u) && !gBuddySettings.BuddyWantsToPlay)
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
                DialogInterface::ShowOneButton(currentPackageName,"",dialog_alert,0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,
                    GetLocalizedString(0x713B9C46u));
            } else {
                const char* currentPackageName=GetPackageName();
                DialogInterface::ShowTwoButtons(currentPackageName,"",dialog_alert,0x70E01038u,0x417B25E4u,
                    5,0xFFFFFFFFu,0xFFFFFFFFu,first_dialog_button2,GetLocalizedString(0xCD787311u));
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
                FEngSNPrintf(msg,512,GetLocalizedString(0x8D0A8371u),gBuddySettings.buddyName);
                DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x70E01038u,0x417B25E4u,
                    8,0xFFFFFFFFu,0xFFFFFFFFu,first_dialog_button2,msg);
            }
        } else {
            char msg[512]={0};
            FEngSNPrintf(msg,512,GetLocalizedString(0x121F05D4u),gBuddySettings.buddyName);
            DialogInterface::ShowTwoButtons(GetPackageName(),"",dialog_alert,0x70E01038u,0x417B25E4u,
                9,0xFFFFFFFFu,0xFFFFFFFFu,first_dialog_button2,msg);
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
    if (gBuddySettings.isBlocked && !(gBuddySettings.gameInviteFlags&0x00400000u) && !gBuddySettings.BuddyWantsToPlay)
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
    FEngApplyScript(GetPackageName(),0x4B4E3889u,0x7AB5521Au,true);
    if (inGameRoom && !bAlreadyInRoom) {
        if ((gBuddySettings.gameInviteFlags&0x00020000u) || gBuddySettings.IWannaPlayBuddy) {
            FEngSetLanguageHash(GetPackageName(),0x4B4E3889u,0x5632D96Du);
            FEngSNPrintf(sztemp,32,GetLocalizedString(0x5632D96Du));
            return true;
        }
        if (!gBuddySettings.IsSameProduct || gBuddySettings.BuddyWantsToPlay || !bOpenSlots) return false;
        FEngSetLanguageHash(GetPackageName(),0x4B4E3889u,0x3438B351u);
        FEngSNPrintf(sztemp,32,GetLocalizedString(0x3438B351u));
        return true;
    }
    if ((gBuddySettings.gameInviteFlags&0x00400000u) || gBuddySettings.BuddyWantsToPlay) {
        FEngSetLanguageHash(GetPackageName(),0x4B4E3889u,0xC48A4103u);
        FEngSNPrintf(sztemp,32,GetLocalizedString(0xC48A4103u));
        return true;
    }
    if (gBuddySettings.isRealBuddy && bAlreadyInRoom && !rpMsg.isSessionPrivate && !inGameRoom) {
        FEngSetLanguageHash(GetPackageName(),0x4B4E3889u,0x23C37B11u);
        FEngSNPrintf(sztemp,32,GetLocalizedString(0x23C37B11u));
        return true;
    }
    FEngSNPrintf(sztemp,32,GetLocalizedString(0x6729A51Eu));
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
extern "C" void HLBApiCancelOp(HLBApiRefT*);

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
BuddySettings EA_Messenger_GetBuddySettings(HLBBudT*);
int FEngMapJoyportToJoyParam(int);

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
static_assert(sizeof(InvitationList)==196,"Native32 pointers and two32-byte flag arrays");
extern InvitationList g_inviteList;
extern "C" int HLBListAnswerGameInvite(HLBApiRefT*,const char*,int,void (*)(HLBApiRefT*,int,int,void*),void*);

void UIOnlineEAM_Options::AnswerChallenge()
{
    char name[16] = {0};
    bStrNCpy(name, gBuddySettings.buddyName, sizeof(name));
    gBuddySettings = EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(gBuddySettings.buddyName));
    bStrNCpy(gBuddySettings.buddyName, name, sizeof(name));

    if (FEngFindScreen(g_GameRoomName))
    {
        if (!gBuddySettings.IWannaPlayBuddy && !(gBuddySettings.gameInviteFlags & 0x20000u))
        {
            if (gBuddySettings.buddyState && gBuddySettings.IsSameProduct)
            {
                if (gBuddySettings.isPassive)
                {
                    char message[128] = {0};
                    FEngSNPrintf(message, sizeof(message), GetLocalizedString(0xA4CA09C8u), gBuddySettings.buddyName);
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                        0x34DC1BECu, 0x34DC1BECu, message);
                    return;
                }
                int result = LobbyChat::Instance().SendGameInvite(gBuddySettings.buddyName);
                if (result == -13) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                        0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0xE973EA37u), gBuddySettings.buddyName);
                    return;
                }
                if (result == -16) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                        0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0x89E3B31Fu));
                    return;
                }
                if (result == -14) {
                    DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                        0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0x02AD727Fu));
                    return;
                }
                FEngSetScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
            }
            else
            {
                DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                    0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0x97B25A02u));
            }
            gBuddyListHasChanged = 1;
        }
        else if (gBuddySettings.IsSameProduct)
        {
            LobbyChat::Instance().CancelInvite(gBuddySettings.buddyName);
            cFEng::Get()->SendGameNotification(0xF9E94D58u, g_GameRoomName, 0xFFu);
            gBuddyListHasChanged = 1;
            FEngApplyScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
        }
        else
        {
            cFEng::Get()->SendGameNotification(0xF9E94D58u, g_GameRoomName, 0xFFu);
            int result = HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
                2, &options_hlb_op_callback<&UIOnlineEAM_Options::CancelInviteCB>::call, this);
            if (!result)
            {
                ShowWaitingForCallbackDialog(0xED8E446Bu, gBuddySettings.buddyName);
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
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert, 0x417B2601u,
                0xFFFFFFFFu, 0xFFFFFFFFu, GetLocalizedString(0xD831EAB3u));
    }
}

extern unsigned char uIOnlineByte;
extern int gVOIP_InviteState;
extern "C" int HLBListFlagTempBuddy(HLBApiRefT*,const char*,int);
extern "C" void HLBMsgListDeleteAll(HLBBudT*,int);
extern "C" void LobbyChalDeclineChallenge(LobbyChalRefT*,int);
extern "C" int HLBListBlockBuddy(HLBApiRefT*,const char*,void (*)(HLBApiRefT*,int,int,void*),void*);
extern "C" int HLBListUnBlockBuddy(HLBApiRefT*,const char*,void (*)(HLBApiRefT*,int,int,void*),void*);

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
        FEngSNPrintf(text, sizeof(text), GetLocalizedString(0x050185F4u),
            gBuddySettings.buddyName, gBuddySettings.buddyName);
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
            0x417B2601u, 0x34DC1BECu, 0x34DC1BECu, text);
        UpdateStatusIcons(0, false);
        gBuddyListHasChanged = 1;
    }
    else if (status == -5)
        DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
            0x417B2601u, 0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0xD7A26411u));
    else
        DisplayError(status);

    if (FEngPackageIsPushed(cFEng::Get(), "OLX_Message.fng"))
    {
        cFEng::Get()->QueueGameMessagePkg(0xE1FDE1D1u, cFEng::Get()->FindPackage("OLX_Message.fng"));
    }
}

void UIOnlineEAM_Options::NotificationMessage(unsigned int msg, FEObject*, unsigned int, unsigned int)
{
    if (msg == 0xD15C04ECu)
    {
        cFEng::Get()->QueuePackagePop(1);
        return;
    }
    if (uIOnlineByte)
        m_viewingModalDialog = true;
    if (msg != 0xC98356BAu && msg != 0xE1FDE1D1u &&
        msg != 0x4FBEE42Au && msg != 0x7C42D6DBu && m_viewingModalDialog)
        return;

    switch (msg)
    {
    case 2:
        if (!gBuddySettings.IsWannaBeMyBuddy)
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0x2106E2FEu));
        else if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 0,
            &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call, this))
            ShowWaitingForCallbackDialog(0x91070FF2u, gBuddySettings.buddyName);
        break;
    case 3:
        if (!gBuddySettings.IsWannaBeMyBuddy)
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0x2106E2FEu));
        else if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1,
            &options_hlb_op_callback<&UIOnlineEAM_Options::AnswerInviteCB>::call, this))
            ShowWaitingForCallbackDialog(0xC744B7ABu, gBuddySettings.buddyName);
        break;
    case 4:
        if (gBuddySettings.IsWannaBeMyBuddy)
        {
            if (!HLBListAnswerInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 3,
                &options_hlb_op_callback<&UIOnlineEAM_Options::BlockCB>::call, this))
                ShowWaitingForCallbackDialog(0x7F1025E7u, gBuddySettings.buddyName);
        }
        else
        {
            cFEng* engine = cFEng::Get();
            engine->QueueGameMessagePkg(8, engine->FindPackage(GetPackageName()));
        }
        break;
    case 5:
        RemoveFriend();
        break;
    case 6:
        if (msgHandle)
        {
            DialogInterface::DismissDialog(msgHandle);
            msgHandle = 0;
        }
        break;
    case 8:
    {
        int result = HLBListBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
            &options_hlb_op_callback<&UIOnlineEAM_Options::BlockCB>::call, this);
        if (!result)
            ShowWaitingForCallbackDialog(0x78300EBFu, gBuddySettings.buddyName);
        else if (result == -5)
            DialogInterface::ShowOneButton(GetPackageName(), "", dialog_alert,
                0x417B2601u, 0x34DC1BECu, 0x34DC1BECu, GetLocalizedString(0xFBE5AD60u));
        break;
    }
    case 9:
        if (!HLBListUnBlockBuddy(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName,
            &options_hlb_op_callback<&UIOnlineEAM_Options::UnBlockCB>::call, this))
            ShowWaitingForCallbackDialog(0xA33AA702u, gBuddySettings.buddyName);
        break;
    case 10:
    {
        char text[512] = {0};
        FEngSNPrintf(text, sizeof(text), GetLocalizedString(0x8D0A8371u), gBuddySettings.buddyName);
        DialogInterface::ShowTwoButtons(GetPackageName(), "", dialog_alert, 0x70E01038u,
            0x417B25E4u, 4, 0xFFFFFFFFu, 0xFFFFFFFFu, first_dialog_button2, text);
        break;
    }
    case 11:
        gVOIP_InviteState = gVOIP_InviteState ? 2 : 1;
        
    case 7:
        cFEng::Get()->QueuePackagePush("OL_VoiceChat.fng", 0, 0, false);
        break;
    case 0x0C407210u:
    case 0x406415E3u:
        OptionAction();
        break;
    case 0x35F8620Bu:
        PopulateOptions();
        break;
    case 0x34DC1BECu:
    case 0x911AB364u:
        FEngSetScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
        break;
    case 0x1CAD26E2u:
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
    case 0x7C42D6DBu:
        if (m_viewingModalDialog)
        {
            m_viewingModalDialog = false;
            m_optionScroller.HighlightSelected();
        }
        break;
    case 0x72619778u:
        ScrollOptions(-1);
        break;
    case 0x911C0A4Bu:
        ScrollOptions(1);
        break;
    case 0x4FBEE42Au:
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
    case 0x9803F6E2u:
        m_optionScroller.UpdateMousePC();
        break;
    case 0x97C1B72Fu:
        m_declinedInvite = true;
        msgHandle = 0;
        HLBListAnswerGameInvite(BuddyCore::instance()->getApiRef(), gBuddySettings.buddyName, 1, 0, 0);
        FEngSetScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
        break;
    case 0xC98356BAu:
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
                cFEng::Get()->SendGameNotification(0x4FBEE42Au, "OL_EAMessenger.fng", 0xFFu);
            else
                cFEng::Get()->QueuePackagePop(1);
            m_exitToParent = false;
        }
        break;
    case 0xE1FDE1D1u:
        cFEng::Get()->SendGameNotification(0x7A548B3Fu, "OL_EAMessenger.fng", 0xFFu);
        m_exitToParent = true;
        break;
    case 0xCA4CB0DDu:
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
        FEngApplyScript(GetPackageName(), 0x47FF4E7Cu, 0xDE6EFF34u, true);
        return;
    }
    int result = BuddyCore::instance()->RemoveBuddyPC(gBuddySettings.buddyName, 4,
        &options_hlb_op_callback<&UIOnlineEAM_Options::RemoveFriendCB>::call, this);
    if (result)
        DisplayError(result);
    else
        ShowWaitingForCallbackDialog(0x0B8066FDu, gBuddySettings.buddyName);
    gBuddyListHasChanged = 1;
}
