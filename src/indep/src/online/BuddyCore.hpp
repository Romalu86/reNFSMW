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
    void connectchanged(int op,int status);
    void buddyListChangedCallback(int op,int opStatus);
    void messageCallback(BuddyApiMsgT* pMsg);
    void LobbyChallengeCB(LobbyApiMsgT* pMesg);
    static void gameinvite(HLBApiRefT* buddyRef,HLBBudT* bud,int action,void* context);
    static void InviteCB(const char* fromPlayer,int gameIdent,LobbyChatN::CBReason reason,void* context);
    void debugoutput(const char* str);
    static void NotifyBuddyChange(HLBApiRefT* buddyRef,int op,int code,void* context);
    static void NotifyConnect(HLBApiRefT* buddyRef,int op,int code,void* context);
    static void NotifyMessage(HLBApiRefT* buddyRef,BuddyApiMsgT* message,void* context);
    static void NotifyChallenge(LobbyChalRefT* lobbyChalRefT,LobbyApiMsgT* message,void* context);
    static void* AllocateBuddy(int bytes);
    static void FreeBuddy(void* memory);
    static void DebugBuddy(void* owner,const char* text);
public:
    static BuddyCore* instance();
    void UpdatePC();
    HLBApiRefT* getApiRef();
    state_type GetConnectedState();
    bool InVoiceChat();
    void handledisconnect();
    void disconnect();
    void pause();
    int connect(const char* persona,const char* ticket,void (*callback)(int,void*),void* context);
    int resume();
private:
    int RegisterCallbacks();
    void CreateChallenge();
public:
    HLBBudT* getBuddyByIndex(int index);
    HLBBudT* getBuddyByName(const char* name);
    LobbyChalRefT* GetLobbyChallengeApiRef();
    int GetNextAvailableVOIPSlot();
    bool DoIHaveAVOIPInviteFromThisBuddy(char* buddyName);
    VOIP_ChallengeInfo* GetVOIPChallengeInfo(char* buddyName);
    void RemoveVOIPChallenge(char* buddyName);
    void CountBuddys();
    int GetNumRealBuddys();
    int GetNumberTempBuddys();
    int GetNumBlockedBuddys();
    int GetNumFriendRequests();
    void AddTempBuddy(char* name,int tempType);
    int RemoveBuddyPC(const char* name,unsigned int flags,void (*callback)(HLBApiRefT*,int,int,void*),void* context);
    int getBuddyCount();
    void DisplayDeclinedInviteInGame(const char* name);
    void DisplayDeclinedInvite(const char* name);
    void DisplayBlockedInvite(const char* name);
    void DisplayTimedOutInvite(const char* name);
    void DisplayRevokedInvite(const char* name);
    void DisplayBusyInvite(const char* name);
    void DisplayVOIPChatEnded();
    void clearEAMStatusIcons();
    void setNetworkCableUnpluggedFlag();
    void SetPresence(RichPresenceMsg richPresenceMsg,HLBStatE buddyState);
    RichPresenceMsg GetRichPresence(BuddySettings* buddySettings);
};

inline HLBApiRefT* BuddyCore::getApiRef() { return HLBud; }

inline state_type BuddyCore::GetConnectedState() { return state; }
inline bool BuddyCore::InVoiceChat() { return m_InVoiceChat; }
