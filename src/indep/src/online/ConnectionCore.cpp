extern "C" void ConnApiRemoveClient(struct ConnApiRefT*,const char*,int);
#include "../frontend/database/FEDatabase.hpp"
#include "../frontend/database/OnlineDB.hpp"
#include "ConnectionCore.hpp"
#include "LobbyUsers.hpp"
#include "LobbyCore.hpp"
extern "C" void* LobbyApiInfoPtr(LobbyApiRefT*,int);
#include "LobbyGameSessions.hpp"
#include "LobbyGames.hpp"
extern "C" void ConnApiAddClient(ConnApiRefT*,const ConnApiUserInfoT*);
#include "OnlineMutex.hpp"
#include "../../bware/inc/bware.hpp"
extern OnlineMutex networkMutex;
extern "C" {
    const ConnApiClientListT* ConnApiGetClientList(ConnApiRefT*);
    void ConnApiDisconnect(ConnApiRefT*);
    void ConnApiDestroy(ConnApiRefT*);
    void NetConnIdle();
    ConnApiRefT* ConnApiCreate(const char*,int,int,
        void (*)(ConnApiRefT*,ConnApiCbInfoT*,void*),void*);
    int ConnApiControl(ConnApiRefT*,int,int,int,void*);
    void ConnApiOnline(ConnApiRefT*,const char*,const DirtyAddrT*);
    void ConnApiHost(ConnApiRefT*,const ConnApiUserInfoT*,int,int);
    void ConnApiConnect(ConnApiRefT*,const ConnApiUserInfoT*,int,int);
    int ConnApiStatus2(ConnApiRefT*,int,void*,int);
    int TagFieldSetString(char*,int,const char*,const char*);
}
extern int SkipFE;
int extendedConnectionTimeout=0;
extern OnlineMutex lobbyMutex;

// PC0079F590..0079F686. The SDK mutex owns the native recursive lock and count.
void ConnectionCore::Init(int maxNumPlayers,
    void (*cbfunc)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context)
{
    char sessionname[64];
    networkMutex.Lock(0);
    if (!connapi)
    {
        bSPrintf(sessionname,"%s-%s-%s","nfs","pc","2006");
        connapiCallback=cbfunc;
        callbackContext=context;
        numConnectedPlayers=0;
        isOnline=false;
        connapi=ConnApiCreate(sessionname,0xE4A,maxNumPlayers,&ConnApiCallback,0);
        ConnApiControl(connapi,0x74797065,1,0,0);
        if (extendedConnectionTimeout)
            ConnApiControl(connapi,0x74696D65,3600000,0,0);
        ConnApiControl(connapi,0x6D776964,243,0,0);
        ConnApiControl(connapi,0x6D6F7574,16,0,0);
    }
    networkMutex.Unlock(0);
}

// PC0079A220..0079A344. connectionType is not read by the retail PC body.
void ConnectionCore::HostSession(int sessionID,int)
{
    ConnApiUserInfoT myUserInfo;
    networkMutex.Lock(0);
    MaybeGoOnline();
    if (SkipFE)
    {
        myUserInfo.uAddr=NetworkCore::MyIPAddress();
        myUserInfo.uLocalAddr=myUserInfo.uAddr;
        myUserInfo.DirtyAddr=NetworkCore::MyDirtyAddr();
        bStrCpy(myUserInfo.strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona());
    }
    else
        BuildUserInfo(myUserInfo,*LobbyUsers::Instance().GetMyUserRecord());
    ConnApiControl(connapi,0x74797065,1,0,0);
    ConnApiHost(connapi,&myUserInfo,1,sessionID);
    networkMutex.Unlock(0);
}

// PC0079A350..0079A499. Untouched SDK record bytes remain uninitialized.
void ConnectionCore::JoinSession(ConnApiUserInfoT& hostInfo,int sessionID,int)
{
    ConnApiUserInfoT userInfo[2];
    networkMutex.Lock(0);
    MaybeGoOnline();
    userInfo[0]=hostInfo;
    if (SkipFE)
    {
        userInfo[1].uAddr=NetworkCore::MyIPAddress();
        userInfo[1].uLocalAddr=userInfo[1].uAddr;
        userInfo[1].DirtyAddr=NetworkCore::MyDirtyAddr();
        bStrCpy(userInfo[1].strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona());
    }
    else
        BuildUserInfo(userInfo[1],*LobbyUsers::Instance().GetMyUserRecord());
    ConnApiControl(connapi,0x74797065,1,0,0);
    ConnApiConnect(connapi,userInfo,2,sessionID);
    networkMutex.Unlock(0);
}

// PC0079A4A0..0079A5B6. This overload always takes the lobby user records.
void ConnectionCore::JoinSession(LobbyApiUserT& hostInfo,int sessionID,int)
{
    ConnApiUserInfoT userInfo[2];
    networkMutex.Lock(0);
    MaybeGoOnline();
    BuildUserInfo(userInfo[0],hostInfo);
    BuildUserInfo(userInfo[1],*LobbyUsers::Instance().GetMyUserRecord());
    ConnApiControl(connapi,0x74797065,1,0,0);
    ConnApiConnect(connapi,userInfo,2,sessionID);
    networkMutex.Unlock(0);
}

// PC0079A5C0..0079A6D0. strSess and connectionType are unused on PC.
void ConnectionCore::JoinSession(LobbyApiPlayerT& hostInfo,int sessionID,void*,int)
{
    ConnApiUserInfoT userInfo[2];
    networkMutex.Lock(0);
    MaybeGoOnline();
    BuildUserInfo(userInfo[0],hostInfo);
    BuildUserInfo(userInfo[1],*LobbyUsers::Instance().GetMyUserRecord());
    ConnApiControl(connapi,0x74797065,1,0,0);
    ConnApiConnect(connapi,userInfo,2,sessionID);
    networkMutex.Unlock(0);
}

// PC0079E100..0079E15D. The same cleanup is reached by static destruction.
void ConnectionCore::Reset()
{
    networkMutex.Lock(0);
    if (connapi)
    {
        LobbyUsers::Instance().UpdateSessionConnectionStatus();
        ConnApiDestroy(connapi);
    }
    connapi=0;
    connapiCallback=0;
    callbackContext=0;
    numConnectedPlayers=0;
    isOnline=false;
    networkMutex.Unlock(0);
}

// Native forwarding entry0079F040 and static cleanup0088F110 share Reset.
// This forwarding/destruction mapping receives no additional source credit.
ConnectionCore::~ConnectionCore()
{
    Reset();
}

// PC0079E160..0079E227. Removing self or the host resets the whole session.
void ConnectionCore::RemovePlayer(const char* playerName)
{
    if (!connapi) return;
    networkMutex.Lock(0);
    const ConnApiClientListT* clientList=ConnApiGetClientList(connapi);
    if (!clientList)
    {
        networkMutex.Unlock(0);
        return;
    }
    if (!bStrCmp(playerName,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))
        ResetSession_HaveMutex();
    else if (!bStrCmp(playerName,clientList->Clients[0].UserInfo.strName))
        ResetSession_HaveMutex();
    else
    {
        ConnApiRemoveClient(connapi,playerName,0);
        LobbyUsers::Instance().UpdateSessionConnectionStatus();
        UpdateNumConnectedPlayers();
    }
    networkMutex.Unlock(0);
}

// PC007989E0..00798BB4. Removal re-fetches the SDK list and retries its index.
void ConnectionCore::UpdatePlayers(const LobbyApiPlayT& game)
{
    networkMutex.Lock(0);
    const ConnApiClientListT* clientList=ConnApiGetClientList(connapi);
    if (clientList)
    {
        if (game.iIdent<0 || game.iCount==0)
        {
            ResetSession_HaveMutex();
        }
        else
        {
            bool madeChanges=false;
            for (int i=0;i<clientList->iNumClients;++i)
            {
                bool playerInGame=false;
                const ConnApiUserInfoT& userInfo=clientList->Clients[i].UserInfo;
                for (int j=0;j<game.iCount;++j)
                {
                    if (!bStrCmp(userInfo.strName,game.aOpponents[j].strPers))
                    {
                        playerInGame=true;
                        break;
                    }
                }
                if (!playerInGame)
                {
                    madeChanges=true;
                    ConnApiRemoveClient(connapi,0,i);
                    NetConnIdle();
                    --i;
                    clientList=ConnApiGetClientList(connapi);
                    LobbyUsers::Instance().UpdateSessionConnectionStatus();
                }
            }
            for (int i=0;i<game.iCount;++i)
            {
                bool playerIsNew=true;
                const LobbyApiPlayerT& opponent=game.aOpponents[i];
                for (int j=0;j<clientList->iNumClients;++j)
                {
                    if (!bStrCmp(clientList->Clients[j].UserInfo.strName,opponent.strPers))
                    {
                        playerIsNew=false;
                        break;
                    }
                }
                if (playerIsNew)
                {
                    madeChanges=true;
                    AddPlayer_HaveMutex(opponent);
                }
            }
            if (madeChanges) UpdateNumConnectedPlayers();
        }
    }
    networkMutex.Unlock(0);
}

// PC0079F0E0..0079F240. Separate native buffers and stored callback context.
void ConnectionCore::ConnApiCallback(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void*)
{
    ConnApiGetClientList(connapi);
    ConnectionCore& conncore=Instance();
    if (cbinfo->eType==CONNAPI_CBTYPE_GAMEEVENT)
    {
        conncore.UpdateNumConnectedPlayers();
        LobbyUsers::Instance().UpdateSessionConnectionStatus();
    }
    if (cbinfo->eType==CONNAPI_CBTYPE_SESSEVENT && cbinfo->eNewStatus==CONNAPI_STATUS_ACTV)
    {
        char strSess[128]={};
        ConnApiStatus2(conncore.connapi,0x73657373,strSess,128);
        char platformParameters[16]={};
        ConnApiStatus2(conncore.connapi,0x6E6F6E63,platformParameters,16);
        char buf[256]={};
        TagFieldSetString(buf,256,"SESS",strSess);
        TagFieldSetString(buf,256,"PLATPARAMS",platformParameters);
        lobbyMutex.Lock(0);
        LobbyCore::Instance().QueueCommand(0x67736574,buf,&LobbyCore::DefaultCB,
            0,0,0,false);
        lobbyMutex.Unlock(0);
        LobbyGameSessions::Instance().SettingsHaveChanged();
    }
    if (conncore.connapiCallback)
        conncore.connapiCallback(connapi,cbinfo,conncore.callbackContext);
}


ConnectionCore::ConnectionCore()
{
    connapi=0;
    connapiCallback=0;
    callbackContext=0;
    numConnectedPlayers=0;
    isOnline=false;
}


void ConnectionCore::SetCallback(void (*cbfunc)(ConnApiRefT*,ConnApiCbInfoT*,void*),void* context)
{
    bool mutexLocked=false;
    if (connapi) {
        networkMutex.Lock(0);
        mutexLocked=true;
    }
    connapiCallback=cbfunc;
    callbackContext=context;
    if (mutexLocked==true)networkMutex.Unlock(0);
}


int ConnectionCore::GetNumPlayers()
{
    if(!connapi)return 0;
    networkMutex.Lock(0);
    const ConnApiClientListT* list=ConnApiGetClientList(connapi);
    if(!list) { networkMutex.Unlock(0); return 0; }
    const int count=list->iNumClients;
    networkMutex.Unlock(0);
    return count;
}


int ConnectionCore::GetNumConnectedPlayers()
{
    return numConnectedPlayers;
}


ConnApiClientT* ConnectionCore::GetPlayer(int index)
{
    if(!connapi)return 0;
    networkMutex.Lock(0);
    const ConnApiClientListT* list=ConnApiGetClientList(connapi);
    if(!list || !list->iNumClients || index>list->iNumClients) {
        networkMutex.Unlock(0);
        return 0;
    }
    networkMutex.Unlock(0);
    return const_cast<ConnApiClientT*>(&list->Clients[index]);
}


void ConnectionCore::BuildUserInfo(ConnApiUserInfoT& info,const LobbyApiUserT& user)
{
    info.uAddr=user.addr;
    info.uLocalAddr=user.uLocalAddr;
    info.DirtyAddr=user.MachineAddr;
    bStrCpy(info.strName,user.name);
}


void ConnectionCore::BuildUserInfo(ConnApiUserInfoT& info,const LobbyApiPlayerT& player)
{
    info.uAddr=player.uAddr;
    info.uLocalAddr=player.uLocalAddr;
    bStrCpy(info.DirtyAddr.strMachineAddr,player.strMachineAddr);
    bStrCpy(info.strName,player.strPers);
}


void ConnectionCore::UpdateNumConnectedPlayers()
{
    numConnectedPlayers=0;
    NetConnIdle();
    const ConnApiClientListT* list=ConnApiGetClientList(connapi);
    if(list)for(int i=0;i<list->iNumClients;++i)
        if(list->Clients[i].GameInfo.eStatus==CONNAPI_STATUS_ACTV)++numConnectedPlayers;
}


bool ConnectionCore::IsSessionStarted()
{
    if (connapi && ConnApiGetClientList(connapi)->iNumClients>0) return true;
    return false;
}


__declspec(noinline) void ConnectionCore::ResetSession_HaveMutex()
{
    if(connapi) {
        const ConnApiClientListT* list=ConnApiGetClientList(connapi);
        if(list && list->iNumClients) {
            ConnApiDisconnect(connapi);
            numConnectedPlayers=0;
        }
    }
}


void ConnectionCore::AddPlayer(ConnApiUserInfoT& info)
{
    networkMutex.Lock(0);
    if(bStrCmp(info.strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))ConnApiAddClient(connapi,&info);
    networkMutex.Unlock(0);
}


void ConnectionCore::AddPlayer_HaveMutex(const LobbyApiPlayerT& player)
{
    ConnApiUserInfoT info;
    BuildUserInfo(info,player);
    if(bStrCmp(info.strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))ConnApiAddClient(connapi,&info);
}


ConnApiClientT* ConnectionCore::GetPlayer(const char* name)
{
    networkMutex.Lock(0);
    const ConnApiClientListT* list=ConnApiGetClientList(connapi);
    if(!list || !list->iNumClients) {
        networkMutex.Unlock(0);
        return 0;
    }
    ConnApiClientT* result=0;
    const char* playerName=name?name:FEDatabase->GetOnlineSettings()->GetLobbyPersona();
    for(int i=0;i<list->iNumClients;++i) {
        if(!bStrCmp(list->Clients[i].UserInfo.strName,playerName)) {
            result=const_cast<ConnApiClientT*>(&list->Clients[i]);
            break;
        }
    }
    networkMutex.Unlock(0);
    return result;
}


void ConnectionCore::AddPlayer(LobbyApiUserT& user)
{
    networkMutex.Lock(0);
    ConnApiUserInfoT info;
    BuildUserInfo(info,user);
    if(bStrCmp(info.strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona()))ConnApiAddClient(connapi,&info);
    networkMutex.Unlock(0);
}


void ConnectionCore::AddPlayer(LobbyApiPlayerT& player)
{
    networkMutex.Lock(0);
    AddPlayer_HaveMutex(player);
    networkMutex.Unlock(0);
}


void ConnectionCore::LeaveSession()
{
    if(connapi && ConnApiGetClientList(connapi)->iNumClients>0) {
        networkMutex.Lock(0);
        if (connapi) {
            const ConnApiClientListT* list=ConnApiGetClientList(connapi);
            if(list && list->iNumClients) {
                ConnApiDisconnect(connapi);
                numConnectedPlayers=0;
            }
        }
        networkMutex.Unlock(0);
    }
}


void ConnectionCore::RemovePlayer(int index)
{
    if(!connapi)return;
    networkMutex.Lock(0);
    const ConnApiClientListT* list=ConnApiGetClientList(connapi);
    if(!list) { networkMutex.Unlock(0); return; }
    if(index==0) {
        ResetSession_HaveMutex();
    } else if(!bStrCmp(list->Clients[index].UserInfo.strName,FEDatabase->GetOnlineSettings()->GetLobbyPersona())) {
        ResetSession_HaveMutex();
    } else {
        ConnApiRemoveClient(connapi,0,index);
        UpdateNumConnectedPlayers();
    }
    networkMutex.Unlock(0);
}


ConnectionCore& ConnectionCore::Instance()
{
    static ConnectionCore theConnectionCore;
    return theConnectionCore;
}

#include "ingame/server.hpp"
#include "ingame/online.hpp"
#include "../world/OnlineManager.hpp"
#include <cstring>

extern "C" int NetGameLinkSend(NetGameLinkRefT*,NetGamePacketT*,int);

__forceinline void SendReliableFragment(NetGameLinkRefT* link,char* buffer,int bytes)
{
    NetGamePacketT message;
    message.head.kind=5;
    std::memcpy(message.body.data,buffer,static_cast<unsigned int>(bytes));
    message.head.len=static_cast<unsigned short>(bytes);
    networkMutex.Lock(0);
    NetGameLinkSend(link,&message,1);
    networkMutex.Unlock(0);
}

void Server::SendCarDescriptionMessage(int client,int driver)
{
    SmartBitStream data(true);
    data.AddInt(driver);
    TheOnlineManager.ExportDriverInfo(driver,data);
    bTList<SplitPacketNode> packets;
    Online::SplitPacket(R_BI_CARDESCRIPTION,data,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SmartBitStream& fragment=packet->data;
        ConnApiClientT* recipient=ConnectionCore::Instance().GetPlayer(client);
        if(recipient && recipient->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
            SendReliableFragment(recipient->pGameLinkRef,fragment.GetBuffer(),fragment.PcGetInlineByteLength());
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}
