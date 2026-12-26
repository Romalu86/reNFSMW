#pragma once
#include "../frontend/database/OnlineDB.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "LobbyRanks.hpp"

enum YesNoAny { YES=0, ON=0, NO=1, OFF=1, ANY=2 };

struct FilterGameSessionParamsT
{
    unsigned int count;
    GRace::Type gameMode;
    YesNoAny rankedGames, collisionDetection, performanceMatching;
    YesNoAny additionalSessionFlag;
    char sessionNameSubstr[17];
    eOnlineDisconnectPerc disconnectPerc;
    bool ignoreSessionFlags;
    FilterGameSessionParamsT(unsigned int num,GRace::Type mode,YesNoAny ranked,YesNoAny collision,YesNoAny performance,
                            eOnlineDisconnectPerc disconnect,YesNoAny sessionFlag);
    FilterGameSessionParamsT(unsigned int num,const char* sessionNameSubstring);
};
extern FilterGameSessionParamsT OnlineSessionFilter;

struct LobbyApiRefT;
struct LobbyApiMsgT;
struct DirtyAddrT;
namespace LobbyGameSessionsN {
enum SessionStatusCode {
    SESSION_DELETED=0,SESSION_CHANGED=1,SESSION_LIST_CHANGED=2,
    SESSION_KICKED=3,GAME_STARTED=4
};
enum SortField {
    SORT_PING=0,SORT_SESSION_NAME=1,SORT_GAME_MODE=2,SORT_PLAYER_COUNT=3,
    SORT_COURSE_NAME=4,SORT_INVALID=(-2147483647-1)
};
}
struct LobbyApiUserSetT
{
    int iIdent, iType;
    unsigned int uSysFlags, uCustFlags;
    char strOwner[16];
    int iSize, iCount;
    char strName[36], strDesc[68], strParams[68];
};
struct LobbyApiUserSetMemberT
{
    int iIdent;
    char strPers[16];
    unsigned int uFlags;
    int iGame;
    char strAux[132];
};
struct ExtraSessionData { long pingToHostInMsec; };

namespace UTL { namespace Std {
typedef NativeTree<int,std::pair<const int,ExtraSessionData>,
    PairTreeKey<int,ExtraSessionData>,std::less<int>,
    Allocator<std::pair<const int,ExtraSessionData>,::_type_map> > SessionDataTree;

template<> __declspec(noinline) inline SessionDataTree::Node* SessionDataTree::AllocateHead()
    {
        Node* head = mAllocator.allocate(1);
        if (head)
            ::new (static_cast<void*>(&head->left)) Node*(0);
        Node** parent = reinterpret_cast<Node**>(
            reinterpret_cast<std::size_t>(head) + offsetof(Node, parent));
        if (parent)
            ::new (static_cast<void*>(parent)) Node*(0);
        Node** right = reinterpret_cast<Node**>(
            reinterpret_cast<std::size_t>(head) + offsetof(Node, right));
        if (right)
            ::new (static_cast<void*>(right)) Node*(0);
        head->color = 1;
        head->isNil = 0;
        return head;
    }
} }

class LobbyGameSessions
{
    friend void ResetLobbySubsystems();
    friend class LobbyGames;
    friend class LobbyCore;
    friend class BuddyCore;
    friend class LobbyChat;
    UTL::Std::map<int,ExtraSessionData> extraSessionDataMap;
    DispListRef* sessionList;
    DispListRef* sessionMembers;
    void (*sessionUpdateCB)(LobbyGameSessionsN::SessionStatusCode,const LobbyApiUserSetT*,void*);
    void* updateContext;
    LobbyApiUserSetT myCurrentSession;
    unsigned int currentSortParams,lastSearchCount;
    void (*createSessionCB)(LobbyApiMsgT*,void*);
    void* createSessionContext;

    unsigned int hostStartSessionTimer,hostHurryTimer,hostInactiveTimer;

    bool mHurryTimerStarted,mHurryTimerStopped;
    LobbyGameSessions();
    int Init();
    void Reset();
    void Suspend();
    void Resume();
    void RefilterAndUpdateSessionsList();
    void UpdateSessionParams(char* buffer,int bufsize);
    int UpdateSessionInfo(bool forceUpdate);
    void UpdateSessionFlags(unsigned int& sessionFlags);
    void ExtractSessionInfo();
    void SessionWasDeleted();
    void SendUpdateCallback(LobbyGameSessionsN::SessionStatusCode code);
    int LeaveSession_HaveMutex(void (*leaveSessionCB)(LobbyApiMsgT*,void*),void* context);
    LobbyApiUserSetT* GetSessionByIndex_HaveMutex(int index) const;
    LobbyApiUserSetMemberT* GetMemberByIndex_HaveMutex(int index) const;
    void SetSortField_HaveMutex(LobbyGameSessionsN::SortField sortField,bool ascending);
    bool IsMemberMakingChanges_HaveMutex(int index);
    int GetMemberLatency_HaveMutex(int index);
    int GetMemberConnectionStatus(int index);
    static void SessionDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void SessionMembersDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void CreateSessionCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void JoinSessionCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void CreateGameCB(LobbyApiMsgT* pMsg,void* pData);
    static void RecreateGameCB(LobbyApiMsgT* pMsg,void* pData);
    static void LeaveSessionCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void GlobalEventCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void FindSessionsCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void SessionUpdateCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static int SortFunc(void* sortref,int sortcon,void* recptr1,void* recptr2);
    static int FilterFunc(void* filtref,int filtcon,void* recptr);
    static void PingManagerCB(DirtyAddrT* pAddr,unsigned int uPing,void* pData);
public:
    ~LobbyGameSessions();
    static LobbyGameSessions& Instance();
    int CreateSession(const char* sessionName,void (*createSessionCB)(LobbyApiMsgT*,void*),void* context);
    int JoinSession(const char* sessionName,const char* password,void (*joinSessionCB)(LobbyApiMsgT*,void*),void* context);
    void CreateGameInSession();
    int LeaveSession(void (*leaveSessionCB)(LobbyApiMsgT*,void*),void* context);
    int KickPlayer(const char* name,void (*kickUserCB)(LobbyApiMsgT*,void*),void* context);
    void SettingsHaveChanged();
    void StartSessionChanges();
    void FinishSessionChanges();
    void SetSessionLatency(int late);
    void PublishSessionCounter(int value);
    int GetHostSessionCounter();
    int FindSessions(const FilterGameSessionParamsT& filterParams,void (*filterSessionsCB)(LobbyApiMsgT*,void*),void* context);
    bool FoundAllSessions();
    void SetSortField(LobbyGameSessionsN::SortField sortField,bool ascending);
    LobbyApiUserSetT* GetMySession() const;
    const char* GetSessionDisplayName(const LobbyApiUserSetT* session);
    eOnlineDisconnectPerc GetSessionDisconnectPercentage(const LobbyApiUserSetT* session);
    ExtraSessionData* GetExtraSessionDataByIdent(int ident);
    _OnlineRaceModeE GetRaceMode(const LobbyApiUserSetT* session);
    int GetNumSessions() const;
    LobbyApiUserSetT* GetSessionByName(const char* sessionName) const;
    LobbyApiUserSetT* GetSessionByIndex(int index) const;
    LobbyApiUserSetMemberT* GetMemberByIndex(int index) const;
    bool IsMemberMakingChanges(int index);
    int GetMemberLatency(int index);
    int GetMemberConnectionStatusLocked(int index);
    unsigned int GetSecsBeforeHostCanStart();
    void CancelHostCountdown();

    void UpdateSessionOption(const bool& enabled);
    void SetSessionUpdateCB(void (*func)(LobbyGameSessionsN::SessionStatusCode,
                                    const LobbyApiUserSetT*,void*),void* context);
    void AbortCommand(int commandID);
};
