#include "../../Identifiers/Sound.hpp"
#include "../sfxctl/SFXCTL.hpp"

SndBase::TypeInfo SFXCTL::s_TypeInfo = {static_cast<int>(AUDIO_CONTROLLER_KEY_BASE_CONTROLLER), const_cast<char*>("SFXCTL"), &SndBase::s_TypeInfo, 0};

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
