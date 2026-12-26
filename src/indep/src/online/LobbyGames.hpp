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

class LobbyGames {
    friend void ResetLobbySubsystems();

    friend class LobbyGameSessions;
    friend class LobbyUsers;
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
    int DoPing(int index,const LobbyApiPlayT* game,void (*func)(DirtyAddrT*,unsigned int,void*),void* context);
    int CreateGame(const char* gameName,cOnlineSettings& raceOptions,void (*createGameCB)(LobbyApiMsgT*,void*),void* context);
    int JoinGame(const char* gameName,const char* password,void (*joinGameCB)(LobbyApiMsgT*,void*),void* context);
    int LeaveGame(void (*leaveGameCB)(LobbyApiMsgT*,void*),void* context,bool force);
    int KickPlayer(const char* name);
    static void GamesDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void GameCreatedCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void LeaveGameCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
    static void GlobalEventCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData);
public:
    ~LobbyGames();
    static LobbyGames& Instance();
    LobbyApiPlayT* GetMyGame() const;
    void SetResultUpdateCB(void (*callback)(const LobbyGamesN::_GameResultUpdateT*,void*),void* context);
    int StartGame(void (*startGameCB)(LobbyApiMsgT*,void*),void* context,bool kickUnready);
    int UpdateGame(void (*updateGameCB)(LobbyApiMsgT*,void*),void* context);
    int LockGame(void (*lockGameCB)(LobbyApiMsgT*,void*),void* context);
    int UnlockGame(void (*unlockGameCB)(LobbyApiMsgT*,void*),void* context);
    int PingPlayer(const char* playerName,const LobbyApiPlayT* lobbyApiPlayT,void (*callback)(DirtyAddrT*,unsigned int,void*),void* context);
    int PingPlayer(int playerIndex,const LobbyApiPlayT* lobbyApiPlayT,void (*callback)(DirtyAddrT*,unsigned int,void*),void* context);
};
