#include "../sfxctl/SFXCTL.hpp"

// PC TypeInfo 0x8ee688; all four original fields traced.
SndBase::TypeInfo SFXCTL::s_TypeInfo = {static_cast<int>(0xffffffffu), const_cast<char*>("SFXCTL"), &SndBase::s_TypeInfo, 0};


SndBase::TypeInfo* SFXCTL::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXCTL::InitSFX()
{

}



SFXCTL::SFXCTL()
{
    m_UGL = static_cast<eAemsUpgradeLevel>(0);
}
