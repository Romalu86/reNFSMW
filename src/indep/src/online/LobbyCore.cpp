#include "../Identifiers/Network.hpp"
#include "LobbyCore.hpp"
#include "OnlineMutex.hpp"
#include "../../bware/inc/bware.hpp"
#pragma bss_seg(push, ".bss$N04")
OnlineMutex lobbyMutex(0);
#pragma bss_seg(pop)
extern "C" void* LobbyApiInfoPtr(LobbyApiRefT* lobby,int kind);
extern "C" void LobbyApiDebug(LobbyApiRefT* lobbyRef,LobbyApiMsgT* lobbyMessage);
const char* OLGetProductName() { return "nfs"; }

const char* OLGetProductYear() { return "2006"; }

const char* OLGetPlatform() { return "pc"; }

void LobbyCore::SaveRaceResults(const char* results)
{
    if(results) {
        lobbyMutex.Lock(0);
        bStrNCpy(raceResults.results,results,1023);
        lobbyMutex.Unlock(0);
    }
}

LobbyApiServerStatT* LobbyCore::GetServerStats()
{
    return static_cast<LobbyApiServerStatT*>(LobbyApiInfoPtr(pLobbyRef,NET_TAG_SERVER));
}

void LobbyCore::SetDisconnectCallback(void (*callback)(LobbyCoreN::OnlineDisconnectReason,LobbyApiMsgT*,void*),void* context)
{
    disconnectCB=callback;
    disconnectContext=context;
}

const char* LobbyCore::GetServerConfig()
{
    if (!pLobbyRef) return 0;
    return static_cast<const char*>(LobbyApiInfoPtr(pLobbyRef,NET_TAG_CONFIGURATION));
}


void LobbyCore::LobbyPrintf(void* context ,const char* text)
{
    if(text)bStrLen(text);
}


LobbyCore::LobbyCommand* LobbyCore::FindCommandByID(int commandID)
{
    LobbyCommand* command=currentCommand;
    if(command && command->commandID==commandID)return command;
    command=lobbyCommandQueue.GetHead();
    LobbyCommand* end=lobbyCommandQueue.EndOfList();
    while(command!=end) {
        if(commandID==command->commandID)return command;
        command=command->GetNext();
    }
    return 0;
}

void LobbyCore::GlobalResponseCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    LobbyCore* core=static_cast<LobbyCore*>(context);
    GlobalCB* callback=core->globalCBList[LOBBYAPI_CBTYPE_RESP].GetHead();
    GlobalCB* end=core->globalCBList[LOBBYAPI_CBTYPE_RESP].EndOfList();
    while(callback!=end) {
        callback->cbFunc(pRef,message,callback->context);
        callback=callback->GetNext();
    }
    LobbyApiDebug(pRef,message);
}

void LobbyCore::GlobalEventCB(LobbyApiRefT* pRef,LobbyApiMsgT* message,void* context)
{
    LobbyCore* core=static_cast<LobbyCore*>(context);
    GlobalCB* callback=core->globalCBList[LOBBYAPI_CBTYPE_EVNT].GetHead();
    GlobalCB* end=core->globalCBList[LOBBYAPI_CBTYPE_EVNT].EndOfList();
    while(callback!=end) {
        callback->cbFunc(pRef,message,callback->context);
        callback=callback->GetNext();
    }
    LobbyApiDebug(pRef,message);
}

#include <new>
extern "C" void LobbyApiUpdate(LobbyApiRefT* lobby);
extern "C" int LobbyApiRequestCB(LobbyApiRefT* lobby,int kind,char* parameters,
    void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
extern "C" int LobbyApiCancelCB(LobbyApiRefT* lobby,int id);
extern LobbyCore* pcLobbyCoreInstance;

LobbyCore::LobbyCore()
    : pLobbyRef(0),pingManagerRef(0),currentCommand(0),
      disconnectCB(0),disconnectContext(0),groupStarted(false),
      raceResultsAccepted(false),cheatResponseActive(false),sendCDKey(false),
      mIsSuspended(false)
{
    lobbyMutex.Create();
}

LobbyCore& LobbyCore::Instance()
{
    static LobbyCore instance;
    pcLobbyCoreInstance=&instance;
    return instance;
}

inline void LobbyCore::AbortCurrentCommand()
{
    if(currentCommand) {
        if(currentCommand->lobbyCallbackID!=-1)
            LobbyApiCancelCB(pLobbyRef,currentCommand->lobbyCallbackID);
        delete currentCommand;
        currentCommand=0;
    }
}

void LobbyCore::DoProcessing()
{
    lobbyMutex.Lock(0);
    if(!pLobbyRef) {
        lobbyMutex.Unlock(0);
        return;
    }
    LobbyApiUpdate(pLobbyRef);
    if(!currentCommand && !lobbyCommandQueue.IsEmpty()) {
        currentCommand=static_cast<LobbyCommand*>(lobbyCommandQueue.RemoveHead());
        int result=LobbyApiRequestCB(pLobbyRef,currentCommand->kind,
            currentCommand->req,currentCommand->lobbyCB,currentCommand->lobbyContext);
        if(result==-1) {
            lobbyCommandQueue.AddHead(currentCommand);
            currentCommand=0;
            lobbyMutex.Unlock(0);
            return;
        }
        currentCommand->lobbyCallbackID=result;
        if(!currentCommand->lobbyCB)FinishCommand(0,true);
    }
    lobbyMutex.Unlock(0);
}

int LobbyCore::RegisterGlobalCallback(LobbyApiCBTypeE type,
    void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context)
{
    if(type<=LOBBYAPI_CBTYPE_INVALID || type>=LOBBYAPI_CBTYPE_TOTAL)return -1;
    if(!func)return -1;
    bTList<GlobalCB>& callbacks=globalCBList[type];
    GlobalCB* cb=callbacks.GetHead();
    while(cb!=callbacks.EndOfList()) {
        if(cb->cbFunc==func && cb->context==context)return 0;
        cb=cb->GetNext();
    }
    void* allocation=PcAllocateWithFlags(sizeof(GlobalCB),8);
    if(allocation) {
        cb=::new (allocation) GlobalCB;
        cb->cbFunc=func;
        cb->context=context;
        callbacks.AddTail(cb);
        return 0;
    }
    return -1;
}

#include "NetworkCore.hpp"
extern "C" int LobbyApiClearCallback(LobbyApiRefT* lobby,int id);
extern "C" int LobbyApiDisconnect(LobbyApiRefT* lobby,int code);
extern "C" void LobbyApiDestroy(LobbyApiRefT* lobby);
extern "C" void PingManagerDestroy(LobbyPingManagerRefT* manager);

LobbyCore::LobbyCommand::LobbyCommand(int kind,const char* req,bool commandGroup,
    void (*lobbyCB)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,
    void (*commandCB)(LobbyApiMsgT*,void*),void* commandContext)
    :kind(kind),req(0),lobbyCB(lobbyCB),lobbyContext(lobbyContext),
     commandCB(commandCB),commandContext(commandContext),lobbyCallbackID(-1)
{
    struct CommandIDs {
        unsigned int cmdID;
        int grpID;
    };
    static CommandIDs ids={0,0};
    commandID=static_cast<int>(++ids.cmdID);
    if(commandID<=0)commandID=1;
    if(commandGroup==true) {
        if(!ids.grpID)ids.grpID=commandID;
        groupID=ids.grpID;
    } else if(ids.grpID) {
        ids.grpID=0;
    }
    if(req && *req) {
        const int requestBytes=bStrLen(req)+1;
        this->req=static_cast<char*>(PcAllocateWithFlags(requestBytes,8));
        bStrCpy(this->req,req);
    }
}

inline void* operator new(std::size_t size,const char* allocationName,int sourceLine,unsigned int flags) throw()
{
    return PcAllocateWithFlags(size,flags);
}

inline void operator delete(void* memory,const char* allocationName,int sourceLine,unsigned int allocationFlags) throw()
{
    std::free(memory);
}

int LobbyCore::QueueCommand(int kind,const char* req,
    void (*lobbyCB)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* lobbyContext,
    void (*commandCB)(LobbyApiMsgT*,void*),void* commandContext,bool makeNextCommand)
{
    LobbyCommand* command=::new (__FILE__,__LINE__,8u) LobbyCommand(kind,req,
        groupStarted,lobbyCB,lobbyContext,commandCB,commandContext);
    if(!command)return -2;
    if(!makeNextCommand)lobbyCommandQueue.AddTail(command);
    else lobbyCommandQueue.AddHead(command);
    return command->commandID;
}

void LobbyCore::AbortCommand(int commandID)
{
    lobbyMutex.Lock(0);
    if(currentCommand && currentCommand->commandID==commandID) {
        AbortCurrentCommand();
    } else {
        LobbyCommand* lc=lobbyCommandQueue.GetHead();
        while(lc!=lobbyCommandQueue.EndOfList()) {
            if(lc->commandID==commandID) {
                lc->Remove();
                delete lc;
                break;
            }
            lc=lc->GetNext();
        }
    }
    lobbyMutex.Unlock(0);
}

void LobbyCore::AbortCommand(void (*commandCB)(LobbyApiMsgT*,void*),bool abortAll)
{
    lobbyMutex.Lock(0);
    if(currentCommand && commandCB==currentCommand->commandCB) {
        AbortCurrentCommand();
        if(!abortAll) {
            lobbyMutex.Unlock(0);
            return;
        }
    }
    LobbyCommand* lc=lobbyCommandQueue.GetHead();
    while(lc!=lobbyCommandQueue.EndOfList()) {
        if(lc->commandCB==commandCB) {
            LobbyCommand* previous=static_cast<LobbyCommand*>(lc->Prev);
            lc->Remove();
            delete lc;
            lc=previous;
            if(!abortAll)break;
        }
        lc=lc->GetNext();
    }
    lobbyMutex.Unlock(0);
}

void LobbyCore::AbortGroup(int commandID)
{
    int group;
    if(currentCommand && currentCommand->commandID==commandID) {
        group=currentCommand->groupID;
        AbortCurrentCommand();
    } else {
        LobbyCommand* lc=lobbyCommandQueue.GetHead();
        for (;;) {
            if (lc==lobbyCommandQueue.EndOfList()) return;
            if (lc->commandID==commandID) break;
            lc=lc->GetNext();
        }
        group=lc->groupID;
        lc->Remove();
        delete lc;
    }
    if(!group)return;
    LobbyCommand* lc=lobbyCommandQueue.GetHead();
    while(lc!=lobbyCommandQueue.EndOfList()) {
        if(lc->groupID==group) {
            LobbyCommand* previous=static_cast<LobbyCommand*>(lc->Prev);
            lc->Remove();
            delete lc;
            lc=previous;
        }
        lc=lc->GetNext();
    }
}

void LobbyCore::AbortAllCommands_HaveMutex()
{
    AbortCurrentCommand();
    for (LobbyCommand* command=lobbyCommandQueue.GetHead();command!=lobbyCommandQueue.EndOfList();command=lobbyCommandQueue.GetHead()) {
        lobbyCommandQueue.RemoveHead();
        delete command;
    }
}

void LobbyCore::AbortAllCommands()
{
    lobbyMutex.Lock(0);
    AbortAllCommands_HaveMutex();
    lobbyMutex.Unlock(0);
}

void LobbyCore::UnregisterGlobalCallback(LobbyApiCBTypeE type,
    void (*func)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context)
{
    if (static_cast<int>(type) <= -1) return;
    if (type >= LOBBYAPI_CBTYPE_TOTAL) return;
    bTList<GlobalCB>& callbacks=globalCBList[type];
    for (GlobalCB* cb = callbacks.GetHead(); cb != callbacks.EndOfList(); cb = cb->GetNext()) {
        if(cb->cbFunc==func && cb->context==context) {
            cb->Remove();
            ::delete cb;
            return;
        }
    }
}

void LobbyCore::Reset()
{
    for(int type=0;type<LOBBYAPI_CBTYPE_TOTAL;++type) {
        bTList<GlobalCB>& callbacks=globalCBList[type];
        GlobalCB* callback=callbacks.GetHead();
        while(callback!=callbacks.EndOfList()) {
            callbacks.RemoveHead();
            if(callback) delete callback;
            callback=callbacks.GetHead();
        }
    }
    if(pLobbyRef) {
        AbortAllCommands_HaveMutex();
        for(int cb=0;cb<LOBBYAPI_CBTYPE_TOTAL;++cb)
            LobbyApiClearCallback(pLobbyRef,cb);
        LobbyApiDisconnect(pLobbyRef,0);
        if(pingManagerRef) {
            PingManagerDestroy(pingManagerRef);
            pingManagerRef=0;
        }
        LobbyApiDestroy(pLobbyRef);
        pLobbyRef=0;
    }
    currentCommand=0;
    disconnectCB=0;
    disconnectContext=0;
    groupStarted=false;
    raceResultsAccepted=false;
    sendCDKey=false;
    mIsSuspended=false;
}

LobbyCore::~LobbyCore()
{
    Reset();
    lobbyMutex.Destroy();
}

void LobbyCore::GlobalConnStatusCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    bool boMutexLocked=false;
    if(lobbyMutex.lockCount<=0) {
        lobbyMutex.Lock(0);
        boMutexLocked=true;
    }
    if(pMsg->kind==NET_TAG_DISCONNECT) {
        LobbyCore* lobbyCore=static_cast<LobbyCore*>(pData);
        lobbyCore->AbortAllCommands_HaveMutex();
        int status=NetworkCore::Instance().GetConnectionStatusPC();
        int reason=pMsg->code==NET_TAG_DOWN?1:0;
        if(status==1)reason=5;
        else if(status==3)reason=6;
        lobbyCore->disconnectCB(static_cast<LobbyCoreN::OnlineDisconnectReason>(reason),
                                 pMsg,lobbyCore->disconnectContext);
    }
    if(boMutexLocked)lobbyMutex.Unlock(0);
}

inline void LobbyCore::RaceResults::Clear()
{
    raceResults.auth[0]=0;
    raceResults.when=0;
    raceResults.rept[0]=0;
    for(int index=0;index<4;++index) raceResults.name[index][0]=0;
    raceResults.results[0]=0;
}

void LobbyCore::RankCB(LobbyApiRefT* pRef,LobbyApiMsgT* pMsg,void* pData)
{
    (void)pRef;
    LobbyCore* lobbyCore=static_cast<LobbyCore*>(pData);
    lobbyCore->raceResultsAccepted=true;
    if(pMsg->code)lobbyCore->raceResultsAccepted=false;
    raceResults.Clear();
    lobbyCore->FinishCommand(pMsg,true);
}


#include "ConnectionCore.hpp"
#include "LobbyGameSessions.hpp"
#include "LobbyGames.hpp"
#include "LobbyRooms.hpp"
#include "LobbyChat.hpp"
#include "LobbyRanks.hpp"
#include "LobbyUsers.hpp"
#include "LobbyAccount.hpp"
#include "BuddyCore.hpp"
#include "../frontend/database/FEDatabase.hpp"

#include <cstring>
extern "C" void LobbyApiListFree(LobbyApiRefT* lobby,int kind,DispListRef* list);

void ResetLobbySubsystems()
{
    lobbyMutex.Lock(0);
    ConnectionCore::Instance().Reset();
    LobbyGameSessions::Instance().Reset();
    LobbyGames& games=LobbyGames::Instance();
    games.Suspend();
    std::memset(&games.myCurrentGame,0,sizeof(games.myCurrentGame));
    games.myCurrentGame.iIdent=-1;
    LobbyRooms& rooms=LobbyRooms::Instance();
    if (LobbyCore::Instance().pLobbyRef && rooms.roomList) {
        LobbyApiListFree(LobbyCore::Instance().pLobbyRef,0,rooms.roomList);
        rooms.roomList=0;
    }
    rooms.roomUpdateCB=0;
    rooms.roomUpdateContext=0;
    rooms.currentRoomName[0]=0;
    LobbyChat::Instance().Reset();
    LobbyRanks::Instance().Reset();
    LobbyUsers& users=LobbyUsers::Instance();
    users.ClearUserOnlineRecordCache();
    users.myStats.persona[0]=0;
    users.myStats.lastGameTime=0;
    users.myStats.stats.Clear();
    users.myStats.lastMonthStats.Clear();
    users.gotMyStats=false;
    bFree(users.auxiData);
    users.auxiData=0;
    LobbyAccount::Instance().pendingPersona[0]=0;
    if (!FEDatabase->IsLANMode())
        BuddyCore::instance()->disconnect();
    LobbyCore::Instance().Reset();
    lobbyMutex.Unlock(0);
}

#pragma bss_seg(push, ".bss$X04")
LobbyCore* pcLobbyCoreInstance;
#pragma bss_seg(pop)
LobbyCore::RaceResults::RaceResults()
{
    for(int i=0;i<4;++i) name[i][0]=0;
    results[0]=0;
}
LobbyCore::RaceResults::~RaceResults() {}
#pragma bss_seg(push, ".bss$N05")
LobbyCore::RaceResults LobbyCore::raceResults;
#pragma bss_seg(pop)






#include "../misc/BuildRegion.hpp"
#include "LobbyLogin.hpp"
#include <cstring>
#include <cstdint>
#include <windows.h>
extern "C" {
    void LobbyApiSuspend(LobbyApiRefT* lobby);
    void LobbyApiResume(LobbyApiRefT* lobby);
    LobbyPingManagerRefT* PingManagerCreate(int capacity);
    int TagFieldPrintf(char* record,int length,const char* format,...);
    int TagFieldSetString(char* record,int length,const char* name,const char* value);
    int TagFieldSetEpoch(char* record,int length,const char* name,unsigned int seconds);
    void NetConnIdle();
}
extern void* pcLocalServerModule;
extern std::uintptr_t pcLocalServerStartProcedure,pcLocalServerStopProcedure,pcLocalServerRunningProcedure;


void LobbyCore::Suspend()
{
    lobbyMutex.Lock(0);
    if(!mIsSuspended) {
        if(pLobbyRef) LobbyApiSuspend(pLobbyRef);
        if(pingManagerRef) { PingManagerDestroy(pingManagerRef);pingManagerRef=0; }
        LobbyGames::Instance().Suspend();
        LobbyRooms& rooms=LobbyRooms::Instance();
        if (LobbyCore::Instance().pLobbyRef && rooms.roomList) {
            LobbyApiListFree(LobbyCore::Instance().pLobbyRef,0,rooms.roomList);
            rooms.roomList=0;
        }
        rooms.roomUpdateCB=0;
        rooms.roomUpdateContext=0;
        rooms.currentRoomName[0]=0;
        LobbyGameSessions::Instance().Suspend();
        LobbyRanks::Instance().Reset();
        if(!FEDatabase->IsLANMode()) BuddyCore::instance()->pause();
        mIsSuspended=true;
    }
    lobbyMutex.Unlock(0);
}

void LobbyCore::Resume(bool fullResume)
{
    lobbyMutex.Lock(0);
    if(mIsSuspended) {
        if(pLobbyRef) { LobbyApiResume(pLobbyRef);SetAsyncServerMessages_HaveMutex(); }
        if(fullResume==true) {
            pingManagerRef=PingManagerCreate(1000);
            LobbyGames::Instance().Resume();
            LobbyRooms::Instance().Init();
            LobbyGameSessions::Instance().Resume();
            if(!FEDatabase->IsLANMode()) BuddyCore::instance()->resume();
        }
        mIsSuspended=false;
    }
    if(!NetworkCore::Instance().GetConnectionStatusPC()) SendSavedRaceResults(0,0);
    lobbyMutex.Unlock(0);
}

extern "C" int TagFieldSetFlags(char* record,int length,const char* name,unsigned int flags);

inline Invite::~Invite() throw()
{
    if (gameSettings) delete[] gameSettings;
}

int LobbyChat::SendGameInvite(const char* toPlayer)
{
    lobbyMutex.Lock(0);
    LobbyGames& games=LobbyGames::Instance();
    const LobbyApiPlayT* game;
    if(games.myCurrentGame.iIdent==-1) game=0;
    else game=&games.myCurrentGame;
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    const LobbyApiUserSetT* session;
    if(sessions.myCurrentSession.iIdent==-1) session=0;
    else session=&sessions.myCurrentSession;
    const char* persona=FEDatabase->GetOnlineSettings()->GetLobbyPersona();
    if (!toPlayer || !*toPlayer) { lobbyMutex.Unlock(0); return -20; }
    if (!bStrICmp(persona,toPlayer)) { lobbyMutex.Unlock(0); return -12; }
    if (game) {
        for (int i=0;i<game->iCount;++i)
            if (!bStrICmp(toPlayer,game->aOpponents[i].strPers)) { lobbyMutex.Unlock(0); return -13; }
    }
    for (Invite* sent=sentInvites.GetHead();sent!=sentInvites.EndOfList();sent=sent->GetNext())
        if (!bStrICmp(sent->player,toPlayer)) { lobbyMutex.Unlock(0); return -14; }
    if (sentInvites.CountElements()==5) { lobbyMutex.Unlock(0); return -16; }
    const bool first=sentInvites.IsEmpty();
    Invite* invite=::new (__FILE__,__LINE__) Invite(toPlayer,game,*session,120.0f);
    if (!invite) { lobbyMutex.Unlock(0); return -2; }
    sentInvites.AddTail(invite);
    if (first==true && receivedInvites.IsEmpty() &&
        NetworkCore::Instance().RegisterProcessingFunc(InviteTimeoutFunc,this)==-1) {
        sentInvites.RemoveTail();
        delete invite;
        lobbyMutex.Unlock(0);
        return -2;
    }
    char message[512]={0};
    TagFieldSetString(message,sizeof(message),"TEXT",invite->gameSettings);
    TagFieldSetString(message,sizeof(message),"PRIV",toPlayer);
    TagFieldSetFlags(message,sizeof(message),"ATTR",LOBBY_CHAT_FLAG_SEND_BROADCAST);
    int result=LobbyCore::Instance().QueueCommand(NET_TAG_MESSAGE,message,LobbyCore::DefaultCB,
                                                   0,0,0,false);
    lobbyMutex.Unlock(0);
    return result;
}

void LobbyCore::SetAsyncServerMessages_HaveMutex()
{
    char request[128]={0};
    TagFieldPrintf(request,sizeof(request),"MYGAME=1 STATS=5000 ASYNC=1 MESGS=1 ROOMS=1 USERSETS=1");
    LobbyGameSessions& sessions=LobbyGameSessions::Instance();
    LobbyApiUserSetT* session;
    if (sessions.myCurrentSession.iIdent==-1) session=0;
    else session=&sessions.myCurrentSession;
    if(session) TagFieldSetString(request,sizeof(request),"USERSET0",session->strName);
    QueueCommand(NET_TAG_SELECT,request,0,0,0,0,true);
}

int LobbyCore::SendSavedRaceResults(void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    int result;
    if(bStrLen(raceResults.results)>0) {
        char request[2344]={0};
        TagFieldSetString(request,sizeof(request),"AUTH",raceResults.auth);
        TagFieldSetEpoch(request,sizeof(request),"WHEN",raceResults.when);
        TagFieldSetString(request,sizeof(request),"REPT",raceResults.rept);
        TagFieldSetString(request,sizeof(request),"RESU",raceResults.results);
        TagFieldSetString(request,sizeof(request),"VENUE","NFSMW");
        TagFieldSetString(request,sizeof(request),"SKU",BuildRegion::GetSkuCode());
        for(int player=0;player<4 && bStrLen(raceResults.name[player])>0;++player) {
            char field[8];
            bSPrintf(field,"NAME%d",player);
            TagFieldSetString(request,sizeof(request),field,raceResults.name[player]);
            bSPrintf(field,"TEAM%d",player);
            TagFieldSetString(request,sizeof(request),field,"NFSMW");
            bSPrintf(field,"ROOM%d",player);
            TagFieldSetString(request,sizeof(request),field,"");
        }
        result=QueueCommand(NET_TAG_RANK,request,&RankCB,this,callback,context,false);
    } else result=0;
    LobbyGames& games=LobbyGames::Instance();
    std::memset(&games.myCurrentGame,0,sizeof(games.myCurrentGame));
    games.myCurrentGame.iIdent=-1;
    lobbyMutex.Unlock(0);
    return result;
}

#include "../world/OnlineManager.hpp"

void OnlineManager::StopLocalLobbyServer()
{
    if(!pcLocalServerModule) return;
    if(pcLocalServerStopProcedure) {
        typedef void (__cdecl*StopServer)();
        reinterpret_cast<StopServer>(pcLocalServerStopProcedure)();
    }
    FreeLibrary(static_cast<HMODULE>(pcLocalServerModule));
    pcLocalServerModule=0;
    pcLocalServerStartProcedure=0;
    pcLocalServerStopProcedure=0;
    pcLocalServerRunningProcedure=0;
}

void NetworkCore::LobbyDisconnect()
{
    extern OnlineMutex networkMutex;
    ConnectionCore& connection=ConnectionCore::Instance();
    bool locked=false;
    if(connection.connapi) {
        networkMutex.Lock(0);
        locked=true;
    }
    connection.connapiCallback=0;
    connection.callbackContext=0;
    if(locked==true) networkMutex.Unlock(0);
    ConnectionCore::Instance().Reset();
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    if(online->GetState()>=cOnlineSettings::OLS_CONNECTED_TO_ISP && FEDatabase->IsLANMode() && online->IsUserHostingLANServer)
        TheOnlineManager.StopLocalLobbyServer();
    extern int NetworkUseLobbies;
    if(NetworkUseLobbies) {
        LobbyLogin::Instance().Finish();
        LobbyCore& lobby=LobbyCore::Instance();
        lobby.disconnectCB=0;
        lobby.disconnectContext=0;
        ResetLobbySubsystems();
    }
    NetConnIdle();
    if(FEDatabase->GetOnlineSettings()->GetState()>cOnlineSettings::OLS_CONNECTED_TO_ISP)
        FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_CONNECTED_TO_ISP);
}

#include "WebOfferUG2.hpp"
extern int gPcVersionBuild;
extern void GetGameVersionNumberString(char* buffer,int bufsize);
extern const char* GetNetworkMacText();
extern "C" {
    LobbyApiRefT* LobbyApiCreate(const char* application,void (*print)(void*,const char*),void* context);
    int LobbyApiControl(LobbyApiRefT* lobby,int kind,int value);
    int LobbyApiGlobalCallback(LobbyApiRefT* lobby,int type,void (*callback)(LobbyApiRefT*,LobbyApiMsgT*,void*),void* context);
    int TagFieldSetNumber(char* record,int length,const char* name,int value);
}


int pcExtendedLobbyTimeout;


int LobbyCore::Init()
{
    if (pLobbyRef) return 0;
    char request[1024]={},product[64]={},version[16]={},versionText[64]={};
    TagFieldSetString(request,sizeof(request),"REGN",BuildRegion::GetAbbreviation());
    TagFieldSetNumber(request,sizeof(request),"CLST",gPcVersionBuild);
    TagFieldSetNumber(request,sizeof(request),"NETV",20);
    if (ISOCodes::GetCountryISOCode())
        TagFieldSetString(request,sizeof(request),"FROM",ISOCodes::GetCountryISOCode());
    if (BuildRegion::GetLanguageISOCode())
        TagFieldSetString(request,sizeof(request),"LANG",BuildRegion::GetLanguageISOCode());
    TagFieldSetString(request,sizeof(request),"MID",GetNetworkMacText());
    bSPrintf(product,"%s-%s-%s",OLGetProductName(),OLGetPlatform(),OLGetProductYear());
    TagFieldSetString(request,sizeof(request),"PROD",product);
    GetGameVersionNumberString(version,sizeof(version));
    bSPrintf(versionText,"%s/%s-%s",OLGetPlatform(),version,"Nov 21 2005");
    TagFieldSetString(request,sizeof(request),"VERS",versionText);
    TagFieldSetString(request,sizeof(request),"SLUS",BuildRegion::GetSlusCode());
    TagFieldSetString(request,sizeof(request),"SKU",BuildRegion::GetSkuCode());
    pingManagerRef=PingManagerCreate(1000);
    pLobbyRef=LobbyApiCreate(request,LobbyPrintf,0);
    if (!pLobbyRef) {
        Reset();
        return -1;
    }
    LobbyApiControl(pLobbyRef,NET_TAG_REQUEST_TIMEOUT,pcExtendedLobbyTimeout?500000000:40000);
    if (pcExtendedLobbyTimeout) LobbyApiControl(pLobbyRef,NET_TAG_SERVER_TIME,500000000);
    LobbyApiGlobalCallback(pLobbyRef,LOBBYAPI_CBTYPE_CONN,GlobalConnStatusCB,this);
    LobbyApiGlobalCallback(pLobbyRef,LOBBYAPI_CBTYPE_RESP,GlobalResponseCB,this);
    LobbyApiGlobalCallback(pLobbyRef,LOBBYAPI_CBTYPE_EVNT,GlobalEventCB,this);
    return 0;
}


int LobbyCore::InitSubsystems()
{
    lobbyMutex.Lock(0);
    int result=-1;
    if (Init()>=0 && LobbyGames::Instance().Init()>=0 &&
        LobbyGameSessions::Instance().Init()>=0 && LobbyChat::Instance().Init()>=0) {
        LobbyRanks::Instance();
        LobbyUsers::Instance();
        LobbyAccount::Instance();
        if (LobbyRooms::Instance().Init()>=0) {
            ConnectionCore::Instance().Init(cOnlineSettings::MaxOnlinePlayers,0,0);
            result=0;
        }
    }
    lobbyMutex.Unlock(0);
    return result;
}


void LobbyCore::SetAsyncServerMessages()
{
    lobbyMutex.Lock(0);
    SetAsyncServerMessages_HaveMutex();
    lobbyMutex.Unlock(0);
}
