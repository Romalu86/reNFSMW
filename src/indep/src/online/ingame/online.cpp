#include "online.hpp"
#include "../ConnectionCore.hpp"
#include "client.hpp"
#include "server.hpp"

bool Online::IsInitialized()
{
    return Client::m_state>0 || Server::m_state>0;
}

void Online::SendUpdates()
{
    if(Client::m_state>0)Client::SendCarSpam();
}

void Online::Close()
{
    if(!IsInitialized()) return;
    if(Client::m_state>0)Client::Close();
    if(Server::m_state>0)Server::Close();
}

void Online::ReadIncomingPackets()
{
    if(Client::m_state>0)Client::ReadIncomingPackets();
    if(Server::m_state>0)Server::ReadIncomingPackets();
}

void Online::SignalStartClockSync()
{
    if(Server::m_state>0)Server::SetState(SERVERSTATE_NIS);
    else Client::SignalStartClockSync();
}

void Online::SignalReady()
{
    if(Server::m_state>0)Server::SetState(SERVERSTATE_WAITLOADS);
    else Client::SetState(CLIENTSTATE_READY);
}

void Online::SignalRestart()
{
    if(Server::m_state>0)Server::SetState(SERVERSTATE_LOADING);
    else Client::SignalRestart();
}

void Online::SignalDriverFinish(SmartBitStream& payload_data)
{
    if(Server::m_state>0)Server::SignalDriverFinish(payload_data);
    else Client::SignalDriverFinish(payload_data);
}

void Online::SignalScoreMessage(SmartBitStream& payload_data)
{
    if(Server::m_state>0)Server::SignalScoreMessage(payload_data);
    else Client::SignalScoreMessage(payload_data);
}

void Online::SignalDataCRCMessage(SmartBitStream& payload_data)
{
    if(Server::m_state>0)Server::SignalDataCRCMessage(payload_data);
    else Client::SignalDataCRCMessage(payload_data);
}

void Online::SignalSyncAnimationMessage(SmartBitStream& payload_data)
{
    Server::SignalSyncAnimationMessage(payload_data);
}

#include "../intquantizer.hpp"
#pragma bss_seg(push, ".bss$NQ1")
IntQuantizer Online::m_driverNumberQuantizer;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$NQ2")
IntQuantizer onlinePositionPriorityQuantizer;
#pragma bss_seg(pop)

#include <new>
#include <cstring>
extern IntQuantizer messageTypeQuantizer;

void Online::SplitPacket(MessageTypesEnum type,SmartBitStream& bitstream_data,bTList<SplitPacketNode>& splitPackets)
{
    const int bytes=bitstream_data.PcGetInlineByteLength();
    unsigned char numChunks=static_cast<unsigned char>(bytes/243+1);
    numChunks+=bytes%243+static_cast<int>(numChunks)*5>243;
    for(unsigned char index=1;index<=numChunks;++index) {
        void* memory=::operator new[](sizeof(SplitPacketNode));
        SplitPacketNode* packet=memory?::new(memory) SplitPacketNode:0;
        AddMessageType(packet->data,type);
        packet->data.AddBits(0,8-messageTypeQuantizer.GetNumBits());
        packet->chunk=index;
        packet->data.AddByte(index);
        packet->totalChunks=numChunks;
        packet->data.AddByte(numChunks);
        packet->totalBits=static_cast<unsigned short>(index<numChunks?1904:bitstream_data.GetBitLengthRemaining());
        packet->data.AddShort(static_cast<short>(packet->totalBits));
        int bytesThisPacket;
        if(index<numChunks) bytesThisPacket=238;
        else {
            const float length=static_cast<float>(bitstream_data.GetBitLengthRemaining())/8;
            const int whole=static_cast<int>(length);
            bytesThisPacket=static_cast<int>(whole<length?whole+1.0f:static_cast<float>(whole));
        }
        if(index==numChunks && bytesThisPacket>0) --bytesThisPacket;
        unsigned char buffer[243]={0};
        for(int i=0;i<bytesThisPacket;++i) buffer[i]=bitstream_data.GetByte();
        for(int i=0;i<bytesThisPacket;++i) packet->data.AddByte(buffer[i]);
        if(index==numChunks && bitstream_data.GetBitLengthRemaining()!=0) {
            const int bits=bitstream_data.GetBitLengthRemaining();
            packet->data.AddBits(bitstream_data.GetBits(bits),bits);
        }
        splitPackets.AddTail(packet);
    }
}

bool Online::ReceiveChunk(SmartBitStream& bitstream_data,bTList<SplitPacketNode>& splitPackets)
{
    void* memory=::operator new[](sizeof(SplitPacketNode));
    SplitPacketNode* packet=memory?::new(memory) SplitPacketNode:0;
    bitstream_data.GetBits(8-messageTypeQuantizer.GetNumBits());
    packet->chunk=bitstream_data.GetByte();
    packet->totalChunks=bitstream_data.GetByte();
    packet->totalBits=static_cast<unsigned short>(bitstream_data.GetShort());
    unsigned char buffer[243]={0};
    const float length=static_cast<float>(bitstream_data.GetBitLengthRemaining())/8;
    const int whole=static_cast<int>(length);
    const int bytes=static_cast<int>(whole<length?whole+1.0f:static_cast<float>(whole));
    if(bytes>0) {
        bitstream_data.GetRawDataWithoutSize(reinterpret_cast<char*>(buffer),bytes);
        packet->data.AddRawDataWithoutSize(reinterpret_cast<const char*>(buffer),bytes);
    }
    const int bitsLeft=bitstream_data.GetBitLengthRemaining();
    if(bitsLeft==8) packet->data.AddByte(bitstream_data.GetByte());
    else if(bitsLeft>0) packet->data.AddBits(bitstream_data.GetBits(bitsLeft),bitsLeft);
    splitPackets.AddTail(packet);
    return packet->chunk==packet->totalChunks;
}

void Online::JoinPackets(SmartBitStream& joinedPacket,bTList<SplitPacketNode>& splitPackets)
{
    joinedPacket.ClearPacket();
    while(!splitPackets.IsEmpty()) {
        SplitPacketNode* packet=splitPackets.GetHead();
        const unsigned char bytes=static_cast<unsigned char>(packet->totalBits>>3);
        unsigned char buffer[243]={0};
        for(int i=0;i<bytes;++i) buffer[i]=packet->data.GetByte();
        for(int i=0;i<bytes;++i) joinedPacket.AddByte(buffer[i]);
        if(packet->chunk==packet->totalChunks) {
            const unsigned char bits=static_cast<unsigned char>(packet->totalBits-static_cast<unsigned char>(bytes<<3));
            if(bits) joinedPacket.AddBits(packet->data.GetBits(bits),bits);
        }
        splitPackets.RemoveHead();
        delete packet;
    }
}

void Online::Init()
{
    messageTypeQuantizer.Init("m_messageTypeQuantizer",0,15);
    m_driverNumberQuantizer.Init("m_driverNumberQuantizer",0,3);
    onlinePositionPriorityQuantizer.Init("m_driverNumberQuantizer",0,15);
    if(OnlineIsServer) Server::Init();
    else {
        Client::Init();
        ConnectionCore& connection=ConnectionCore::Instance();
        Client::hostConnection=connection.GetPlayer(0);
        Client::m_state=CLIENTSTATE_CONNECTED;
    }
}

void Online::ShowDiagnostics() {}
