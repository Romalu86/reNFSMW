#include "NetworkCore.hpp"
#include "OnlineMutex.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"
#include <cstring>
#include <windows.h>

#pragma bss_seg(push, ".bss$N02")
THREAD networkThread;
#pragma bss_seg(pop)
extern OnlineMutex networkMutex;
#pragma bss_seg(push, ".bss$X06")
unsigned int networkStartTick;
#pragma bss_seg(pop)
bool THREAD_iscurrent(THREAD*);
extern "C" {
    int NetGameLinkSend(NetGameLinkRefT*,NetGamePacketT*,int);
    int NetGameLinkRecv(NetGameLinkRefT*,NetGamePacketT*,int);
    char* SocketInAddrGetText(unsigned int);
    int DirtyAddrFromHostAddr(DirtyAddrT*,const void*);
}

bool NetworkCore::IsNetworkThread() const
{
    return THREAD_iscurrent(&networkThread);
}

unsigned int NetworkCore::MyIPAddress()
{
    return myIPAddress;
}

char* NetworkCore::MyIPAddressText()
{
    return SocketInAddrGetText(myIPAddress);
}

DirtyAddrT& NetworkCore::MyDirtyAddr()
{
    static DirtyAddrT dirtyAddr;
    DirtyAddrFromHostAddr(&dirtyAddr,&myIPAddress);
    return dirtyAddr;
}


unsigned int NetworkCore::GetTime()
{
    return GetTickCount()-networkStartTick;
}

bool NetworkCore::IsInitialized()
{
    return networkIsInitialized;
}

int NetworkCore::Send(NetGameLinkRefT* pLinkRef,char* data,int num_bytes,bool is_reliable)
{
    NetGamePacketT sGamePacketOutbound;
    sGamePacketOutbound.head.kind=is_reliable?5:6;
    std::memcpy(sGamePacketOutbound.body.data,data,static_cast<unsigned int>(num_bytes));
    sGamePacketOutbound.head.len=static_cast<unsigned short>(num_bytes);
    networkMutex.Lock(0);
    const int rc=NetGameLinkSend(pLinkRef,&sGamePacketOutbound,1);
    networkMutex.Unlock(0);
    return rc;
}

bool NetworkCore::Recv(NetGameLinkRefT* pLinkRef,NetGamePacketT& sGamePacketInbound,bool& reliable)
{
    if(!pLinkRef)return false;
    networkMutex.Lock(0);
    const int rc=NetGameLinkRecv(pLinkRef,&sGamePacketInbound,1);
    networkMutex.Unlock(0);
    if(rc) { reliable=sGamePacketInbound.head.kind==5; return true; }
    return false;
}

#include "LobbyCore.hpp"
#include "../world/OnlineManager.hpp"
#include "../../libs/realcore/6.24.00/include/common/realcore/system.h"

#pragma bss_seg(push, ".bss$N01")
SIGNAL pcNetworkStopEvent;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$N02")
#pragma bss_seg(push, ".bss$X07")
SIGNAL pcNetworkWakeEvent;
#pragma bss_seg(pop)
#pragma bss_seg(pop)
__declspec(align(16)) char pcNetworkThreadStack[0x3800];
#pragma bss_seg(push, ".bss$W71")
int NetworkUseLobbies;
#pragma bss_seg(pop)
static_assert(sizeof(SIGNAL)==8 && sizeof(THREAD)==12,"Native network platform storage");
void TIMER_addtask(void (*)());
extern "C" {
    int NetConnStartup(const char*);
    int NetConnShutdown(unsigned int);
    int NetConnStatus(int,void*,int);
    void NetConnIdle();
}

#pragma bss_seg(push, ".bss$N03")
NetworkCore NetworkCore::mInstance;
#pragma bss_seg(pop)
// Native88D970 constructs the SDK mutex base and clears lockCount+1C.
#pragma bss_seg(push, ".bss$N03")
OnlineMutex networkMutex(0);
#pragma bss_seg(pop)
static_assert(sizeof(OnlineMutex)==32,"Native complete PC OnlineMutex");
#pragma bss_seg(push, ".bss$X05")
unsigned int NetworkCore::myIPAddress;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W58")
int OnlineIsServer;
#pragma bss_seg(pop)
int SkipFEOnlineNumExpectedRemotePlayers=1;
unsigned int SkipFEOnlineHostAddr=0;
unsigned int SkipFEOnlineClientAddr[3]={};

NetworkCore::NetworkCore()
    : networkIsInitialized(false),pcConnectionLost(0),
      pcConnectionActivity(0),pcConnectionFlag(0)
{
}

NetworkCore::~NetworkCore()
{
}

// PC78B260: loss is latched. Preserve the two separate SDK status queries.
int NetworkCore::GetConnectionStatusPC()
{
    if(pcConnectionLost || !NetConnStatus(0x706C7567,0,0)) {
        pcConnectionLost=1;
        return 1;
    }
    if(!NetConnStatus(0x6F6E6C6E,0,0))return 2;
    return pcConnectionFlag!=0;
}

void NetworkCore::SetConnectionFlagPC(unsigned char value)
{
    pcConnectionFlag=value;
}

void NetworkCore::SignalThread()
{
    SIGNAL_set(&pcNetworkWakeEvent);
}

void NetworkCore::NetworkTimerFunc()
{
    SIGNAL_set(&pcNetworkWakeEvent);
}

// PC799EB0: every failure returns immediately without undoing earlier work.
bool NetworkCore::Init()
{
    if(networkIsInitialized!=true) {
        pcConnectionLost=0;
        pcConnectionActivity=0;
        pcConnectionFlag=0;
        NetConnStartup("");
        NetConnIdle();
        if(!SIGNAL_create(&pcNetworkStopEvent))return false;
        if(!SIGNAL_create(&pcNetworkWakeEvent))return false;
        if(!THREAD_create(&networkThread,&NetworkCore::NetworkThreadFunc,this,
                          pcNetworkThreadStack,0x3800,1))return false;
        networkMutex.Create();
        LobbyCore::Instance();
        const unsigned int tick=GetTickCount();
        networkStartTick=tick;
        TIMER_addtask(&NetworkCore::NetworkTimerFunc);
        networkIsInitialized=true;
    }
    return true;
}

// PC797610: deletion resumes from the removed node's predecessor.
void NetworkCore::DoNetworkProcessing()
{
    NetworkCore& networkCore=Instance();
    if(!networkCore.networkIsInitialized)return;
    networkMutex.Lock(0);
    NetConnIdle();
    ProcFuncNode* pfn=networkCore.procFuncList.GetHead();
    while(pfn!=networkCore.procFuncList.EndOfList()) {
        if(pfn->func(pfn->context)<0) {
            ProcFuncNode* previous=static_cast<ProcFuncNode*>(pfn->Prev);
            pfn->Remove();
            ::delete pfn;
            pfn=previous;
        }
        pfn=pfn->GetNext();
    }
    networkMutex.Unlock(0);
    TheOnlineManager.Update(true);
    if(NetworkUseLobbies)LobbyCore::Instance().DoProcessing();
}

int NetworkCore::NetworkThreadFunc(void* param)
{
    (void)param;
    while(!SIGNAL_test(&pcNetworkStopEvent)) {
        SIGNAL_wait(&pcNetworkWakeEvent);
        DoNetworkProcessing();
    }
    return 0;
}

#include "../../bware/inc/bware.hpp"
#include <new>

int NetworkCore::RegisterProcessingFunc(int (*func)(void*),void* context)
{
    if(!func)return -1;
    networkMutex.Lock(0);
    ProcFuncNode* pfn=procFuncList.GetHead();
    void* allocation;
    while(pfn!=procFuncList.EndOfList()) {
        if(pfn->func==func && pfn->context==context) goto registered;
        pfn=pfn->GetNext();
    }
    allocation=PcAllocateWithFlags(sizeof(ProcFuncNode),8);
    if(allocation) {
        pfn=::new (allocation) ProcFuncNode;
        pfn->func=func;
        pfn->context=context;
        procFuncList.AddTail(pfn);
registered:
        networkMutex.Unlock(0);
        return 0;
    }
    networkMutex.Unlock(0);
    return -1;
}

void NetworkCore::UnregisterProcessingFunc(int (*func)(void*),void* context)
{
    networkMutex.Lock(0);
    ProcFuncNode* pfn=procFuncList.GetHead();
    while(pfn!=procFuncList.EndOfList()) {
        if(pfn->func==func && pfn->context==context) {
            pfn->Remove();
            ::delete pfn;
            break;
        }
        pfn=pfn->GetNext();
    }
    networkMutex.Unlock(0);
}

#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
void TIMER_removetask(void (*)());

void NetworkCore::Destroy()
{
    if(networkIsInitialized==true) {
        TIMER_removetask(&NetworkCore::NetworkTimerFunc);
        SIGNAL_set(&pcNetworkStopEvent);
        SIGNAL_set(&pcNetworkWakeEvent);
        THREAD_waitexit(&networkThread,0);
        THREAD_destroy(&networkThread);
        SIGNAL_destroy(&pcNetworkWakeEvent);
        SIGNAL_destroy(&pcNetworkStopEvent);
        LobbyDisconnect();
        ProcFuncNode* node=procFuncList.GetHead();
        while(node!=procFuncList.EndOfList()) {
            procFuncList.RemoveHead();
            if(node) delete node;
            node=procFuncList.GetHead();
        }
        networkMutex.Destroy();
        NetConnShutdown(1);
    }
    networkIsInitialized=false;
    FEDatabase->GetOnlineSettings()->SetState(cOnlineSettings::OLS_NETWORK_UNINITIALIZED);
}

#include "LobbyUsers.hpp"
extern int SkipFE;
extern "C" void* LobbyApiInfoPtr(LobbyApiRefT*,int);
extern "C" void ConnApiOnline(ConnApiRefT*,const char*,const DirtyAddrT*);

LobbyApiUserT* LobbyUsers::GetMyUserRecord() const
{
    if(!LobbyCore::Instance().GetLobbyApiRef())return 0;
    return static_cast<LobbyApiUserT*>(LobbyApiInfoPtr(LobbyCore::Instance().pLobbyRef,0x73656C66));
}

// PC00798BC0..00798C5D. No fallback is added for a missing lobby user record.
void ConnectionCore::MaybeGoOnline()
{
    if (isOnline) return;
    cOnlineSettings* settings=FEDatabase->GetOnlineSettings();
    if (SkipFE)
    {
        DirtyAddrT& address=NetworkCore::MyDirtyAddr();
        ConnApiOnline(connapi,settings->GetLobbyPersona(),&address);
        isOnline=true;
        return;
    }
    LobbyApiUserT* me=LobbyUsers::Instance().GetMyUserRecord();
    ConnApiOnline(connapi,me->name,&me->MachineAddr);
    isOnline=true;
}

extern int FinishGraphicsFrame();
extern unsigned int bGetTicker();
extern float bGetTickerDifference(unsigned int,unsigned int);
// Whole native78B190; links/count are deliberately unused after the null test.
void NetworkCore::Flush(NetGameLinkRefT* const* links,int count )
{
    if(!links) return;
    networkMutex.Lock(0);
    const unsigned int start=bGetTicker();
    int loops=0;
    float elapsed;
    do {
        FinishGraphicsFrame();
        elapsed=bGetTickerDifference(start,bGetTicker())*0.001f;
        if(++loops>1000000) break;
    } while(!(elapsed>1.0f));
    networkMutex.Unlock(0);
}
