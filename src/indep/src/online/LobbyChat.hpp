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
    Invite(const char* name,const char* gameDetails,float expireInSeconds);
    Invite(const char* name,const LobbyApiPlayT* game,const LobbyApiUserSetT& session,float expireInSeconds);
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
    static void GlobalChatCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    ~LobbyChat();
    void Reset();
    int SendCancelInvite(const Invite* node);
    int QueueInviteResponse(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response);
    int CancelAllInvites_HaveMutex();
    int RespondToInvite_HaveMutex(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response);
    static int InviteTimeoutFunc(void* context);
    bool IsServerStatusMessage(const char* from,const char* msg);
public:
    static LobbyChat& Instance();
    int SendChatMessage(const char* text,const char* to_persona,void (*callback)(LobbyApiMsgT*,void*),void* context);
    int PublishSessionCountdown(unsigned int countdown,bool pause,int hurry);
    int PublishSessionGameCreated();
    int CancelAllInvites();
    int CancelInvite(const char* toPlayer);
    int SendGameInvite(const char* toPlayer);
    void SetChatCallback(void* chat_wnd,void (*cb_function)(void*,char*,bool,bool,bool));
    void SetInviteCallback(void (*callback)(const char*,int,LobbyChatN::CBReason,void*),void* context);
    int GetNumReceivedInvites();
    int RespondToInvite(const char* fromPlayer,int gameIdent,LobbyChatN::InviteResponse response);
    Invite* GetReceivedInvite(const char* fromPlayer,int gameIdent);
    Invite* GetReceivedInvite(unsigned int index);
    Invite* GetSentInvite(const char* name);
    Invite* GetSentInvite(unsigned int index);
};

inline int LobbyChat::GetNumReceivedInvites()
{
    return receivedInvites.CountElements();
}
