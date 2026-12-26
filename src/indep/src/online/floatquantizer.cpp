#include "floatquantizer.hpp"
#include "../../bware/inc/bware.hpp"
#include <cfloat>

FloatQuantizer::FloatQuantizer()
{
    m_numBits=0;m_minValue=0.0f;m_maxValue=0.0f;m_maxError=0.0f;
    m_increment=0.0f;m_minValuePacked=0.0f;m_maxValuePacked=0.0f;
    m_isInitialized=false;
    bStrCpy(m_name,"");
}

FloatQuantizer::~FloatQuantizer()
{
}

void FloatQuantizer::Init(const char* name,float minimum,float maximum,float error)
{
    bStrCpy(m_name,name);
    m_minValue=minimum;m_maxValue=maximum;m_maxError=error;
    m_increment=error+error;
    float range=maximum-minimum;
    unsigned int values=static_cast<unsigned int>(range/m_increment+0.5)+1;
    m_numBits=0;
    unsigned int capacity=0;
    if(values)
        do { ++m_numBits;capacity=1U<<m_numBits; } while(capacity<values);
    m_increment=range/static_cast<float>(capacity-1);
    m_maxError=m_increment*0.5f;
    m_minValuePacked=FLT_MAX;m_maxValuePacked=-FLT_MAX;
    m_isInitialized=true;
}

void FloatQuantizer::Init(const char* name,float minimum,float maximum,int bits)
{
    bStrCpy(m_name,name);
    m_minValue=minimum;m_maxValue=maximum;m_numBits=bits;
    m_increment=(maximum-minimum)/static_cast<float>((1U<<bits)-1);
    m_maxError=m_increment*0.5f;
    m_minValuePacked=FLT_MAX;m_maxValuePacked=-FLT_MAX;
    m_isInitialized=true;
}

unsigned int FloatQuantizer::Pack(float value)
{
    if(value<m_minValue)value=m_minValue;
    if(value>m_maxValue)value=m_maxValue;
    return static_cast<unsigned int>((value-m_minValue)/m_increment+0.5f);
}

float FloatQuantizer::UnPack(unsigned int packed_value)
{
    float result=packed_value*m_increment+m_minValue;
    if(result<m_minValue)result=m_minValue;
    if(result>m_maxValue)result=m_maxValue;
    return result;
}

float FloatQuantizer::PackAndUnPackTest(float value)
{
    return UnPack(Pack(value));
}

void FloatQuantizer::PrintUsageReport()
{
}
