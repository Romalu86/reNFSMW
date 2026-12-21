#include "server.hpp"
#include <cstring>
#include "client.hpp"
#include "online.hpp"
#include "../../../bware/inc/bware.hpp"

void Server::SetState(ServerStateEnum new_state)
{
    m_state=new_state;
    if(new_state>SERVERSTATE_INITIAL) {
        SmartBitStream bitstream_data(true);
        AddMessageType(bitstream_data, 12);
        bitstream_data.AddInt(new_state);
        SendMessageToAllClients(12,bitstream_data,true);
    }
}

void Server::SignalStartClockSync()
{
    SetState(SERVERSTATE_NIS);
}

void Server::SignalReady()
{
    SetState(SERVERSTATE_WAITLOADS);
}

void Server::SignalRestart()
{
    SetState(SERVERSTATE_LOADING);
}

void Server::SignalScoreMessage(SmartBitStream& payload_data)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 5);
    bitstream_data.AddRawDataWithoutSize(payload_data.GetBuffer(),payload_data.PcGetInlineByteLength());
    SendMessageToAllClients(5,bitstream_data,false);
}

void Server::SignalDataCRCMessage(SmartBitStream& payload_data)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 13);
    bitstream_data.AddRawDataWithoutSize(payload_data.GetBuffer(),payload_data.PcGetInlineByteLength());
    SendMessageToAllClients(13,bitstream_data,true);
}

void Server::SignalSyncAnimationMessage(SmartBitStream& payload_data)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 6);
    bitstream_data.AddInt(++m_syncAnimationSendId);
    bitstream_data.AddRawDataWithoutSize(payload_data.GetBuffer(),payload_data.PcGetInlineByteLength());
    SendMessageToAllClients(6,bitstream_data,false);
}

const char* Server::DescribeState(int state)
{
    switch(state) {
    case 0:return "INITIAL";
    case 1:return "WELCOME";
    case 2:return "WAITJOINS";
    case 3:return "LOADING";
    case 4:return "NIS";
    case 5:return "WAITLOADS";
    case 6:return "READY";
    case 7:return "RACING";
    default:return "Unknown";
    }
}

ServerStateEnum Server::m_state=SERVERSTATE_INITIAL;
bool Server::m_bForceClientShutdown=false;
unsigned int Server::m_syncAnimationSendId=0;

int Server::m_driverNumber=-1;
int Server::m_ticker=0;
#pragma bss_seg(push, ".bss$NS1")
Timer Server::m_readyStateStartTime;
#pragma bss_seg(pop)





















#include "../ConnectionCore.hpp"
#include "onlineplayermgr.hpp"
#include "../../world/OnlineManager.hpp"
#include <new>

void Server::Init()
{
    OnlinePlayerMgr::Init();
    ConnectionCore::Instance().SetCallback(&ConnectionCoreCB,0);
    m_driverNumber=FindRandomAvailableDriverNumber();
    SetState(SERVERSTATE_WELCOME);
}

#include "../OnlineMutex.hpp"
#ifdef SendMessage
#undef SendMessage
#endif
extern OnlineMutex networkMutex;

void Server::Close()
{
    if(m_state<=SERVERSTATE_INITIAL) return;
    ConnectionCore::Instance().SetRaceCallback(0,networkMutex);
    SendQuitMessage();
    OnlinePlayerMgr::Close();
    m_driverNumber=-1;
    m_syncAnimationSendId=0;
    const int count=ConnectionCore::Instance().GetNumPlayers();
    NetGameLinkRefT** links=static_cast<NetGameLinkRefT**>(::operator new[](count*sizeof(NetGameLinkRefT*)));
    int active=0;
    for(int i=0;i<count;++i) {
        ConnApiClientT* player=ConnectionCore::Instance().GetPlayer(i);
        if(player->GameInfo.eStatus==CONNAPI_STATUS_ACTV) links[active++]=player->pGameLinkRef;
    }
    NetworkCore::Instance().Flush(links,active);
    ::operator delete[](links);
    m_state=SERVERSTATE_INITIAL;
}

extern "C" int NetGameLinkRecv(NetGameLinkRefT*,NetGamePacketT*,int);

__forceinline bool ReceiveRacePacket(NetGameLinkRefT* link,NetGamePacketT& packet,bool& reliable)
{
    if(!link) return false;
    networkMutex.Lock(0);
    const int received=NetGameLinkRecv(link,&packet,1);
    networkMutex.Unlock(0);
    if(!received) return false;
    reliable=packet.head.kind==5;
    return true;
}

void Server::ReadIncomingPackets()
{
    if(m_state<=SERVERSTATE_INITIAL) return;
    ConnectionCore& connection=ConnectionCore::Instance();
    const int count=connection.GetNumPlayers();
    for(int i=0;i<count;++i) {
        ConnApiClientT* player=connection.GetPlayer(i);
        if(player->GameInfo.eStatus!=CONNAPI_STATUS_ACTV) continue;
        for(;;) {
            NetGameLinkRefT* link=player->pGameLinkRef;
            NetGamePacketT packet;
            bool reliable;
            if(!ReceiveRacePacket(link,packet,reliable)) break;
            HandleIncomingPacket(i,reinterpret_cast<char*>(packet.body.data),packet.head.len,reliable);
        }
    }
    Think();
}

void Server::SendMessageToOneClient(int client,unsigned char type ,SmartBitStream& data,bool reliable)
{
    ConnApiClientT* player=ConnectionCore::Instance().GetPlayer(client);
    if(player && player->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
        NetworkCore::Instance().Send(player->pGameLinkRef,data.GetBuffer(),data.GetByteLength(),reliable);
}

void Server::SendMessageToAllClients(unsigned char type,SmartBitStream& data,bool reliable)
{
    static_cast<void>(type);
    for(int i=0;i<3;++i) {
        OnlinePlayer* player=0;
        const int client=OnlinePlayerMgr::m_OnlinePlayer[i].GetClientId();
        if(client!=-1) player=&OnlinePlayerMgr::m_OnlinePlayer[i];
        if(!player) continue;
        ConnApiClientT* connection=ConnectionCore::Instance().GetPlayer(client);
        if(connection && connection->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
            NetworkCore::Instance().Send(connection->pGameLinkRef,data.GetBuffer(),data.PcGetInlineByteLength(),reliable);
    }
}

void Server::SendMessageToAlmostAllClients(int excluded,unsigned char type,SmartBitStream& data,bool reliable)
{
    static_cast<void>(type);
    for(int i=0;i<3;++i) {
        OnlinePlayer* player=0;
        const int client=OnlinePlayerMgr::m_OnlinePlayer[i].GetClientId();
        if(client!=-1) player=&OnlinePlayerMgr::m_OnlinePlayer[i];
        if(!player || client==excluded) continue;
        ConnApiClientT* connection=ConnectionCore::Instance().GetPlayer(client);
        if(connection && connection->GameInfo.eStatus==CONNAPI_STATUS_ACTV) {
            const int bytes=data.PcGetInlineByteLength();
            NetworkCore::Instance().Send(connection->pGameLinkRef,data.GetBuffer(),bytes,reliable);
        }
    }
}

void Server::SignalDriverFinish(SmartBitStream& payload)
{
    bTList<SplitPacketNode> packets;
    Online::SplitPacket(R_BI_DRIVERFINISH,payload,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SendMessageToAllClients(7,packet->data,true);
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}

int Server::FindRandomAvailableDriverNumber()
{
    for(;;) {
        const int driver=static_cast<int>(bRandom(4));
        if(driver==m_driverNumber) continue;
        bool used=false;
        for(int i=0;i<3;++i) {
            OnlinePlayer* player=&OnlinePlayerMgr::m_OnlinePlayer[i];
            if(player->m_clientId!=-1 && player->m_driverNumber==driver) { used=true;break; }
        }
        if(!used) return driver;
    }
}

void Server::DisconnectLaggers()
{
    for(int i=0;i<3;++i) {
        OnlinePlayer* player=OnlinePlayerMgr::GetOnlinePlayer(i);
        if(player && player->m_clientState!=CLIENTSTATE_READY)
            HandleClientDeparture(player->GetClientId(),true);
    }
}

void Server::HandleIncomingPacket(int client,char* packet,int length,bool reliable )
{
    SmartBitStream data(true);
    data.LoadPacket(packet,length);
    const unsigned char type=static_cast<unsigned char>(messageTypeQuantizer.Dequantize(data.GetBits(messageTypeQuantizer.GetNumBits())));
    if(type>=16) return;
    switch(type) {
    case U_BI_CARSPAM: ProcessCarMessage(data,client);break;
    case U_CS_CLOCKSYNC: ProcessClockSyncMessage(data,client);break;
    case U_BI_SCORE: ProcessScoreMessage(data,client);break;
    case R_BI_CARDESCRIPTION: ProcessCarDescriptionMessage(data,client);break;
    case R_CS_CLIENTQUIT: HandleClientDeparture(client,true);break;
    case R_BI_DRIVERFINISH: ProcessDriverFinishMessage(data,client);break;
    case R_CS_CSTATECHANGE: ProcessClientStateChangeMessage(data,client);break;
    case R_BI_DATACRC: ProcessDataCRCMessage(data,client);break;
    case U_BI_STARTRACESYNC: ProcessStartRaceSyncMessage(data,client);break;
    default: break;
    }
}

void Server::SendQuitMessage()
{
    SmartBitStream data(true);
    AddMessageType(data, 9);
    data.AddBool(m_bForceClientShutdown);
    SendMessageToAllClients(9,data,true);
}

void Server::SendClientLeftMessage(int client,int driver,bool disconnected)
{
    SmartBitStream data(true);
    AddMessageType(data, 10);
    data.AddInt(driver);
    data.AddBool(disconnected);
    SendMessageToAlmostAllClients(client,10,data,true);
}

void Server::SendClientLoadMessage(int client,int driver)
{
    TheOnlineManager.SignalRestartLoad(driver);
    SmartBitStream data(true);
    AddMessageType(data, 14);
    data.AddInt(driver);
    SendMessageToAlmostAllClients(client,14,data,true);
}

void Server::HandleClientDeparture(int client,bool disconnected)
{
    OnlinePlayer* player=OnlinePlayerMgr::FindPlayerWithClientId(client);
    if(!player) return;
    const int driver=player->m_driverNumber;
    OnlinePlayerMgr::RemoveOnlinePlayer(client);
    TheOnlineManager.DriverLeft(driver,disconnected);
    SendClientLeftMessage(client,driver,disconnected);
}

void Server::ConnectionCoreCB(ConnApiRefT*,ConnApiCbInfoT* info,void*)
{
    if(info->eType==CONNAPI_CBTYPE_GAMEEVENT && info->eNewStatus==CONNAPI_STATUS_DISC)
        HandleClientDeparture(info->iClientId,false);
}

void Server::ProcessClientStateChangeMessage(SmartBitStream& data,int client)
{
    const int state=data.GetInt();
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client) {
            player=candidate;
            break;
        }
    }
    const int oldState=player->m_clientState;
    player->m_clientState=state;
    if(state==CLIENTSTATE_LOADING) {
        if(oldState!=CLIENTSTATE_DESCRIBED) SendClientLoadMessage(client,player->m_driverNumber);
    } else if(state==CLIENTSTATE_READY) player->m_ticker=static_cast<unsigned int>(data.GetInt());
}

void Server::SendWelcomeMessage(int client)
{
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client) {
            player=candidate;
            break;
        }
    }
    const int driver=player->m_driverNumber;
    SmartBitStream data(true);
    AddMessageType(data, 0);
    data.AddInt(client);
    data.AddInt(driver);
    const int hostDriver=m_driverNumber;
    data.AddInt(hostDriver);
    TheOnlineManager.ExportRaceParams(hostDriver,data);
    ConnApiClientT* recipient=ConnectionCore::Instance().GetPlayer(client);
    if(recipient && recipient->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
        NetworkCore::Instance().Send(recipient->pGameLinkRef,data.GetBuffer(),data.PcGetInlineByteLength(),true);
}

void Server::ProcessClockSyncMessage(SmartBitStream& data,int client)
{
    const unsigned int packedTime=data.GetBits(32);
    float time;
    std::memcpy(&time,&packedTime,sizeof(time));
    const float elapsed=RealTimer.GetSeconds()-time;
    const int latency=static_cast<int>(static_cast<long long>((elapsed*0.5f)*1000.0f+0.5f));
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client) {
            player=candidate;
            break;
        }
    }
    if(time>player->m_lastClockSyncRealTimeReceived) {
        player->m_lastClockSyncRealTimeReceived=time;
        player->m_oneWayLatencyMs=static_cast<unsigned short>(latency);
    }
}

void Server::ProcessScoreMessage(SmartBitStream& data,int client)
{
    TheOnlineManager.SignalScoreMessage(data);
    SendMessageToAlmostAllClients(client,5,data,false);
}

void Server::ProcessDataCRCMessage(SmartBitStream& data,int client)
{
    TheOnlineManager.SignalDataCRCMessage(data);
    SendMessageToAlmostAllClients(client,13,data,true);
}

#include "../LobbyCore.hpp"
extern "C" int LobbyApiInfo(LobbyApiRefT*,int);

void Server::Think()
{
    switch(m_state) {
    case SERVERSTATE_WELCOME:
        for(int client=1;client<ConnectionCore::Instance().GetNumPlayers();++client) {
            ConnApiClientT* connection=ConnectionCore::Instance().GetPlayer(client);
            if(connection->GameInfo.eStatus!=CONNAPI_STATUS_ACTV) continue;
            OnlinePlayer* p_new_player=OnlinePlayerMgr::AddOnlinePlayer(client);
            p_new_player->m_driverNumber=FindRandomAvailableDriverNumber();
            SendWelcomeMessage(client);
            SendCarDescriptionMessage(client,m_driverNumber);
            for(int i=0;i<3;++i) {
                OnlinePlayer* described=OnlinePlayerMgr::GetOnlinePlayer(i);
                if(described && described->m_clientState>=CLIENTSTATE_DESCRIBED)
                    SendCarDescriptionMessage(client,described->m_driverNumber);
            }
        }
        SetState(SERVERSTATE_WAITJOINS);
        break;
    case SERVERSTATE_WAITJOINS: {
        int description_count=0;
        for(int i=0;i<3;++i) {
            OnlinePlayer* player=OnlinePlayerMgr::GetOnlinePlayer(i);
            if(player && player->m_clientState>=CLIENTSTATE_DESCRIBED) ++description_count;
        }
        if(description_count==ConnectionCore::Instance().numConnectedPlayers) {
            if(description_count>0) {
                TheOnlineManager.SignalLoad();
                SetState(SERVERSTATE_LOADING);
            } else m_state=SERVERSTATE_INITIAL;
        }
        break;
    }
    case SERVERSTATE_WAITLOADS: {
        int ready_count=0;
        for(int i=0;i<3;++i) {
            OnlinePlayer* player=OnlinePlayerMgr::GetOnlinePlayer(i);
            if(player && player->m_clientState==CLIENTSTATE_READY) ++ready_count;
        }
        if(ready_count!=OnlinePlayerMgr::m_numPlayers) break;
        m_readyStateStartTime=RealTimer;
        m_ticker=static_cast<int>(bGetTicker());
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),0x7374696D))+2u;
        TheOnlineManager.SetStartRaceTime(bGetTicker(),2.0f,0.0f,seconds);
        SetState(SERVERSTATE_READY);
        break;
    }
    case SERVERSTATE_READY:
        if(TheOnlineManager.GetStartRaceTime(bGetTicker())<=0.0f) SetState(SERVERSTATE_RACING);
        break;
    default: break;
    }
}

void Server::ProcessCarDescriptionMessage(SmartBitStream& data,int client)
{
    static bTList<SplitPacketNode>* partial[4]={};
    static bool first=true;
    if(first==true) {
        first=false;
        for(int i=0;i<4;++i) partial[i]=0;
    }
    if(!partial[client]) {
        void* memory=::operator new[](sizeof(bTList<SplitPacketNode>));
        partial[client]=memory?::new(memory) bTList<SplitPacketNode>:0;
    }
    if(Online::ReceiveChunk(data,*partial[client])!=true) return;
    SmartBitStream joined;
    Online::JoinPackets(joined,*partial[client]);
    const int driver=joined.GetInt();
    TheOnlineManager.ImportDriverInfo(driver,joined);
    delete partial[client];
    partial[client]=0;
    bTList<SplitPacketNode> packets;
    joined.Rewind();
    Online::SplitPacket(R_BI_CARDESCRIPTION,joined,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SendMessageToAlmostAllClients(client,1,packet->data,true);
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}

void Server::ProcessDriverFinishMessage(SmartBitStream& data,int client)
{
    static bTList<SplitPacketNode>* partial[4]={};
    static bool first=true;
    if(first==true) {
        first=false;
        for(int i=0;i<4;++i) partial[i]=0;
    }
    if(!partial[client]) {
        void* memory=::operator new[](sizeof(bTList<SplitPacketNode>));
        partial[client]=memory?::new(memory) bTList<SplitPacketNode>:0;
    }
    if(Online::ReceiveChunk(data,*partial[client])!=true) return;
    SmartBitStream joined(true);
    Online::JoinPackets(joined,*partial[client]);
    TheOnlineManager.SignalDriverFinish(joined);
    delete partial[client];
    partial[client]=0;
    bTList<SplitPacketNode> packets;
    joined.Rewind();
    Online::SplitPacket(R_BI_DRIVERFINISH,joined,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SendMessageToAlmostAllClients(client,7,packet->data,true);
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}

#include "../../world/World.hpp"
extern IntQuantizer onlinePositionPriorityQuantizer;

void Server::ProcessCarMessage(SmartBitStream& data,int client)
{
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client) {
            player=candidate;
            break;
        }
    }
    if(m_state<SERVERSTATE_READY || TheOnlineManager.GetState()!=OLS_RACING || !player) return;
    data.GetQuantizedInt(Online::m_driverNumberQuantizer);
    const unsigned int mask=static_cast<unsigned int>(data.GetQuantizedInt(onlinePositionPriorityQuantizer));
    const int driver=player->m_driverNumber;
    OnlineRacer* sender=TheOnlineManager.GetOnlineRacer(driver);
    if(!sender || !sender->IsConnected()) return;
    TheOnlineManager.ImportPositionData(driver,data,static_cast<ePosDataPriorityMask>(mask));
    for(int i=0;i<3;++i) {
        OnlinePlayer* destination=&OnlinePlayerMgr::m_OnlinePlayer[i];
        if(destination->m_clientId==-1 || destination->m_clientId==client || destination->m_clientState<CLIENTSTATE_NIS) continue;
        OnlineRacer* receiver=TheOnlineManager.GetOnlineRacer(destination->m_driverNumber);
        if(receiver) SendMessageToOneClient(destination->m_clientId,2,data,false);
    }
    SendCarSpamClockSyncMessage(client,mask);
}

static inline void AddPositionField(SmartBitStream& data,int value,const IntQuantizer& quantizer)
{
    const int minimum=quantizer.GetMinValue();
    if(value<minimum) value=minimum;
    if(value>quantizer.GetMaxValue()) value=quantizer.GetMaxValue();
    data.AddBits(static_cast<unsigned int>(value)-static_cast<unsigned int>(minimum),quantizer.GetNumBits());
}

void Server::SendCarSpamClockSyncMessage(int client,unsigned int mask)
{
    if(!pCurrentWorld || !TheOnlineManager.pRacers[m_driverNumber]) return;
    SmartBitStream data(true);
    AddMessageType(data, 4);
    data.AddInt(TheOnlineManager.GetMasterTime());
    const int driver=m_driverNumber;
    AddPositionField(data,driver,Online::m_driverNumberQuantizer);
    AddPositionField(data,mask&15,onlinePositionPriorityQuantizer);
    TheOnlineManager.ExportPositionData(driver,data,static_cast<ePosDataPriorityMask>(mask));
    SendMessageToOneClient(client,4,data,false);
}

void Server::ProcessStartRaceSyncMessage(SmartBitStream& data,int client)
{
    const unsigned int tick=static_cast<unsigned int>(data.GetInt());
    for(int i=0;i<3;++i) {
        if(OnlinePlayerMgr::m_OnlinePlayer[i].m_clientId==client) break;
    }
    if(m_state!=SERVERSTATE_READY) return;
    SmartBitStream reply(true);
    AddMessageType(reply, 15);
    reply.AddInt(tick);
    const float startTime=TheOnlineManager.GetStartRaceTime(bGetTicker());
    unsigned int packed;
    std::memcpy(&packed,&startTime,sizeof(packed));
    reply.AddBits(packed,32);
    reply.AddInt(TheOnlineManager.mSunPhaseTime);
    ConnApiClientT* player=ConnectionCore::Instance().GetPlayer(client);
    if(player && player->GameInfo.eStatus==CONNAPI_STATUS_ACTV) {
        const int length=reply.PcGetInlineByteLength();
        NetworkCore::Instance().Send(player->pGameLinkRef,reply.GetBuffer(),length,false);
    }
}
