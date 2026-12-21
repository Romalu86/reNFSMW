#pragma once
#include <cstring>

// Original declaration 0x019C0514. PC fields +0x400/+0x404/+0x408.
class BitStream
{
    static const int MAX_BITS=8192;
    static const int BIT_DEPTH;
    unsigned char m_buffer[1024];
    int m_bitWritePosition,m_bitReadPosition;
    bool m_isWritePositionPrecise;
    void Reset(bool precise)
    {
        m_buffer[0] = 0;
        m_bitWritePosition = 0;
        m_bitReadPosition = 0;
        m_isWritePositionPrecise = precise;
    }
public:
    BitStream();
    explicit BitStream(bool precise) { Reset(precise); }
    void AddBits(unsigned int value,int bits);
    void GetBits(unsigned int& value,int bits);
    unsigned int GetBits(int bits);
    void PokeBytes(const char* buffer,int count);
    void LoadPacket(const char* buffer,int count)
    {
        std::memcpy(m_buffer,buffer,static_cast<unsigned int>(count));
        m_bitWritePosition=count*8;
        m_isWritePositionPrecise=false;
    }
    void ClearPacket() { Reset(true); }
    int GetBitLength() const;
    int GetByteLength() const;
    // The native Client and Server callers retain this constant-folded inline
    // calculation, whereas the standalone original method reads BIT_DEPTH.
    // Provisional reconstruction helper; no independent source/F credit.
    int PcGetInlineByteLength() const
    {
        float bytes=static_cast<float>(m_bitWritePosition)/8;
        int whole=static_cast<int>(bytes);
        return static_cast<int>(whole<bytes?whole+1.0f:static_cast<float>(whole));
    }
    int GetByteLengthRemaining() const;
    int GetBitLengthRemaining() const;
    char* GetBuffer() const;
    void Clear();
    void Rewind();
};
static_assert(sizeof(BitStream)==1036,"PC BitStream object size 0x40C");

// R09 PC 00732DE0: original header definition.
inline unsigned int BitStream::GetBits(int bits)
{
    unsigned int value=0; GetBits(value,bits); return value;
}

// R09 PC 00732E00: original header definition.
inline int BitStream::GetByteLength() const
{
    float bytes=static_cast<float>(m_bitWritePosition)/BIT_DEPTH; int whole=static_cast<int>(bytes); return static_cast<int>(whole<bytes?whole+1.0f:static_cast<float>(whole));
}

// R09 PC 00732E40: original header definition.
inline int BitStream::GetByteLengthRemaining() const
{
    float bytes=static_cast<float>(m_bitWritePosition-m_bitReadPosition)/BIT_DEPTH; int whole=static_cast<int>(bytes); return static_cast<int>(whole<bytes?whole+1.0f:static_cast<float>(whole));
}

// R09 PC 00732E90: original header definition.
inline char* BitStream::GetBuffer() const
{
    return reinterpret_cast<char*>(const_cast<unsigned char*>(m_buffer));
}

// R09 PC 0078A2F0: original header definition.
inline int BitStream::GetBitLengthRemaining() const
{
    return m_bitWritePosition-m_bitReadPosition;
}

// R09 PC 0078A300: original header definition.
inline void BitStream::Rewind()
{
    m_bitReadPosition=0;
}
