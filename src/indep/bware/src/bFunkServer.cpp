#include "bFunk.hpp"
#include "bware.hpp"
#include <cstring>
#include <cstddef>
#include <new>

static_assert(sizeof(bFunkPacketHeader) == 28, "PC packet header stride");
static_assert(sizeof(bFunkPacket) == 2044, "PC packet-array stride");
static_assert(sizeof(bFunkServer) == 0x2D0, "PC server size");
static_assert(sizeof(bFunkServerPlatform) == 0x2E0, "PC platform server size");

// Original global, PC 00910EE0. The emitted startup initializer makes the
// sentinel self-referential; this declaration records the same initial state.
bTList<bFunkServer> bFunkServerList;

// PC 00462540..004625D9. PS2 __11bFunkServerPCc.
bFunkServer::bFunkServer(const char* name)
{
    NameHash = bStringHash(name);
    std::memset(Name, 0, sizeof(Name));
    bStrNCpy(Name, name, 63);
    std::memset(FunctionTypes, 0, sizeof(FunctionTypes));
    std::memset(FunctionTable, 0, sizeof(FunctionTable));
    bNode* head = &bFunkServerList.HeadNode;
    Prev = head->Prev;
    head->Prev->Next = this;
    head->Prev = this;
    Next = head;
}

// PC 004625F0..00462601. PS2 _$_11bFunkServer.
bFunkServer::~bFunkServer()
{
    bNode::Remove();
}

// PC 0045D0D0..0045D0F1. PS2 AddASync__11bFunkServeriPFPCvi_v.
void bFunkServer::AddASync(int number, bFunkHandleASyncFunction function)
{
    if (number >= 0 && number < 128)
    {
        FunctionTypes[number] = 0;
        FunctionTable[number] = reinterpret_cast<void*>(function);
    }
}

// PC 0045D100..0045D121. PS2 AddSync__11bFunkServeriPFPCviPv_i.
void bFunkServer::AddSync(int number, bFunkHandleSyncFunction function)
{
    if (number >= 0 && number < 128)
    {
        FunctionTypes[number] = 1;
        FunctionTable[number] = reinterpret_cast<void*>(function);
    }
}

// PC 0045D130..0045D14C. PS2 Remove__11bFunkServeri.
void bFunkServer::Remove(int function_num)
{
    if (function_num >= 0 && function_num < 128)
        FunctionTable[function_num] = 0;
}

// PC 0045D150..0045D275. PS2 ProcessPacket__11bFunkServerPC11bFunkPacket.
void bFunkServer::ProcessPacket(const bFunkPacket* packet)
{
    bFunkPacket returnPacket;
    int number = packet->FunctionNum;
    if (packet->Type == 0)
    {
        if (FunctionTypes[number] == 0 && FunctionTable[number])
            reinterpret_cast<bFunkHandleASyncFunction>(FunctionTable[number])(packet->Data, packet->TotalSize - 28);
        else if (FunctionTypes[number] == 1 && FunctionTable[number])
            reinterpret_cast<bFunkHandleSyncFunction>(FunctionTable[number])(packet->Data, packet->TotalSize - 28, 0);
    }
    else if (packet->Type == 1)
    {
        int result;
        if (!FunctionTable[number])
            result = -4;
        else if (!FunctionTypes[number])
        {
            reinterpret_cast<bFunkHandleASyncFunction>(FunctionTable[number])(packet->Data, packet->TotalSize - 28);
            result = 0;
        }
        else
            result = reinterpret_cast<bFunkHandleSyncFunction>(FunctionTable[number])(packet->Data, packet->TotalSize - 28, returnPacket.Data);
        returnPacket.InitReturnPacketHeader(packet, result);
        DeliverPacket(&returnPacket);
    }
    else if (packet->Type == 2)
    {
        if (packet->ReturnCode > 0)
            std::memcpy(reinterpret_cast<void*>(packet->ReturnBufferAddress), packet->Data, packet->ReturnCode);
        *reinterpret_cast<int*>(packet->ReturnCodeAddress) = packet->ReturnCode;
    }
}

// PC 00462610..0046264B. PS2 bFunkFindServer__FUi.
bFunkServer* bFunkFindServer(unsigned int server_hash)
{
    for (bFunkServer* server = static_cast<bFunkServer*>(bFunkServerList.HeadNode.Next);
         server != static_cast<bFunkServer*>(&bFunkServerList.HeadNode);
         server = static_cast<bFunkServer*>(server->Next))
    {
        if (server->NameHash == server_hash)
            return server;
    }
    return 0;
}

// PC 00462650..0046266F. PS2 CanDeliverPacket__11bFunkServerUi.
bool bFunkServer::CanDeliverPacket(unsigned int server_hash)
{
    if (server_hash == NameHash || bFunkFindServer(server_hash) != 0) return true;
    return false;
}

// PC 00462670..004626AB. PS2 DeliverPacket__11bFunkServerP11bFunkPacket.
bool bFunkServer::DeliverPacket(bFunkPacket* packet)
{
    if (packet->DestServer == NameHash)
    {
        ProcessPacket(packet);
        return true;
    }
    bFunkServer* server = bFunkFindServer(packet->DestServer);
    if (server)
    {
        server->ProcessPacket(packet);
        return true;
    }
    return false;
}

// PC 004626B0..00462789. PS2 __19bFunkServerPlatformPCci.
bFunkServerPlatform::bFunkServerPlatform(const char* name, int max_receive_packets) : bFunkServer(name)
{
    MaxReceivePackets = max_receive_packets;
    NextReceivePacketNum = 0;
    ProcessingPacket = false;
    pReceivePackets = static_cast<bFunkPacket*>(::operator new[](static_cast<unsigned int>(max_receive_packets) * 2044u));
    for (int i = 0; i < MaxReceivePackets; ++i)
        pReceivePackets[i].TotalSize = 0;
    char packetName[128];
    bStrNCpy(packetName, name, 127);
}

// PC 00462790..004627DF. PS2 _$_19bFunkServerPlatform.
bFunkServerPlatform::~bFunkServerPlatform()
{
    // Actual release PC still reads Name to its NUL, then invokes the base
    // destructor. It performs no receive-buffer deallocation in this body.
    (void)bStrLen(Name);
}

// PC 0045D280..0045D302. PS2 Service__19bFunkServerPlatform.
int bFunkServerPlatform::Service()
{
    int processed = 0;
    if (!ProcessingPacket)
    {
        for (;;)
        {
            bFunkPacket* packet = &pReceivePackets[NextReceivePacketNum % MaxReceivePackets];
            if (!packet->TotalSize)
                break;
            NextReceivePacketNum = static_cast<int>(static_cast<unsigned int>(NextReceivePacketNum) + 1u);
            ++processed;
            ProcessingPacket = true;
            ProcessPacket(packet);
            ProcessingPacket = false;
            packet->TotalSize = 0;
        }
    }
    return processed;
}

// PC 004627E0..004627E4. PS2 DeliverPacket__19bFunkServerPlatformP11bFunkPacket.
bool bFunkServerPlatform::DeliverPacket(bFunkPacket* packet)
{
    (void)packet;
    return false; // Actual platform vtable target in this release PC binary.
}

// PC 004627F0..0046282D. PS2 bFunkService__Fv.
void bFunkService()
{
    for (bFunkServer* server = static_cast<bFunkServer*>(bFunkServerList.HeadNode.Next);
         server != static_cast<bFunkServer*>(&bFunkServerList.HeadNode);
         server = static_cast<bFunkServer*>(server->Next))
        server->Service();
}
