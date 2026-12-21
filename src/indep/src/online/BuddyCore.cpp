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
char* GetLocalizedString(unsigned int);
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
    void HLBApiUpdate(HLBApiRefT*);
    void HLBApiCancelOp(HLBApiRefT*);
    HLBBudT* HLBListGetBuddyByIndex(HLBApiRefT*,int);
    HLBBudT* HLBListGetBuddyByName(HLBApiRefT*,const char*);
    int HLBListGetBuddyCount(HLBApiRefT*);
    int HLBBudIsRealBuddy(HLBBudT*);
    int HLBBudIsBlocked(HLBBudT*);
    int HLBBudIsTemporary(HLBBudT*);
    int HLBBudIsWannaBeMyBuddy(HLBBudT*);
    int HLBBudIsIWannaBeHisBuddy(HLBBudT*);
    int HLBBudTempBuddyIs(HLBBudT*,int);
    int HLBListFlagTempBuddy(HLBApiRefT*,const char*,int);
    int HLBApiPresenceSend(HLBApiRefT*,HLBStatE,int,const char*,int);
    int TagFieldSetNumber(char*,int,const char*,int);
    int TagFieldSetString(char*,int,const char*,const char*);
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetNumber(const char*,int);
    int TagFieldGetString(const char*,char*,int,const char*);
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

bool BuddyCore::DoIHaveAVOIPInviteFromThisBuddy(char* name)
{
    bool result=false;
    for(int i=0;i<6;++i)if(!bStrCmp(name,m_voipChallenge[i].challengerName))result=true;
    return result;
}

VOIP_ChallengeInfo* BuddyCore::GetVOIPChallengeInfo(char* name)
{
    for(int i=0;i<6;++i)if(!bStrCmp(name,m_voipChallenge[i].challengerName))return &m_voipChallenge[i];
    return 0;
}

void BuddyCore::RemoveVOIPChallenge(char* name)
{
    for(int i=0;i<6;++i)if(!bStrCmp(name,m_voipChallenge[i].challengerName))std::memset(&m_voipChallenge[i],0,sizeof(VOIP_ChallengeInfo));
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

void BuddyCore::AddTempBuddy(char* name,int type)
{
    HLBBudT* buddy=getBuddyByName(name);
    if(!buddy || !HLBBudTempBuddyIs(buddy,type)) {
        CountBuddys();
        BuddyCore* service=instance();
        HLBListFlagTempBuddy(service->HLBud,name,type);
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
    FEngSNPrintf(sztemp,128,GetLocalizedString(0xADE22A0Eu),name);
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),0x417B2601u,0x99C73215u,0x99C73215u,sztemp);
}

void BuddyCore::DisplayDeclinedInvite(const char* name)
{
    char sztemp[128]={0};
    FEngSNPrintf(sztemp,128,GetLocalizedString(0xD0BA5D76u),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),0x417B2601u,0x99C73215u,0x99C73215u,sztemp);
}

void BuddyCore::DisplayBlockedInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(0xD0BA5D76u),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),0x417B2601u,0x99C73215u,0x99C73215u,sztemp);
}

void BuddyCore::DisplayTimedOutInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(0x924CF95Eu),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),0x417B2601u,0x99C73215u,0x99C73215u,sztemp);
}

void BuddyCore::DisplayRevokedInvite(const char* name )
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(0x88A7CF05u));
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),0x417B2601u,0x1CAD26E2u,0x1CAD26E2u,sztemp);
}

void BuddyCore::DisplayBusyInvite(const char* name)
{
    char sztemp[128];
    FEngSNPrintf(sztemp,128,GetLocalizedString(0x6C02F6E1u),name);
    DialogInterface::ShowOneButton("OL_GameRoom.fng","",static_cast<eDialogTitle>(4),0x417B2601u,0x99C73215u,0x99C73215u,sztemp);
}

void BuddyCore::DisplayVOIPChatEnded()
{
    char sztemp[128];
    if(FEngFindScreen(g_GameRoomName))return;
    FEngSNPrintf(sztemp,128,GetLocalizedString(0x0266BA2Cu));
    DialogInterface::ShowOneButton("","",static_cast<eDialogTitle>(4),0x417B2601u,0xFFFFFFFFu,0xFFFFFFFFu,sztemp);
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
    unsigned int HLBBudGetGameInviteFlags(HLBBudT*);
    const char* HLBBudGetName(HLBBudT*);
    int HLBListAnswerGameInvite(HLBApiRefT*,const char*,int,
        void (*)(HLBApiRefT*,int,int,void*),void*);
    int HLBApiRegisterBuddyChangeCallback(HLBApiRefT*,
        void (*)(HLBApiRefT*,int,int,void*),void*);
    int HLBApiRegisterConnectCallback(HLBApiRefT*,
        void (*)(HLBApiRefT*,int,int,void*),void*);
    int HLBApiRegisterGameInviteCallback(HLBApiRefT*,
        void (*)(HLBApiRefT*,HLBBudT*,int,void*),void*);
    void HLBApiDisconnect(HLBApiRefT*);
    void HLBApiDestroy(HLBApiRefT*);
    void LobbyChalDeclineChallenge(LobbyChalRefT*,int);
    void LobbyChalDestroy(LobbyChalRefT*);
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
            if (buddy && (HLBBudGetGameInviteFlags(buddy)&0x00400000u))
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
    int HLBApiRegisterNewMsgCallback(HLBApiRefT*,void (*)(HLBApiRefT*,BuddyApiMsgT*,void*),void*);
    int HLBApiSuspend(HLBApiRefT*);
    int HLBApiResume(HLBApiRefT*);
    int HLBBudGetState(HLBBudT*);
    void HLBMsgListDeleteAll(HLBBudT*,int);
    void HLBApiPresenceDiff(HLBApiRefT*,const char*,const char*);
    LobbyChalRefT* LobbyChalCreate(LobbyApiRefT*,const char*,void (*)(LobbyChalRefT*,LobbyApiMsgT*,void*),void*,unsigned int);
    void LobbyChalBlockChallenge(LobbyChalRefT*);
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

void BuddyCore::NotifyBuddyChange(HLBApiRefT*,int op,int code,void* context) {
        static_cast<BuddyCore*>(context)->buddyListChangedCallback(op,code);
    }
void BuddyCore::NotifyConnect(HLBApiRefT*,int op,int code,void* context) {
        static_cast<BuddyCore*>(context)->connectchanged(op,code);
    }
void BuddyCore::NotifyMessage(HLBApiRefT*,BuddyApiMsgT* message,void* context) {
        static_cast<BuddyCore*>(context)->messageCallback(message);
    }
void BuddyCore::NotifyChallenge(LobbyChalRefT*,LobbyApiMsgT* message,void* context) {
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
            HLBListFlagTempBuddy(HLBud,name,0x40);
    }
    std::memset(savedNames,0,sizeof(savedNames));
    if (HLBud) {
        HLBApiPresenceDiff(HLBud,"BlackBox Games","English");
        RichPresence::Instance()->Init();
    }
    m_paused=false;
    return 0;
}

void BuddyCore::buddyListChangedCallback(int,int)
{
    bool pending=false;
    const int count=getBuddyCount();
    for (int i=0;i<count;++i) {
        HLBBudT* buddy=getBuddyByIndex(i);
        if (buddy && !HLBBudIsRealBuddy(buddy) && HLBBudIsWannaBeMyBuddy(buddy) && !HLBBudIsBlocked(buddy)) {
            pending=true;
            HLBListFlagTempBuddy(HLBud,HLBBudGetName(buddy),1);
        }
    }
    for (unsigned int i=0;i<10;++i) {
        Invite* invite=LobbyChat::Instance().GetSentInvite(i);
        if (!invite) break;
        HLBBudT* buddy=HLBListGetBuddyByName(HLBud,invite->player);
        if (buddy && !HLBBudGetState(buddy)) {
            DisplayDeclinedInvite(invite->player);
            LobbyChat::Instance().CancelInvite(invite->player);
        }
    }
    if (pending) g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(86));
    MenuScreen::UpdateStatusIcons(3,pending);
    gBuddyListHasChanged=1;
}

void BuddyCore::messageCallback(BuddyApiMsgT* message)
{
    int icon=0;
    bool show=false;
    switch (message->iType) {
    case 0x63686174:
        icon=0;
        show=true;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(86));
        break;
    case 0x696E7674:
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

void BuddyCore::gameinvite(HLBApiRefT*,HLBBudT* buddy,int action,void* context)
{
    BuddyCore& owner=*static_cast<BuddyCore*>(context);
    if (action==0x400) {
        owner.DisplayDeclinedInvite(HLBBudGetName(buddy));
        return;
    }
    if (action==0x4000000) owner.DisplayTimedOutInvite(HLBBudGetName(buddy));
    if (action==0x4000000 || action==0x800) {
        if (!bStrCmp(gBuddySettings.buddyName,HLBBudGetName(buddy)) && FEngFindScreen("OL_FriendDialogue.fng"))
            cFEng::Get()->QueuePackageMessage(0x1CAD26E2u,"OL_FriendDialogue.fng",0);
        if (!LobbyChat::Instance().GetNumReceivedInvites()) MenuScreen::UpdateStatusIcons(1,false);
    } else {
        const bool received=action==0x400000;
        MenuScreen::UpdateStatusIcons(received?1:0,received);
    }
    gBuddyListHasChanged=1;
}

void BuddyCore::InviteCB(const char* name,int gameIdent,LobbyChatN::CBReason reason,void* context)
{
    BuddyCore& owner=*static_cast<BuddyCore*>(context);
    switch (reason) {
    case LobbyChatN::REASON_NEW_INVITE:
        if (!owner.getBuddyByName(name)) HLBListFlagTempBuddy(owner.HLBud,name,0x40);
        if (HLBBudIsBlocked(owner.getBuddyByName(name))) {
            LobbyChat::Instance().RespondToInvite(name,gameIdent,LobbyChatN::RESPONSE_DECLINE_BLOCK);
        } else {
            g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(87));
            MenuScreen::UpdateStatusIcons(1,true);
        }
        break;
    case LobbyChatN::REASON_CANCELLED_INVITE:
        cFEng::Get()->QueueGameMessage(0xF9E94D58u,0,255);
        goto updateInviteIcon;
    case LobbyChatN::REASON_ACCEPTED_INVITE:
        cFEng::Get()->QueueGameMessage(0x4FBEE42Au,g_GameRoomName,255);
        break;
    case LobbyChatN::REASON_DECLINED_INVITE:
        if (FEngFindScreen(g_GameRoomName)) {
            LobbyGameSessions& sessions=LobbyGameSessions::Instance();
            const LobbyApiUserSetT* session=sessions.myCurrentSession.iIdent==-1 ? 0 : &sessions.myCurrentSession;
            LobbyGames::Instance();
            if (session) {
                for (int i=0;i<session->iCount;++i) {
                    const LobbyApiUserSetMemberT* player=sessions.GetMemberByIndex(i);
                    if (player && !bStrCmp(player->strPers,name)) {
                        goto changed;
                    }
                }
                owner.DisplayDeclinedInvite(name);
            }
        }
        break;
    case LobbyChatN::REASON_DECLINED_INVITE_AND_BLOCKED:
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayBlockedInvite(name);
        break;
    case LobbyChatN::REASON_INVITE_TIMEOUT:
        cFEng::Get()->QueueGameMessage(0x67BFA959u,0,255);
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayTimedOutInvite(name);
updateInviteIcon:
        if (!LobbyChat::Instance().GetReceivedInvite(0u)) MenuScreen::UpdateStatusIcons(1,false);
        break;
    case LobbyChatN::REASON_DECLINE_PLAYER_IN_GAME:
        if (FEngFindScreen(g_GameRoomName)) owner.DisplayDeclinedInviteInGame(name);
        break;
    default: break;
    }
changed:
    gBuddyListHasChanged=1;
}

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

void BuddyCore::LobbyChallengeCB(LobbyApiMsgT* message)
{
    char parameters[512]={0};
    switch (message->kind) {
    case 0x61637074:
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        if (gVOIP_InviteState==1) cFEng::Get()->QueueGameMessage(0x7C1BB77Fu,"OL_VoiceChat.fng",255);
        break;
    case 0x626C636B:
    case 0x62757379:
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        gVOIP_InviteState=0;
        break;
    case 0x6368616C: {
        char name[128]={0};
        TagFieldGetString(TagFieldFind(message->pData,"PARM"),parameters,sizeof(parameters),"none");
        TagFieldGetString(TagFieldFind(parameters,"GAMENAME"),name,sizeof(name),"voip");
        if (bStrCmp(name,"voip")) return;
        const int index=GetNextAvailableVOIPSlot();
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),name,sizeof(name),"unknown");
        AddTempBuddy(name,2);
        if (HLBBudIsBlocked(getBuddyByName(name))) {
            LobbyChalBlockChallenge(instance()->m_lobbyChalRefT);
            return;
        }
        if (index<0) return;
        VOIP_ChallengeInfo& invite=m_voipChallenge[index];
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),invite.challengerName,sizeof(invite.challengerName),"unknown challenger");
        TagFieldGetString(TagFieldFind(parameters,"GAMENAME"),invite.gameRoomName,sizeof(invite.gameRoomName),"unknown game");
        CopyFixedText(invite.hostName,parameters,sizeof(invite.hostName)-1);
        invite.hostName[sizeof(invite.hostName)-1]=0;
        char externalHostName[64],internalHostName[64];
        externalHostName[0]=internalHostName[0]=0;
        TagFieldGetString(TagFieldFind(parameters,"EXTHOSTNAME"),externalHostName,sizeof(externalHostName),"");
        TagFieldGetString(TagFieldFind(parameters,"INTHOSTNAME"),internalHostName,sizeof(internalHostName),"");
        MenuScreen::UpdateStatusIcons(2,true);
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(85));
        HLBListFlagTempBuddy(HLBud,invite.challengerName,8);
        gBuddyListHasChanged=1;
        // Keep the buddy-list notification before the pending voice invitation.
        _ReadWriteBarrier();
        gVOIP_InviteState=2;
        return;
    }
    case 0x636E636C: {
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        char* sender=const_cast<char*>(message->pData);
        if (DoIHaveAVOIPInviteFromThisBuddy(sender)) {
            RemoveVOIPChallenge(sender);
            cFEng::Get()->QueueGameMessage(0x519201F5u,0,255);
            gVOIP_InviteState=0;
        }
        gBuddyListHasChanged=1;
        MenuScreen::UpdateStatusIcons(2,false);
        return;
    }
    case 0x6465636C:
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        if (gVOIP_InviteState==1) cFEng::Get()->QueueGameMessage(0x39992A2Cu,"OL_VoiceChat.fng",255);
        break;
    case 0x6D657367:
    case 0x706C6179:
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        break;
    case 0x74696D65:
        TagFieldGetString(TagFieldFind(message->pData,"NAME"),parameters,sizeof(parameters),"unknown");
        gVOIP_InviteState=0;
        onlineInvitationResult=0;
        break;
    default:
        return;
    }
    gBuddyListHasChanged=1;
}

extern int _HLBListRemoveBuddy(HLBApiRefT*,const char*,unsigned int,void (*)(HLBApiRefT*,int,int,void*),void*);

int BuddyCore::RemoveBuddyPC(const char* name,unsigned int flags,void (*callback)(HLBApiRefT*,int,int,void*),void* context)
{
    return _HLBListRemoveBuddy(HLBud,name,flags,callback,context);
}

extern "C" {
    HLBApiRefT* HLBApiCreate2(void* (*)(int),void (*)(void*),const char*,const char*);
    void HLBApiSetDebugFunction(HLBApiRefT*,void*,void (*)(void*,const char*));
    int HLBApiInitialize(HLBApiRefT*,const char*,unsigned int,const char*);
    int HLBApiConnect(HLBApiRefT*,const char*,int,const char*,const char*);
}

// PC 0079E3A0
int BuddyCore::connect(const char* persona,const char* ticket,void (*callback)(int,void*),void* context)
{
    pcBuddyMutex.Create();
    m_paused=false;
    HLBud=HLBApiCreate2(AllocateBuddy,
        FreeBuddy,"NFS-2006","0.1");
    HLBApiSetDebugFunction(HLBud,this,DebugBuddy);
    static char resource[16];
    bSPrintf(resource,"%d",FEDatabase->GetOnlineSettings()->GetLobbyServerPort());
    int result=HLBApiInitialize(HLBud,resource,0x6e667336u,"en");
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
