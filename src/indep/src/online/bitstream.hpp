#pragma once
#include <cstring>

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
    void AddBits(unsigned int value,int num_bits);
    void GetBits(unsigned int& value,int num_bits);
    unsigned int GetBits(int num_bits);
    void PokeBytes(const char* buffer,int num_bytes);
    void LoadPacket(const char* buffer,int count)
    {
        std::memcpy(m_buffer,buffer,static_cast<unsigned int>(count));
        m_bitWritePosition=count*8;
        m_isWritePositionPrecise=false;
    }
    void ClearPacket() { Reset(true); }
    int GetBitLength() const;
    int GetByteLength() const;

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

inline unsigned int BitStream::GetBits(int num_bits)
{
    unsigned int value=0; GetBits(value,num_bits); return value;
}

inline int BitStream::GetByteLength() const
{
    float bytes=static_cast<float>(m_bitWritePosition)/BIT_DEPTH; int whole=static_cast<int>(bytes); return static_cast<int>(whole<bytes?whole+1.0f:static_cast<float>(whole));
}

inline int BitStream::GetByteLengthRemaining() const
{
    float bytes=static_cast<float>(m_bitWritePosition-m_bitReadPosition)/BIT_DEPTH; int whole=static_cast<int>(bytes); return static_cast<int>(whole<bytes?whole+1.0f:static_cast<float>(whole));
}

inline char* BitStream::GetBuffer() const
{
    return reinterpret_cast<char*>(const_cast<unsigned char*>(m_buffer));
}

inline int BitStream::GetBitLengthRemaining() const
{
    return m_bitWritePosition-m_bitReadPosition;
}

inline void BitStream::Rewind()
{
    m_bitReadPosition=0;
}
