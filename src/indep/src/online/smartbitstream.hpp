#pragma once
#include "bitstream.hpp"
#include "floatquantizer.hpp"
#include "intquantizer.hpp"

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
    void AddRawData(const char* data,int num_bytes);
    int GetRawData(char* buffer,int bufsize);
    void AddTerminatedString(const char* text);
    void GetTerminatedString(char* buffer,int bufsize);
    void AddRawDataWithoutSize(const char* data,int num_bytes);
    int GetRawDataWithoutSize(char* buffer,int num_bytes);
    void AddFloat(float value);
    void GetFloat(float& value);
    float GetFloat();
};

inline void SmartBitStream::AddQuantizedFloat(float value,FloatQuantizer& quantizer)
{
    AddBits(quantizer.Pack(value),quantizer.GetNumBits());
}

inline void SmartBitStream::AddQuantizedInt(int value,IntQuantizer& quantizer)
{
    AddBits(quantizer.Pack(value),quantizer.GetNumBits());
}

inline void SmartBitStream::AddBool(bool value)
{
    AddBits(value,1);
}

inline void SmartBitStream::AddByte(unsigned char value)
{
    AddBits(value,8);
}

inline void SmartBitStream::AddShort(short value)
{
    AddBits(value,16);
}

inline void SmartBitStream::AddInt(int value)
{
    AddBits(value,32);
}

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

inline void SmartBitStream::GetQuantizedInt(int& value,IntQuantizer& quantizer)
{
    value=quantizer.UnPack(GetBits(quantizer.GetNumBits()));
}

inline int SmartBitStream::GetQuantizedInt(IntQuantizer& quantizer)
{
    return quantizer.UnPack(GetBits(quantizer.GetNumBits()));
}

inline void SmartBitStream::GetBool(bool& value)
{
    value=GetBits(1)!=0;
}

inline bool SmartBitStream::GetBool()
{
    return GetBits(1)==1;
}

inline void SmartBitStream::GetByte(unsigned char& value)
{
    value=static_cast<unsigned char>(GetBits(8));
}

inline unsigned char SmartBitStream::GetByte()
{
    return static_cast<unsigned char>(GetBits(8));
}

inline short SmartBitStream::GetShort()
{
    return static_cast<short>(GetBits(16));
}

inline int SmartBitStream::GetInt()
{
    return static_cast<int>(GetBits(32));
}

inline void SmartBitStream::AddRawDataWithoutSize(const char* data,int num_bytes)
{
    for(int i=0;i<num_bytes;++i)AddByte(static_cast<unsigned char>(data[i]));
}
