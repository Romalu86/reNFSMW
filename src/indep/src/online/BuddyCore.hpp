#pragma once
#include "NetworkCore.hpp"
#include "../../bware/inc/bware.hpp"
#include <cstring>
enum HLBStatE {
    HLB_STAT_UNDEFINED=-1, HLB_STAT_DISC=0, HLB_STAT_CHAT=1,
    HLB_STAT_AWAY=2, HLB_STAT_XA=3, HLB_STAT_DND=4, HLB_STAT_PASSIVE=5
};
struct RichPresenceMsg {
    char IPaddress[32];
    unsigned int eventHash,isRacing;
    char session[32];
    unsigned int isSessionPassworded;
    char password[32];
    unsigned int isSessionPrivate;
    void Default() {
        std::memset(this,0,sizeof(*this));
        bStrCpy(IPaddress,NetworkCore::MyIPAddressText());
    }
};
static_assert(sizeof(RichPresenceMsg)==112,"Native by-value rich presence message");
struct HLBApiRefT;
struct HLBBudT;
struct LobbyChalRefT;
struct BuddyApiMsgT;
struct LobbyApiMsgT;
#include "LobbyChat.hpp"
enum state_type { disconnected=0, connected=1 };
struct InvitedPlayers { bool hasAccepted; char name[16]; };
struct VOIP_ChallengeInfo {
    bool isActive; char hostName[192],challengerName[32],gameRoomName[128];
};
struct BuddySettings {
    int gameIdent,BuddyWantsToPlay,IWannaPlayBuddy,voipState,canVoiceChat;
    int isTemporary,isRealBuddy,IsWannaBeMyBuddy,IsIWannaBeHisBuddy,isTempBuddy,isInGroup;
    int buddyState,isBlocked,isPassive,IsAvailableForChat,IsSameProduct,IsJoinable,IsNoReplyBud;
    int unreadMsgCount,totalMsgCount;
    unsigned int gameInviteFlags;
    char* gameBuddyIsPlaying;
    HLBBudT* pBuddy;
    char buddyName[32],presence[256],presenceExtra[256];
};
class BuddyCore {
    InvitedPlayers m_invitedPlayers[5];
    char savedNames[10][16];
    HLBApiRefT* HLBud;
    state_type state;
    void (*connectcallback)(int,void*);
    void* connectcontext;
    LobbyChalRefT* m_lobbyChalRefT;
    int m_lastVOIPstate;
    VOIP_ChallengeInfo m_voipChallenge[6];
    int m_realBuddys,m_tempBuddys,m_blockedBuddys,m_friendRequestBuddys;
    bool m_InVoiceChat;
    int m_myVoiceChatChannel,m_buddyVoiceChatChannel;
    bool m_networkCableUnplugged,m_paused;
    BuddyCore();
    void connectchanged(int,int);
    void buddyListChangedCallback(int,int);
    void messageCallback(BuddyApiMsgT*);
    void LobbyChallengeCB(LobbyApiMsgT*);
    static void gameinvite(HLBApiRefT*,HLBBudT*,int,void*);
    static void InviteCB(const char*,int,LobbyChatN::CBReason,void*);
    void debugoutput(const char*);
    static void NotifyBuddyChange(HLBApiRefT*,int op,int code,void* context);
    static void NotifyConnect(HLBApiRefT*,int op,int code,void* context);
    static void NotifyMessage(HLBApiRefT*,BuddyApiMsgT* message,void* context);
    static void NotifyChallenge(LobbyChalRefT*,LobbyApiMsgT* message,void* context);
    static void* AllocateBuddy(int bytes);
    static void FreeBuddy(void* memory);
    static void DebugBuddy(void* owner,const char* text);
public:
    static BuddyCore* instance();
    void UpdatePC(); // Provisional complete native0078C640 boundary.
    HLBApiRefT* getApiRef();
    state_type GetConnectedState();
    bool InVoiceChat();
    void handledisconnect();
    void disconnect();
    void pause();
    int connect(const char*,const char*,void (*)(int,void*),void*);
    int resume();
private:
    int RegisterCallbacks();
    void CreateChallenge();
public:
    HLBBudT* getBuddyByIndex(int);
    HLBBudT* getBuddyByName(const char*);
    LobbyChalRefT* GetLobbyChallengeApiRef();
    int GetNextAvailableVOIPSlot();
    bool DoIHaveAVOIPInviteFromThisBuddy(char*);
    VOIP_ChallengeInfo* GetVOIPChallengeInfo(char*);
    void RemoveVOIPChallenge(char*);
    void CountBuddys();
    int GetNumRealBuddys();
    int GetNumberTempBuddys();
    int GetNumBlockedBuddys();
    int GetNumFriendRequests();
    void AddTempBuddy(char*,int);
    int RemoveBuddyPC(const char*,unsigned int,void (*)(HLBApiRefT*,int,int,void*),void*);
    int getBuddyCount();
    void DisplayDeclinedInviteInGame(const char*);
    void DisplayDeclinedInvite(const char*);
    void DisplayBlockedInvite(const char*);
    void DisplayTimedOutInvite(const char*);
    void DisplayRevokedInvite(const char*);
    void DisplayBusyInvite(const char*);
    void DisplayVOIPChatEnded();
    void clearEAMStatusIcons();
    void setNetworkCableUnpluggedFlag();
    void SetPresence(RichPresenceMsg,HLBStatE);
    RichPresenceMsg GetRichPresence(BuddySettings*);
};
static_assert(sizeof(InvitedPlayers)==17,"PC invitation stride");
static_assert(sizeof(VOIP_ChallengeInfo)==353,"PC challenge stride");
static_assert(sizeof(BuddySettings)==636,"Original typed buddy details");
static_assert(sizeof(BuddyCore)==2424,"Native bool packing and aligned counters");

inline HLBApiRefT* BuddyCore::getApiRef() { return HLBud; }

inline state_type BuddyCore::GetConnectedState() { return state; }
inline bool BuddyCore::InVoiceChat() { return m_InVoiceChat; }
