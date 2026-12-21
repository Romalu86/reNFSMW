#include "bFunk.hpp"

void (*SendPacketFunction)(bFunkPacketHeader*, const void*, int); // PC 0090E640
void (*ServiceMonitorFunction)(); // PC 0090E644

// PC 0045D060..0045D073. PS2 bSetupMonitorFunctionHooks__FPFP17bFunkPacketHeaderPCvi_vPFv_v.
void bSetupMonitorFunctionHooks(void (*sendPacket)(bFunkPacketHeader*, const void*, int), void (*serviceMonitor)())
{
    SendPacketFunction = sendPacket;
    ServiceMonitorFunction = serviceMonitor;
}

// PC 0045D080..0045D08B. PS2 bSendPacket__FP17bFunkPacketHeaderPCvi.
void bSendPacket(bFunkPacketHeader* header, const void* data, int size)
{
    if (SendPacketFunction)
        SendPacketFunction(header, data, size);
}

// PC 0045D090..0045D09B. PS2 bMonitorService__Fv.
void bMonitorService()
{
    if (ServiceMonitorFunction)
        ServiceMonitorFunction();
}

// PC 0045D0A0..0045D0C0. PS2 CalculateChecksum__17bFunkPacketHeaderPCvi.
unsigned short bFunkPacketHeader::CalculateChecksum(const void* data, int data_size)
{
    unsigned short checksum = 0;
    for (int i = 0; i < data_size; ++i)
        checksum = static_cast<unsigned short>(checksum + static_cast<const unsigned char*>(data)[i]);
    return checksum;
}

// PC 00462520..00462521. Original bRefreshTweaker__Fv; native release no-op.
void bRefreshTweaker()
{
}

// Native PC release implementation has no observable packet operation.
void bFunkCallASync(const char* server_name ,int function_num ,const void* data ,int size )
{
}

// Native004624D0 keeps both terminator scans before returning0.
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

// R26 full PC 0045CB40..0045CB45.
int bFunkPacketHeader::GetType() const
{
    return Type;
}

// R26 full PC 0045CB50..0045CB54.
int bFunkPacketHeader::GetTotalSize() const
{
    return TotalSize;
}

// R26 full PC 0045CB60..0045CB67.
int bFunkPacketHeader::GetDataSize() const
{
    return static_cast<int>(TotalSize) - 0x1C;
}

// R26 full PC 0045CB70..0045CB74.
unsigned char* bFunkPacketHeader::GetData() const
{
    return reinterpret_cast<unsigned char*>(const_cast<bFunkPacketHeader*>(this) + 1);
}

// R26 full PC 0045CB80..0045CB8D.
void bFunkPacketHeader::SetDataSize(int size)
{
    TotalSize = static_cast<unsigned short>(static_cast<unsigned int>(size) + 0x1Cu);
}

// R26 full PC 0045CB90..0045CB9B.
void bFunkPacketHeader::SetTotalSize(int size)
{
    TotalSize = static_cast<unsigned short>(size);
}

// R26 full PC 0045CBA0..0045CBEB.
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

// R26 full PC004624B0..004624B6. The release service returns disconnected(-5).
// Six actual arguments are corroborated by native callers652A40/652A70.
int bFunkCallSync(const char* server_name , int function_num , const void* data , int size ,
                  void* return_data , int max_return_size )
{
    return -5;
}

// PC 00462500..00462519. Complete retail symbol-filename scan; provisional name.
// This native body consumes the zero-terminated text and makes no service call.
void ScanSymbolFilename(const char* filename)
{
    if (filename && *filename)
    {
        do { ++filename; } while (*filename);
    }
}
