#pragma once
#include "bitstream.hpp"
#include "floatquantizer.hpp"
#include "intquantizer.hpp"

// Original declaration FDR32 0x019C0BF8, no additional data members.
class SmartBitStream : public BitStream
{
public:
    SmartBitStream() {}
    explicit SmartBitStream(bool precise) : BitStream(precise) {}
    void AddQuantizedFloat(float value,FloatQuantizer& quantizer);
    void GetQuantizedFloat(float& value,FloatQuantizer& quantizer);
    float GetQuantizedFloat(FloatQuantizer& quantizer);
    void AddQuantizedInt(int value,IntQuantizer& quantizer);
    void GetQuantizedInt(int& value,IntQuantizer& quantizer);
    int GetQuantizedInt(IntQuantizer& quantizer);
    void AddBool(bool value);
    void GetBool(bool& value);
    bool GetBool();
    void AddByte(unsigned char value);
    void GetByte(unsigned char& value);
    unsigned char GetByte();
    void AddShort(short value);
    void GetShort(short& value);
    short GetShort();
    void AddInt(int value);
    void GetInt(int& value);
    int GetInt();
    void AddRawData(const char* data,int size);
    int GetRawData(char* data,int size);
    void AddTerminatedString(const char* string);
    void GetTerminatedString(char* string,int size);
    void AddRawDataWithoutSize(const char* data,int size);
    int GetRawDataWithoutSize(char* data,int size);
    void AddFloat(float value);
    void GetFloat(float& value);
    float GetFloat();
};

// R09 PC 00732EF0: original header definition.
inline void SmartBitStream::AddQuantizedFloat(float value,FloatQuantizer& quantizer)
{
    AddBits(quantizer.Pack(value),quantizer.GetNumBits());
}

// R09 PC 00732F60: original header definition.
inline void SmartBitStream::AddQuantizedInt(int value,IntQuantizer& quantizer)
{
    AddBits(quantizer.Pack(value),quantizer.GetNumBits());
}

// R09 PC 00733000: original header definition.
inline void SmartBitStream::AddBool(bool value)
{
    AddBits(value,1);
}

// R09 PC 00733070: original header definition.
inline void SmartBitStream::AddByte(unsigned char value)
{
    AddBits(value,8);
}

// R09 PC 007330D0: original header definition.
inline void SmartBitStream::AddShort(short value)
{
    AddBits(value,16);
}

// R09 PC 00733100: original header definition.
inline void SmartBitStream::AddInt(int value)
{
    AddBits(value,32);
}

// R09 PC 00732F20: original header definition.
inline void SmartBitStream::GetQuantizedFloat(float& value,FloatQuantizer& quantizer)
{
    value=quantizer.UnPack(GetBits(quantizer.GetNumBits()));
}

inline float SmartBitStream::GetQuantizedFloat(FloatQuantizer& quantizer)
{
    float value;
    GetQuantizedFloat(value,quantizer);
    return value;
}

// R09 PC 00732F90: original header definition.
inline void SmartBitStream::GetQuantizedInt(int& value,IntQuantizer& quantizer)
{
    value=quantizer.UnPack(GetBits(quantizer.GetNumBits()));
}

// R09 PC 00732FD0: original header definition.
inline int SmartBitStream::GetQuantizedInt(IntQuantizer& quantizer)
{
    return quantizer.UnPack(GetBits(quantizer.GetNumBits()));
}

// R09 PC 00733010: original header definition.
inline void SmartBitStream::GetBool(bool& value)
{
    value=GetBits(1)!=0;
}

// R09 PC 00733040: original header definition.
inline bool SmartBitStream::GetBool()
{
    return GetBits(1)==1;
}

// R09 PC 00733080: original header definition.
inline void SmartBitStream::GetByte(unsigned char& value)
{
    value=static_cast<unsigned char>(GetBits(8));
}

// R09 PC 007330B0: original header definition.
inline unsigned char SmartBitStream::GetByte()
{
    return static_cast<unsigned char>(GetBits(8));
}

// R09 PC 007330E0: original header definition.
inline short SmartBitStream::GetShort()
{
    return static_cast<short>(GetBits(16));
}

// R09 PC 00733110: original header definition.
inline int SmartBitStream::GetInt()
{
    return static_cast<int>(GetBits(32));
}

// PC 0078A510 | PS2 AddRawDataWithoutSize__14SmartBitStreamPCci
inline void SmartBitStream::AddRawDataWithoutSize(const char* data,int size)
{
    for(int i=0;i<size;++i)AddByte(static_cast<unsigned char>(data[i]));
}
