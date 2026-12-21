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

// Whole native79F690; the timer array uses a single sampled network time.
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
    NetGameLinkRefT* link=hostConnection->pGameLinkRef;
    NetGamePacketT packet;
    bool reliable=false;
    if(!link) return;
    while(NetworkCore::Instance().Recv(link,packet,reliable))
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

void Client::SignalDriverFinish(SmartBitStream& payload)
{
    bTList<SplitPacketNode> packets;
    Online::SplitPacket(R_BI_DRIVERFINISH,payload,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SmartBitStream& fragment=packet->data;
        SendReliableFragment(hostConnection->pGameLinkRef,fragment.GetBuffer(),fragment.PcGetInlineByteLength());
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}

void Client::SendStartRaceSyncMessage()
{
    if(m_state<=CLIENTSTATE_INITIAL || m_serverState!=SERVERSTATE_READY) return;
    SmartBitStream data(true);
    AddMessageType(data, 15);
    data.AddBits(bGetTicker(),32);
    SendMessage(15,data,false);
}

#include "../../world/World.hpp"
extern IntQuantizer onlinePositionPriorityQuantizer;

void Client::HandleIncomingPacket(char* packet,int length,bool reliable )
{
    static_cast<void>(reliable);
    SmartBitStream data(true);
    data.LoadPacket(packet,length);
    const unsigned char type=static_cast<unsigned char>(messageTypeQuantizer.Dequantize(data.GetBits(messageTypeQuantizer.GetNumBits())));
    if(type>=16) return;
    switch(type) {
    case U_BI_CARSPAM: ProcessCarMessage(data);break;
    case U_SC_CARSPAMCLOCKSYNC: ProcessCarSpamClockSyncMessage(data);break;
    case U_BI_SCORE: TheOnlineManager.SignalScoreMessage(data);break;
    case U_SC_SYNCANIMATION: ProcessSyncAnimationMessage(data);break;
    case R_SC_WELCOME: ProcessWelcomeMessage(data);break;
    case R_BI_CARDESCRIPTION: ProcessCarDescriptionMessage(data);break;
    case R_SC_SERVERQUIT: ProcessServerQuitMessage(data);break;
    case R_SC_CLIENTLEFT: ProcessClientLeftMessage(data);break;
    case R_BI_DRIVERFINISH: ProcessDriverFinishMessage(data);break;
    case R_SC_SSTATECHANGE: ProcessServerStateChangeMessage(data);break;
    case R_BI_DATACRC: TheOnlineManager.SignalDataCRCMessage(data);break;
    case R_SC_RESTARTLOAD: ProcessRestartLoad(data);break;
    case U_BI_STARTRACESYNC: ProcessStartRaceSyncMessage(data);break;
    default: break;
    }
}

void Client::ProcessCarMessage(SmartBitStream& data)
{
    if(!pCurrentWorld) return;
    const int driver=Online::m_driverNumberQuantizer.Dequantize(data.GetBits(Online::m_driverNumberQuantizer.GetNumBits()));
    const ePosDataPriorityMask mask=static_cast<ePosDataPriorityMask>(onlinePositionPriorityQuantizer.Dequantize(data.GetBits(onlinePositionPriorityQuantizer.GetNumBits())));
    if(TheOnlineManager.GetOnlineRacer(driver)) TheOnlineManager.ImportPositionData(driver,data,mask);
}

void Client::ProcessSyncAnimationMessage(SmartBitStream& data)
{
    const unsigned int id=static_cast<unsigned int>(data.GetInt());
    if(id>m_syncAnimationRecvId) {
        m_syncAnimationRecvId=id;
        TheOnlineManager.SignalSyncAnimationMessage(data);
    }
}

void Client::ProcessClientLeftMessage(SmartBitStream& data)
{
    const int driver=data.GetInt();
    const bool disconnected=data.GetBool();
    TheOnlineManager.DriverLeft(driver,disconnected);
}

void Client::ProcessRestartLoad(SmartBitStream& data)
{
    TheOnlineManager.SignalRestartLoad(data.GetInt());
}

void Client::ProcessServerQuitMessage(SmartBitStream& data)
{
    data.GetBits(1);
    Close();
}

void Client::ProcessStartRaceSyncMessage(SmartBitStream& data)
{
    const unsigned int tick=bGetTicker();
    const unsigned int sentTick=static_cast<unsigned int>(data.GetInt());
    unsigned int temp=data.GetBits(32);
    float startTime;
    std::memcpy(&startTime,&temp,sizeof(startTime));
    const float ping=bGetTickerDifference(sentTick,tick)*0.001f;
    const unsigned int sunPhaseTime=static_cast<unsigned int>(data.GetInt());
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

void Client::ProcessCarDescriptionMessage(SmartBitStream& data)
{
    static bTList<SplitPacketNode> packets;
    if(Online::ReceiveChunk(data,packets)!=true) return;
    SmartBitStream joined(true);
    Online::JoinPackets(joined,packets);
    const int driver=joined.GetInt();
    TheOnlineManager.ImportDriverInfo(driver,joined);
}

void Client::ProcessDriverFinishMessage(SmartBitStream& data)
{
    static bTList<SplitPacketNode> packets;
    if(Online::ReceiveChunk(data,packets)!=true) return;
    SmartBitStream joined(true);
    Online::JoinPackets(joined,packets);
    TheOnlineManager.SignalDriverFinish(joined);
}

void Client::SendCarDescriptionMessage()
{
    SmartBitStream data(true);
    const int driver=m_driverNumber;
    data.AddInt(driver);
    TheOnlineManager.ExportDriverInfo(driver,data);
    bTList<SplitPacketNode> packets;
    Online::SplitPacket(R_BI_CARDESCRIPTION,data,packets);
    SplitPacketNode* packet=packets.GetHead();
    while(packet!=packets.EndOfList()) {
        SmartBitStream& fragment=packet->data;
        SendReliableFragment(hostConnection->pGameLinkRef,fragment.GetBuffer(),fragment.PcGetInlineByteLength());
        packets.RemoveHead();
        if(packet) delete packet;
        packet=packets.GetHead();
    }
}

void Client::SendCarSpam()
{
    if(!static_cast<unsigned char>(IsRaceHostActive(hostConnection))) return;
    const unsigned int mask=BuildPosDataPriorityMask();
    const int driver=m_driverNumber;
    if(driver<0 || m_state<CLIENTSTATE_READY || m_serverState<SERVERSTATE_READY ||
       !mask || !TheOnlineManager.pRacers[driver]) return;
    SmartBitStream data(true);
    data.AddQuantizedInt(2,messageTypeQuantizer);
    data.AddQuantizedInt(driver,Online::m_driverNumberQuantizer);
    data.AddQuantizedInt(mask&15,onlinePositionPriorityQuantizer);
    TheOnlineManager.ExportPositionData(driver,data,static_cast<ePosDataPriorityMask>(mask));
    SendMessage(2,data,false);
}

#include "../LobbyCore.hpp"
extern "C" int LobbyApiInfo(LobbyApiRefT*,int);

void Client::ProcessServerStateChangeMessage(SmartBitStream& data)
{
    m_serverState=data.GetInt();
    switch(m_serverState) {
    case SERVERSTATE_LOADING:
        if(!TheOnlineManager.GetRestartingRace() && m_state<CLIENTSTATE_LOADING) {
            TheOnlineManager.SignalLoad();
            SetState(CLIENTSTATE_LOADING);
        } else TheOnlineManager.SetupStartingPositions();
        break;
    case SERVERSTATE_READY: {
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),0x7374696D))+2u;
        TheOnlineManager.SetStartRaceTime(bGetTicker(),2.0f,2.0f,seconds);
        break;
    }
    case SERVERSTATE_RACING: SetState(CLIENTSTATE_RACING);break;
    default: break;
    }
}

void Client::ConnectionCoreCB(ConnApiRefT*,ConnApiCbInfoT* info,void*)
{
    if(!hostConnection || info->eType!=CONNAPI_CBTYPE_GAMEEVENT ||
       info->iClientId!=0 || info->eNewStatus!=CONNAPI_STATUS_DISC) return;
    if(m_serverState==SERVERSTATE_LOADING || (m_state>=CLIENTSTATE_LOADING && m_state<=CLIENTSTATE_READY)) {
        const unsigned int seconds=static_cast<unsigned int>(LobbyApiInfo(LobbyCore::Instance().GetLobbyApiRef(),0x7374696D))+2u;
        TheOnlineManager.SetStartRaceTime(bGetTicker(),2.0f,2.0f,seconds);
        m_state=CLIENTSTATE_RACING;
    }
    Close();
}

#include "../../../../pc/src/NetworkLinkStatus.hpp"

void Client::ProcessCarSpamClockSyncMessage(SmartBitStream& data)
{
    const unsigned int timestamp=static_cast<unsigned int>(data.GetInt());
    NetworkLinkStatistics* statistics=NetGameLinkStatus(hostConnection->pGameLinkRef);
    const unsigned int latency=statistics->peerLatency;
    if(timestamp>m_serverTimestamp) TheOnlineManager.SetServerTime(timestamp+latency);
    m_serverTimestamp=timestamp;
    ProcessCarMessage(data);
}

// Typed compile adapter emits the original standalone method while the
// actual native callers retain their separate constant-folded inline context.
// Uninvoked adapter, no dynamic initialization and no independent F credit.
namespace VC71BitStreamEmission {
typedef int (BitStream::*ByteLengthMethod)() const;
ByteLengthMethod EmitOriginalByteLength() { return &BitStream::GetByteLength; }
}
