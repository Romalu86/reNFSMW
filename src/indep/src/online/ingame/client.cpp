#include "../../Identifiers/Network.hpp"
#include "../ConnectionCore.hpp"
#include "client.hpp"
#include "server.hpp"
#include "online.hpp"
#include "../../../bware/inc/bware.hpp"

void Client::SetState(ClientStateEnum new_state)
{
    m_state=new_state;
    if(new_state>CLIENTSTATE_CONNECTED) {
        SmartBitStream bitstream_data(true);
        AddMessageType(bitstream_data, 11);
        bitstream_data.AddInt(new_state);
        if(new_state==CLIENTSTATE_READY)bitstream_data.AddBits(bGetTicker(),32);
        SendMessage(11,bitstream_data,true);
    }
}

void Client::SimpleSendMessage(unsigned char msg_type)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, msg_type);
    SendMessage(msg_type,bitstream_data,true);
}

void Client::SignalStartClockSync()
{
    m_state=CLIENTSTATE_NIS;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 11);
    bitstream_data.AddInt(CLIENTSTATE_NIS);
    SendMessage(11,bitstream_data,true);
}

void Client::SignalRestart()
{
    m_state=CLIENTSTATE_LOADING;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 11);
    bitstream_data.AddInt(CLIENTSTATE_LOADING);
    SendMessage(11,bitstream_data,true);
}

void Client::SignalReady()
{
    SetState(CLIENTSTATE_READY);
}

void Client::SignalScoreMessage(SmartBitStream& payload_data)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 5);
    bitstream_data.AddRawDataWithoutSize(payload_data.GetBuffer(),payload_data.PcGetInlineByteLength());
    SendMessage(5,bitstream_data,false);
}

void Client::SignalDataCRCMessage(SmartBitStream& payload_data)
{
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 13);
    bitstream_data.AddRawDataWithoutSize(payload_data.GetBuffer(),payload_data.PcGetInlineByteLength());
    SendMessage(13,bitstream_data,true);
}

const char* Client::DescribeState(int state)
{
    switch(state) {
    case 0:return "INITIAL";
    case 1:return "WAITING";
    case 2:return "CONNECTED";
    case 3:return "DESCRIBED";
    case 4:return "LOADING";
    case 5:return "NIS";
    case 6:return "READY";
    case 7:return "RACING";
    default:return "Unknown";
    }
}

void Client::SendMessage(unsigned char msg_type ,SmartBitStream& bitstream_data,bool is_reliable)
{
    static_cast<void>(msg_type);
    NetworkCore::Instance().Send(hostConnection->pGameLinkRef,bitstream_data.GetBuffer(),bitstream_data.PcGetInlineByteLength(),is_reliable);
}

#pragma bss_seg(push, ".bss$X54")
ClientStateEnum Client::m_state;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W53")
ConnApiClientT* Client::hostConnection;
#pragma bss_seg(pop)

int Client::m_clientId=-1,Client::m_driverNumber=-1,Client::m_serverDriverNumber=-1;
unsigned short Client::m_oneWayLatencyMs=0;
float Client::m_lastClockSyncRealTimeReceived=-1.0f;
#pragma bss_seg(push, ".bss$W56")
unsigned int Client::m_serverTimestamp;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$NC1")
int Client::m_timestampCorrectionCount;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$NC3")
int Client::m_timestampErrorCount;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$NC4")
int Client::m_lastErrorSign;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$NC5")
int Client::m_serverState;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W54")
unsigned int Client::m_syncAnimationRecvId;
#pragma bss_seg(pop)
unsigned long Client::m_tSendCarUpdatesTimer[4]={};
float Client::m_sendCarFrequencyHz[4]={16,8,4,2};

#include "onlineplayermgr.hpp"
#include "../../world/OnlineManager.hpp"
#include <new>

#pragma bss_seg(push, ".bss$NC2")
unsigned int Client::pcClockState;
#pragma bss_seg(pop)

#include <cstring>
#include "../OnlineMutex.hpp"
#ifdef SendMessage
#undef SendMessage
#endif
extern OnlineMutex networkMutex;
extern unsigned int networkStartTick;

static inline int IsRaceHostActive(const ConnApiClientT* host)
{
    if(!host) return false;
    const ConnApiConnStatusE state=host->GameInfo.eStatus;
    return state==CONNAPI_STATUS_ACTV;
}

void Client::Init()
{
    m_serverTimestamp=0;
    const unsigned int now=GetTickCount()-networkStartTick;
    for(int i=0;i<4;++i) m_tSendCarUpdatesTimer[i]=now;
    ConnectionCore::Instance().SetRaceCallback(&ConnectionCoreCB,networkMutex);
    m_state=CLIENTSTATE_WAITING;
}

void Client::Close()
{
    if(m_state<=CLIENTSTATE_INITIAL) return;
    ConnectionCore::Instance().SetRaceCallback(0,networkMutex);
    if(static_cast<unsigned char>(IsRaceHostActive(hostConnection))==true) {
        SimpleSendMessage(8);
        NetworkCore::Instance().Flush(&hostConnection->pGameLinkRef,1);
    }
    if(m_serverDriverNumber!=-1) TheOnlineManager.DriverLeft(m_serverDriverNumber,false);
    m_clientId=-1;
    m_driverNumber=-1;
    m_serverDriverNumber=-1;
    m_oneWayLatencyMs=0;
    m_lastClockSyncRealTimeReceived=-1;
    const float clock=0.0f;
    std::memcpy(&pcClockState,&clock,sizeof(clock));
    m_timestampCorrectionCount=0;
    m_timestampErrorCount=0;
    m_lastErrorSign=0;
    m_syncAnimationRecvId=0;
    hostConnection=0;
    m_state=CLIENTSTATE_INITIAL;
}

void Client::ReadIncomingPackets()
{
    if(!static_cast<unsigned char>(IsRaceHostActive(hostConnection))) return;
    NetGameLinkRefT* gameLink=hostConnection->pGameLinkRef;
    NetGamePacketT packet;
    bool reliable=false;
    if(!gameLink) return;
    while(NetworkCore::Instance().Recv(gameLink,packet,reliable))
        HandleIncomingPacket(reinterpret_cast<char*>(packet.body.data),packet.head.len,reliable);
}

unsigned int Client::BuildPosDataPriorityMask()
{
    unsigned int mask=0;
    const unsigned int now=GetTickCount()-networkStartTick;
    for(int priority=0;priority<4;++priority) {
        if(!(m_sendCarFrequencyHz[priority]>0)) continue;
        const unsigned int delta=now-m_tSendCarUpdatesTimer[priority];
        const float elapsed=static_cast<float>(delta)*0.001f;
        const float interval=1.0f/m_sendCarFrequencyHz[priority];
        if(!(elapsed>=interval)) continue;
        if(priority && mask==0) break;
        m_tSendCarUpdatesTimer[priority]=now;
        mask|=1u<<priority;
    }
    return mask;
}

extern "C" int NetGameLinkSend(NetGameLinkRefT* link,NetGamePacketT* packets,int count);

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

void Client::SignalDriverFinish(SmartBitStream& payload_data)
{
    bTList<SplitPacketNode> splitPackets;
    Online::SplitPacket(R_BI_DRIVERFINISH,payload_data,splitPackets);
    SplitPacketNode* packet=splitPackets.GetHead();
    while(packet!=splitPackets.EndOfList()) {
        SmartBitStream& fragment=packet->data;
        SendReliableFragment(hostConnection->pGameLinkRef,fragment.GetBuffer(),fragment.PcGetInlineByteLength());
        splitPackets.RemoveHead();
        if(packet) delete packet;
        packet=splitPackets.GetHead();
    }
}

void Client::SendStartRaceSyncMessage()
{
    if(m_state<=CLIENTSTATE_INITIAL || m_serverState!=SERVERSTATE_READY) return;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 15);
    bitstream_data.AddBits(bGetTicker(),32);
    SendMessage(15,bitstream_data,false);
}

#include "../../world/World.hpp"
extern IntQuantizer onlinePositionPriorityQuantizer;

void Client::HandleIncomingPacket(char* packet,int numBytes,bool isReliable )
{
    static_cast<void>(isReliable);
    SmartBitStream bitstream_data(true);
    bitstream_data.LoadPacket(packet,numBytes);
    const unsigned char message_type=static_cast<unsigned char>(messageTypeQuantizer.Dequantize(bitstream_data.GetBits(messageTypeQuantizer.GetNumBits())));
    if(message_type>=16) return;
    switch(message_type) {
    case U_BI_CARSPAM: ProcessCarMessage(bitstream_data);break;
    case U_SC_CARSPAMCLOCKSYNC: ProcessCarSpamClockSyncMessage(bitstream_data);break;
    case U_BI_SCORE: TheOnlineManager.SignalScoreMessage(bitstream_data);break;
    case U_SC_SYNCANIMATION: ProcessSyncAnimationMessage(bitstream_data);break;
    case R_SC_WELCOME: ProcessWelcomeMessage(bitstream_data);break;
    case R_BI_CARDESCRIPTION: ProcessCarDescriptionMessage(bitstream_data);break;
    case R_SC_SERVERQUIT: ProcessServerQuitMessage(bitstream_data);break;
    case R_SC_CLIENTLEFT: ProcessClientLeftMessage(bitstream_data);break;
    case R_BI_DRIVERFINISH: ProcessDriverFinishMessage(bitstream_data);break;
    case R_SC_SSTATECHANGE: ProcessServerStateChangeMessage(bitstream_data);break;
    case R_BI_DATACRC: TheOnlineManager.SignalDataCRCMessage(bitstream_data);break;
    case R_SC_RESTARTLOAD: ProcessRestartLoad(bitstream_data);break;
    case U_BI_STARTRACESYNC: ProcessStartRaceSyncMessage(bitstream_data);break;
    default: break;
    }
}

void Client::ProcessCarMessage(SmartBitStream& bitstream_data)
{
    if(!pCurrentWorld) return;
    const int driver=Online::m_driverNumberQuantizer.Dequantize(bitstream_data.GetBits(Online::m_driverNumberQuantizer.GetNumBits()));
    const ePosDataPriorityMask mask=static_cast<ePosDataPriorityMask>(onlinePositionPriorityQuantizer.Dequantize(bitstream_data.GetBits(onlinePositionPriorityQuantizer.GetNumBits())));
    if(TheOnlineManager.GetOnlineRacer(driver)) TheOnlineManager.ImportPositionData(driver,bitstream_data,mask);
}

void Client::ProcessSyncAnimationMessage(SmartBitStream& bitstream_data)
{
    const unsigned int id=static_cast<unsigned int>(bitstream_data.GetInt());
    if(id>m_syncAnimationRecvId) {
        m_syncAnimationRecvId=id;
        TheOnlineManager.SignalSyncAnimationMessage(bitstream_data);
    }
}

void Client::ProcessClientLeftMessage(SmartBitStream& bitstream_data)
{
    const int driver=bitstream_data.GetInt();
    const bool disconnected=bitstream_data.GetBool();
    TheOnlineManager.DriverLeft(driver,disconnected);
}

void Client::ProcessRestartLoad(SmartBitStream& bitstream_data)
{
    TheOnlineManager.SignalRestartLoad(bitstream_data.GetInt());
}

void Client::ProcessServerQuitMessage(SmartBitStream& bitstream_data)
{
    bitstream_data.GetBits(1);
    Close();
}

void Client::ProcessStartRaceSyncMessage(SmartBitStream& bitstream_data)
{
    const unsigned int tick=bGetTicker();
    const unsigned int sentTick=static_cast<unsigned int>(bitstream_data.GetInt());
    unsigned int startTimeBits=bitstream_data.GetBits(32);
    float startTime;
    std::memcpy(&startTime,&startTimeBits,sizeof(startTime));
    const float ping=bGetTickerDifference(sentTick,tick)*0.001f;
    const unsigned int sunPhaseTime=static_cast<unsigned int>(bitstream_data.GetInt());
    TheOnlineManager.SetStartRaceTime(tick,startTime,ping,sunPhaseTime);
}

void Client::ProcessWelcomeMessage(SmartBitStream& data)
{
    m_clientId=data.GetInt();
    m_driverNumber=data.GetInt();
    m_serverDriverNumber=data.GetInt();
    TheOnlineManager.ImportRaceParams(m_driverNumber,m_serverDriverNumber,data);
    SendCarDescriptionMessage();
    m_state=CLIENTSTATE_DESCRIBED;
    SmartBitStream bitstream_data(true);
    AddMessageType(bitstream_data, 11);
    bitstream_data.AddInt(CLIENTSTATE_DESCRIBED);
    SendMessage(11,bitstream_data,true);
}

void Client::ProcessCarDescriptionMessage(SmartBitStream& bitstream_data)
{
    static bTList<SplitPacketNode> packets;
    if(Online::ReceiveChunk(bitstream_data,packets)!=true) return;
    SmartBitStream reassembledData(true);
    Online::JoinPackets(reassembledData,packets);
    const int driver=reassembledData.GetInt();
    TheOnlineManager.ImportDriverInfo(driver,reassembledData);
}

void Client::ProcessDriverFinishMessage(SmartBitStream& bitstream_data)
{
    static bTList<SplitPacketNode> packets;
    if(Online::ReceiveChunk(bitstream_data,packets)!=true) return;
    SmartBitStream reassembledData(true);
    Online::JoinPackets(reassembledData,packets);
    TheOnlineManager.SignalDriverFinish(reassembledData);
}

void Client::SendCarDescriptionMessage()
{
    SmartBitStream payload_data(true);
    const int driver=m_driverNumber;
    payload_data.AddInt(driver);
    TheOnlineManager.ExportDriverInfo(driver,payload_data);
    bTList<SplitPacketNode> splitPackets;
    Online::SplitPacket(R_BI_CARDESCRIPTION,payload_data,splitPackets);
    SplitPacketNode* packet=splitPackets.GetHead();
    while(packet!=splitPackets.EndOfList()) {
        SmartBitStream& fragment=packet->data;
        SendReliableFragment(hostConnection->pGameLinkRef,fragment.GetBuffer(),fragment.PcGetInlineByteLength());
        splitPackets.RemoveHead();
        if(packet) delete packet;
        packet=splitPackets.GetHead();
    }
}

void Client::SendCarSpam()
{
    if(!static_cast<unsigned char>(IsRaceHostActive(hostConnection))) return;
    const ePosDataPriorityMask pdp_mask=static_cast<ePosDataPriorityMask>(BuildPosDataPriorityMask());
    const int driver_number=m_driverNumber;
    if(driver_number<0 || m_state<CLIENTSTATE_READY || m_serverState<SERVERSTATE_READY ||
       !pdp_mask || !TheOnlineManager.pRacers[driver_number]) return;
    SmartBitStream bitstream_data(true);
    bitstream_data.AddQuantizedInt(2,messageTypeQuantizer);
    bitstream_data.AddQuantizedInt(driver_number,Online::m_driverNumberQuantizer);
    bitstream_data.AddQuantizedInt(pdp_mask&15,onlinePositionPriorityQuantizer);
    TheOnlineManager.ExportPositionData(driver_number,bitstream_data,pdp_mask);
    SendMessage(2,bitstream_data,false);
}

#include "../LobbyCore.hpp"
extern "C" int LobbyApiInfo(LobbyApiRefT* lobby,int kind);

void Client::ProcessServerStateChangeMessage(SmartBitStream& bitstream_data)
{
    m_serverState=bitstream_data.GetInt();
    switch(m_serverState) {
    case SERVERSTATE_LOADING:
        if(!TheOnlineManager.GetRestartingRace() && m_state<CLIENTSTATE_LOADING) {
            TheOnlineManager.SignalLoad();
            SetState(CLIENTSTATE_LOADING);
        } else TheOnlineManager.SetupStartingPositions();
        break;
    case SERVERSTATE_READY: {
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),NET_TAG_SERVER_TIME))+2u;
        TheOnlineManager.SetStartRaceTime(bGetTicker(),2.0f,2.0f,seconds);
        break;
    }
    case SERVERSTATE_RACING: SetState(CLIENTSTATE_RACING);break;
    default: break;
    }
}

void Client::ConnectionCoreCB(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void* context)
{
    if(!hostConnection || cbinfo->eType!=CONNAPI_CBTYPE_GAMEEVENT ||
       cbinfo->iClientId!=0 || cbinfo->eNewStatus!=CONNAPI_STATUS_DISC) return;
    if(m_serverState==SERVERSTATE_LOADING || (m_state>=CLIENTSTATE_LOADING && m_state<=CLIENTSTATE_READY)) {
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),NET_TAG_SERVER_TIME))+2u;
        TheOnlineManager.SetStartRaceTime(bGetTicker(),2.0f,2.0f,seconds);
        m_state=CLIENTSTATE_RACING;
    }
    Close();
}

#include "../../../../pc/src/NetworkLinkStatus.hpp"

void Client::ProcessCarSpamClockSyncMessage(SmartBitStream& bitstream_data)
{
    const unsigned int timestamp=static_cast<unsigned int>(bitstream_data.GetInt());
    NetworkLinkStatistics* statistics=NetGameLinkStatus(hostConnection->pGameLinkRef);
    const unsigned int latency=statistics->peerLatency;
    if(timestamp>m_serverTimestamp) TheOnlineManager.SetServerTime(timestamp+latency);
    m_serverTimestamp=timestamp;
    ProcessCarMessage(bitstream_data);
}

namespace PacketBindings {
typedef int (BitStream::*ByteLengthMethod)() const;
ByteLengthMethod GetByteLengthMethod() { return &BitStream::GetByteLength; }
}
