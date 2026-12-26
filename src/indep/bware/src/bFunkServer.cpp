#include "bFunk.hpp"
#include "bware.hpp"
#include <cstring>
#include <cstddef>
#include <new>

bTList<bFunkServer> bFunkServerList;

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

bFunkServer::~bFunkServer()
{
    bNode::Remove();
}

void bFunkServer::AddASync(int function_num, bFunkHandleASyncFunction function)
{
    if (function_num >= 0 && function_num < 128)
    {
        FunctionTypes[function_num] = 0;
        FunctionTable[function_num] = reinterpret_cast<void*>(function);
    }
}

void bFunkServer::AddSync(int function_num, bFunkHandleSyncFunction function)
{
    if (function_num >= 0 && function_num < 128)
    {
        FunctionTypes[function_num] = 1;
        FunctionTable[function_num] = reinterpret_cast<void*>(function);
    }
}

void bFunkServer::Remove(int function_num)
{
    if (function_num >= 0 && function_num < 128)
        FunctionTable[function_num] = 0;
}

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

bool bFunkServer::CanDeliverPacket(unsigned int server_hash)
{
    if (server_hash == NameHash || bFunkFindServer(server_hash) != 0) return true;
    return false;
}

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

bFunkServerPlatform::~bFunkServerPlatform()
{

    (void)bStrLen(Name);
}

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

bool bFunkServerPlatform::DeliverPacket(bFunkPacket* packet)
{
    (void)packet;
    return false;
}

void bFunkService()
{
    for (bFunkServer* server = static_cast<bFunkServer*>(bFunkServerList.HeadNode.Next);
         server != static_cast<bFunkServer*>(&bFunkServerList.HeadNode);
         server = static_cast<bFunkServer*>(server->Next))
        server->Service();
}
