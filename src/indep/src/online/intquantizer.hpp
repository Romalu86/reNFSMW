#pragma once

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
    int UnPack(unsigned int packed_value);
    int Dequantize(unsigned int value) const;
    int PackAndUnPackTest(int value);
    const char* GetName() const;
};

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
