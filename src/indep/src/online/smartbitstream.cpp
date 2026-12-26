#include "smartbitstream.hpp"
#include "../../bware/inc/bware.hpp"

void SmartBitStream::AddRawData(const char* data,int num_bytes)
{
    AddShort(static_cast<short>(num_bytes));
    for(int i=0;i<num_bytes;++i)AddByte(static_cast<unsigned char>(data[i]));
}

int SmartBitStream::GetRawData(char* buffer,int bufsize )
{
    int count=GetShort();
    for(int i=0;i<count;++i)buffer[i]=static_cast<char>(GetByte());
    return count;
}

void SmartBitStream::AddTerminatedString(const char* text)
{
    AddRawData(text,bStrLen(text));
}

void SmartBitStream::GetTerminatedString(char* buffer,int bufsize)
{
    int count=GetRawData(buffer,bufsize);
    buffer[count]=0;
}

int SmartBitStream::GetRawDataWithoutSize(char* buffer,int num_bytes)
{
    for(int i=0;i<num_bytes;++i)buffer[i]=static_cast<char>(GetByte());
    return num_bytes;
}

void SmartBitStream::AddFloat(float value)
{
    AddBits(*reinterpret_cast<unsigned int*>(&value),32);
}

void SmartBitStream::GetFloat(float& value)
{
    unsigned int floatBits=0;
    GetBits(floatBits,32);
    std::memcpy(&value,&floatBits,sizeof(value));
}

float SmartBitStream::GetFloat()
{
    unsigned int bits=0;
    GetBits(bits,32);
    float value;
    std::memcpy(&value,&bits,sizeof(value));
    return value;
}
