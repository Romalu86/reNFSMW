#pragma once
#include "../smartbitstream.hpp"
#include "../../../bware/inc/bList.hpp"
enum MessageTypesEnum {
    R_SC_WELCOME=0,R_BI_CARDESCRIPTION,U_BI_CARSPAM,U_CS_CLOCKSYNC,
    U_SC_CARSPAMCLOCKSYNC,U_BI_SCORE,U_SC_SYNCANIMATION,R_BI_DRIVERFINISH,
    R_CS_CLIENTQUIT,R_SC_SERVERQUIT,R_SC_CLIENTLEFT,R_CS_CSTATECHANGE,
    R_SC_SSTATECHANGE,R_BI_DATACRC,R_SC_RESTARTLOAD,U_BI_STARTRACESYNC
};
struct SplitPacketNode : bTNode<SplitPacketNode>
{
    unsigned char chunk,totalChunks;
    unsigned short totalBits;
    SmartBitStream data;
    SplitPacketNode() : data(true) {}
};

class IntQuantizer;

class Online
{
public:
    static IntQuantizer m_driverNumberQuantizer;
    static void SplitPacket(MessageTypesEnum type,SmartBitStream& bitstream_data,bTList<SplitPacketNode>& splitPackets);
    static void JoinPackets(SmartBitStream& joinedPacket,bTList<SplitPacketNode>& splitPackets);
    static bool ReceiveChunk(SmartBitStream& bitstream_data,bTList<SplitPacketNode>& splitPackets);
    static void Init();
    static void Close();
    static bool IsInitialized();
    static void ReadIncomingPackets();
    static void SendUpdates();
    static void ShowDiagnostics();
    static void SignalStartClockSync();
    static void SignalReady();
    static void SignalRestart();
    static void SignalDriverFinish(SmartBitStream& payload_data);
    static void SignalScoreMessage(SmartBitStream& payload_data);
    static void SignalDataCRCMessage(SmartBitStream& payload_data);
    static void SignalSyncAnimationMessage(SmartBitStream& payload_data);
};

extern IntQuantizer messageTypeQuantizer;

inline void AddMessageType(SmartBitStream& data, int type)
{
    const int minimum = messageTypeQuantizer.GetMinValue();
    if (type < minimum)
        type = minimum;
    if (type > messageTypeQuantizer.GetMaxValue())
        type = messageTypeQuantizer.GetMaxValue();
    data.AddBits(static_cast<unsigned int>(type) - static_cast<unsigned int>(minimum), messageTypeQuantizer.GetNumBits());
}
