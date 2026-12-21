#pragma once

// Original declaration 0x017BADE0. PC bool occupies one byte at +0x140.
class IntQuantizer
{
    char m_name[300];
    int m_numBits,m_minValue,m_maxValue,m_minValuePacked,m_maxValuePacked;
    bool m_isInitialized;
public:
    IntQuantizer();
    ~IntQuantizer();
    void Init(const char* name,int minimum,int maximum);
    int GetNumBits() const;
    int GetMinValue() const;
    int GetMaxValue() const;
    unsigned int Pack(int value);
    int UnPack(unsigned int value);
    int Dequantize(unsigned int value) const;
    int PackAndUnPackTest(int value);
    const char* GetName() const;
};
static_assert(sizeof(IntQuantizer)==324,"PC IntQuantizer stride 0x144");

// R09 PC 00732EE0: original header definition.
inline int IntQuantizer::GetNumBits() const
{
    return m_numBits;
}

inline int IntQuantizer::GetMinValue() const
{
    return m_minValue;
}

inline int IntQuantizer::GetMaxValue() const
{
    return m_maxValue;
}

inline int IntQuantizer::Dequantize(unsigned int value) const
{
    return static_cast<int>(value + static_cast<unsigned int>(m_minValue));
}
