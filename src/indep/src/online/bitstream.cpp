#include "bitstream.hpp"
#include <cstring>

// PC 0078F8A0 | PS2 __9BitStream
BitStream::BitStream()
{
    Clear();
}
// PC 0078A310 | PS2 AddBits__9BitStreamUii
void BitStream::AddBits(unsigned int value,int bits)
{
    int byte=m_bitWritePosition>>3;
    int offset=m_bitWritePosition&7;
    m_bitWritePosition+=bits;
    value<<=32-bits;
    if(offset)
    {
        int count=8-offset;
        if(count>bits)count=bits;
        bits-=count;
        const volatile unsigned int current=value;
        value<<=count;
        m_buffer[byte++]|=static_cast<unsigned char>(current>>(24+offset));
    }
    if(bits>8)
    {
        while(bits>0)
        {
            m_buffer[byte++]=static_cast<unsigned char>(value>>24);
            value<<=8;
            bits-=8;
        }
    }
    else m_buffer[byte]=static_cast<unsigned char>(value>>24);
}
// PC 0078A3A0 | PS2 GetBits__9BitStreamRUii
void BitStream::GetBits(unsigned int& value,int bits)
{
    const int requested=bits;
    int byte=m_bitReadPosition/8;
    int offset=m_bitReadPosition%8;
    m_bitReadPosition+=bits;
    int count=8-offset;
    if(count>bits)count=bits;
    value=static_cast<unsigned int>(m_buffer[byte++])<<(24+offset);
    bits-=count;
    int shift=24-count;
    while(shift>0)
    {
        value|=static_cast<unsigned int>(m_buffer[byte++])<<shift;
        shift-=8;
        bits-=8;
    }
    if(bits>0)value|=static_cast<unsigned int>(m_buffer[byte])>>(-shift);
    value>>=32-requested;
}
// PC 0078A450 | PS2 PokeBytes__9BitStreamPCci
void BitStream::PokeBytes(const char* buffer,int count)
{
    std::memcpy(m_buffer,buffer,count);
    m_bitWritePosition=count*8;
    m_isWritePositionPrecise=false;
}
// PC 0078A490 | PS2 Clear__9BitStream
void BitStream::Clear()
{
    Reset(true);
}

// Native 008B5E88: separate integer divisor, also used by header methods.
__declspec(selectany) const int BitStream::BIT_DEPTH=8;
