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
    static void SignalDriverFinish(SmartBitStream&);
    static void SignalScoreMessage(SmartBitStream&);
    static void SignalDataCRCMessage(SmartBitStream&);
    static void SignalSyncAnimationMessage(SmartBitStream&);
    static const char* DescribeState(int);
    static void SetState(ServerStateEnum);
    static void SendMessageToAllClients(unsigned char,SmartBitStream&,bool);
private:

    static void HandleIncomingPacket(int,char*,int,bool);
    static void Think();
    static void SendQuitMessage();
    static int FindRandomAvailableDriverNumber();
    static void DisconnectLaggers();
    static void ConnectionCoreCB(ConnApiRefT*,ConnApiCbInfoT*,void*);
    static void HandleClientDeparture(int,bool);
    static void SendWelcomeMessage(int);
    static void SendCarDescriptionMessage(int,int);
    static void SendMessageToOneClient(int,unsigned char,SmartBitStream&,bool);
    static void SendMessageToAlmostAllClients(int,unsigned char,SmartBitStream&,bool);
    static void ProcessClockSyncMessage(SmartBitStream&,int);
    static void ProcessScoreMessage(SmartBitStream&,int);
    static void ProcessDataCRCMessage(SmartBitStream&,int);
    static void SendClientLeftMessage(int client,int driver,bool disconnected);
    static void SendCarSpamClockSyncMessage(int client,unsigned int mask);
    static void SendClientLoadMessage(int client,int driver);
    static void ProcessCarDescriptionMessage(SmartBitStream&,int);
    static void ProcessDriverFinishMessage(SmartBitStream&,int);
    static void ProcessClientStateChangeMessage(SmartBitStream&,int);
    static void ProcessCarMessage(SmartBitStream&,int);
    static void ProcessStartRaceSyncMessage(SmartBitStream&,int);
    static int m_driverNumber,m_ticker;
    static bool m_bForceClientShutdown;
    static Timer m_readyStateStartTime;
    static ServerStateEnum m_state;
    static unsigned int m_syncAnimationSendId;
};
