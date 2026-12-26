#include "../../Identifiers/Network.hpp"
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

#include "../OnlineMutex.hpp"
#ifdef SendMessage
#undef SendMessage
#endif
extern OnlineMutex networkMutex;

void Server::Init()
{
    OnlinePlayerMgr::Init();
    ConnectionCore::Instance().SetRaceCallback(&ConnectionCoreCB,networkMutex);
    m_driverNumber=FindRandomAvailableDriverNumber();
    SetState(SERVERSTATE_WELCOME);
}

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

extern "C" int NetGameLinkRecv(NetGameLinkRefT* link,NetGamePacketT* packets,int capacity);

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
            NetGameLinkRefT* gameLink=player->pGameLinkRef;
            NetGamePacketT packet;
            bool reliable;
            if(!ReceiveRacePacket(gameLink,packet,reliable)) break;
            HandleIncomingPacket(i,reinterpret_cast<char*>(packet.body.data),packet.head.len,reliable);
        }
    }
    Think();
}

void Server::SendMessageToOneClient(int client_id,unsigned char msg_type ,SmartBitStream& bitstream_data,bool is_reliable)
{
    ConnApiClientT* player=ConnectionCore::Instance().GetPlayer(client_id);
    if(player && player->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
        NetworkCore::Instance().Send(player->pGameLinkRef,bitstream_data.GetBuffer(),bitstream_data.GetByteLength(),is_reliable);
}

void Server::SendMessageToAllClients(unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable)
{
    static_cast<void>(msg_type);
    for(int i=0;i<3;++i) {
        OnlinePlayer* player=0;
        const int client=OnlinePlayerMgr::m_OnlinePlayer[i].GetClientId();
        if(client!=-1) player=&OnlinePlayerMgr::m_OnlinePlayer[i];
        if(!player) continue;
        ConnApiClientT* connection=ConnectionCore::Instance().GetPlayer(client);
        if(connection && connection->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
            NetworkCore::Instance().Send(connection->pGameLinkRef,bitstream_data.GetBuffer(),bitstream_data.PcGetInlineByteLength(),is_reliable);
    }
}

void Server::SendMessageToAlmostAllClients(int exclude_client_id,unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable)
{
    static_cast<void>(msg_type);
    for(int i=0;i<3;++i) {
        OnlinePlayer* player=0;
        const int client=OnlinePlayerMgr::m_OnlinePlayer[i].GetClientId();
        if(client!=-1) player=&OnlinePlayerMgr::m_OnlinePlayer[i];
        if(!player || client==exclude_client_id) continue;
        ConnApiClientT* connection=ConnectionCore::Instance().GetPlayer(client);
        if(connection && connection->GameInfo.eStatus==CONNAPI_STATUS_ACTV) {
            const int bytes=bitstream_data.PcGetInlineByteLength();
            NetworkCore::Instance().Send(connection->pGameLinkRef,bitstream_data.GetBuffer(),bytes,is_reliable);
        }
    }
}

void Server::SignalDriverFinish(SmartBitStream& payload_data)
{
    bTList<SplitPacketNode> splitPackets;
    Online::SplitPacket(R_BI_DRIVERFINISH,payload_data,splitPackets);
    SplitPacketNode* packet=splitPackets.GetHead();
    while(packet!=splitPackets.EndOfList()) {
        SendMessageToAllClients(7,packet->data,true);
        splitPackets.RemoveHead();
        if(packet) delete packet;
        packet=splitPackets.GetHead();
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

void Server::HandleIncomingPacket(int client_id,char* raw_data,int num_bytes,bool is_reliable )
{
    SmartBitStream bitstream_data(true);
    bitstream_data.LoadPacket(raw_data,num_bytes);
    const unsigned char message_type=static_cast<unsigned char>(messageTypeQuantizer.Dequantize(bitstream_data.GetBits(messageTypeQuantizer.GetNumBits())));
    if(message_type>=16) return;
    switch(message_type) {
    case U_BI_CARSPAM: ProcessCarMessage(bitstream_data,client_id);break;
    case U_CS_CLOCKSYNC: ProcessClockSyncMessage(bitstream_data,client_id);break;
    case U_BI_SCORE: ProcessScoreMessage(bitstream_data,client_id);break;
    case R_BI_CARDESCRIPTION: ProcessCarDescriptionMessage(bitstream_data,client_id);break;
    case R_CS_CLIENTQUIT: HandleClientDeparture(client_id,true);break;
    case R_BI_DRIVERFINISH: ProcessDriverFinishMessage(bitstream_data,client_id);break;
    case R_CS_CSTATECHANGE: ProcessClientStateChangeMessage(bitstream_data,client_id);break;
    case R_BI_DATACRC: ProcessDataCRCMessage(bitstream_data,client_id);break;
    case U_BI_STARTRACESYNC: ProcessStartRaceSyncMessage(bitstream_data,client_id);break;
    default: break;
    }
}

void Server::SendQuitMessage()
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 9);
    bitstream_data.AddBool(m_bForceClientShutdown);
    SendMessageToAllClients(9,bitstream_data,true);
}

void Server::SendClientLeftMessage(int leaving_client_id,int driver_number,bool he_quit)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 10);
    bitstream_data.AddInt(driver_number);
    bitstream_data.AddBool(he_quit);
    SendMessageToAlmostAllClients(leaving_client_id,10,bitstream_data,true);
}

void Server::SendClientLoadMessage(int client_id,int driver_num)
{
    TheOnlineManager.SignalRestartLoad(driver_num);
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 14);
    bitstream_data.AddInt(driver_num);
    SendMessageToAlmostAllClients(client_id,14,bitstream_data,true);
}

void Server::HandleClientDeparture(int client_id,bool he_quit)
{
    OnlinePlayer* player=OnlinePlayerMgr::FindPlayerWithClientId(client_id);
    if(!player) return;
    const int driver=player->m_driverNumber;
    OnlinePlayerMgr::RemoveOnlinePlayer(client_id);
    TheOnlineManager.DriverLeft(driver,he_quit);
    SendClientLeftMessage(client_id,driver,he_quit);
}

void Server::ConnectionCoreCB(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void* context)
{
    if(cbinfo->eType==CONNAPI_CBTYPE_GAMEEVENT && cbinfo->eNewStatus==CONNAPI_STATUS_DISC)
        HandleClientDeparture(cbinfo->iClientId,false);
}

void Server::ProcessClientStateChangeMessage(SmartBitStream& bitstream_data,int client_id)
{
    const int state=bitstream_data.GetInt();
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client_id) {
            player=candidate;
            break;
        }
    }
    const int oldState=player->m_clientState;
    player->m_clientState=state;
    if(state==CLIENTSTATE_LOADING) {
        if(oldState!=CLIENTSTATE_DESCRIBED) SendClientLoadMessage(client_id,player->m_driverNumber);
    } else if(state==CLIENTSTATE_READY) player->m_ticker=static_cast<unsigned int>(bitstream_data.GetInt());
}

void Server::SendWelcomeMessage(int client_id)
{
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client_id) {
            player=candidate;
            break;
        }
    }
    const int driver=player->m_driverNumber;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 0);
    bitstream_data.AddInt(client_id);
    bitstream_data.AddInt(driver);
    const int hostDriver=m_driverNumber;
    bitstream_data.AddInt(hostDriver);
    TheOnlineManager.ExportRaceParams(hostDriver,bitstream_data);
    ConnApiClientT* recipient=ConnectionCore::Instance().GetPlayer(client_id);
    if(recipient && recipient->GameInfo.eStatus==CONNAPI_STATUS_ACTV)
        NetworkCore::Instance().Send(recipient->pGameLinkRef,bitstream_data.GetBuffer(),bitstream_data.PcGetInlineByteLength(),true);
}

void Server::ProcessClockSyncMessage(SmartBitStream& bitstream_data,int client_id)
{
    const unsigned int packedTime=bitstream_data.GetBits(32);
    float time;
    std::memcpy(&time,&packedTime,sizeof(time));
    const float elapsed=RealTimer.GetSeconds()-time;
    const int latency=static_cast<int>(static_cast<long long>((elapsed*0.5f)*1000.0f+0.5f));
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client_id) {
            player=candidate;
            break;
        }
    }
    if(time>player->m_lastClockSyncRealTimeReceived) {
        player->m_lastClockSyncRealTimeReceived=time;
        player->m_oneWayLatencyMs=static_cast<unsigned short>(latency);
    }
}

void Server::ProcessScoreMessage(SmartBitStream& bitstream_data,int client_id)
{
    TheOnlineManager.SignalScoreMessage(bitstream_data);
    SendMessageToAlmostAllClients(client_id,5,bitstream_data,false);
}

void Server::ProcessDataCRCMessage(SmartBitStream& bitstream_data,int client_id)
{
    TheOnlineManager.SignalDataCRCMessage(bitstream_data);
    SendMessageToAlmostAllClients(client_id,13,bitstream_data,true);
}

#include "../LobbyCore.hpp"
extern "C" int LobbyApiInfo(LobbyApiRefT* lobby,int kind);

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
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),NET_TAG_SERVER_TIME))+2u;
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

void Server::ProcessCarDescriptionMessage(SmartBitStream& bitstream_data,int client_id)
{
    static bTList<SplitPacketNode>* partial[4]={};
    static bool first=true;
    if(first==true) {
        first=false;
        for(int i=0;i<4;++i) partial[i]=0;
    }
    if(!partial[client_id]) {
        partial[client_id]=new(__FILE__,__LINE__) bTList<SplitPacketNode>;
    }
    if(Online::ReceiveChunk(bitstream_data,*partial[client_id])!=true) return;
    SmartBitStream reassembledData(true);
    Online::JoinPackets(reassembledData,*partial[client_id]);
    const int driver=reassembledData.GetInt();
    for(int slot=0;slot<3;++slot)
        if(OnlinePlayerMgr::m_OnlinePlayer[slot].m_clientId==client_id) break;
    TheOnlineManager.ImportDriverInfo(driver,reassembledData);
    delete partial[client_id];
    partial[client_id]=0;
    bTList<SplitPacketNode> packetsToSend;
    reassembledData.Rewind();
    Online::SplitPacket(R_BI_CARDESCRIPTION,reassembledData,packetsToSend);
    SplitPacketNode* node=packetsToSend.GetHead();
    while(node!=packetsToSend.EndOfList()) {
        SendMessageToAlmostAllClients(client_id,1,node->data,true);
        packetsToSend.RemoveHead();
        if(node) delete node;
        node=packetsToSend.GetHead();
    }
}

void Server::ProcessDriverFinishMessage(SmartBitStream& bitstream_data,int client_id)
{
    static bTList<SplitPacketNode>* partial[4]={};
    static bool first=true;
    if(first==true) {
        first=false;
        for(int i=0;i<4;++i) partial[i]=0;
    }
    if(!partial[client_id]) {
        void* memory=::operator new[](sizeof(bTList<SplitPacketNode>));
        partial[client_id]=memory?::new(memory) bTList<SplitPacketNode>:0;
    }
    if(Online::ReceiveChunk(bitstream_data,*partial[client_id])!=true) return;
    SmartBitStream reassembledData(true);
    Online::JoinPackets(reassembledData,*partial[client_id]);
    TheOnlineManager.SignalDriverFinish(reassembledData);
    delete partial[client_id];
    partial[client_id]=0;
    bTList<SplitPacketNode> packetsToSend;
    reassembledData.Rewind();
    Online::SplitPacket(R_BI_DRIVERFINISH,reassembledData,packetsToSend);
    SplitPacketNode* packet=packetsToSend.GetHead();
    while(packet!=packetsToSend.EndOfList()) {
        SendMessageToAlmostAllClients(client_id,7,packet->data,true);
        packetsToSend.RemoveHead();
        if(packet) delete packet;
        packet=packetsToSend.GetHead();
    }
}

#include "../../world/World.hpp"
extern IntQuantizer onlinePositionPriorityQuantizer;

bool ExtrapolatedCar::IsAbleToSee(ExtrapolatedCar& extrapolatedCar,ePosDataPriorityMask posDataPriorityMask)
{
    return true;
}

void Server::ProcessCarMessage(SmartBitStream& bitstream_data,int client_id)
{
    OnlinePlayer* player=0;
    for(int slot=0;slot<3;++slot) {
        OnlinePlayer* candidate=&OnlinePlayerMgr::m_OnlinePlayer[slot];
        if(candidate->m_clientId==client_id) {
            player=candidate;
            break;
        }
    }
    if(m_state<SERVERSTATE_READY || TheOnlineManager.GetState()!=OLS_RACING || !player) return;
    int (SmartBitStream::*readInt)(IntQuantizer&)=&SmartBitStream::GetQuantizedInt;
    (bitstream_data.*readInt)(Online::m_driverNumberQuantizer);
    const ePosDataPriorityMask pos_priority=static_cast<ePosDataPriorityMask>((bitstream_data.*readInt)(onlinePositionPriorityQuantizer));
    const int driver_number=player->GetDriverNumber();
    OnlineRacer* sender=TheOnlineManager.GetOnlineRacer(driver_number);
    bool (OnlineRacer::*connected)()=&OnlineRacer::IsConnected;
    if(!sender || !(sender->*connected)()) return;
    TheOnlineManager.ImportPositionData(driver_number,bitstream_data,pos_priority);
    for(int i=0;i<3;++i) {
        OnlinePlayer* destination=OnlinePlayerMgr::GetOnlinePlayer(i);
        if(!destination || destination->GetClientId()==client_id || destination->m_clientState<CLIENTSTATE_NIS) continue;
        OnlineRacer* receiver=TheOnlineManager.GetOnlineRacer(destination->GetDriverNumber());
        if(receiver && receiver->IsAbleToSee(*sender,pos_priority)) SendMessageToOneClient(destination->GetClientId(),2,bitstream_data,false);
    }
    SendCarSpamClockSyncMessage(client_id,pos_priority);
}

static inline void AddPositionField(SmartBitStream& data,int value,const IntQuantizer& quantizer)
{
    const int minimum=quantizer.GetMinValue();
    if(value<minimum) value=minimum;
    if(value>quantizer.GetMaxValue()) value=quantizer.GetMaxValue();
    data.AddBits(static_cast<unsigned int>(value)-static_cast<unsigned int>(minimum),quantizer.GetNumBits());
}

void Server::SendCarSpamClockSyncMessage(int to_client_id,unsigned int priority_mask)
{
    if(!pCurrentWorld || !TheOnlineManager.pRacers[m_driverNumber]) return;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 4);
    bitstream_data.AddInt(TheOnlineManager.GetMasterTime());
    const int driver_number=m_driverNumber;
    AddPositionField(bitstream_data,driver_number,Online::m_driverNumberQuantizer);
    AddPositionField(bitstream_data,priority_mask&15,onlinePositionPriorityQuantizer);
    TheOnlineManager.ExportPositionData(driver_number,bitstream_data,static_cast<ePosDataPriorityMask>(priority_mask));
    SendMessageToOneClient(to_client_id,4,bitstream_data,false);
}

void Server::ProcessStartRaceSyncMessage(SmartBitStream& bitstream_data,int client_id)
{
    const unsigned int tick=static_cast<unsigned int>(bitstream_data.GetInt());
    for(int i=0;i<3;++i) {
        if(OnlinePlayerMgr::m_OnlinePlayer[i].m_clientId==client_id) break;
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
    ConnApiClientT* player=ConnectionCore::Instance().GetPlayer(client_id);
    if(player && player->GameInfo.eStatus==CONNAPI_STATUS_ACTV) {
        const int length=reply.PcGetInlineByteLength();
        NetworkCore::Instance().Send(player->pGameLinkRef,reply.GetBuffer(),length,false);
    }
}
