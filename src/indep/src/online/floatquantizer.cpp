#include "floatquantizer.hpp"
#include "../../bware/inc/bware.hpp"
#include <cfloat>

// PC 0078A550 | PS2 __14FloatQuantizer
FloatQuantizer::FloatQuantizer()
{
    m_numBits=0;m_minValue=0.0f;m_maxValue=0.0f;m_maxError=0.0f;
    m_increment=0.0f;m_minValuePacked=0.0f;m_maxValuePacked=0.0f;
    m_isInitialized=false;
    bStrCpy(m_name,"");
}
// PC 0078A5A0 | PS2 _$_14FloatQuantizer
FloatQuantizer::~FloatQuantizer()
{
}
// PC 0078A5B0 | PS2 Init__14FloatQuantizerPCcfff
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
// PC 0078A670 | PS2 Init__14FloatQuantizerPCcffi
void FloatQuantizer::Init(const char* name,float minimum,float maximum,int bits)
{
    bStrCpy(m_name,name);
    m_minValue=minimum;m_maxValue=maximum;m_numBits=bits;
    m_increment=(maximum-minimum)/static_cast<float>((1U<<bits)-1);
    m_maxError=m_increment*0.5f;
    m_minValuePacked=FLT_MAX;m_maxValuePacked=-FLT_MAX;
    m_isInitialized=true;
}
// PC 0078A700 | PS2 Pack__14FloatQuantizerf
unsigned int FloatQuantizer::Pack(float value)
{
    if(value<m_minValue)value=m_minValue;
    if(value>m_maxValue)value=m_maxValue;
    return static_cast<unsigned int>((value-m_minValue)/m_increment+0.5f);
}
// PC 0078A750 | PS2 UnPack__14FloatQuantizerUi
float FloatQuantizer::UnPack(unsigned int value)
{
    float result=value*m_increment+m_minValue;
    if(result<m_minValue)result=m_minValue;
    if(result>m_maxValue)result=m_maxValue;
    return result;
}
// PC 0078A7A0 | PS2 PackAndUnPackTest__14FloatQuantizerf
float FloatQuantizer::PackAndUnPackTest(float value)
{
    return UnPack(Pack(value));
}
// PC 0078A840 | PS2 PrintUsageReport__14FloatQuantizer
void FloatQuantizer::PrintUsageReport()
{
}
