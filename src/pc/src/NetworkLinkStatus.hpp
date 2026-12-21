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

static_assert(sizeof(NetworkLinkStatistics)==88,"Network statistics output extent");
static_assert(offsetof(NetworkLinkStatistics,peerLatency)==12,"Network latency output");
static_assert(offsetof(NetworkLinkStatistics,lastReceiveTick)==32,"Network receive timestamp output");
static_assert(offsetof(NetworkLinkStatistics,active)==85,"Network connection output");

extern "C" NetworkLinkStatistics* NetGameLinkStatus(NetGameLinkRefT*);
