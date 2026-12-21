
#pragma once
#include "ConnectionCore.hpp"
struct LobbyApiMsgT;
struct LobbyApiRefT;
class cOnlineSettings;
namespace LobbyGamesN {
struct _GameResultUpdateT {
    char name[8][20];
    bool final;
    unsigned int status[8],time,score[8],place[8];
    bool save[8];
    int reason[8];
    signed char points[8];
};
}
static_assert(sizeof(LobbyGamesN::_GameResultUpdateT)==312,"Native result callback record");
// Original SDK records. Native complete1652-byte game storage, plus the
// original Options reads at iMaxsize+16C/iCount+20C, close this geometry.
struct LobbyApiPartitionT { int iSize;char strParams[36]; };
struct LobbyApiPlayT {
    int iIdent;
    char strName[36],strSelf[16],strHost[16];
    int iRoom;
    char strSess[128],strParams[132],strPlatParams[16];
    unsigned int uCustflags,uSysflags;
    int iMinsize,iMaxsize;
    unsigned int uSeed,uWhen;
    char strAuth[64];
    int iNumPartitions;
    LobbyApiPartitionT aPartitions[2];
    int iCount,iPrivSlots;
    LobbyApiPlayerT aOpponents[8];
};
static_assert(sizeof(LobbyApiPlayerT)==140,"Original native opponent record");
static_assert(sizeof(LobbyApiPartitionT)==40,"Original native partition record");
static_assert(sizeof(LobbyApiPlayT)==1652,"Native complete game record clear/copy extent");
class LobbyGames {
    friend void ResetLobbySubsystems();
    // Native callers need this original private interface. The textual access
    // declaration is unconfirmed; its call evidence is recorded separately.
    friend class LobbyGameSessions;
    friend class LobbyCore;
    friend class LobbyChat;
    void (*resultUpdateCB)(const LobbyGamesN::_GameResultUpdateT*,void*);
    void* resultContext;
    LobbyApiPlayT myCurrentGame;
    LobbyGames();
    int Init();
    void Reset();
    void Suspend();
    void Resume();
    int DoPing(int,const LobbyApiPlayT*,void (*)(DirtyAddrT*,unsigned int,void*),void*);
    int CreateGame(const char*,cOnlineSettings&,void (*)(LobbyApiMsgT*,void*),void*);
    int JoinGame(const char*,const char*,void (*)(LobbyApiMsgT*,void*),void*);
    int LeaveGame(void (*)(LobbyApiMsgT*,void*),void*,bool);
    int KickPlayer(const char*);
    static void GamesDispListCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void GameCreatedCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void LeaveGameCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
    static void GlobalEventCB(LobbyApiRefT*,LobbyApiMsgT*,void*);
public:
    ~LobbyGames();
    static LobbyGames& Instance();
    LobbyApiPlayT* GetMyGame() const;
    void SetResultUpdateCB(void (*)(const LobbyGamesN::_GameResultUpdateT*,void*),void*);
    int StartGame(void (*)(LobbyApiMsgT*,void*),void*,bool);
    int UpdateGame(void (*)(LobbyApiMsgT*,void*),void*);
    int LockGame(void (*)(LobbyApiMsgT*,void*),void*);
    int UnlockGame(void (*)(LobbyApiMsgT*,void*),void*);
    int PingPlayer(const char*,const LobbyApiPlayT*,void (*)(DirtyAddrT*,unsigned int,void*),void*);
    int PingPlayer(int,const LobbyApiPlayT*,void (*)(DirtyAddrT*,unsigned int,void*),void*);
};
static_assert(sizeof(LobbyGames)==1660,"Native singleton extent before guard");
