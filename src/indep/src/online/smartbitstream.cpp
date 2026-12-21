#include "smartbitstream.hpp"
#include "../../bware/inc/bware.hpp"

// PC 0078A4B0 | PS2 AddRawData__14SmartBitStreamPCci
void SmartBitStream::AddRawData(const char* data,int size)
{
    AddShort(static_cast<short>(size));
    for(int i=0;i<size;++i)AddByte(static_cast<unsigned char>(data[i]));
}
// PC 0078F8C0 | PS2 GetRawData__14SmartBitStreamPci
int SmartBitStream::GetRawData(char* data,int size )
{
    int count=GetShort();
    for(int i=0;i<count;++i)data[i]=static_cast<char>(GetByte());
    return count;
}
// PC 0078A4F0 | PS2 AddTerminatedString__14SmartBitStreamPCc
void SmartBitStream::AddTerminatedString(const char* string)
{
    AddRawData(string,bStrLen(string));
}
// PC 0078F920 | PS2 GetTerminatedString__14SmartBitStreamPci
void SmartBitStream::GetTerminatedString(char* string,int size)
{
    int count=GetRawData(string,size);
    string[count]=0;
}
// PC 0078F940 | PS2 GetRawDataWithoutSize__14SmartBitStreamPci
int SmartBitStream::GetRawDataWithoutSize(char* data,int size)
{
    for(int i=0;i<size;++i)data[i]=static_cast<char>(GetByte());
    return size;
}
// PC 0078A540 | PS2 AddFloat__14SmartBitStreamf
void SmartBitStream::AddFloat(float value)
{
    AddBits(*reinterpret_cast<unsigned int*>(&value),32);
}
// PC 0078F980 | PS2 GetFloat__14SmartBitStreamRf
void SmartBitStream::GetFloat(float& v)
{
    unsigned int temp=0;
    GetBits(temp,32);
    std::memcpy(&v,&temp,sizeof(v));
}
// PC 0078F9B0 | PS2 GetFloat__14SmartBitStream
float SmartBitStream::GetFloat()
{
    unsigned int bits=0;
    GetBits(bits,32);
    float value;
    std::memcpy(&value,&bits,sizeof(value));
    return value;
}
