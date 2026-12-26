#include "../../../../Identifiers/FrontEnd.hpp"
#include "../../../../Identifiers/MenuText.hpp"
#include "../../../../online/BuddyCore.hpp"
#include "../../../../../bware/inc/bware.hpp"
#include <cstdarg>
char* GetLocalizedString(unsigned int string_label);

int gVOIP_InviteState=0;
int gBuddyListHasChanged=0;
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

void DisplayHLBerrorType(const char* pkgName,int errorNum)
{
    char* msg=0;
    switch (errorNum) {
    case -108:
        if (BuddyCore::instance()->GetConnectedState()==disconnected) return;
        msg=GetLocalizedString(FE_TEXT_ACTION_CANCELLED);
        break;
    case -5:
        msg=GetLocalizedString(FE_TEXT_PLAYER_FULL_FRIENDS_LIST);
        break;
    }
    if (!msg) msg=GetLocalizedString(FE_TEXT_SERVER_COMMUNICATION_ERROR);
    DialogInterface::ShowOneButton(pkgName,"",dialog_alert,text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,msg);
}

#include "../../../../online/LobbyChat.hpp"
extern "C" {
    const char* HLBBudGetName(HLBBudT* buddy);
    unsigned int HLBBudGetGameInviteFlags(HLBBudT* buddy);
    int HLBBudGetVOIPState(HLBBudT* buddy);
    int HLBBudCanVoiceChat(HLBBudT* buddy);
    int HLBBudTempBuddyIs(HLBBudT* buddy,int flags);
    int HLBBudIsTemporary(HLBBudT* buddy);
    int HLBBudIsIWannaBeHisBuddy(HLBBudT* buddy);
    int HLBBudIsWannaBeMyBuddy(HLBBudT* buddy);
    int HLBBudIsBlocked(HLBBudT* buddy);
    int HLBBudIsRealBuddy(HLBBudT* buddy);
    char* HLBBudGetTitle(HLBBudT* buddy);
    int HLBBudIsInGroup(HLBBudT* buddy);
    int HLBBudGetState(HLBBudT* buddy);
    int HLBBudIsPassive(HLBBudT* buddy);
    int HLBBudIsAvailableForChat(HLBBudT* buddy);
    int HLBBudIsSameProduct(HLBBudT* buddy);
    int HLBBudIsJoinable(HLBBudT* buddy);
    int HLBBudIsNoReplyBud(HLBBudT* buddy);
    void HLBBudGetPresence(HLBBudT* buddy,char* destination);
    int HLBBudGetPresenceExtra(HLBBudT* buddy,char* destination,int capacity);
    int HLBMsgListGetUnreadCount(HLBBudT* buddy);
    int HLBMsgListGetTotalCount(HLBBudT* buddy);
}

BuddySettings EA_Messenger_GetBuddySettings(HLBBudT* pBuddy)
{
    BuddySettings settings = {};
    if (pBuddy) {
        settings.pBuddy=pBuddy;
        bStrCpy(settings.buddyName,HLBBudGetName(pBuddy));
        settings.gameInviteFlags=HLBBudGetGameInviteFlags(pBuddy);
        settings.voipState=HLBBudGetVOIPState(pBuddy);
        settings.canVoiceChat=HLBBudCanVoiceChat(pBuddy);
        const int sessionBuddy=64;
        settings.isTemporary=HLBBudTempBuddyIs(pBuddy,sessionBuddy) |
            HLBBudIsWannaBeMyBuddy(pBuddy) | HLBBudIsIWannaBeHisBuddy(pBuddy) |
            HLBBudIsTemporary(pBuddy);
        settings.isBlocked=HLBBudIsBlocked(pBuddy);
        settings.isRealBuddy=HLBBudIsRealBuddy(pBuddy);
        settings.IsWannaBeMyBuddy=HLBBudIsWannaBeMyBuddy(pBuddy);
        settings.IsIWannaBeHisBuddy=HLBBudIsIWannaBeHisBuddy(pBuddy);
        if (settings.isRealBuddy && (settings.IsWannaBeMyBuddy || settings.IsIWannaBeHisBuddy))
        {
            settings.IsWannaBeMyBuddy=0;
            settings.IsIWannaBeHisBuddy=0;
        }
        settings.gameBuddyIsPlaying=HLBBudGetTitle(pBuddy);
        settings.isInGroup=HLBBudIsInGroup(pBuddy);
        settings.buddyState=HLBBudGetState(pBuddy);
        settings.isPassive=HLBBudIsPassive(pBuddy);
        settings.IsAvailableForChat=HLBBudIsAvailableForChat(pBuddy);
        settings.IsSameProduct=HLBBudIsSameProduct(pBuddy);
        settings.IsJoinable=HLBBudIsJoinable(pBuddy);
        settings.IsNoReplyBud=HLBBudIsNoReplyBud(pBuddy);
        HLBBudGetPresence(pBuddy,settings.presence);
        HLBBudGetPresenceExtra(pBuddy,settings.presenceExtra,sizeof settings.presenceExtra);
        settings.unreadMsgCount=HLBMsgListGetUnreadCount(pBuddy);
        settings.totalMsgCount=HLBMsgListGetTotalCount(pBuddy);
        for (int i=0;i<LobbyChat::Instance().GetNumReceivedInvites();++i)
        {
            Invite* invite=LobbyChat::Instance().GetReceivedInvite(static_cast<unsigned int>(i));
            if (invite && !bStrCmp(invite->player,settings.buddyName))
            {
                settings.BuddyWantsToPlay=1;
                settings.gameIdent=invite->gameIdent;
                break;
            }
        }
        if (LobbyChat::Instance().GetSentInvite(settings.buddyName))
            settings.IWannaPlayBuddy=1;
    }
    return settings;
}

BuddySettings EA_Messenger_GetBuddySettingsByName(const char* name)
{
    return EA_Messenger_GetBuddySettings(BuddyCore::instance()->getBuddyByName(name));
}

BuddySettings gBuddySettings;

#pragma bss_seg(push, ".bss$X21")
const char* gNewBuddyName;
#pragma bss_seg(pop)

#include "../../../../online/OnlineMenuRuntime.hpp"

int onlineInvitationResult;

float g_KBDelaySeconds=0.75f;
