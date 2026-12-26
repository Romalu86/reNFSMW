#pragma once
#include "bList.hpp"

struct bFunkPacketHeader
{
    unsigned short TotalSize;
    unsigned char Type;
    unsigned char FunctionNum;
    unsigned int DestServer;
    unsigned int SourceServer;
    unsigned char PacketIDAndChecksum[4];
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
    unsigned int NameHash;
    char Name[64];
    char FunctionTypes[128];
    void* FunctionTable[128];

    bFunkServer(const char* name);
    virtual ~bFunkServer();
    virtual bool CanDeliverPacket(unsigned int destination);
    virtual bool DeliverPacket(bFunkPacket* packet);

    virtual int Service()
    {
        return 0;
    }

    unsigned int GetNameHash()
    {
        return NameHash;
    }

    char* GetName()
    {
        return Name;
    }

    void AddASync(int function_num, bFunkHandleASyncFunction function);
    void AddSync(int function_num, bFunkHandleSyncFunction function);
    void Remove(int number);
    void ProcessPacket(const bFunkPacket* packet);
};

class bFunkServerPlatform : public bFunkServer
{
public:
    int MaxReceivePackets;
    int NextReceivePacketNum;
    bool ProcessingPacket;
    unsigned char AlignmentPadding[3];
    bFunkPacket* pReceivePackets;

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

void bFunkCallASync(const char* server_name,int function_num,const void* data,int size);
int bFunkDoesServerExist(const char* server_name);

int bFunkCallSync(const char* server_name, int function_num, const void* data, int size, void* return_data, int max_return_size);

void ScanSymbolFilename(const char* filename);
