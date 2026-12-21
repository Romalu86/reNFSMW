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

// Whole native794180; the five-byte fragment header shares the first byte
// with the message quantizer. Preserve its extra final fragment calculation.
void Online::SplitPacket(MessageTypesEnum type,SmartBitStream& input,bTList<SplitPacketNode>& packets)
{
    const int bytes=input.PcGetInlineByteLength();
    unsigned char chunks=static_cast<unsigned char>(bytes/243+1);
    chunks+=bytes%243+static_cast<int>(chunks)*5>243;
    for(unsigned char index=1;index<=chunks;++index) {
        void* memory=::operator new[](sizeof(SplitPacketNode));
        SplitPacketNode* packet=memory?::new(memory) SplitPacketNode:0;
        AddMessageType(packet->data,type);
        packet->data.AddBits(0,8-messageTypeQuantizer.GetNumBits());
        packet->chunk=index;
        packet->data.AddByte(index);
        packet->totalChunks=chunks;
        packet->data.AddByte(chunks);
        packet->totalBits=static_cast<unsigned short>(index<chunks?1904:input.GetBitLengthRemaining());
        packet->data.AddShort(static_cast<short>(packet->totalBits));
        int copyBytes;
        if(index<chunks) copyBytes=238;
        else {
            const float length=static_cast<float>(input.GetBitLengthRemaining())/8;
            const int whole=static_cast<int>(length);
            copyBytes=static_cast<int>(whole<length?whole+1.0f:static_cast<float>(whole));
        }
        if(index==chunks && copyBytes>0) --copyBytes;
        unsigned char buffer[243]={0};
        for(int i=0;i<copyBytes;++i) buffer[i]=input.GetByte();
        for(int i=0;i<copyBytes;++i) packet->data.AddByte(buffer[i]);
        if(index==chunks && input.GetBitLengthRemaining()!=0) {
            const int bits=input.GetBitLengthRemaining();
            packet->data.AddBits(input.GetBits(bits),bits);
        }
        packets.AddTail(packet);
    }
}

bool Online::ReceiveChunk(SmartBitStream& input,bTList<SplitPacketNode>& packets)
{
    void* memory=::operator new[](sizeof(SplitPacketNode));
    SplitPacketNode* packet=memory?::new(memory) SplitPacketNode:0;
    input.GetBits(8-messageTypeQuantizer.GetNumBits());
    packet->chunk=input.GetByte();
    packet->totalChunks=input.GetByte();
    packet->totalBits=static_cast<unsigned short>(input.GetShort());
    unsigned char buffer[243]={0};
    const float length=static_cast<float>(input.GetBitLengthRemaining())/8;
    const int whole=static_cast<int>(length);
    const int bytes=static_cast<int>(whole<length?whole+1.0f:static_cast<float>(whole));
    if(bytes>0) {
        input.GetRawDataWithoutSize(reinterpret_cast<char*>(buffer),bytes);
        packet->data.AddRawDataWithoutSize(reinterpret_cast<const char*>(buffer),bytes);
    }
    const int remaining=input.GetBitLengthRemaining();
    if(remaining==8) packet->data.AddByte(input.GetByte());
    else if(remaining>0) packet->data.AddBits(input.GetBits(remaining),remaining);
    packets.AddTail(packet);
    return packet->chunk==packet->totalChunks;
}

// Whole native794420. Each chunk's bit cursor is consumed, then its node is
// unlinked and released before the next list-head query.
void Online::JoinPackets(SmartBitStream& output,bTList<SplitPacketNode>& packets)
{
    output.ClearPacket();
    while(!packets.IsEmpty()) {
        SplitPacketNode* packet=packets.GetHead();
        const unsigned char bytes=static_cast<unsigned char>(packet->totalBits>>3);
        unsigned char buffer[243]={0};
        for(int i=0;i<bytes;++i) buffer[i]=packet->data.GetByte();
        for(int i=0;i<bytes;++i) output.AddByte(buffer[i]);
        if(packet->chunk==packet->totalChunks) {
            const unsigned char bits=static_cast<unsigned char>(packet->totalBits-static_cast<unsigned char>(bytes<<3));
            if(bits) output.AddBits(packet->data.GetBits(bits),bits);
        }
        packets.RemoveHead();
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
        Client::hostConnection=ConnectionCore::Instance().GetPlayer(0);
        Client::m_state=CLIENTSTATE_CONNECTED;
    }
}

void Online::ShowDiagnostics() {}
