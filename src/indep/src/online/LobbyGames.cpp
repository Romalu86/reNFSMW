#include "../Identifiers/Network.hpp"
#include "LobbyGames.hpp"
#include <cstring>
#include "OnlineMutex.hpp"
#include "LobbyCore.hpp"
#include "LobbyGameSessions.hpp"
#include "LobbyUsers.hpp"
#include "LobbyChat.hpp"
#include "NetworkCore.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "../../bware/inc/bware.hpp"
extern OnlineMutex lobbyMutex;
extern OnlineMutex networkMutex;
extern "C" {
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
    const char* TagFieldFind(const char* record,const char* name);
    int TagFieldGetString(const char* value,char* destination,int length,const char* defaultValue);
    int TagFieldGetNumber(const char* value,int defaultValue);
    int TagFieldGetStructure(const char* value,void* destination,int byteCount,const char* pattern);
    void LobbyApiExtractPlayRecord(LobbyApiPlayT* game,const char* record);
    int PingManagerPingAddress(LobbyPingManagerRefT* manager,DirtyAddrT* address,
                              void (*callback)(DirtyAddrT*,unsigned int,void*),void* context);
}

int LobbyGames::StartGame(void (*startGameCB)(LobbyApiMsgT*,void*),void* context,bool kickUnready)
{
    (void)kickUnready;
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        LobbyCore::Instance().FindCommandID(NET_TAG_START_GAME,0,0,0,0)==-1 &&
        myCurrentGame.iCount>=myCurrentGame.iMinsize)
    {
        char buf[512]="";
        TagFieldSetString(buf,512,"NAME",myCurrentGame.strName);
        int rc=LobbyCore::Instance().QueueCommand(NET_TAG_START_GAME,buf,&LobbyCore::DefaultCB,
            0,startGameCB,context,false);
        lobbyMutex.Unlock(0);
        return rc;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

int LobbyGames::UpdateGame(void (*updateGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))
    {
        char buf[64]={0};
        TagFieldSetString(buf,64,"NAME",myCurrentGame.strName);
        TagFieldSetNumber(buf,64,"MINSIZE",FEDatabase->GetOnlineSettings()->MinOnlinePlayers);
        int rc=LobbyCore::Instance().QueueCommand(NET_TAG_SET_GAME,buf,&LobbyCore::DefaultCB,
            0,updateGameCB,context,false);
        lobbyMutex.Unlock(0);
        return rc;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

int LobbyGames::LockGame(void (*lockGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        !(myCurrentGame.uSysflags&LOBBY_GAME_FLAG_IN_PROGRESS))
    {
        for (int i=1;i<myCurrentGame.iCount;++i)
        {
            if (!(myCurrentGame.aOpponents[i].uFlags&LOBBY_GAME_FLAG_OPPONENT_STATE)) continue;
            char buf[128]={0};
            TagFieldSetString(buf,128,"NAME",myCurrentGame.strName);
            TagFieldSetNumber(buf,128,"SYSFLAGS",myCurrentGame.uSysflags|LOBBY_GAME_FLAG_IN_PROGRESS);
            TagFieldSetNumber(buf,128,"USERFLAGS",myCurrentGame.aOpponents[0].uFlags|LOBBY_GAME_FLAG_OPPONENT_STATE);
            int rc=LobbyCore::Instance().QueueCommand(NET_TAG_SET_GAME,buf,&LobbyCore::DefaultCB,
                0,lockGameCB,context,false);
            lobbyMutex.Unlock(0);
            return rc;
        }
    }
    lobbyMutex.Unlock(0);
    return -1;
}

int LobbyGames::UnlockGame(void (*unlockGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        (myCurrentGame.uSysflags&LOBBY_GAME_FLAG_IN_PROGRESS))
    {
        char buf[128]={0};
        TagFieldSetString(buf,128,"NAME",myCurrentGame.strName);
        TagFieldSetNumber(buf,128,"SYSFLAGS",myCurrentGame.uSysflags&~LOBBY_GAME_FLAG_IN_PROGRESS_UINT);
        TagFieldSetNumber(buf,128,"USERFLAGS",myCurrentGame.aOpponents[0].uFlags&~LOBBY_GAME_FLAG_OPPONENT_STATE_UINT);
        int rc=LobbyCore::Instance().QueueCommand(NET_TAG_SET_GAME,buf,&LobbyCore::DefaultCB,
            0,unlockGameCB,context,false);
        lobbyMutex.Unlock(0);
        return rc;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

void LobbyGames::SetResultUpdateCB(void (*callback)(const LobbyGamesN::_GameResultUpdateT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    resultUpdateCB=callback;
    resultContext=context;
    lobbyMutex.Unlock(0);
}

LobbyGames::LobbyGames() : resultUpdateCB(0),resultContext(0)
{
    std::memset(&myCurrentGame,0,sizeof(myCurrentGame));
    myCurrentGame.iIdent=-1;
}

LobbyGames& LobbyGames::Instance()
{
    static LobbyGames theLobbyGames;
    return theLobbyGames;
}

LobbyApiPlayT* LobbyGames::GetMyGame() const
{
    return myCurrentGame.iIdent==-1 ? 0 : const_cast<LobbyApiPlayT*>(&myCurrentGame);
}

int LobbyGames::DoPing(int index,const LobbyApiPlayT* game,
    void (*func)(DirtyAddrT*,unsigned int,void*),void* context)
{
    const LobbyApiPlayT* theGame=game?game:&myCurrentGame;
    if(theGame->iIdent<0 || index<0 || index>=theGame->iCount)return -1;
    if(!bStrCmp(theGame->aOpponents[index].strPers,
                FEDatabase->GetOnlineSettings()->GetLobbyPersona()))return 0;
    DirtyAddrT addr={};
    bStrCpy(addr.strMachineAddr,theGame->aOpponents[index].strMachineAddr);
    return PingManagerPingAddress(LobbyCore::Instance().pingManagerRef,&addr,func,context);
}

int LobbyGames::PingPlayer(const char* persona,const LobbyApiPlayT* game,
    void (*func)(DirtyAddrT*,unsigned int,void*),void* context)
{
    lobbyMutex.Lock(0);
    const LobbyApiPlayT* theGame=game?game:&myCurrentGame;
    if(!persona || !*persona || theGame->iIdent<0) {
        lobbyMutex.Unlock(0);
        return -2;
    }
    if(!bStrCmp(persona,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        lobbyMutex.Unlock(0);
        return 0;
    }
    for(int i=0;i<theGame->iCount;++i) {
        if(!bStrCmp(persona,theGame->aOpponents[i].strPers)) {
            int rc=DoPing(i,theGame,func,context);
            lobbyMutex.Unlock(0);
            return rc;
        }
    }
    lobbyMutex.Unlock(0);
    return -2;
}

int LobbyGames::PingPlayer(int index,const LobbyApiPlayT* game,
    void (*func)(DirtyAddrT*,unsigned int,void*),void* context)
{
    lobbyMutex.Lock(0);
    int rc=DoPing(index,game,func,context);
    lobbyMutex.Unlock(0);
    return rc;
}

int LobbyGames::KickPlayer(const char* name)
{
    if(!name || !*name || myCurrentGame.iIdent<0)return -1;
    char buf[128]={0};
    TagFieldSetString(buf,128,"NAME",myCurrentGame.strName);
    TagFieldSetString(buf,128,"KICK",name);
    return LobbyCore::Instance().QueueCommand(NET_TAG_SET_GAME,buf,&LobbyCore::DefaultCB,
                                             0,0,0,false);
}

int LobbyGames::CreateGame(const char* gameName,cOnlineSettings& raceOptions,
    void (*createGameCB)(LobbyApiMsgT*,void*),void* context)
{
    if(!gameName || !*gameName || myCurrentGame.iIdent!=-1)return -1;
    if(LobbyCore::Instance().FindCommandID(NET_TAG_JOIN_GAME,0,0,0,0)!=-1)
        return -1;
    if(LobbyCore::Instance().FindCommandID(NET_TAG_CREATE_GAME,0,0,0,0)!=-1)
        return -1;
    char buf[1024]={0};
    TagFieldSetString(buf,1024,"NAME",gameName);
    TagFieldSetNumber(buf,1024,"MAXSIZE",cOnlineSettings::MaxOnlinePlayers);
    TagFieldSetNumber(buf,1024,"MINSIZE",raceOptions.MinOnlinePlayers);
    unsigned int flags=0;
    if(raceOptions.RankedGame==true)flags=LOBBY_GAME_FLAG_RANKED;
    TagFieldSetNumber(buf,1024,"SYSFLAGS",flags);
    return LobbyCore::Instance().QueueCommand(NET_TAG_CREATE_GAME,buf,&GameCreatedCB,this,
                                             createGameCB,context,false);
}

int LobbyGames::JoinGame(const char* gameName,const char* password,
    void (*joinGameCB)(LobbyApiMsgT*,void*),void* context)
{
    if(myCurrentGame.iIdent==-1 &&
       LobbyCore::Instance().FindCommandID(NET_TAG_JOIN_GAME,0,0,0,0)==-1 &&
       LobbyCore::Instance().FindCommandID(NET_TAG_CREATE_GAME,0,0,0,0)==-1) {
        LobbyUsers::Instance().ClearUserOnlineRecordCache();
        char buf[96]={0};
        OnlineIsServer=0;
        TagFieldSetString(buf,96,"NAME",gameName);
        if(password && *password)TagFieldSetString(buf,96,"PASS",password);
        return LobbyCore::Instance().QueueCommand(NET_TAG_JOIN_GAME,buf,&GameCreatedCB,this,
                                                 joinGameCB,context,false);
    }
    return -1;
}

int LobbyGames::LeaveGame(void (*leaveGameCB)(LobbyApiMsgT*,void*),void* context,bool force)
{
    if(myCurrentGame.iIdent!=-1 &&
       LobbyCore::Instance().FindCommandID(NET_TAG_DELETE_GAME,0,0,0,0)==-1 &&
       LobbyCore::Instance().FindCommandID(NET_TAG_LEAVE_GAME,0,0,0,0)==-1) {
        char leaveRequest[96]={0};
        TagFieldSetString(leaveRequest,96,"NAME",myCurrentGame.strName);
        if(force==true)TagFieldSetNumber(leaveRequest,96,"FORCE",1);
        int command;
        if(!bStrCmp(FEDatabase->GetOnlineSettings()->GetLobbyPersona(),myCurrentGame.strHost))
            command=LobbyCore::Instance().QueueCommand(NET_TAG_DELETE_GAME,leaveRequest,&LeaveGameCB,this,leaveGameCB,context,false);
        else
            command=LobbyCore::Instance().QueueCommand(NET_TAG_LEAVE_GAME,leaveRequest,&LeaveGameCB,this,leaveGameCB,context,false);
        return command;
    }
    return -1;
}

void LobbyGames::Suspend()
{
    LobbyCore::Instance().UnregisterEventCallback(GlobalEventCB,this);
    resultUpdateCB=0;
    resultContext=0;
}

void LobbyGames::Reset()
{
    Suspend();
    std::memset(&myCurrentGame,0,sizeof(myCurrentGame));
    myCurrentGame.iIdent=-1;
}

LobbyGames::~LobbyGames()
{
    Reset();
}

void LobbyGames::Resume()
{
    if(LobbyCore::Instance().GetLobbyApiRef() &&
       LobbyCore::Instance().RegisterGlobalCallback(LOBBYAPI_CBTYPE_EVNT,&GlobalEventCB,this)<0)
        Reset();
}

int LobbyGames::Init()
{
    if(LobbyCore::Instance().GetLobbyApiRef()) {
        Reset();
        if(LobbyCore::Instance().RegisterGlobalCallback(LOBBYAPI_CBTYPE_EVNT,&GlobalEventCB,this)<0) {
            Reset();
            return -1;
        }
        return 0;
    }
    return -1;
}

void LobbyGames::GamesDispListCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    (void)pData;
    LobbyCore& lobbyCore=LobbyCore::Instance();
    if(lobbyCore.currentCommand && lobbyCore.currentCommand->kind==NET_TAG_SEARCH_GAMES)
        lobbyCore.FinishCommand(pMsg,true);
}

void LobbyGames::LeaveGameCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    if(pMsg->code==0 || pMsg->code==NET_TAG_SESSION_GAME) {
        LobbyGames* lobbyGames=static_cast<LobbyGames*>(pData);
        std::memset(&lobbyGames->myCurrentGame,0,sizeof(lobbyGames->myCurrentGame));
        lobbyGames->myCurrentGame.iIdent=-1;
    }
    LobbyCore::Instance().FinishCommand(pMsg,true);
}

void LobbyGames::GameCreatedCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    if(pMsg->code==0) {
        LobbyApiPlayT& game=static_cast<LobbyGames*>(pData)->myCurrentGame;
        LobbyApiExtractPlayRecord(&game,pMsg->pData);
        if(bStrCmp(game.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
            OnlineIsServer=0;
            ConnectionCore::Instance().JoinSession(game.aOpponents[0],game.iIdent,game.strSess,3);
            for(int i=1;i<game.iCount;++i) {
                ConnectionCore& connection=ConnectionCore::Instance();
                networkMutex.Lock(0);
                connection.AddPlayer_HaveMutex(game.aOpponents[i]);
                networkMutex.Unlock(0);
            }
            LobbyChat::Instance().PublishSessionGameCreated();
        } else {
            OnlineIsServer=1;
            ConnectionCore::Instance().HostSession(game.iIdent,3);
        }
    }
    LobbyCore::Instance().FinishCommand(pMsg,true);
}

void LobbyGames::GlobalEventCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    LobbyGames* lobbyGames=static_cast<LobbyGames*>(pData);
    static LobbyGamesN::_GameResultUpdateT results;
    if(pMsg->kind==NET_TAG_GAME && lobbyGames->myCurrentGame.iIdent!=-1) {
        LobbyApiPlayT* myGame=&lobbyGames->myCurrentGame;
        if(TagFieldFind(pMsg->pData,"NAME")) {
            LobbyApiExtractPlayRecord(myGame,pMsg->pData);
            LobbyUsers::Instance().ClearUserOnlineRecordCache(*myGame);
            LobbyUsers::Instance();
            LobbyApiUserT* user;
            if(!LobbyCore::Instance().pLobbyRef)user=0;
            else user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(LobbyCore::Instance().pLobbyRef,NET_TAG_SELF));
            if(user->game==0) {
                std::memset(myGame,0,sizeof(*myGame));
                myGame->iIdent=-1;
                ConnectionCore::Instance().UpdatePlayers(*myGame);
                return;
            }
        } else {
            std::memset(myGame,0,sizeof(*myGame));
            myGame->iIdent=-1;
        }
        if(ConnectionCore::Instance().GetNumPlayers()>0)
            ConnectionCore::Instance().UpdatePlayers(*myGame);
        LobbyGameSessions& sessions=LobbyGameSessions::Instance();
        if(sessions.sessionUpdateCB)
            sessions.sessionUpdateCB(LobbyGameSessionsN::SESSION_CHANGED,&sessions.myCurrentSession,sessions.updateContext);
        return;
    }
    if(pMsg->kind==NET_TAG_PLAY) {
        LobbyGameSessions& activeSessions=LobbyGameSessions::Instance();
        LobbyApiUserSetT* current;
        if (activeSessions.myCurrentSession.iIdent==-1) current=0;
        else current=&activeSessions.myCurrentSession;
        if(!current || lobbyGames->myCurrentGame.iIdent==-1)
            return;
        LobbyApiPlayT* myGame=&lobbyGames->myCurrentGame;
        LobbyCore::Instance().AbortAllCommands_HaveMutex();
        LobbyApiExtractPlayRecord(myGame,pMsg->pData);
        LobbyCore::raceResults.Clear();
        bStrCpy(LobbyCore::raceResults.auth,myGame->strAuth);
        LobbyCore::raceResults.when=myGame->uWhen;
        bStrCpy(LobbyCore::raceResults.rept,FEDatabase->GetOnlineSettings()->GetLobbyPersona());
        for(int i=0;i<myGame->iCount;++i)
            bStrCpy(LobbyCore::raceResults.name[i],myGame->aOpponents[i].strPers);
        LobbyGameSessions& sessions=LobbyGameSessions::Instance();
        if(sessions.sessionUpdateCB)
            sessions.sessionUpdateCB(LobbyGameSessionsN::GAME_STARTED,&sessions.myCurrentSession,sessions.updateContext);
        return;
    }
    if(pMsg->kind==NET_TAG_UPDATE_RUP && lobbyGames->resultUpdateCB) {
        std::memset(&results,0,sizeof(results));
        for(int i=0;i<8;++i) {
            char buf[12]={0};
            bSPrintf(buf,"OPPO%d",i);
            TagFieldGetString(TagFieldFind(pMsg->pData,buf),results.name[i],20,"");
            bSPrintf(buf,"STAT%d",i);
            results.status[i]=TagFieldGetNumber(TagFieldFind(pMsg->pData,buf),0);
            results.time=TagFieldGetNumber(TagFieldFind(pMsg->pData,"TIME"),0);
        }
        results.final=false;
        lobbyGames->resultUpdateCB(&results,lobbyGames->resultContext);
        return;
    }
    if(pMsg->kind==NET_TAG_UPDATE_RFN && lobbyGames->resultUpdateCB) {
        std::memset(&results,0,sizeof(results));
        for(int i=0;i<8;++i) {
            char buf[12]={0};
            bSPrintf(buf,"OPPO%d",i);
            if(TagFieldGetString(TagFieldFind(pMsg->pData,buf),results.name[i],20,"")>0) {
                struct { int score,place,save,reason,points; } rbuf;
                bSPrintf(buf,"DATA%d",i);
                TagFieldGetStructure(TagFieldFind(pMsg->pData,buf),&rbuf,sizeof(rbuf),"l*");
                results.score[i]=rbuf.score;
                results.place[i]=rbuf.place;
                results.save[i]=(rbuf.save==1);
                if(!results.save[i])results.reason[i]=rbuf.reason;
                results.points[i]=static_cast<signed char>(rbuf.points);
            }
        }
        results.final=true;
        lobbyGames->resultUpdateCB(&results,lobbyGames->resultContext);
    }
}
