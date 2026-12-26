#include "bitstream.hpp"
#include <cstring>

BitStream::BitStream()
{
    Clear();
}

void BitStream::AddBits(unsigned int value,int num_bits)
{
    int byte_num=m_bitWritePosition>>3;
    int bit_offset=m_bitWritePosition&7;
    m_bitWritePosition+=num_bits;
    value<<=32-num_bits;
    if(bit_offset)
    {
        int bit_count=8-bit_offset;
        if(bit_count>num_bits)bit_count=num_bits;
        num_bits-=bit_count;
        const volatile unsigned int current=value;
        value<<=bit_count;
        m_buffer[byte_num++]|=static_cast<unsigned char>(current>>(24+bit_offset));
    }
    if(num_bits>8)
    {
        while(num_bits>0)
        {
            m_buffer[byte_num++]=static_cast<unsigned char>(value>>24);
            value<<=8;
            num_bits-=8;
        }
    }
    else m_buffer[byte_num]=static_cast<unsigned char>(value>>24);
}

void BitStream::GetBits(unsigned int& value,int num_bits)
{
    const int read_len=num_bits;
    int byte_num=m_bitReadPosition/8;
    int bit_offset=m_bitReadPosition%8;
    m_bitReadPosition+=num_bits;
    int bit_count=8-bit_offset;
    if(bit_count>num_bits)bit_count=num_bits;
    value=static_cast<unsigned int>(m_buffer[byte_num++])<<(24+bit_offset);
    num_bits-=bit_count;
    int shift=24-bit_count;
    while(shift>0)
    {
        value|=static_cast<unsigned int>(m_buffer[byte_num++])<<shift;
        shift-=8;
        num_bits-=8;
    }
    if(num_bits>0)value|=static_cast<unsigned int>(m_buffer[byte_num])>>(-shift);
    value>>=32-read_len;
}

void BitStream::PokeBytes(const char* buffer,int num_bytes)
{
    std::memcpy(m_buffer,buffer,num_bytes);
    m_bitWritePosition=num_bytes*8;
    m_isWritePositionPrecise=false;
}

void BitStream::Clear()
{
    Reset(true);
}

__declspec(selectany) const int BitStream::BIT_DEPTH=8;
