#include "intquantizer.hpp"
#include "../../bware/inc/bware.hpp"

IntQuantizer::IntQuantizer()
{
    m_numBits=0;m_minValue=0;m_maxValue=0;m_minValuePacked=0;m_maxValuePacked=0;
    m_isInitialized=false;
    bStrCpy(m_name,"");
}

IntQuantizer::~IntQuantizer()
{
}

void IntQuantizer::Init(const char* name,int min_value,int max_value)
{
    bStrCpy(m_name,name);
    m_minValue=min_value;m_maxValue=max_value;
    unsigned int values=static_cast<unsigned int>(max_value)-static_cast<unsigned int>(min_value)+1;
    m_numBits=0;
    if(values)
        do { ++m_numBits; } while((1U<<m_numBits)<values);
    m_minValuePacked=max_value+1;
    m_maxValuePacked=min_value-1;
    m_isInitialized=true;
}

unsigned int IntQuantizer::Pack(int value)
{
    if(value<m_minValue)value=m_minValue;
    if(value>m_maxValue)value=m_maxValue;
    return static_cast<unsigned int>(value)-static_cast<unsigned int>(m_minValue);
}

int IntQuantizer::UnPack(unsigned int packed_value)
{
    return Dequantize(packed_value);
}

int IntQuantizer::PackAndUnPackTest(int value)
{
    return UnPack(Pack(value));
}
