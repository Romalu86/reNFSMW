#include "LobbyGameSessions.hpp"
#include "LobbyCore.hpp"
#include "LobbyUsers.hpp"
#include "LobbyGames.hpp"
#include "LobbyChat.hpp"
#include "OnlineMutex.hpp"
#include "../frontend/database/FEDatabase.hpp"
#include "../misc/GameFlow.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bMath.hpp"
#include <cstdint>
#include <cstring>

extern OnlineMutex lobbyMutex;
extern "C" {
    int DispListShown(DispListRef*);
    void* DispListIndex(DispListRef*,int);
    void* DispListGet(DispListRef*,void*);
    void DispListSort(DispListRef*,void*,int,int (*)(void*,int,void*,void*));
    void DispListFilt(DispListRef*,void*,int,int (*)(void*,int,void*));
    int DispListChange(DispListRef*,int);
    int DispListOrder(DispListRef*);
    DispListRef* LobbyApiListAlloc(LobbyApiRefT*,int,
        void (*)(LobbyApiRefT*,LobbyApiMsgT*,void*),void*);
    void LobbyApiListFree(LobbyApiRefT*,int,DispListRef*);
    void* LobbyApiListFindByName(LobbyApiRefT*,int,const char*);
    int TagFieldSetString(char*,int,const char*,const char*);
    int TagFieldSetNumber(char*,int,const char*,int);
    int TagFieldSetFlags(char*,int,const char*,unsigned int);
    const char* TagFieldFind(const char*,const char*);
    int TagFieldGetNumber(const char*,int);
    int TagFieldGetStructure(const char*,void*,int,const char*);
    int TagFieldPrintf(char*,int,const char*,...);
    int LobbyApiInfo(LobbyApiRefT*,int);
    void* LobbyApiInfoPtr(LobbyApiRefT*,int);
    int PingManagerPingAddress(LobbyPingManagerRefT*,DirtyAddrT*,
        void (*)(DirtyAddrT*,unsigned int,void*),void*);
}
// Exact original SDK spelling is present in the provided ELF symbol table.
extern "C" void LobbyApiExtractUserSet(LobbyApiUserSetT*,const char*);

#pragma bss_seg(push, ".bss$X20")
FilterGameSessionParamsT OnlineSessionFilter(1000,static_cast<GRace::Type>(11),
    ANY,ANY,ANY,OLS_DISCONNECT_PERC_ANY,ANY);
#pragma bss_seg(pop)

FilterGameSessionParamsT::FilterGameSessionParamsT(unsigned int num,GRace::Type mode,
    YesNoAny ranked,YesNoAny collision,YesNoAny performance,
    eOnlineDisconnectPerc disconnect,YesNoAny sessionFlag)
    : count(num),gameMode(mode),rankedGames(ranked),collisionDetection(collision),
      performanceMatching(performance),additionalSessionFlag(sessionFlag),
      disconnectPerc(disconnect),ignoreSessionFlags(false)
{
    sessionNameSubstr[0]=0;
}

FilterGameSessionParamsT::FilterGameSessionParamsT(unsigned int num,const char* name)
    : count(num),gameMode(static_cast<GRace::Type>(11)),rankedGames(ANY),
      collisionDetection(ANY),performanceMatching(ANY),additionalSessionFlag(ANY),
      disconnectPerc(OLS_DISCONNECT_PERC_ANY),ignoreSessionFlags(false)
{
    std::memset(sessionNameSubstr,0,sizeof(sessionNameSubstr));
    bStrNCpy(sessionNameSubstr,name,16);
}

LobbyGameSessions::LobbyGameSessions()
    : sessionList(0),sessionMembers(0),sessionUpdateCB(0),
      updateContext(0),currentSortParams(0x80000000u),lastSearchCount(0),
      hostStartSessionTimer(~0u),hostHurryTimer(~0u),hostInactiveTimer(~0u),
      mHurryTimerStarted(false),mHurryTimerStopped(false)
{
    std::memset(&myCurrentSession,0,sizeof(myCurrentSession));
    myCurrentSession.iIdent=-1;
}

LobbyGameSessions::~LobbyGameSessions()
{
    Reset();
}

LobbyGameSessions& LobbyGameSessions::Instance()
{
    static LobbyGameSessions theLobbyGameSessions;
    return theLobbyGameSessions;
}

void LobbyGameSessions::Reset()
{
    Suspend();
    extraSessionDataMap.clear();
    sessionUpdateCB=0;
    updateContext=0;
    createSessionCB=0;
    createSessionContext=0;
    currentSortParams=0x80000000u;
    lastSearchCount=0;
    hostInactiveTimer=~0u;
    hostStartSessionTimer=~0u;
    hostHurryTimer=~0u;
    mHurryTimerStarted=false;
    mHurryTimerStopped=false;
    std::memset(&myCurrentSession,0,sizeof(myCurrentSession));
    myCurrentSession.iIdent=-1;
}

void LobbyGameSessions::Suspend()
{
    LobbyCore::Instance().UnregisterEventCallback(GlobalEventCB,this);
    if (LobbyCore::Instance().GetLobbyApiRef())
    {
        if (sessionList)
        {
            LobbyApiListFree(LobbyCore::Instance().pLobbyRef,23,sessionList);
            sessionList=0;
        }
        if (sessionMembers)
        {
            LobbyApiListFree(LobbyCore::Instance().pLobbyRef,24,sessionMembers);
            sessionMembers=0;
        }
    }
}

void LobbyGameSessions::Resume()
{
    LobbyCore::Instance().RegisterGlobalCallback(LOBBYAPI_CBTYPE_EVNT,GlobalEventCB,this);
    sessionList=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,23,SessionDispListCB,this);
    sessionMembers=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,24,SessionMembersDispListCB,this);
    if (sessionList)
    {
        currentSortParams=0x80000000u;
        DispListSort(sessionList,0,static_cast<int>(currentSortParams),SortFunc);
    }
    DispListFilt(sessionList,0,0,FilterFunc);
    hostInactiveTimer=~0u;
    hostStartSessionTimer=~0u;
    hostHurryTimer=~0u;
    mHurryTimerStarted=false;
    mHurryTimerStopped=false;
}

int LobbyGameSessions::Init()
{
    if (!sessionList)
    {
        Resume();
        extraSessionDataMap.clear();
    }
    return 0;
}

void LobbyGameSessions::SettingsHaveChanged()
{
    lobbyMutex.Lock(0);
    UpdateSessionInfo(false);
    lobbyMutex.Unlock(0);
}

// Complete PC0079A1D0..0079A21C. The store is one byte at online-settings+44,
// not a four-byte replacement of SelectedGameRoomListOption.
void LobbyGameSessions::UpdateSessionOption(const bool& enabled)
{
    std::memcpy(reinterpret_cast<unsigned char*>(FEDatabase->GetOnlineSettings())+0x44,
                &enabled,1);
    lobbyMutex.Lock(0);
    UpdateSessionInfo(false);
    lobbyMutex.Unlock(0);
}

static __forceinline void WriteSessionChangeFlag(char*& auxiData,bool changing)
{
    if (!auxiData)
    {
        auxiData=static_cast<char*>(bMalloc(132,8));
        auxiData[0]=0;
    }
    TagFieldSetNumber(auxiData,128,"SCF",changing?1:0);
}

void LobbyGameSessions::StartSessionChanges()
{
    lobbyMutex.Lock(0);
    LobbyUsers& users=LobbyUsers::Instance();
    if (FEDatabase->GetOnlineSettings()->GetState()>=2)
    {
        WriteSessionChangeFlag(users.auxiData,true);
        users.SendAuxiData();
    }
    lobbyMutex.Unlock(0);
}

void LobbyGameSessions::FinishSessionChanges()
{
    if (FEDatabase->GetOnlineSettings()->GetState()<2) return;
    lobbyMutex.Lock(0);
    LobbyUsers& users=LobbyUsers::Instance();
    if (FEDatabase->GetOnlineSettings()->GetState()>=2)
    {
        WriteSessionChangeFlag(users.auxiData,false);
        users.SendAuxiData();
    }
    lobbyMutex.Unlock(0);
}

void LobbyGameSessions::SetSessionLatency(int late)
{
    lobbyMutex.Lock(0);
    LobbyUsers::Instance().SetSessionLatency(late);
    lobbyMutex.Unlock(0);
}

void LobbyGameSessions::PublishSessionCounter(int value)
{
    lobbyMutex.Lock(0);
    LobbyUsers::Instance().PublishSessionCounter(value);
    lobbyMutex.Unlock(0);
}

LobbyApiUserSetT* LobbyGameSessions::GetMySession() const
{
    return myCurrentSession.iIdent==-1?0:
        const_cast<LobbyApiUserSetT*>(&myCurrentSession);
}

const char* LobbyGameSessions::GetSessionDisplayName(const LobbyApiUserSetT* session)
{
    if (!session) session=&myCurrentSession;
    if (session->iIdent==-1) return 0;
    const char* separator=bStrChr(session->strName,'.');
    if (!separator) return 0;
    static char realName[36];
    bStrNCpy(realName,separator+1,32);
    return realName;
}

eOnlineDisconnectPerc LobbyGameSessions::GetSessionDisconnectPercentage(const LobbyApiUserSetT* session)
{
    const LobbyApiUserSetT* active=session?session:&myCurrentSession;
    eOnlineDisconnectPerc limit=OLS_DISCONNECT_PERC_ANY;
    if (active->uCustFlags&0x00100000u) limit=OLS_DISCONNECT_PERC_5;
    else if (active->uCustFlags&0x00200000u) limit=OLS_DISCONNECT_PERC_10;
    else if (active->uCustFlags&0x00400000u) limit=OLS_DISCONNECT_PERC_15;
    else if (active->uCustFlags&0x00800000u) limit=OLS_DISCONNECT_PERC_20;
    else if (active->uCustFlags&0x01000000u) limit=OLS_DISCONNECT_PERC_25;
    else if (active->uCustFlags&0x02000000u) limit=OLS_DISCONNECT_PERC_50;
    return limit;
}

_OnlineRaceModeE LobbyGameSessions::GetRaceMode(const LobbyApiUserSetT* session)
{
    lobbyMutex.Lock(0);
    if (myCurrentSession.iIdent<0 && !session)
    {
        lobbyMutex.Unlock(0);
        return OL_RACE_MODE_INVALID;
    }
    const LobbyApiUserSetT* active=session?session:&myCurrentSession;
    _OnlineRaceModeE mode=OL_RACE_MODE_INVALID;
    if (active->uCustFlags&0x80000000u) mode=OL_RACE_MODE_CIRCUIT;
    else if (active->uCustFlags&0x40000000u) mode=OL_RACE_MODE_SPRINT;
    else if (active->uCustFlags&0x20000000u) mode=OL_RACE_MODE_DRAG;
    lobbyMutex.Unlock(0);
    return mode;
}

int LobbyGameSessions::GetNumSessions() const
{
    if (!sessionList) return 0;
    return DispListShown(sessionList);
}

LobbyApiUserSetT* LobbyGameSessions::GetSessionByIndex_HaveMutex(int index) const
{
    return static_cast<LobbyApiUserSetT*>(DispListIndex(sessionList,index));
}

LobbyApiUserSetMemberT* LobbyGameSessions::GetMemberByIndex_HaveMutex(int index) const
{
    if (index==0)
    {
        for (int i=0;i<myCurrentSession.iCount;++i)
        {
            LobbyApiUserSetMemberT* member=static_cast<LobbyApiUserSetMemberT*>(DispListIndex(sessionMembers,i));
            if (!member || !bStrCmp(member->strPers,myCurrentSession.strOwner)) return member;
        }
        return 0;
    }
    LobbyApiUserSetMemberT* member=static_cast<LobbyApiUserSetMemberT*>(DispListIndex(sessionMembers,index));
    if (member && !bStrCmp(member->strPers,myCurrentSession.strOwner))
        return static_cast<LobbyApiUserSetMemberT*>(DispListIndex(sessionMembers,0));
    return member;
}

bool LobbyGameSessions::IsMemberMakingChanges_HaveMutex(int index)
{
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(index);
    bool makingChanges=false;
    if(member) makingChanges=TagFieldGetNumber(TagFieldFind(member->strAux,"SCF"),0)!=0;
    return makingChanges;
}

int LobbyGameSessions::GetMemberLatency_HaveMutex(int index)
{
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(index);
    int late=-1;
    if(member) late=TagFieldGetNumber(TagFieldFind(member->strAux,"LT"),-1);
    return late;
}

int LobbyGameSessions::GetMemberConnectionStatus(int index)
{
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(0);
    if (index>=0 && index<4 && !member) return 0;
    int status[4];
    TagFieldGetStructure(TagFieldFind(member->strAux,"CE"),status,16,"l*");
    return status[index];
}

// PC 00793850. The front end calls the locked wrapper; the host already holds lobbyMutex.
int LobbyGameSessions::GetMemberConnectionStatusLocked(int index)
{
    lobbyMutex.Lock(0);
    const int status=GetMemberConnectionStatus(index);
    lobbyMutex.Unlock(0);
    return status;
}

// PC 007938A0. The latency comes from the selected member's LT field.
int LobbyGameSessions::GetMemberLatency(int index)
{
    lobbyMutex.Lock(0);
    const int latency=GetMemberLatency_HaveMutex(index);
    lobbyMutex.Unlock(0);
    return latency;
}

int LobbyGameSessions::GetHostSessionCounter()
{
    lobbyMutex.Lock(0);
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(0);
    int value=-1;
    if (member) value=TagFieldGetNumber(TagFieldFind(member->strAux,"CD"),-1);
    lobbyMutex.Unlock(0);
    return value;
}

LobbyApiUserSetT* LobbyGameSessions::GetSessionByIndex(int index) const
{
    lobbyMutex.Lock(0);
    LobbyApiUserSetT* session=static_cast<LobbyApiUserSetT*>(DispListIndex(sessionList,index));
    lobbyMutex.Unlock(0);
    return session;
}

LobbyApiUserSetMemberT* LobbyGameSessions::GetMemberByIndex(int index) const
{
    lobbyMutex.Lock(0);
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(index);
    lobbyMutex.Unlock(0);
    return member;
}

void LobbyGameSessions::SetSessionUpdateCB(
    void (*func)(LobbyGameSessionsN::SessionStatusCode,const LobbyApiUserSetT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    sessionUpdateCB=func;
    updateContext=context;
    if (sessionUpdateCB)
    {
        if (myCurrentSession.iIdent!=-1)
            sessionUpdateCB(LobbyGameSessionsN::SESSION_CHANGED,&myCurrentSession,updateContext);
        if (sessionList && sessionUpdateCB)
            sessionUpdateCB(LobbyGameSessionsN::SESSION_LIST_CHANGED,0,updateContext);
    }
    lobbyMutex.Unlock(0);
}

void LobbyGameSessions::RefilterAndUpdateSessionsList()
{
    if (sessionList)
    {
        DispListChange(sessionList,1);
        DispListOrder(sessionList);
        if (sessionUpdateCB)
            sessionUpdateCB(LobbyGameSessionsN::SESSION_LIST_CHANGED,0,updateContext);
    }
}

void LobbyGameSessions::SessionWasDeleted()
{
    std::memset(&myCurrentSession,0,sizeof(myCurrentSession));
    myCurrentSession.iIdent=-1;
    if (sessionUpdateCB)
        sessionUpdateCB(LobbyGameSessionsN::SESSION_DELETED,0,updateContext);
}

ExtraSessionData* LobbyGameSessions::GetExtraSessionDataByIdent(int ident)
{
    ExtraSessionData* extra=0;
    lobbyMutex.Lock(0);
    UTL::Std::map<int,ExtraSessionData>::iterator position;
    if ((position=extraSessionDataMap.find(ident))!=extraSessionDataMap.end()) extra=&position->second;
    lobbyMutex.Unlock(0);
    return extra;
}

LobbyApiUserSetT* LobbyGameSessions::GetSessionByName(const char* name) const
{
    lobbyMutex.Lock(0);
    LobbyApiUserSetT* session=static_cast<LobbyApiUserSetT*>(DispListGet(sessionList,
        LobbyApiListFindByName(LobbyCore::Instance().pLobbyRef,23,name)));
    lobbyMutex.Unlock(0);
    return session;
}

void LobbyGameSessions::SendUpdateCallback(LobbyGameSessionsN::SessionStatusCode code)
{
    if (sessionUpdateCB)
        sessionUpdateCB(code,
            code==LobbyGameSessionsN::SESSION_DELETED || code==LobbyGameSessionsN::SESSION_LIST_CHANGED
                ?0:&myCurrentSession,updateContext);
}

bool LobbyGameSessions::FoundAllSessions()
{
    if (!sessionList) return true;
    return lastSearchCount==static_cast<unsigned int>(DispListShown(sessionList));
}

void LobbyGameSessions::SessionMembersDispListCB(LobbyApiRefT*,LobbyApiMsgT*,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (sessions->sessionUpdateCB)
        sessions->sessionUpdateCB(LobbyGameSessionsN::SESSION_CHANGED,
            &sessions->myCurrentSession,sessions->updateContext);
}

void LobbyGameSessions::SessionDispListCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (sessions->sessionUpdateCB)
    {
        if (sessions->myCurrentSession.iIdent!=-1 &&
            TagFieldGetNumber(TagFieldFind(msg->pData,"IDENT"),-2)==sessions->myCurrentSession.iIdent)
            return;
        if (sessions->sessionUpdateCB)
            sessions->sessionUpdateCB(LobbyGameSessionsN::SESSION_LIST_CHANGED,0,sessions->updateContext);
    }
    LobbyCore& lobby=LobbyCore::Instance();
    if (lobby.currentCommand && lobby.currentCommand->kind==0x75736561)
        lobby.FinishCommand(msg,true);
}

void LobbyGameSessions::SessionUpdateCB(LobbyApiRefT*,LobbyApiMsgT* msg,void*)
{
    LobbyCore::Instance().FinishCommand(msg,true);
}

void LobbyGameSessions::FindSessionsCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    LobbyCore& lobby=LobbyCore::Instance();
    if (!lobby.currentCommand) return;
    if (msg->code==0)
    {
        LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
        sessions->lastSearchCount=TagFieldGetNumber(TagFieldFind(msg->pData,"COUNT"),0);
        if (sessions->sessionUpdateCB)
            sessions->sessionUpdateCB(LobbyGameSessionsN::SESSION_LIST_CHANGED,0,sessions->updateContext);
        if (sessions->lastSearchCount<=0u) LobbyCore::Instance().FinishCommand(msg,true);
    }
    else LobbyCore::Instance().FinishCommand(msg,true);
}

void LobbyGameSessions::UpdateSessionParams(char* buffer,int bufferSize)
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    LobbyUsers::Instance();
    LobbyApiUserT* user;
    if(!LobbyCore::Instance().pLobbyRef)user=0;
    else user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(LobbyCore::Instance().pLobbyRef,0x73656C66));
    OnlineRaceParameters* race=online->GetRaceSettings();
    TagFieldPrintf(buffer,bufferSize,"V=%d P=%s E=%d L=%d M=%d",0x2ef67,
                   user->ping,race->EventHash,race->NumLaps,online->MinOnlinePlayers);
}

void LobbyGameSessions::UpdateSessionFlags(unsigned int& flags)
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    flags&=~0x200u;
    if (online->RankedGame==true) flags|=0x200u;
    flags&=~0x400u;
    if (online->CollisionDetection==true) flags|=0x400u;
    flags&=~0x2000u;
    if (online->PerformanceMatching==true) flags|=0x2000u;
    flags&=~0x800u;
    if (online->UseNOS==true) flags|=0x800u;
    flags&=~0x1000u;
    if (online->GetRaceSettings()->TrackDirection==1) flags|=0x1000u;
    flags&=0x1fffffffu;
    if (online->RaceMode==static_cast<GRace::Type>(1)) flags|=0x80000000u;
    else if (online->RaceMode==static_cast<GRace::Type>(0)) flags|=0x40000000u;
    else if (online->RaceMode==static_cast<GRace::Type>(2)) flags|=0x20000000u;
    flags&=~1u;
    if (online->IsPrivateRoom==true) flags|=1u;
    flags&=~0x4000u;
    // The session option is the same byte written by UpdateSessionOption.
    if (reinterpret_cast<const unsigned char*>(online)[0x44]==1)
        flags|=0x4000u;
    flags&=0xfc0fffffu;
    if (online->DisconnectPerc==OLS_DISCONNECT_PERC_5) flags|=0x00100000u;
    else if (online->DisconnectPerc==OLS_DISCONNECT_PERC_10) flags|=0x00200000u;
    else if (online->DisconnectPerc==OLS_DISCONNECT_PERC_15) flags|=0x00400000u;
    else if (online->DisconnectPerc==OLS_DISCONNECT_PERC_20) flags|=0x00800000u;
    else if (online->DisconnectPerc==OLS_DISCONNECT_PERC_25) flags|=0x01000000u;
    else if (online->DisconnectPerc==OLS_DISCONNECT_PERC_50) flags|=0x02000000u;
}

int LobbyGameSessions::UpdateSessionInfo(bool force)
{
    if (myCurrentSession.iIdent!=-1)
    {
        char params[68]={0};
        UpdateSessionParams(params,64);
        unsigned int flags=myCurrentSession.uCustFlags;
        UpdateSessionFlags(flags);
        char description[68]={0};
        LobbyUsers::Instance();
        LobbyApiUserT* user;
        if(!LobbyCore::Instance().pLobbyRef)user=0;
        else user=static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(LobbyCore::Instance().pLobbyRef,0x73656C66));
        const char* address=user->MachineAddr.strMachineAddr;
        const char* separator=bStrChr(address,'^');
        if (separator)
        {
            bStrNCpy(description,address,static_cast<int>(separator-address));
            description[separator-address]=0;
        }
        else
        {
            bStrNCpy(description,address,67);
            description[67]=0;
        }
        if (force || flags!=myCurrentSession.uCustFlags ||
            bStrCmp(params,myCurrentSession.strParams)!=0 ||
            bStrCmp(description,myCurrentSession.strDesc)!=0)
        {
            char buffer[512]={0};
            TagFieldSetString(buffer,512,"NAME",myCurrentSession.strName);
            TagFieldSetString(buffer,512,"DESC",description);
            TagFieldSetString(buffer,512,"PARAMS",params);
            TagFieldSetFlags(buffer,512,"CUSTFLAGS",flags);
            LobbyCore::Instance().QueueCommand(0x7561646d,buffer,SessionUpdateCB,this,
                                               0,0,false);
        }
        LobbyGames::Instance().UpdateGame(0,0);
    }
    return 0;
}

void LobbyGameSessions::ExtractSessionInfo()
{
    cOnlineSettings* online=FEDatabase->GetOnlineSettings();
    online->RankedGame=(myCurrentSession.uCustFlags>>9)&1;
    online->CollisionDetection=(myCurrentSession.uCustFlags>>10)&1;
    online->UseNOS=(myCurrentSession.uCustFlags>>11)&1;
    online->PerformanceMatching=(myCurrentSession.uCustFlags>>13)&1;
    reinterpret_cast<unsigned char*>(online)[0x44]=
        static_cast<unsigned char>((myCurrentSession.uCustFlags>>14)&1);
    const unsigned int modeFlags=myCurrentSession.uCustFlags;
    if (modeFlags&0x80000000u) online->RaceMode=static_cast<GRace::Type>(1);
    else if (modeFlags&0x40000000u) online->RaceMode=static_cast<GRace::Type>(0);
    else if (modeFlags&0x20000000u) online->RaceMode=static_cast<GRace::Type>(2);
    online->GetRaceSettings()->EventHash=TagFieldGetNumber(TagFieldFind(myCurrentSession.strParams,"E"),0);
    online->GetRaceSettings()->NumLaps=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(myCurrentSession.strParams,"L"),0));
    online->GetRaceSettings()->TrackDirection=static_cast<unsigned char>((myCurrentSession.uCustFlags>>12)&1);
    online->MinOnlinePlayers=static_cast<unsigned char>(TagFieldGetNumber(TagFieldFind(myCurrentSession.strParams,"M"),0));
    if (myCurrentSession.uCustFlags&0x00100000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_5;
    else if (myCurrentSession.uCustFlags&0x00200000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_10;
    else if (myCurrentSession.uCustFlags&0x00400000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_15;
    else if (myCurrentSession.uCustFlags&0x00800000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_20;
    else if (myCurrentSession.uCustFlags&0x01000000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_25;
    else if (myCurrentSession.uCustFlags&0x02000000u) online->DisconnectPerc=OLS_DISCONNECT_PERC_50;
    else online->DisconnectPerc=OLS_DISCONNECT_PERC_ANY;
    LobbyGames& games=LobbyGames::Instance();
    LobbyApiPlayT* game;
    if (games.myCurrentGame.iIdent==-1) game=0;
    else game=&games.myCurrentGame;
    if (!game)
    {
        const char* separator=bStrChr(myCurrentSession.strName,'.');
        if (separator) LobbyGames::Instance().JoinGame(separator+1,0,0,0);
    }
}

// PC CreateSession and JoinSession both call this boundary before composing
// the lobby request. Keep the calls visible to VC7.1. The compiler barrier
// emits no instructions, so the callee still consists of the original RET.
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __declspec(noinline) void BeforeSessionCommand()
{
    _ReadWriteBarrier();
}
static unsigned int sessionNameSequence;

int LobbyGameSessions::CreateSession(const char* sessionName,
    void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    hostInactiveTimer=hostHurryTimer=hostStartSessionTimer=~0u;
    mHurryTimerStopped=mHurryTimerStarted=false;
    if (!sessionName || !*sessionName || myCurrentSession.iIdent!=-1 ||
        LobbyCore::Instance().FindCommandID(0x756a6f69,0,0,0,0)!=-1 ||
        LobbyCore::Instance().FindCommandID(0x75637265,0,0,0,0)!=-1)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    BeforeSessionCommand();
    char uniqueName[68]={0};
    unsigned int sequence=sessionNameSequence++;
    bSPrintf(uniqueName,"%d%02d.%s",sequence,bRandom(99),sessionName);
    uniqueName[32]=0;
    char buffer[1024]={0};
    TagFieldSetString(buffer,1024,"NAME",uniqueName);
    TagFieldSetNumber(buffer,1024,"SIZE",cOnlineSettings::MaxOnlinePlayers);
    TagFieldSetNumber(buffer,1024,"TYPE",0);
    TagFieldSetNumber(buffer,1024,"UPDATES",0);
    TagFieldSetFlags(buffer,1024,"SYSFLAGS",0x400800);
    unsigned int flags=0;
    UpdateSessionFlags(flags);
    TagFieldSetFlags(buffer,1024,"CUSTFLAGS",flags);
    char params[68]={0};
    UpdateSessionParams(params,64);
    TagFieldSetString(buffer,1024,"PARAMS",params);
    if (!sessionMembers)
        sessionMembers=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,24,SessionMembersDispListCB,this);
    int command=LobbyCore::Instance().QueueCommand(0x75637265,buffer,CreateSessionCB,this,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyGameSessions::JoinSession(const char* sessionName,const char* password,
    void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    hostInactiveTimer=hostHurryTimer=hostStartSessionTimer=~0u;
    mHurryTimerStopped=mHurryTimerStarted=false;
    if (myCurrentSession.iIdent!=-1 ||
        LobbyCore::Instance().FindCommandID(0x756a6f69,0,0,0,0)!=-1 ||
        LobbyCore::Instance().FindCommandID(0x75637265,0,0,0,0)!=-1)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    BeforeSessionCommand();
    if (!sessionMembers)
        sessionMembers=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,24,SessionMembersDispListCB,this);
    LobbyUsers::Instance().ClearUserOnlineRecordCache();
    char buffer[96]={0};
    TagFieldSetString(buffer,96,"USERSET0",sessionName);
    LobbyCore::Instance().QueueCommand(0x73656c65,buffer,0,0,0,0,false);
    buffer[0]=0;
    TagFieldSetString(buffer,96,"NAME",sessionName);
    if (password && *password) TagFieldSetString(buffer,96,"PASS",password);
    int command=LobbyCore::Instance().QueueCommand(0x756a6f69,buffer,JoinSessionCB,this,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

void LobbyGameSessions::CreateGameInSession()
{
    lobbyMutex.Lock(0);
    hostInactiveTimer=hostHurryTimer=hostStartSessionTimer=~0u;
    mHurryTimerStopped=mHurryTimerStarted=false;
    LobbyGames::Instance().CreateGame(myCurrentSession.strOwner,*FEDatabase->GetOnlineSettings(),RecreateGameCB,this);
    lobbyMutex.Unlock(0);
}

int LobbyGameSessions::LeaveSession_HaveMutex(void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    if (myCurrentSession.iIdent==-1 ||
        LobbyCore::Instance().FindCommandID(0x7564656c,0,0,0,0)!=-1 ||
        LobbyCore::Instance().FindCommandID(0x756c6561,0,0,0,0)!=-1)
        return -1;
    LobbyGames& games=LobbyGames::Instance();
    LobbyApiPlayT* game;
    if (games.myCurrentGame.iIdent==-1) game=0;
    else game=&games.myCurrentGame;
    if (game) LobbyGames::Instance().LeaveGame(0,0,true);
    char buffer[64]={0};
    TagFieldSetString(buffer,64,"NAME",myCurrentSession.strName);
    int command;
    if (!bStrCmp(FEDatabase->GetOnlineSettings()->GetLobbyPersona(),myCurrentSession.strOwner))
        command=LobbyCore::Instance().QueueCommand(0x7564656c,buffer,LeaveSessionCB,this,callback,context,false);
    else {
        char selection[32]={0};
        TagFieldSetString(selection,32,"USERSET0","");
        LobbyCore::Instance().QueueCommand(0x73656c65,selection,0,0,0,0,false);
        command=LobbyCore::Instance().QueueCommand(0x756c6561,buffer,LeaveSessionCB,this,callback,context,false);
    }
    return command;
}

int LobbyGameSessions::LeaveSession(void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    int command=LeaveSession_HaveMutex(callback,context);
    if (sessionMembers)
    {
        LobbyApiListFree(LobbyCore::Instance().pLobbyRef,24,sessionMembers);
        sessionMembers=0;
    }
    std::memset(&myCurrentSession,0,sizeof(myCurrentSession));
    myCurrentSession.iIdent=-1;
    lobbyMutex.Unlock(0);
    return command;
}

int LobbyGameSessions::KickPlayer(const char* name,void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (!name || !*name || myCurrentSession.iIdent<0)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    LobbyGames& games=LobbyGames::Instance();
    LobbyApiPlayT* game;
    if (games.myCurrentGame.iIdent==-1) game=0;
    else game=&games.myCurrentGame;
    if (game) LobbyGames::Instance().KickPlayer(name);
    char buffer[128]={0};
    TagFieldSetString(buffer,128,"NAME",myCurrentSession.strName);
    TagFieldSetString(buffer,128,"KICK",name);
    int command=LobbyCore::Instance().QueueCommand(0x7561646d,buffer,LobbyCore::DefaultCB,
                                                  0,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

void LobbyGameSessions::CreateSessionCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    LobbyCore& lobby=LobbyCore::Instance();
    if (!msg->code)
    {
        LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
        LobbyApiExtractUserSet(&sessions->myCurrentSession,msg->pData);
        sessions->createSessionCB=lobby.currentCommand->commandCB;
        sessions->createSessionContext=lobby.currentCommand->commandContext;
        lobby.FinishCommand(msg,false);
        LobbyGames::Instance().CreateGame(sessions->myCurrentSession.strOwner,
            *FEDatabase->GetOnlineSettings(),CreateGameCB,sessions);
    }
    else lobby.FinishCommand(msg,true);
}

void LobbyGameSessions::JoinSessionCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (!msg->code)
    {
        LobbyApiExtractUserSet(&sessions->myCurrentSession,msg->pData);
        sessions->ExtractSessionInfo();
    }
    else sessions->LeaveSession(0,0);
    LobbyCore::Instance().FinishCommand(msg,true);
}

void LobbyGameSessions::CreateGameCB(LobbyApiMsgT* msg,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (msg->code) sessions->LeaveSession_HaveMutex(0,0);
    else sessions->UpdateSessionInfo(false);
    if (sessions->createSessionCB) sessions->createSessionCB(msg,sessions->createSessionContext);
}

void LobbyGameSessions::RecreateGameCB(LobbyApiMsgT* msg,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (msg->code) sessions->LeaveSession_HaveMutex(0,0);
    else sessions->UpdateSessionInfo(true);
    LobbyCore::Instance().FinishCommand(msg,false);
}

void LobbyGameSessions::LeaveSessionCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    sessions->hostHurryTimer=sessions->hostStartSessionTimer=sessions->hostInactiveTimer=~0u;
    sessions->mHurryTimerStarted=false;
    if (!msg->code || msg->code==0x6a6f696e)
    {
        std::memset(&sessions->myCurrentSession,0,sizeof(sessions->myCurrentSession));
        sessions->myCurrentSession.iIdent=-1;
    }
    LobbyCore::Instance().FinishCommand(msg,true);
}

void LobbyGameSessions::GlobalEventCB(LobbyApiRefT*,LobbyApiMsgT* msg,void* context)
{
    if (TheGameFlowManager.GetState()!=GAMEFLOW_STATE_IN_FRONTEND) return;
    LobbyGameSessions* sessions=static_cast<LobbyGameSessions*>(context);
    if (msg->kind==0x75736574 && sessions->myCurrentSession.iIdent!=-1)
    {
        sessions->hostHurryTimer=sessions->hostStartSessionTimer=~0u;
        if (TagFieldFind(msg->pData,"N"))
        {
            LobbyApiExtractUserSet(&sessions->myCurrentSession,msg->pData);
            if (FEDatabase->GetOnlineSettings()->GameDetails==eJOINING) sessions->ExtractSessionInfo();
            if (FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING) sessions->UpdateSessionInfo(false);
            if (sessions->sessionUpdateCB)
                sessions->sessionUpdateCB(LobbyGameSessionsN::SESSION_CHANGED,
                    &sessions->myCurrentSession,sessions->updateContext);
        }
        else if (TagFieldGetNumber(TagFieldFind(msg->pData,"I"),0)==sessions->myCurrentSession.iIdent)
            sessions->SessionWasDeleted();
    }
    else if (msg->kind==0x706c6179 && FEDatabase->GetOnlineSettings()->GameDetails==eHOSTING)
    {
        char buffer[96]={0};
        TagFieldSetString(buffer,96,"NAME",sessions->myCurrentSession.strName);
        LobbyCore::Instance().QueueCommand(0x7561646d,buffer,0,0,0,0,false);
    }
}

int LobbyGameSessions::FindSessions(const FilterGameSessionParamsT& filter,
    void (*callback)(LobbyApiMsgT*,void*),void* context)
{
    lobbyMutex.Lock(0);
    if (LobbyCore::Instance().FindCommandID(0x75736561,0,0,0,0)!=-1)
    {
        lobbyMutex.Unlock(0);
        return -1;
    }
    char buffer[512]={0};
    unsigned int flags=0,mask=1;
    if (filter.sessionNameSubstr[0]) TagFieldSetString(buffer,512,"NAME",filter.sessionNameSubstr);
    else
    {
        if (filter.collisionDetection!=ANY)
        {
            mask=0x401;
            if (filter.collisionDetection==YES) flags=0x400;
        }
        if (filter.performanceMatching!=ANY)
        {
            mask|=0x2000;
            if (filter.performanceMatching==YES) flags|=0x2000;
        }
        if (filter.gameMode!=static_cast<GRace::Type>(11))
        {
            if (filter.gameMode==static_cast<GRace::Type>(1)) { flags|=0x80000000u; mask|=0x80000000u; }
            else if (filter.gameMode==static_cast<GRace::Type>(0)) { flags|=0x40000000u; mask|=0x40000000u; }
            else if (filter.gameMode==static_cast<GRace::Type>(2)) { flags|=0x20000000u; mask|=0x20000000u; }
        }
        if (filter.rankedGames!=ANY)
        {
            mask|=0x200;
            if (filter.rankedGames==YES) flags|=0x200;
        }
        if (filter.additionalSessionFlag!=ANY)
        {
            mask|=0x4000;
            if (filter.additionalSessionFlag==YES) flags|=0x4000;
        }
        if (filter.disconnectPerc>=OLS_DISCONNECT_PERC_10) { mask|=0x00100000; flags&=~0x00100000u; }
        if (filter.disconnectPerc>=OLS_DISCONNECT_PERC_15) { mask|=0x00200000; flags&=~0x00200000u; }
        if (filter.disconnectPerc>=OLS_DISCONNECT_PERC_20) { mask|=0x00400000; flags&=~0x00400000u; }
        if (filter.disconnectPerc>=OLS_DISCONNECT_PERC_25) { mask|=0x00800000; flags&=~0x00800000u; }
        if (filter.disconnectPerc>=OLS_DISCONNECT_PERC_50) { mask|=0x01000000; flags&=~0x01000000u; }
        if (filter.disconnectPerc==OLS_DISCONNECT_PERC_ANY) { mask|=0x02000000; flags&=~0x02000000u; }
    }
    if (filter.ignoreSessionFlags) flags=mask=0;
    TagFieldSetNumber(buffer,512,"START",0);
    TagFieldSetNumber(buffer,512,"COUNT",filter.count);
    TagFieldSetNumber(buffer,512,"CUSTFLAGS",static_cast<int>(flags));
    TagFieldSetNumber(buffer,512,"CUSTMASK",static_cast<int>(mask));
    if (sessionList)
    {
        LobbyApiListFree(LobbyCore::Instance().pLobbyRef,23,sessionList);
        sessionList=0;
    }
    sessionList=LobbyApiListAlloc(LobbyCore::Instance().pLobbyRef,23,SessionDispListCB,this);
    extraSessionDataMap.clear();
    DispListSort(sessionList,0,static_cast<int>(currentSortParams),SortFunc);
    DispListFilt(sessionList,0,0,FilterFunc);
    int command=LobbyCore::Instance().QueueCommand(0x75736561,buffer,FindSessionsCB,this,callback,context,false);
    lobbyMutex.Unlock(0);
    return command;
}

void LobbyGameSessions::SetSortField_HaveMutex(LobbyGameSessionsN::SortField field,bool ascending)
{
    if (sessionList && !(static_cast<unsigned int>(field)&0x80000000u))
    {
        currentSortParams=static_cast<unsigned int>(field)|(ascending==true?0x80000000u:0u);
        DispListSort(sessionList,0,static_cast<int>(currentSortParams),SortFunc);
    }
}

void LobbyGameSessions::SetSortField(LobbyGameSessionsN::SortField field,bool ascending)
{
    lobbyMutex.Lock(0);
    SetSortField_HaveMutex(field,ascending);
    lobbyMutex.Unlock(0);
}

int LobbyGameSessions::SortFunc(void*,int sort,void* left,void* right)
{
    LobbyApiUserSetT* first=static_cast<LobbyApiUserSetT*>(left);
    LobbyApiUserSetT* second=static_cast<LobbyApiUserSetT*>(right);
    const bool ascending=(static_cast<unsigned int>(sort)>>31)!=0;
    switch (static_cast<unsigned int>(sort)&0x0fffffffu)
    {
    case LobbyGameSessionsN::SORT_PING:
    {
        LobbyGameSessions& sessions=Instance();
        const UTL::Std::map<int,ExtraSessionData>::const_iterator firstData=sessions.extraSessionDataMap.find(first->iIdent);
        const UTL::Std::map<int,ExtraSessionData>::const_iterator secondData=sessions.extraSessionDataMap.find(second->iIdent);
        int result;
        if (firstData->second.pingToHostInMsec<0 && secondData->second.pingToHostInMsec>=0) result=1;
        else if (firstData->second.pingToHostInMsec>=0 && secondData->second.pingToHostInMsec<0) result=-1;
        else result=firstData->second.pingToHostInMsec-secondData->second.pingToHostInMsec;
        return ascending?result:static_cast<int>(0u-static_cast<unsigned int>(result));
    }
    case LobbyGameSessionsN::SORT_SESSION_NAME:
    {
        const char* firstName=bStrChr(first->strName,'.');
        const char* secondName=bStrChr(second->strName,'.');
        const int result=bStrICmp(firstName+1,secondName+1);
        return ascending?result:static_cast<int>(0u-static_cast<unsigned int>(result));
    }
    case LobbyGameSessionsN::SORT_PLAYER_COUNT:
    {
        const int result=first->iCount-second->iCount;
        return ascending?result:static_cast<int>(0u-static_cast<unsigned int>(result));
    }
    case LobbyGameSessionsN::SORT_GAME_MODE: return 0;
    case LobbyGameSessionsN::SORT_COURSE_NAME: return 0;
    default: return 0;
    }
}

namespace std {
template __declspec(noinline) pair<int,ExtraSessionData>::pair(const int&,const ExtraSessionData&);
template __declspec(noinline) pair<const int,ExtraSessionData>::pair(const pair<int,ExtraSessionData>&);
}

int LobbyGameSessions::FilterFunc(void*,int,void* value)
{
    LobbyGameSessions& sessions=Instance();
    LobbyApiUserSetT* session=static_cast<LobbyApiUserSetT*>(value);
    bool incompatible=false;
    if (TagFieldGetNumber(TagFieldFind(session->strParams,"V"),-1)!=0x2ef67) incompatible=true;
    UTL::Std::map<int,ExtraSessionData>::iterator position=sessions.extraSessionDataMap.find(session->iIdent);
    if (position==sessions.extraSessionDataMap.end())
    {
        const ExtraSessionData initial={-1};
        std::pair<UTL::Std::map<int,ExtraSessionData>::iterator,bool> inserted=
            sessions.extraSessionDataMap.insert(std::pair<int,ExtraSessionData>(session->iIdent,initial));
        if (!inserted.second) return 0;
        position=inserted.first;
        if (incompatible) --sessions.lastSearchCount;
    }
    if (incompatible) return 0;
    DirtyAddrT address={};
    const char* separator=bStrChr(session->strDesc,'^');
    if (separator)
    {
        bStrNCpy(address.strMachineAddr,session->strDesc,static_cast<int>(separator-session->strDesc));
        address.strMachineAddr[separator-session->strDesc]=0;
    }
    else
    {
        bStrNCpy(address.strMachineAddr,session->strDesc,63);
        address.strMachineAddr[63]=0;
    }
    position->second.pingToHostInMsec=PingManagerPingAddress(LobbyCore::Instance().pingManagerRef,
        &address,PingManagerCB,reinterpret_cast<void*>(static_cast<std::intptr_t>(session->iIdent)));
    if (position->second.pingToHostInMsec<0)
        position->second.pingToHostInMsec=TagFieldGetNumber(TagFieldFind(session->strParams,"P"),-1);
    if (position->second.pingToHostInMsec>0) position->second.pingToHostInMsec/=2;
    return 1;
}

void LobbyGameSessions::PingManagerCB(DirtyAddrT*,unsigned int ping,void* context)
{
    LobbyGameSessions& sessions=Instance();
    int ident=static_cast<int>(reinterpret_cast<std::intptr_t>(context));
    UTL::Std::map<int,ExtraSessionData>::iterator position=sessions.extraSessionDataMap.find(ident);
    if (position==sessions.extraSessionDataMap.end()) return;
    position->second.pingToHostInMsec=static_cast<long>(ping);
    lobbyMutex.Lock(0);
    sessions.RefilterAndUpdateSessionsList();
    lobbyMutex.Unlock(0);
}

// Native static flags consumed by the frontend. Original PC spellings unproved.
// Shared with LobbyChat::GlobalChatCB and the game-room countdown.
extern bool pcSessionHurryStart,pcSessionHurryStop;

static __forceinline LobbyApiPlayT* ActiveSessionGame(LobbyApiPlayT& game)
{
    return game.iIdent==-1?0:&game;
}

unsigned int LobbyGameSessions::GetSecsBeforeHostCanStart()
{
    LobbyApiRefT* lobby=LobbyCore::Instance().GetLobbyApiRef();
    if (!lobby) return ~0u;
    lobbyMutex.Lock(0);
    unsigned int now=static_cast<unsigned int>(LobbyApiInfo(lobby,0x7374696d));
    if (FEDatabase->GetOnlineSettings()->GameDetails!=eHOSTING)
    {
        if (hostInactiveTimer!=~0u && mHurryTimerStarted!=true)
        {
            lobbyMutex.Unlock(0);
            return hostInactiveTimer>now?hostInactiveTimer-now:0;
        }
        lobbyMutex.Unlock(0);
        return hostInactiveTimer;
    }
    if (mHurryTimerStopped==true)
    {
        mHurryTimerStopped=false;
        unsigned int timer=hostStartSessionTimer==~0u?hostInactiveTimer:hostStartSessionTimer;
        LobbyChat::Instance().PublishSessionCountdown(timer,mHurryTimerStarted,0);
    }
    LobbyApiPlayT* game=ActiveSessionGame(LobbyGames::Instance().myCurrentGame);
    if (myCurrentSession.iIdent!=-1 && game && game->iCount>=2 &&
        !(game->uSysflags&0x80000u) && FEDatabase->GetOnlineSettings()->MinOnlinePlayers<=game->iCount)
    {
        bool allConnected=true;
        for (int i=0;i<game->iCount;++i)
            if (GetMemberConnectionStatus(i)!=3) { allConnected=false; break; }
        if (!allConnected)
        {
            if (hostInactiveTimer!=~0u)
            {
                if (!mHurryTimerStarted)
                {
                    hostInactiveTimer=hostInactiveTimer>now?hostInactiveTimer-now:0;
                    mHurryTimerStarted=true;
                    LobbyChat::Instance().PublishSessionCountdown(hostInactiveTimer,true,0);
                }
                hostHurryTimer=hostStartSessionTimer=~0u;
            }
        }
        else if (hostInactiveTimer==~0u || mHurryTimerStarted==true)
        {
            unsigned int remaining=mHurryTimerStarted?hostInactiveTimer:60;
            hostInactiveTimer=remaining+now;
            mHurryTimerStarted=false;
            LobbyChat::Instance().PublishSessionCountdown(hostInactiveTimer,false,0);
            lobbyMutex.Unlock(0);
            return hostInactiveTimer-now;
        }
        else
        {
            bool changes=false;
            for (int i=0;i<myCurrentSession.iCount;++i)
                if (IsMemberMakingChanges_HaveMutex(i)) { changes=true; break; }
            unsigned int remaining=hostInactiveTimer>now?hostInactiveTimer-now:0;
            if (changes)
            {
                if (hostStartSessionTimer!=~0u)
                {
                    LobbyChat::Instance().PublishSessionCountdown(hostInactiveTimer,false,-1);
                    pcSessionHurryStop=true;
                }
                hostStartSessionTimer=hostHurryTimer=~0u;
                lobbyMutex.Unlock(0);
                return remaining;
            }
            if (hostHurryTimer==~0u) hostHurryTimer=now+5;
            if (hostHurryTimer<now && remaining>10)
            {
                if (hostStartSessionTimer==~0u)
                {
                    hostStartSessionTimer=now+10;
                    pcSessionHurryStart=true;
                    LobbyChat::Instance().PublishSessionCountdown(hostStartSessionTimer,false,1);
                }
                lobbyMutex.Unlock(0);
                return hostStartSessionTimer>now?hostStartSessionTimer-now:0;
            }
            lobbyMutex.Unlock(0);
            return remaining;
        }
    }
    else if (hostInactiveTimer!=~0u)
    {
        hostInactiveTimer=hostHurryTimer=hostStartSessionTimer=~0u;
        LobbyChat::Instance().PublishSessionCountdown(~0u,true,0);
    }
    lobbyMutex.Unlock(0);
    return hostInactiveTimer;
}

void LobbyGameSessions::CancelHostCountdown()
{
    if (hostInactiveTimer!=~0u)
    {
        hostInactiveTimer=hostHurryTimer=hostStartSessionTimer=~0u;
        LobbyChat::Instance().PublishSessionCountdown(~0u,true,0);
    }
}

// Whole native7937E0..793848, including original lock/count behavior.
bool LobbyGameSessions::IsMemberMakingChanges(int index)
{
    lobbyMutex.Lock(0);
    LobbyApiUserSetMemberT* member=GetMemberByIndex_HaveMutex(index);
    bool rc=false;
    if(member) rc=TagFieldGetNumber(TagFieldFind(member->strAux,"SCF"),0)!=0;
    lobbyMutex.Unlock(0);
    return rc;
}
