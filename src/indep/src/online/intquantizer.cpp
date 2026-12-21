#include "intquantizer.hpp"
#include "../../bware/inc/bware.hpp"

// PC 0078A1D0 | PS2 __12IntQuantizer
IntQuantizer::IntQuantizer()
{
    m_numBits=0;m_minValue=0;m_maxValue=0;m_minValuePacked=0;m_maxValuePacked=0;
    m_isInitialized=false;
    bStrCpy(m_name,"");
}
// PC 0078A210 | PS2 _$_12IntQuantizer
IntQuantizer::~IntQuantizer()
{
}
// PC 0078A220 | PS2 Init__12IntQuantizerPCcii
void IntQuantizer::Init(const char* name,int minimum,int maximum)
{
    bStrCpy(m_name,name);
    m_minValue=minimum;m_maxValue=maximum;
    unsigned int values=static_cast<unsigned int>(maximum)-static_cast<unsigned int>(minimum)+1;
    m_numBits=0;
    if(values)
        do { ++m_numBits; } while((1U<<m_numBits)<values);
    m_minValuePacked=maximum+1;
    m_maxValuePacked=minimum-1;
    m_isInitialized=true;
}
// PC 0078A290 | PS2 Pack__12IntQuantizeri
unsigned int IntQuantizer::Pack(int value)
{
    if(value<m_minValue)value=m_minValue;
    if(value>m_maxValue)value=m_maxValue;
    return static_cast<unsigned int>(value)-static_cast<unsigned int>(m_minValue);
}
// PC 0078A2C0 | PS2 UnPack__12IntQuantizerUi
int IntQuantizer::UnPack(unsigned int value)
{
    return Dequantize(value);
}
// PC 0078A2D0 | PS2 PackAndUnPackTest__12IntQuantizeri
int IntQuantizer::PackAndUnPackTest(int value)
{
    return UnPack(Pack(value));
}
