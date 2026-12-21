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
    FilterGameSessionParamsT(unsigned int,GRace::Type,YesNoAny,YesNoAny,YesNoAny,
                            eOnlineDisconnectPerc,YesNoAny);
    FilterGameSessionParamsT(unsigned int,const char*);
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
    // Retail uses unsigned server seconds and an all-bits-set sentinel.
    unsigned int hostStartSessionTimer,hostHurryTimer,hostInactiveTimer;
    // Retail has per-instance bytes; the original PS2 declarations are static.
    bool mHurryTimerStarted,mHurryTimerStopped;
    LobbyGameSessions();
    int Init();
    void Reset();
    void Suspend();
    void Resume();
    void RefilterAndUpdateSessionsList();
    void UpdateSessionParams(char*,int);
    int UpdateSessionInfo(bool);
    void UpdateSessionFlags(unsigned int&);
    void ExtractSessionInfo();
    void SessionWasDeleted();
    void SendUpdateCallback(LobbyGameSessionsN::SessionStatusCode);
    int LeaveSession_HaveMutex(void (*)(LobbyApiMsgT*,void*),void*);
    LobbyApiUserSetT* GetSessionByIndex_HaveMutex(int) const;
    LobbyApiUserSetMemberT* GetMemberByIndex_HaveMutex(int) const;
    void SetSortField_HaveMutex(LobbyGameSessionsN::SortField,bool);
    bool IsMemberMakingChanges_HaveMutex(int);
    int GetMemberLatency_HaveMutex(int);
    int GetMemberConnectionStatus(int);
    static void SessionDispListCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void SessionMembersDispListCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void CreateSessionCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void JoinSessionCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void CreateGameCB(LobbyApiMsgT*,void*);
    static void RecreateGameCB(LobbyApiMsgT*,void*);
    static void LeaveSessionCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void GlobalEventCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void FindSessionsCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void SessionUpdateCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static int SortFunc(void*,int,void*,void*);
    static int FilterFunc(void*,int,void*);
    static void PingManagerCB(DirtyAddrT*,unsigned int,void*);
public:
    ~LobbyGameSessions();
    static LobbyGameSessions& Instance();
    int CreateSession(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int JoinSession(const char*,const char*,void (*)(LobbyApiMsgT*,void*),void*);
    void CreateGameInSession();
    int LeaveSession(void (*)(LobbyApiMsgT*,void*),void*);
    int KickPlayer(const char*,void (*)(LobbyApiMsgT*,void*),void*);
    void SettingsHaveChanged();
    void StartSessionChanges();
    void FinishSessionChanges();
    void SetSessionLatency(int);
    void PublishSessionCounter(int);
    int GetHostSessionCounter();
    int FindSessions(const FilterGameSessionParamsT&,void (*)(LobbyApiMsgT*,void*),void*);
    bool FoundAllSessions();
    void SetSortField(LobbyGameSessionsN::SortField,bool);
    LobbyApiUserSetT* GetMySession() const;
    const char* GetSessionDisplayName(const LobbyApiUserSetT*);
    eOnlineDisconnectPerc GetSessionDisconnectPercentage(const LobbyApiUserSetT*);
    ExtraSessionData* GetExtraSessionDataByIdent(int);
    _OnlineRaceModeE GetRaceMode(const LobbyApiUserSetT*);
    int GetNumSessions() const;
    LobbyApiUserSetT* GetSessionByName(const char*) const;
    LobbyApiUserSetT* GetSessionByIndex(int) const;
    LobbyApiUserSetMemberT* GetMemberByIndex(int) const;
    bool IsMemberMakingChanges(int);
    int GetMemberLatency(int);
    int GetMemberConnectionStatusLocked(int);
    unsigned int GetSecsBeforeHostCanStart();
    void CancelHostCountdown();
    // PC-only one-byte option update followed by the normal locked publish.
    // The corresponding original PS2 method name has not been established.
    void UpdateSessionOption(const bool& enabled);
    void SetSessionUpdateCB(void (*)(LobbyGameSessionsN::SessionStatusCode,
                                    const LobbyApiUserSetT*,void*),void*);
    void AbortCommand(int);
};
static_assert(sizeof(FilterGameSessionParamsT)==52,"Retail session filter extent");
static_assert(sizeof(LobbyApiUserSetT)==212,"Native complete session record");
static_assert(sizeof(LobbyApiUserSetMemberT)==160,"Original typed session member");
static_assert(sizeof(LobbyGameSessions)==272,"Retail singleton before initialization guard");
