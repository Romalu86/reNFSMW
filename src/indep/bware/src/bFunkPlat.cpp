#include "../../src/Identifiers/CommonValues.hpp"
#include "bFunk.hpp"

void (*SendPacketFunction)(bFunkPacketHeader*, const void*, int);
void (*ServiceMonitorFunction)();

void bSetupMonitorFunctionHooks(void (*sendPacket)(bFunkPacketHeader*, const void*, int), void (*serviceMonitor)())
{
    SendPacketFunction = sendPacket;
    ServiceMonitorFunction = serviceMonitor;
}

void bSendPacket(bFunkPacketHeader* header, const void* data, int size)
{
    if (SendPacketFunction)
        SendPacketFunction(header, data, size);
}

void bMonitorService()
{
    if (ServiceMonitorFunction)
        ServiceMonitorFunction();
}

unsigned short bFunkPacketHeader::CalculateChecksum(const void* data, int data_size)
{
    unsigned short checksum = 0;
    for (int i = 0; i < data_size; ++i)
        checksum = static_cast<unsigned short>(checksum + static_cast<const unsigned char*>(data)[i]);
    return checksum;
}

void bRefreshTweaker()
{
}

void bFunkCallASync(const char* server_name ,int function_num ,const void* data ,int size )
{
}

int bFunkDoesServerExist(const char* server_name)
{
    char pc_server_first=*server_name;
    const char* pc_server_scan=server_name;
    if(pc_server_first) {
        do { ++pc_server_scan; } while(*pc_server_scan);
        if(pc_server_first) {
            pc_server_scan=server_name;
            do { ++pc_server_scan; } while(*pc_server_scan);
        }
    }
    return 0;
}

int bFunkPacketHeader::GetType() const
{
    return Type;
}

int bFunkPacketHeader::GetTotalSize() const
{
    return TotalSize;
}

int bFunkPacketHeader::GetDataSize() const
{
    return static_cast<int>(TotalSize) - BFUNK_PACKET_HEADER_BYTES;
}

unsigned char* bFunkPacketHeader::GetData() const
{
    return reinterpret_cast<unsigned char*>(const_cast<bFunkPacketHeader*>(this) + 1);
}

void bFunkPacketHeader::SetDataSize(int size)
{
    TotalSize = static_cast<unsigned short>(static_cast<unsigned int>(size) + BFUNK_PACKET_HEADER_BYTES_UINT);
}

void bFunkPacketHeader::SetTotalSize(int size)
{
    TotalSize = static_cast<unsigned short>(size);
}

void bFunkPacketHeader::InitReturnPacketHeader(const bFunkPacketHeader* packet, int returnCode)
{
    Type = 2;
    FunctionNum = packet->FunctionNum;
    DestServer = packet->SourceServer;
    SourceServer = packet->DestServer;
    ReturnBufferAddress = packet->ReturnBufferAddress;
    ReturnCodeAddress = packet->ReturnCodeAddress;
    ReturnCode = static_cast<short>(returnCode);
    MaxReturnSize = packet->MaxReturnSize;
    if (returnCode < 0)
        TotalSize = sizeof(*this);
    else
        TotalSize = static_cast<unsigned short>(sizeof(*this) + returnCode);
}

int bFunkCallSync(const char* server_name , int function_num , const void* data , int size ,
                  void* return_data , int max_return_size )
{
    return -5;
}

void ScanSymbolFilename(const char* filename)
{
    if (filename && *filename)
    {
        do { ++filename; } while (*filename);
    }
}
