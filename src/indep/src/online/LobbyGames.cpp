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
    int TagFieldSetString(char*,int,const char*,const char*);
    void* LobbyApiInfoPtr(LobbyApiRefT*,int);
    int TagFieldSetNumber(char*,int,const char*,int);
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetString(const char*,char*,int,const char*);
    int TagFieldGetNumber(const char*,int);
    int TagFieldGetStructure(const char*,void*,int,const char*);
    void LobbyApiExtractPlayRecord(LobbyApiPlayT*,const char*);
    int PingManagerPingAddress(LobbyPingManagerRefT*,DirtyAddrT*,
                              void (*)(DirtyAddrT*,unsigned int,void*),void*);
}

// PC00795B00..00795C43. The final original boolean is unused on PC.
int LobbyGames::StartGame(void (*startGameCB)(LobbyApiMsgT*,void*),void* context,bool kickUnready)
{
    (void)kickUnready;
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        LobbyCore::Instance().FindCommandID(0x67737461,0,0,0,0)==-1 &&
        myCurrentGame.iCount>=myCurrentGame.iMinsize)
    {
        char buf[512]={};
        TagFieldSetString(buf,512,"NAME",myCurrentGame.strName);
        int rc=LobbyCore::Instance().QueueCommand(0x67737461,buf,&LobbyCore::DefaultCB,
            0,startGameCB,context,false);
        lobbyMutex.Unlock(0);
        return rc;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

// PC00795C50..00795D4E. Only the host sends the current minimum player count.
int LobbyGames::UpdateGame(void (*updateGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))
    {
        char buf[64]={0};
        TagFieldSetString(buf,64,"NAME",myCurrentGame.strName);
        TagFieldSetNumber(buf,64,"MINSIZE",FEDatabase->GetOnlineSettings()->MinOnlinePlayers);
        int rc=LobbyCore::Instance().QueueCommand(0x67736574,buf,&LobbyCore::DefaultCB,
            0,updateGameCB,context,false);
        lobbyMutex.Unlock(0);
        return rc;
    }
    lobbyMutex.Unlock(0);
    return -1;
}

// PC00795D50..00795EAC. At least one remote opponent must have the actual flag.
int LobbyGames::LockGame(void (*lockGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        !(myCurrentGame.uSysflags&0x1000))
    {
        for (int i=1;i<myCurrentGame.iCount;++i)
        {
            if (!(myCurrentGame.aOpponents[i].uFlags&0x08000000)) continue;
            char buf[128]={0};
            TagFieldSetString(buf,128,"NAME",myCurrentGame.strName);
            TagFieldSetNumber(buf,128,"SYSFLAGS",myCurrentGame.uSysflags|0x1000);
            TagFieldSetNumber(buf,128,"USERFLAGS",myCurrentGame.aOpponents[0].uFlags|0x08000000);
            int rc=LobbyCore::Instance().QueueCommand(0x67736574,buf,&LobbyCore::DefaultCB,
                0,lockGameCB,context,false);
            lobbyMutex.Unlock(0);
            return rc;
        }
    }
    lobbyMutex.Unlock(0);
    return -1;
}

// PC00795EB0..00795FED. No local flag write is added before server response.
int LobbyGames::UnlockGame(void (*unlockGameCB)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (myCurrentGame.iIdent!=-1 &&
        !bStrCmp(myCurrentGame.strHost,FEDatabase->GetOnlineSettings()->GetLobbyPersona()) &&
        (myCurrentGame.uSysflags&0x1000))
    {
        char buf[128]={0};
        TagFieldSetString(buf,128,"NAME",myCurrentGame.strName);
        TagFieldSetNumber(buf,128,"SYSFLAGS",myCurrentGame.uSysflags&~0x1000u);
        TagFieldSetNumber(buf,128,"USERFLAGS",myCurrentGame.aOpponents[0].uFlags&~0x08000000u);
        int rc=LobbyCore::Instance().QueueCommand(0x67736574,buf,&LobbyCore::DefaultCB,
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
    return LobbyCore::Instance().QueueCommand(0x67736574,buf,&LobbyCore::DefaultCB,
                                             0,0,0,false);
}

int LobbyGames::CreateGame(const char* gameName,cOnlineSettings& raceOptions,
    void (*createGameCB)(LobbyApiMsgT*,void*),void* context)
{
    if(!gameName || !*gameName || myCurrentGame.iIdent!=-1)return -1;
    if(LobbyCore::Instance().FindCommandID(0x676A6F69,0,0,0,0)!=-1)
        return -1;
    if(LobbyCore::Instance().FindCommandID(0x67637265,0,0,0,0)!=-1)
        return -1;
    char buf[1024]={0};
    TagFieldSetString(buf,1024,"NAME",gameName);
    TagFieldSetNumber(buf,1024,"MAXSIZE",cOnlineSettings::MaxOnlinePlayers);
    TagFieldSetNumber(buf,1024,"MINSIZE",raceOptions.MinOnlinePlayers);
    unsigned int flags=0;
    if(raceOptions.RankedGame==true)flags=0x40000;
    TagFieldSetNumber(buf,1024,"SYSFLAGS",flags);
    return LobbyCore::Instance().QueueCommand(0x67637265,buf,&GameCreatedCB,this,
                                             createGameCB,context,false);
}

int LobbyGames::JoinGame(const char* gameName,const char* password,
    void (*joinGameCB)(LobbyApiMsgT*,void*),void* context)
{
    if(myCurrentGame.iIdent==-1 &&
       LobbyCore::Instance().FindCommandID(0x676A6F69,0,0,0,0)==-1 &&
       LobbyCore::Instance().FindCommandID(0x67637265,0,0,0,0)==-1) {
        LobbyUsers::Instance().ClearUserOnlineRecordCache();
        char buf[96]={0};
        OnlineIsServer=0;
        TagFieldSetString(buf,96,"NAME",gameName);
        if(password && *password)TagFieldSetString(buf,96,"PASS",password);
        return LobbyCore::Instance().QueueCommand(0x676A6F69,buf,&GameCreatedCB,this,
                                                 joinGameCB,context,false);
    }
    return -1;
}

// Retail has a third boolean argument (ret12); the PS2 declaration has two.
int LobbyGames::LeaveGame(void (*leaveGameCB)(LobbyApiMsgT*,void*),void* context,bool force)
{
    if(myCurrentGame.iIdent!=-1 &&
       LobbyCore::Instance().FindCommandID(0x6764656C,0,0,0,0)==-1 &&
       LobbyCore::Instance().FindCommandID(0x676C6561,0,0,0,0)==-1) {
        char buf[96]={0};
        TagFieldSetString(buf,96,"NAME",myCurrentGame.strName);
        if(force==true)TagFieldSetNumber(buf,96,"FORCE",1);
        int command;
        if(!bStrCmp(FEDatabase->GetOnlineSettings()->GetLobbyPersona(),myCurrentGame.strHost))
            command=LobbyCore::Instance().QueueCommand(0x6764656C,buf,&LeaveGameCB,this,leaveGameCB,context,false);
        else
            command=LobbyCore::Instance().QueueCommand(0x676C6561,buf,&LeaveGameCB,this,leaveGameCB,context,false);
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

// The native destructor and Reset share all cleanup operations (zero extra credit).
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
    if(lobbyCore.currentCommand && lobbyCore.currentCommand->kind==0x67736561)
        lobbyCore.FinishCommand(pMsg,true);
}

void LobbyGames::LeaveGameCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    if(pMsg->code==0 || pMsg->code==0x7567616D) {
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
    if(pMsg->kind==0x67616D65 && lobbyGames->myCurrentGame.iIdent!=-1) {
        LobbyApiPlayT* myGame=&lobbyGames->myCurrentGame;
        if(TagFieldFind(pMsg->pData,"NAME")) {
            LobbyApiExtractPlayRecord(myGame,pMsg->pData);
            LobbyUsers::Instance().ClearUserOnlineRecordCache(*myGame);
            LobbyUsers::Instance();
            LobbyApiUserT* user;
            if(!LobbyCore::Instance().pLobbyRef)user=0;
            else user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(LobbyCore::Instance().pLobbyRef,0x73656C66));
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
    if(pMsg->kind==0x706C6179) {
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
    if(pMsg->kind==0x24727570 && lobbyGames->resultUpdateCB) {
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
    if(pMsg->kind==0x2472666E && lobbyGames->resultUpdateCB) {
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
