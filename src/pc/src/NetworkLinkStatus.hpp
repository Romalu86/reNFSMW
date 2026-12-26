#pragma once
#include <cstddef>
#include <cstdint>

struct NetGameLinkRefT;

struct NetworkLinkStatistics
{
    std::uint32_t volatile tick,sequence,estimatedRoundTripTime,peerLatency;
    std::uint32_t volatile connectionStartTick,sentBytes,receivedBytes;
    std::uint32_t volatile lastSendTick,lastReceiveTick;
    std::uint32_t volatile sendActiveTick,receiveActiveTick,sendIdleTick,receiveIdleTick;
    std::uint32_t volatile payloadBytesPerSecond,packetsPerSecond,transportBytesPerSecond,rateSampleTick;
    std::uint32_t volatile transportPacketsSent,transportPacketsReceived,transportPacketsLost;
    unsigned char unmodifiedOutputBytes[4];
    bool volatile connecting,active;
};

extern "C" NetworkLinkStatistics* NetGameLinkStatus(NetGameLinkRefT* link);
