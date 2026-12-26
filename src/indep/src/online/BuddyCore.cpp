#include "../Identifiers/Menus.hpp"
#include "../Identifiers/Network.hpp"
#include "../frontend/fenginterfaces/FEngInterface.hpp"
#include "../frontend/FEPackageManager.hpp"
#include <cstdarg>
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
char* GetLocalizedString(unsigned int string_label);
extern const char* const g_GameRoomName;
#include "BuddyCore.hpp"
#include "FixedText.h"
#include "PCMutexBoundary.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../frontend/menuscreens/common/FEMenuScreen.hpp"
#include "../misc/Timer.hpp"
extern int gBuddyListHasChanged;
extern "C" {
    void HLBApiUpdate(HLBApiRefT* api);
    void HLBApiCancelOp(HLBApiRefT* api);
    HLBBudT* HLBListGetBuddyByIndex(HLBApiRefT* api,int index);
    HLBBudT* HLBListGetBuddyByName(HLBApiRefT* api,const char* name);
    int HLBListGetBuddyCount(HLBApiRefT* api);
    int HLBBudIsRealBuddy(HLBBudT* buddy);
    int HLBBudIsBlocked(HLBBudT* buddy);
    int HLBBudIsTemporary(HLBBudT* buddy);
    int HLBBudIsWannaBeMyBuddy(HLBBudT* buddy);
    int HLBBudIsIWannaBeHisBuddy(HLBBudT* buddy);
    int HLBBudTempBuddyIs(HLBBudT* buddy,int flags);
    int HLBListFlagTempBuddy(HLBApiRefT* api,const char* name,int flags);
    int HLBApiPresenceSend(HLBApiRefT* api,HLBStatE presence,int extra,const char* text,int flags);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetNumber(const char* value,int defaultValue);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
}

BuddyCore::BuddyCore()
{
    for(int i=0;i<5;++i)std::memset(&m_invitedPlayers[i],0,4);
    HLBud=0;
    state=disconnected;
    connectcallback=0;
    m_lobbyChalRefT=0;
    m_lastVOIPstate=-1;
    for(int i=0;i<6;++i)std::memset(&m_voipChallenge[i],0,4);
    m_InVoiceChat=false;
    m_myVoiceChatChannel=0;
    m_buddyVoiceChatChannel=0;
    m_networkCableUnplugged=false;
    m_paused=false;
    std::memset(savedNames,0,sizeof(savedNames));
}

BuddyCore* BuddyCore::instance()
{
    static BuddyCore the;
    return &the;
}

void BuddyCore::handledisconnect()
{
    if(HLBud) {
        state=disconnected;
        HLBApiCancelOp(HLBud);
    }
}

void BuddyCore::debugoutput(const char* str )
{
    char time_buffer[16];
    bSPrintf(time_buffer,"%-6d: ",RealLoopCounter);
}

void BuddyCore::connectchanged(int op,int status)
{
    if(connectcallback) {
        connectcallback(status,connectcontext);
        if(status!=2)connectcallback=0;
    }
    if(op==1 && status==0)handledisconnect();
    gBuddyListHasChanged=1;
}

HLBBudT* BuddyCore::getBuddyByIndex(int index)
{
    if(HLBud && FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)return HLBListGetBuddyByIndex(HLBud,index);
    return 0;
}

HLBBudT* BuddyCore::getBuddyByName(const char* name)
{
    if(HLBud && FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN)return HLBListGetBuddyByName(HLBud,name);
    return 0;
}

LobbyChalRefT* BuddyCore::GetLobbyChallengeApiRef()
{
    return m_lobbyChalRefT;
}

int BuddyCore::GetNextAvailableVOIPSlot()
{
    for(int i=0;i<6;++i)if(!m_voipChallenge[i].isActive)return i;
    return -1;
}

bool BuddyCore::DoIHaveAVOIPInviteFromThisBuddy(char* buddyName)
{
    bool result=false;
    for(int i=0;i<6;++i)if(!bStrCmp(buddyName,m_voipChallenge[i].challengerName))result=true;
    return result;
}

VOIP_ChallengeInfo* BuddyCore::GetVOIPChallengeInfo(char* buddyName)
{
    for(int i=0;i<6;++i)if(!bStrCmp(buddyName,m_voipChallenge[i].challengerName))return &m_voipChallenge[i];
    return 0;
}

void BuddyCore::RemoveVOIPChallenge(char* buddyName)
{
    for(int i=0;i<6;++i)if(!bStrCmp(buddyName,m_voipChallenge[i].challengerName))std::memset(&m_voipChallenge[i],0,sizeof(VOIP_ChallengeInfo));
}

void BuddyCore::CountBuddys()
{
    m_realBuddys=0;
    m_tempBuddys=0;
    m_blockedBuddys=0;
    m_friendRequestBuddys=0;
    for(int i=0;i<HLBListGetBuddyCount(HLBud);++i) {
        HLBBudT* pBud=getBuddyByIndex(i);
        if(HLBBudIsRealBuddy(pBud))++m_realBuddys;
        if(HLBBudIsBlocked(pBud))++m_blockedBuddys;
        if(HLBBudIsTemporary(pBud))++m_tempBuddys;
        if(HLBBudIsWannaBeMyBuddy(pBud) || HLBBudIsIWannaBeHisBuddy(pBud))++m_friendRequestBuddys;
    }
}

int BuddyCore::GetNumRealBuddys()
{
    CountBuddys();
    return m_realBuddys;
}

int BuddyCore::GetNumberTempBuddys()
{
    CountBuddys();
    return m_tempBuddys;
}

int BuddyCore::GetNumBlockedBuddys()
{
    CountBuddys();
    return m_blockedBuddys;
}

int BuddyCore::GetNumFriendRequests()
{
    CountBuddys();
    return m_friendRequestBuddys;
}

void BuddyCore::AddTempBuddy(char* name,int tempType)
{
    HLBBudT* buddy=getBuddyByName(name);
    if(!buddy || !HLBBudTempBuddyIs(buddy,tempType)) {
        CountBuddys();
        BuddyCore* service=instance();
        HLBListFlagTempBuddy(service->HLBud,name,tempType);
    }
}

int BuddyCore::getBuddyCount()
{
    return HLBud?HLBListGetBuddyCount(HLBud):0;
}

void BuddyCore::setNetworkCableUnpluggedFlag()
{
    m_networkCableUnplugged=true;
}

void BuddyCore::clearEAMStatusIcons()
{
    MenuScreen::UpdateStatusIcons(0,false);
    MenuScreen::UpdateStatusIcons(1,false);
    MenuScreen::UpdateStatusIcons(2,false);
    MenuScreen::UpdateStatusIcons(3,false);
}

void BuddyCore::SetPresence(RichPresenceMsg richPresenceMsg,HLBStatE buddyState)
{
    char parms[80]={0};
    TagFieldSetNumber(parms,80,"E",richPresenceMsg.eventHash);
    TagFieldSetString(parms,80,"S",richPresenceMsg.session);
    TagFieldSetNumber(parms,80,"P",richPresenceMsg.isSessionPassworded);
    TagFieldSetString(parms,80,"W",richPresenceMsg.password);
    TagFieldSetNumber(parms,80,"V",richPresenceMsg.isSessionPrivate);
    TagFieldSetNumber(parms,80,"R",richPresenceMsg.isRacing);
    HLBApiPresenceSend(HLBud,buddyState,0,parms,0);
}

RichPresenceMsg BuddyCore::GetRichPresence(BuddySettings* buddySettings)
{
    RichPresenceMsg richPresenceMsg;
    richPresenceMsg.eventHash=TagFieldGetNumber(TagFieldFind(buddySettings->presence,"E"),0);
    TagFieldGetString(TagFieldFind(buddySettings->presence,"S"),richPresenceMsg.session,32,"");
    richPresenceMsg.isSessionPassworded=TagFieldGetNumber(TagFieldFind(buddySettings->presence,"P"),0);
    TagFieldGetString(TagFieldFind(buddySettings->presence,"W"),richPresenceMsg.password,32,"");
    richPresenceMsg.isSessionPrivate=TagFieldGetNumber(TagFieldFind(buddySettings->presence,"V"),0);
    richPresenceMsg.isRacing=TagFieldGetNumber(TagFieldFind(buddySettings->presence,"R"),0);
    return richPresenceMsg;
}

void BuddyCore::DisplayDeclinedInviteInGame(const char* name)
{
    char sztemp[128]={0};
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITE_DECLINED_IN_GAME),name);
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_DISMISS_BUDDY_INVITE,FE_KEY_DISMISS_BUDDY_INVITE,sztemp);
}

void BuddyCore::DisplayDeclinedInvite(const char* name)
{
    char sztemp[128]={0};
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITE_DECLINED),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_DISMISS_BUDDY_INVITE,FE_KEY_DISMISS_BUDDY_INVITE,sztemp);
}

void BuddyCore::DisplayBlockedInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITE_DECLINED),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_DISMISS_BUDDY_INVITE,FE_KEY_DISMISS_BUDDY_INVITE,sztemp);
}

void BuddyCore::DisplayTimedOutInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITATION_TIMED_OUT),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_DISMISS_BUDDY_INVITE,FE_KEY_DISMISS_BUDDY_INVITE,sztemp);
}

void BuddyCore::DisplayRevokedInvite(const char* name )
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITE_EXPIRED));
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_CLOSE_FRIEND_DIALOGUE,FE_KEY_CLOSE_FRIEND_DIALOGUE,sztemp);
}

void BuddyCore::DisplayBusyInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_INVITE_BUSY),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),text_hash_ok,FE_KEY_DISMISS_BUDDY_INVITE,FE_KEY_DISMISS_BUDDY_INVITE,sztemp);
}

void BuddyCore::DisplayVOIPChatEnded()
{
    char sztemp[128];
    if(FEngFindScreen(g_GameRoomName))return;
    FEngSNPrintf(sztemp,128,GetLocalizedString(FE_KEY_TEXT_VOICE_CHAT_ENDED));
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),text_hash_ok,DIALOG_MESSAGE_NOTHING,DIALOG_MESSAGE_NOTHING,sztemp);
}

void BuddyCore::UpdatePC()
{
    if (HLBud)
    {
        pcBuddyMutex.Lock();
        HLBApiUpdate(HLBud);
        pcBuddyMutex.Unlock();
    }
}

__declspec(align(4)) PCMutexBoundary pcBuddyMutex;
extern int gVOIP_InviteState;
extern "C" {
    unsigned int HLBBudGetGameInviteFlags(HLBBudT* buddy);
    const char* HLBBudGetName(HLBBudT* buddy);
    int HLBListAnswerGameInvite(HLBApiRefT* api,const char* name,int response,
        void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    int HLBApiRegisterBuddyChangeCallback(HLBApiRefT* api,
        void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    int HLBApiRegisterConnectCallback(HLBApiRefT* api,
        void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    int HLBApiRegisterGameInviteCallback(HLBApiRefT* api,
        void (*callback)(HLBApiRefT*,HLBBudT*,int,void*),void* context);
    void HLBApiDisconnect(HLBApiRefT* api);
    void HLBApiDestroy(HLBApiRefT* api);
    void LobbyChalDeclineChallenge(LobbyChalRefT* challenge,int reason);
    void LobbyChalDestroy(LobbyChalRefT* challenge);
}

void BuddyCore::disconnect()
{
    m_paused=false;
    if (!HLBud)
        return;
    m_InVoiceChat=false;
    gVOIP_InviteState=0;
    clearEAMStatusIcons();
    const int count=HLBud?HLBListGetBuddyCount(HLBud):0;
    for (int i=0;i<count;++i)
    {
        if (HLBud && FEDatabase->GetOnlineSettings()->GetState()>=
                         cOnlineSettings::OLS_LOBBY_LOGGED_IN)
        {
            HLBBudT* buddy=HLBListGetBuddyByIndex(HLBud,i);
            if (buddy && (HLBBudGetGameInviteFlags(buddy)&BUDDY_NOTICE_RECEIVED))
                HLBListAnswerGameInvite(HLBud,HLBBudGetName(buddy),1,0,0);
        }
    }
    if (HLBud)
    {
        state=disconnected;
        HLBApiCancelOp(HLBud);
    }
    HLBApiRegisterBuddyChangeCallback(HLBud,0,0);
    HLBApiRegisterConnectCallback(HLBud,0,0);
    HLBApiRegisterGameInviteCallback(HLBud,0,0);
    HLBApiDisconnect(HLBud);
    HLBApiDestroy(HLBud);
    state=disconnected;
    connectcallback=0;
    connectcontext=0;
    HLBud=0;
    m_InVoiceChat=false;
    gVOIP_InviteState=0;
    if (m_lobbyChalRefT)
    {
        LobbyChalDeclineChallenge(m_lobbyChalRefT,0);
        LobbyChalDestroy(m_lobbyChalRefT);
    }
    m_lobbyChalRefT=0;
    std::memset(savedNames,0,sizeof(savedNames));
    pcBuddyMutex.Destroy();
}

#include "LobbyRuntime.hpp"
#include "LobbyCore.hpp"
#include "LobbyGames.hpp"
#include "LobbyGameSessions.hpp"
#include "RichPresence.hpp"
#include "../EAXSound/EAXSound.hpp"

extern int onlineInvitationResult;
extern BuddySettings gBuddySettings;
struct BuddyApiMsgT
{
    int iType,iKind,iCode;
    unsigned int uTimeStamp,uUserFlags;
    const char* pData;
};
extern "C" {
    int HLBApiRegisterNewMsgCallback(HLBApiRefT* api,void (*callback)(HLBApiRefT*,BuddyApiMsgT*,void*),void* context);
    int HLBApiSuspend(HLBApiRefT* api);
    int HLBApiResume(HLBApiRefT* api);
    int HLBBudGetState(HLBBudT* buddy);
    void HLBMsgListDeleteAll(HLBBudT* buddy,int readOnly);
    void HLBApiPresenceDiff(HLBApiRefT* api,const char* text,const char* language);
    LobbyChalRefT* LobbyChalCreate(LobbyApiRefT* lobby,const char* persona,void (*callback)(LobbyChalRefT*,LobbyApiMsgT*,void*),void* context,unsigned int timeout);
    void LobbyChalBlockChallenge(LobbyChalRefT* challenge);
}

void BuddyCore::pause()
{
    if (m_paused) return;
    clearEAMStatusIcons();
    const int count=getBuddyCount();
    int saved=0;
    for (int i=0;i<count;++i) {
        HLBBudT* buddy=getBuddyByIndex(i);
        if (buddy && HLBBudIsTemporary(buddy) && saved<10)
            bStrCpy(savedNames[saved++],HLBBudGetName(buddy));
    }
    HLBApiCancelOp(HLBud);
    HLBApiRegisterBuddyChangeCallback(HLBud,0,0);
    HLBApiRegisterConnectCallback(HLBud,0,0);
    HLBApiRegisterGameInviteCallback(HLBud,0,0);
    HLBApiRegisterNewMsgCallback(HLBud,0,0);
    m_InVoiceChat=false;
    gVOIP_InviteState=0;
    if (m_lobbyChalRefT) {
        LobbyChalDeclineChallenge(m_lobbyChalRefT,0);
        LobbyChalDestroy(m_lobbyChalRefT);
    }
    m_lobbyChalRefT=0;
    HLBApiSuspend(HLBud);
    m_paused=true;
}

void BuddyCore::NotifyBuddyChange(HLBApiRefT* buddyRef,int op,int code,void* context) {
        static_cast<BuddyCore*>(context)->buddyListChangedCallback(op,code);
    }
void BuddyCore::NotifyConnect(HLBApiRefT* buddyRef,int op,int code,void* context) {
        static_cast<BuddyCore*>(context)->connectchanged(op,code);
    }
void BuddyCore::NotifyMessage(HLBApiRefT* buddyRef,BuddyApiMsgT* message,void* context) {
        static_cast<BuddyCore*>(context)->messageCallback(message);
    }
void BuddyCore::NotifyChallenge(LobbyChalRefT* lobbyChalRefT,LobbyApiMsgT* message,void* context) {
            static_cast<BuddyCore*>(context)->LobbyChallengeCB(message);
        }
void* BuddyCore::AllocateBuddy(int bytes) { return bMalloc(bytes,bytes>256000?0:8); }
void BuddyCore::FreeBuddy(void* memory) { bFree(memory); }
void BuddyCore::DebugBuddy(void* owner,const char* text) {
        static_cast<BuddyCore*>(owner)->debugoutput(text);
    }
__forceinline int BuddyCore::RegisterCallbacks()
{
    int status=HLBApiRegisterBuddyChangeCallback(HLBud,NotifyBuddyChange,this);
    if (status<=0) status=HLBApiRegisterConnectCallback(HLBud,NotifyConnect,this);
    if (status<=0) status=HLBApiRegisterGameInviteCallback(HLBud,gameinvite,this);
    if (status<=0) status=HLBApiRegisterNewMsgCallback(HLBud,NotifyMessage,this);
    return status;
}

__forceinline void BuddyCore::CreateChallenge()
{
    LobbyApiRefT* lobby=LobbyCore::Instance().GetLobbyApiRef();
    m_lobbyChalRefT=LobbyChalCreate(lobby,FEDatabase->GetOnlineSettings()->GetLobbyPersona(),
        NotifyChallenge,this,120000);
    BuddyCore* context=instance();
    LobbyChat& chat=LobbyChat::Instance();
    chat.inviteCBContext=context;
    chat.inviteCB=InviteCB;
}

int BuddyCore::resume()
{
    HLBApiResume(HLBud);
    const int status=RegisterCallbacks();
    if (status>0) {
        disconnect();
        return status;
    }
    CreateChallenge();
    for (unsigned i=0;i<sizeof(savedNames)/sizeof(savedNames[0]);++i) {
        const char* name=savedNames[i];
        if (bStrLen(name)>0 && bStrCmp(FEDatabase->GetOnlineSettings()->GetLobbyPersona(),name))
            HLBListFlagTempBuddy(HLBud,name,BUDDY_NOTICE_TEMPORARY);
    }
    std::memset(savedNames,0,sizeof(savedNames));
    if (HLBud) {
        HLBApiPresenceDiff(HLBud,"BlackBox Games","English");
        RichPresence::Instance()->Init();
    }
    m_paused=false;
    return 0;
}

#include "OnlineMutex.hpp"
extern OnlineMutex lobbyMutex;

void BuddyCore::buddyListChangedCallback(int op,int opStatus)
{
    int i;
    const int buddycount=HLBud?HLBListGetBuddyCount(HLBud):0;
    bool budRequestRec=false;
    for (i=0;i<buddycount;++i) {
        HLBBudT* pBud=HLBud && FEDatabase->GetOnlineSettings()->GetState()>=cOnlineSettings::OLS_LOBBY_LOGGED_IN
            ?HLBListGetBuddyByIndex(HLBud,i):0;
        if (pBud && !HLBBudIsRealBuddy(pBud) && HLBBudIsWannaBeMyBuddy(pBud) && !HLBBudIsBlocked(pBud)) {
            budRequestRec=true;
            HLBListFlagTempBuddy(HLBud,HLBBudGetName(pBud),1);
        }
    }
    for (i=0;i<10;++i) {
        LobbyChat& chat=LobbyChat::Instance();
        lobbyMutex.Lock(0);
        Invite* end=chat.sentInvites.EndOfList();
        Invite* thisInvite=chat.sentInvites.GetHead();
        int current=0;
        while(thisInvite!=end) {
            if(current==i)break;
            thisInvite=thisInvite->GetNext();
            ++current;
        }
        lobbyMutex.Unlock(0);
        thisInvite=thisInvite==end?0:thisInvite;
        if (!thisInvite) break;
        HLBBudT* thisBuddy=HLBListGetBuddyByName(HLBud,thisInvite->player);
        if (thisBuddy && !HLBBudGetState(thisBuddy)) {
            DisplayDeclinedInvite(thisInvite->player);
            LobbyChat::Instance().CancelInvite(thisInvite->player);
        }
    }
    if (budRequestRec) g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(86));
    MenuScreen::UpdateStatusIcons(3,budRequestRec);
    gBuddyListHasChanged=1;
}

void BuddyCore::messageCallback(BuddyApiMsgT* message)
{
    int icon=0;
    bool show=false;
    switch (message->iType) {
    case NET_TAG_CHAT:
        icon=0;
        show=true;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(86));
        break;
    case NET_TAG_INVITE:
        icon=3;
        show=true;
        break;
    }
    char name[32]={0};
    TagFieldGetString(TagFieldFind(message->pData,"USER"),name,sizeof(name),"unknown sender");
    HLBBudT* buddy=getBuddyByName(name);
    if (buddy && HLBBudIsBlocked(buddy)) {
        HLBMsgListDeleteAll(buddy,0);
        return;
    }
    MenuScreen::UpdateStatusIcons(icon,show);
    gBuddyListHasChanged=1;
}

void BuddyCore::gameinvite(HLBApiRefT* buddyRef,HLBBudT* bud,int action,void* context)
{
    BuddyCore* pBuddyCore=static_cast<BuddyCore*>(context);
    int icon=0;
    bool status=false;
    switch(action) {
    case BUDDY_NOTICE_DECLINED:
        pBuddyCore->DisplayDeclinedInvite(HLBBudGetName(bud));
        return;
    case BUDDY_NOTICE_RECEIVED_INT:
        icon=1;
        status=true;
        break;
    case BUDDY_NOTICE_TIMED_OUT:
        pBuddyCore->DisplayTimedOutInvite(HLBBudGetName(bud));

    case BUDDY_NOTICE_WITHDRAWN:
        icon=1;
        status=false;
        if (!bStrCmp(gBuddySettings.buddyName,HLBBudGetName(bud)) && FEngFindScreen("OL_FriendDialogue.fng"))
            cFEng::Get()->QueuePackageMessage(FE_KEY_CLOSE_FRIEND_DIALOGUE,"OL_FriendDialogue.fng",0);
        if (LobbyChat::Instance().GetNumReceivedInvites()) {
            gBuddyListHasChanged=1;
            return;
        }
        break;
    }
    MenuScreen::UpdateStatusIcons(icon,status);
    gBuddyListHasChanged=1;
}

void BuddyCore::InviteCB(const char* fromPlayer,int gameIdent,LobbyChatN::CBReason reason,void* context)
{
    BuddyCore& owner=*static_cast<BuddyCore*>(context);
    switch (reason) {
    case LobbyChatN::REASON_NEW_INVITE:
        if (!owner.getBuddyByName(fromPlayer)) HLBListFlagTempBuddy(owner.HLBud,fromPlayer,BUDDY_NOTICE_TEMPORARY);
        if (HLBBudIsBlocked(owner.getBuddyByName(fromPlayer))) {
            LobbyChat::Instance().RespondToInvite(fromPlayer,gameIdent,LobbyChatN::RESPONSE_DECLINE_BLOCK);
        } else {
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(87));
            MenuScreen::UpdateStatusIcons(1,true);
        }
        break;
    case LobbyChatN::REASON_CANCELLED_INVITE:
        cFEng::Get()->QueueGameMessage(FE_KEY_INVITE_CANCELLED,0,255);
        goto updateInviteIcon;
    case LobbyChatN::REASON_ACCEPTED_INVITE:
        cFEng::Get()->QueueGameMessage(FE_KEY_GAME_ROOM_INVITE_ACCEPTED,g_GameRoomName,255);
        break;
    case LobbyChatN::REASON_DECLINED_INVITE:
        if (FEngFindScreen(g_GameRoomName)) {
            LobbyGameSessions& sessions=LobbyGameSessions::Instance();
            const LobbyApiUserSetT* session=sessions.myCurrentSession.iIdent==-1 ? 0 : &sessions.myCurrentSession;
            LobbyGames::Instance();
            if (session) {
                for (int i=0;i<session->iCount;++i) {
                    const LobbyApiUserSetMemberT* player=sessions.GetMemberByIndex(i);
                    if (player && !bStrCmp(player->strPers,fromPlayer)) {
                        goto changed;
                    }
                }
                owner.DisplayDeclinedInvite(fromPlayer);
            }
        }
        break;
    case LobbyChatN::REASON_DECLINED_INVITE_AND_BLOCKED:
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayBlockedInvite(fromPlayer);
        break;
    case LobbyChatN::REASON_INVITE_TIMEOUT:
        cFEng::Get()->QueueGameMessage(FE_KEY_INVITE_EXPIRED,0,255);
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayTimedOutInvite(fromPlayer);
updateInviteIcon:
        if (!LobbyChat::Instance().GetReceivedInvite(0u)) MenuScreen::UpdateStatusIcons(1,false);
        break;
    case LobbyChatN::REASON_DECLINE_PLAYER_IN_GAME:
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayDeclinedInviteInGame(fromPlayer);
        break;
    default: break;
    }
changed:
    gBuddyListHasChanged=1;
}

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

void BuddyCore::LobbyChallengeCB(LobbyApiMsgT* pMesg)
{
    struct ChallengeParams {
        char gameName[128],buf[512],intaddr[64],extaddr[64];
    } fields;
    fields.buf[0]=0;
    memset(fields.buf+1,0,sizeof(fields.buf)-1);
    switch (pMesg->kind) {
    case NET_TAG_DECLINE:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        if (gVOIP_InviteState==1) cFEng::Get()->QueueGameMessage(FE_KEY_VOICE_INVITE_REPLY,"OL_VoiceChat.fng",255);
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_BLOCK:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        gVOIP_InviteState=0;
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_BUSY:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        gVOIP_InviteState=0;
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_CHALLENGE: {
        fields.gameName[0]=0;
        memset(fields.gameName+1,0,sizeof(fields.gameName)-1);
        TagFieldGetString(TagFieldFind(pMesg->pData,"PARM"),fields.buf,sizeof(fields.buf),"none");
        TagFieldGetString(TagFieldFind(fields.buf,"GAMENAME"),fields.gameName,sizeof(fields.gameName),"voip");
        if (bStrCmp(fields.gameName,"voip")) return;
        const int slot=GetNextAvailableVOIPSlot();
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.gameName,sizeof(fields.gameName),"unknown");
        AddTempBuddy(fields.gameName,2);
        if (HLBBudIsBlocked(getBuddyByName(fields.gameName))) {
            LobbyChalBlockChallenge(instance()->m_lobbyChalRefT);
            return;
        }
        if (slot<0) return;
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),m_voipChallenge[slot].challengerName,sizeof(m_voipChallenge[slot].challengerName),"unknown challenger");
        TagFieldGetString(TagFieldFind(fields.buf,"GAMENAME"),m_voipChallenge[slot].gameRoomName,sizeof(m_voipChallenge[slot].gameRoomName),"unknown game");
        CopyFixedText(m_voipChallenge[slot].hostName,fields.buf,sizeof(m_voipChallenge[slot].hostName)-1);
        m_voipChallenge[slot].hostName[sizeof(m_voipChallenge[slot].hostName)-1]=0;
        fields.extaddr[0]=0;
        fields.intaddr[0]=0;
        TagFieldGetString(TagFieldFind(fields.buf,"EXTHOSTNAME"),fields.extaddr,sizeof(fields.extaddr),"");
        TagFieldGetString(TagFieldFind(fields.buf,"INTHOSTNAME"),fields.intaddr,sizeof(fields.intaddr),"");
        MenuScreen::UpdateStatusIcons(2,true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(85));
        HLBListFlagTempBuddy(HLBud,m_voipChallenge[slot].challengerName,8);
        gBuddyListHasChanged=1;

        _ReadWriteBarrier();
        gVOIP_InviteState=2;
        return;
    }
    case NET_TAG_CANCEL: {
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        if (DoIHaveAVOIPInviteFromThisBuddy(const_cast<char*>(pMesg->pData))) {
            RemoveVOIPChallenge(const_cast<char*>(pMesg->pData));
            cFEng::Get()->QueueGameMessage(FE_KEY_VOICE_INVITE_REMOVED,0,255);
            gVOIP_InviteState=0;
        }
        gBuddyListHasChanged=1;
        MenuScreen::UpdateStatusIcons(2,false);
        return;
    }
    case NET_TAG_ACCEPT:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        if (gVOIP_InviteState==1) cFEng::Get()->QueueGameMessage(FE_KEY_VOICE_INVITE_ACCEPTED,"OL_VoiceChat.fng",255);
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_MESSAGE:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_PLAY:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        gBuddyListHasChanged=1;
        return;
    case NET_TAG_TIME:
        TagFieldGetString(TagFieldFind(pMesg->pData,"NAME"),fields.buf,sizeof(fields.buf),"unknown");
        gVOIP_InviteState=0;
        onlineInvitationResult=0;
        gBuddyListHasChanged=1;
        return;
    default:
        return;
    }
}

extern int _HLBListRemoveBuddy(HLBApiRefT* api,const char* name,unsigned int flags,void (*callback)(HLBApiRefT*,int,int,void*),void* context);

int BuddyCore::RemoveBuddyPC(const char* name,unsigned int flags,void (*callback)(HLBApiRefT*,int,int,void*),void* context)
{
    HLBApiRefT* api=HLBud;
    return _HLBListRemoveBuddy(api,name,flags,callback,context);
}

extern "C" {
    HLBApiRefT* HLBApiCreate2(void* (*allocate)(int),void (*release)(void*),const char* product,const char* version);
    void HLBApiSetDebugFunction(HLBApiRefT* api,void* context,void (*print)(void*,const char*));
    int HLBApiInitialize(HLBApiRefT* api,const char* resource,unsigned int product,const char* language);
    int HLBApiConnect(HLBApiRefT* api,const char* server,int port,const char* persona,const char* authentication);
}

int BuddyCore::connect(const char* persona,const char* ticket,void (*callback)(int,void*),void* context)
{
    pcBuddyMutex.Create();
    m_paused=false;
    HLBud=HLBApiCreate2(AllocateBuddy,
        FreeBuddy,"NFS-2006","0.1");
    HLBApiSetDebugFunction(HLBud,this,DebugBuddy);
    static char resource[16];
    bSPrintf(resource,"%d",FEDatabase->GetOnlineSettings()->GetLobbyServerPort());
    int result=HLBApiInitialize(HLBud,resource,NET_TAG_GAME_IDENTIFIER,"en");
    if (result<=0) result=RegisterCallbacks();
    if (result<=0) {
        connectcallback=callback;
        connectcontext=context;
        char authentication[256],service[256],host[64];
        bStrCpy(authentication,ticket);
        bSPrintf(service,"%s%s","/PC/","NFS-2006");
        const char* config=LobbyCore::Instance().GetServerConfig();
        const int port=TagFieldGetNumber(TagFieldFind(config,"BUDDY_PORT"),13505);
        TagFieldGetString(TagFieldFind(config,"BUDDY_SERVER"),host,sizeof(host),"");
        result=HLBApiConnect(HLBud,host,port,authentication,service);
    }
    if (result>0) {
        disconnect();
        return result;
    }
    state=connected;
    CreateChallenge();
    clearEAMStatusIcons();
    std::memset(savedNames,0,sizeof(savedNames));
    (void)persona;
    return result;
}
