#pragma once
#include "../Misc/Timer.hpp"
#include "../../bware/inc/bList.hpp"
struct LobbyApiMsgT;
struct LobbyApiRefT;
struct LobbyApiPlayT;
struct LobbyApiUserSetT;
class LobbyCore;
namespace LobbyChatN {
enum CBReason { REASON_INVALID=-1, REASON_NEW_INVITE=0, REASON_CANCELLED_INVITE=1, REASON_ACCEPTED_INVITE=2, REASON_DECLINED_INVITE=3, REASON_DECLINED_INVITE_AND_BLOCKED=4, REASON_DECLINE_INVITE_LIST_FULL=5, REASON_DECLINE_PLAYER_IN_GAME=6, REASON_INVITE_TIMEOUT=7 };
enum InviteResponse { RESPONSE_ACCEPT=0, RESPONSE_DECLINE=1, RESPONSE_DECLINE_BLOCK=2, RESPONSE_DECLINE_INVITE_LIST_FULL=3, RESPONSE_DECLINE_PLAYER_IN_GAME=4, NUM_RESPONSES=5 };
}
struct Invite : public bTNode<Invite> {
    int gameIdent;
    char player[20];
    char* gameSettings;
    Timer expireTime;
    Invite(const char*,const char*,float);
    Invite(const char*,const LobbyApiPlayT*,const LobbyApiUserSetT&,float);
    ~Invite() throw();
};
class LobbyChat {
    friend class LobbyCore;
    friend class BuddyCore;
    friend void ResetLobbySubsystems();
    void (*userChatCB)(void*,char*,bool,bool,bool);
    void* pChatWindow;
    bTList<Invite> sentInvites;
    bTList<Invite> receivedInvites;
    void (*inviteCB)(const char*,int,LobbyChatN::CBReason,void*);
    void* inviteCBContext;
    LobbyChat();
    int Init();
    static void GlobalChatCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    ~LobbyChat();
    void Reset();
    int SendCancelInvite(const Invite*);
    int QueueInviteResponse(const char*,int,LobbyChatN::InviteResponse);
    int CancelAllInvites_HaveMutex();
    int RespondToInvite_HaveMutex(const char*,int,LobbyChatN::InviteResponse);
    static int InviteTimeoutFunc(void*);
    bool IsServerStatusMessage(const char*,const char*);
public:
    static LobbyChat& Instance();
    int SendChatMessage(const char*,const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int PublishSessionCountdown(unsigned int,bool,int);
    int PublishSessionGameCreated();
    int CancelAllInvites();
    int CancelInvite(const char*);
    int SendGameInvite(const char*);
    void SetChatCallback(void*,void (*)(void*,char*,bool,bool,bool));
    void SetInviteCallback(void (*)(const char*,int,LobbyChatN::CBReason,void*),void*);
    int GetNumReceivedInvites();
    int RespondToInvite(const char*,int,LobbyChatN::InviteResponse);
    Invite* GetReceivedInvite(const char*,int);
    Invite* GetReceivedInvite(unsigned int);
    Invite* GetSentInvite(const char*);
    Invite* GetSentInvite(unsigned int);
};
static_assert(sizeof(Invite)==40,"PC invite fields including intrusive node");
static_assert(sizeof(LobbyChat)==32,"PC chat callback/list layout");

// Original declared accessor; full native inline BaseNotify5A4DDE/5A4E22
// selects receivedInvites+10 and uses the existing list count operation.
inline int LobbyChat::GetNumReceivedInvites()
{
    return receivedInvites.CountElements();
}
