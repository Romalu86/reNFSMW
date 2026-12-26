#pragma once
#ifdef SendMessage
#undef SendMessage
#endif
class SmartBitStream;
struct ConnApiRefT;
struct ConnApiCbInfoT;
class Online;
struct ConnApiClientT;
enum ClientStateEnum { CLIENTSTATE_INITIAL=0, CLIENTSTATE_WAITING=1, CLIENTSTATE_CONNECTED=2, CLIENTSTATE_DESCRIBED=3, CLIENTSTATE_LOADING=4, CLIENTSTATE_NIS=5, CLIENTSTATE_READY=6, CLIENTSTATE_RACING=7 };

class Client {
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
    static const char* DescribeState(int state);
    static void SetState(ClientStateEnum new_state);
    static unsigned int BuildPosDataPriorityMask();
    static void SendCarSpam();
    static void SendMessage(unsigned char msg_type,SmartBitStream& bitstream_data,bool is_reliable);
    static void SimpleSendMessage(unsigned char msg_type);
private:

    static void HandleIncomingPacket(char* packet,int numBytes,bool isReliable);
    static void ProcessCarMessage(SmartBitStream& bitstream_data);
    static void ProcessCarSpamClockSyncMessage(SmartBitStream& bitstream_data);
    static void ProcessSyncAnimationMessage(SmartBitStream& bitstream_data);
    static void ProcessClientLeftMessage(SmartBitStream& bitstream_data);
    static void ProcessStartRaceSyncMessage(SmartBitStream& bitstream_data);
    static void ProcessRestartLoad(SmartBitStream& bitstream_data);
    static void ProcessServerQuitMessage(SmartBitStream& bitstream_data);
    static void ProcessWelcomeMessage(SmartBitStream& bitstream_data);
    static void ProcessCarDescriptionMessage(SmartBitStream& bitstream_data);
    static void ProcessDriverFinishMessage(SmartBitStream& bitstream_data);
    static void ProcessServerStateChangeMessage(SmartBitStream& bitstream_data);
    static void SendStartRaceSyncMessage();
    static void SendCarDescriptionMessage();
    static void ConnectionCoreCB(ConnApiRefT* connapi,ConnApiCbInfoT* cbinfo,void* context);
    static int m_clientId,m_driverNumber,m_serverDriverNumber;
    static unsigned short m_oneWayLatencyMs;
    static float m_lastClockSyncRealTimeReceived;
    static unsigned int m_serverTimestamp;
    static int m_timestampCorrectionCount,m_timestampErrorCount,m_lastErrorSign,m_serverState;
    static unsigned int m_syncAnimationRecvId;
    static unsigned int pcClockState;
    static unsigned long m_tSendCarUpdatesTimer[4];
    static float m_sendCarFrequencyHz[4];
    static ClientStateEnum m_state;
    static ConnApiClientT* hostConnection;
};
