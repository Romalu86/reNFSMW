#pragma once

// Original declaration 0x017BADD4. PC bool occupies one byte at +0x148.
class FloatQuantizer
{
    char m_name[300];
    int m_numBits;
    float m_minValue,m_maxValue,m_maxError,m_increment,m_minValuePacked,m_maxValuePacked;
    bool m_isInitialized;
public:
    FloatQuantizer();
    ~FloatQuantizer();
    void Init(const char* name,float minimum,float maximum,float error);
    void Init(const char* name,float minimum,float maximum,int bits);
    int GetNumBits() const;
    float GetMinValue() const;
    float GetMaxValue() const;
    float GetMaxError() const;
    unsigned int Pack(float value);
    float UnPack(unsigned int value);
    float PackAndUnPackTest(float value);
    const char* GetName() const;
    void PrintUsageReport();
};
static_assert(sizeof(FloatQuantizer)==332,"PC FloatQuantizer stride 0x14C");

// R09 PC 00732EA0: original header definition.
inline int FloatQuantizer::GetNumBits() const
{
    return m_numBits;
}

// R09 PC 00732EB0: original header definition.
inline float FloatQuantizer::GetMinValue() const
{
    return m_minValue;
}

// R09 PC 00732EC0: original header definition.
inline float FloatQuantizer::GetMaxValue() const
{
    return m_maxValue;
}

// R09 PC 00732ED0: original header definition.
inline float FloatQuantizer::GetMaxError() const
{
    return m_maxError;
}
