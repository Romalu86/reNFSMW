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
    static void SignalDriverFinish(SmartBitStream&);
    static void SignalScoreMessage(SmartBitStream&);
    static void SignalDataCRCMessage(SmartBitStream&);
    static const char* DescribeState(int);
    static void SetState(ClientStateEnum);
    static unsigned int BuildPosDataPriorityMask();
    static void SendCarSpam();
    static void SendMessage(unsigned char,SmartBitStream&,bool);
    static void SimpleSendMessage(unsigned char);
private:

    static void HandleIncomingPacket(char*,int,bool);
    static void ProcessCarMessage(SmartBitStream&);
    static void ProcessCarSpamClockSyncMessage(SmartBitStream&);
    static void ProcessSyncAnimationMessage(SmartBitStream&);
    static void ProcessClientLeftMessage(SmartBitStream&);
    static void ProcessStartRaceSyncMessage(SmartBitStream&);
    static void ProcessRestartLoad(SmartBitStream&);
    static void ProcessServerQuitMessage(SmartBitStream&);
    static void ProcessWelcomeMessage(SmartBitStream&);
    static void ProcessCarDescriptionMessage(SmartBitStream&);
    static void ProcessDriverFinishMessage(SmartBitStream&);
    static void ProcessServerStateChangeMessage(SmartBitStream&);
    static void SendStartRaceSyncMessage();
    static void SendCarDescriptionMessage();
    static void ConnectionCoreCB(ConnApiRefT*,ConnApiCbInfoT*,void*);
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
