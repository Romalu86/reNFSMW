#pragma once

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
    float UnPack(unsigned int packed_value);
    float PackAndUnPackTest(float value);
    const char* GetName() const;
    void PrintUsageReport();
};

inline int FloatQuantizer::GetNumBits() const
{
    return m_numBits;
}

inline float FloatQuantizer::GetMinValue() const
{
    return m_minValue;
}

inline float FloatQuantizer::GetMaxValue() const
{
    return m_maxValue;
}

inline float FloatQuantizer::GetMaxError() const
{
    return m_maxError;
}
