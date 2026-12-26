#pragma once
#include "../../misc/Timer.hpp"
class SmartBitStream;
struct ConnApiRefT;
struct ConnApiCbInfoT;
class Online;
enum ServerStateEnum { SERVERSTATE_INITIAL=0, SERVERSTATE_WELCOME=1, SERVERSTATE_WAITJOINS=2, SERVERSTATE_LOADING=3, SERVERSTATE_NIS=4, SERVERSTATE_WAITLOADS=5, SERVERSTATE_READY=6, SERVERSTATE_RACING=7 };

class Server {
    friend class Online;
    friend class OnlineManager;
public:
    static void Init();
    static void Close();
    static void ReadIncomingPackets();
    static void ShowDiagnostics();
    static void SignalStartClockSync();
    static void SignalReady();
    static void SignalRestart();
    static void SignalDriverFinish(SmartBitStream& payload_data);
    static void SignalScoreMessage(SmartBitStream& payload_data);
    static void SignalDataCRCMessage(SmartBitStream& payload_data);
    static void SignalSyncAnimationMessage(SmartBitStream& payload_data);
    static const char* DescribeState(int state);
    static void SetState(ServerStateEnum new_state);
    static void SendMessageToAllClients(unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable);
private:

    static void HandleIncomingPacket(int client_id,char* raw_data,int num_bytes,bool is_reliable);
    static void Think();
    static void SendQuitMessage();
    static int FindRandomAvailableDriverNumber();
    static void DisconnectLaggers();
    static void ConnectionCoreCB(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void* context);
    static void HandleClientDeparture(int client_id,bool he_quit);
    static void SendWelcomeMessage(int client_id);
    static void SendCarDescriptionMessage(int to_client_id,int driver_number);
    static void SendMessageToOneClient(int client_id,unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable);
    static void SendMessageToAlmostAllClients(int exclude_client_id,unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable);
    static void ProcessClockSyncMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessScoreMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessDataCRCMessage(SmartBitStream& bitstream_data,int client_id);
    static void SendClientLeftMessage(int leaving_client_id,int driver_number,bool he_quit);
    static void SendCarSpamClockSyncMessage(int to_client_id,unsigned int priority_mask);
    static void SendClientLoadMessage(int client_id,int driver_num);
    static void ProcessCarDescriptionMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessDriverFinishMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessClientStateChangeMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessCarMessage(SmartBitStream& bitstream_data,int client_id);
    static void ProcessStartRaceSyncMessage(SmartBitStream& bitstream_data,int client_id);
    static int m_driverNumber,m_ticker;
    static bool m_bForceClientShutdown;
    static Timer m_readyStateStartTime;
    static ServerStateEnum m_state;
    static unsigned int m_syncAnimationSendId;
};
