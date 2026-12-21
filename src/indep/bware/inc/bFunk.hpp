#pragma once
#include "bList.hpp"

struct bFunkPacketHeader
{
    unsigned short TotalSize;
    unsigned char Type;
    unsigned char FunctionNum;
    unsigned int DestServer;
    unsigned int SourceServer;
    unsigned char UnusedHeader12[4]; // PC +0C..+0F; no member accesses proved here.
    unsigned int ReturnBufferAddress;
    unsigned int ReturnCodeAddress;
    short ReturnCode;
    short MaxReturnSize;

    int GetType() const;
    int GetTotalSize() const;
    int GetDataSize() const;
    unsigned char* GetData() const;
    void SetDataSize(int size);
    void SetTotalSize(int size);
    static unsigned short CalculateChecksum(const void* data, int size);
    // R26 restores the complete native method; exact definition scope remains provisional.
    void InitReturnPacketHeader(const bFunkPacketHeader* packet, int returnCode);
};

struct bFunkPacket : public bFunkPacketHeader
{
    unsigned char Data[2016];
};

typedef void (*bFunkHandleASyncFunction)(const void*, int);
typedef int (*bFunkHandleSyncFunction)(const void*, int, void*);

class bFunkServer : public bTNode<bFunkServer>
{
public:
    unsigned int NameHash; // PC +0C; vptr +00, bNode +04
    char Name[64]; // +10
    char FunctionTypes[128]; // +50
    void* FunctionTable[128]; // +D0

    bFunkServer(const char* name);
    virtual ~bFunkServer();
    virtual bool CanDeliverPacket(unsigned int destination);
    virtual bool DeliverPacket(bFunkPacket* packet);

    // PC 004625E0..004625E2. PS2 Service__11bFunkServer.
    virtual int Service()
    {
        return 0;
    }

    // PC 0045CBF0..0045CBF3. PS2 GetNameHash__11bFunkServer.
    unsigned int GetNameHash()
    {
        return NameHash;
    }

    // PC 0045CC00..0045CC03. PS2 GetName__11bFunkServer.
    char* GetName()
    {
        return Name;
    }

    void AddASync(int number, bFunkHandleASyncFunction function);
    void AddSync(int number, bFunkHandleSyncFunction function);
    void Remove(int number);
    void ProcessPacket(const bFunkPacket* packet);
};

class bFunkServerPlatform : public bFunkServer
{
public:
    int MaxReceivePackets; // PC +2D0
    int NextReceivePacketNum; // +2D4
    bool ProcessingPacket; // +2D8
    unsigned char AlignmentPadding[3];
    bFunkPacket* pReceivePackets; // +2DC

    bFunkServerPlatform(const char* name, int maxReceivePackets);
    ~bFunkServerPlatform() ;
    bool DeliverPacket(bFunkPacket* packet) ;
    int Service() ;
};

extern bTList<bFunkServer> bFunkServerList;
void bSetupMonitorFunctionHooks(void (*sendPacket)(bFunkPacketHeader*, const void*, int), void (*serviceMonitor)());
void bSendPacket(bFunkPacketHeader* header, const void* data, int size);
void bMonitorService();
bFunkServer* bFunkFindServer(unsigned int nameHash);
void bFunkService();
// Original declaration: PS2 bFunkCallASync__FPCciPCvi, procedure 0x008D59E4;
// corresponding PC call boundary 0x004624A0; complete release no-op restored.
void bFunkCallASync(const char* server_name,int function_num,const void* data,int size);
int bFunkDoesServerExist(const char* server_name);

int bFunkCallSync(const char* server_name, int function_num, const void* data, int size, void* return_data, int max_return_size);

// Native symbol-file boundary; exact original source binding remains provisional.
void ScanSymbolFilename(const char* filename);
