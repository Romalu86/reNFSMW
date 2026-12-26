#include "../../Identifiers/Sound.hpp"
#include "SFXCTL_Collision.hpp"

SndBase::TypeInfo SFXCTL_3DColPos::s_TypeInfo = {static_cast<int>(AUDIO_CONTROLLER_KEY_SPATIAL_COL_POS), const_cast<char*>("SFXCTL_3DColPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DColPos::CreateObject};

SndBase::TypeInfo* SFXCTL_3DColPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXCTL_3DColPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo SFXCTL_3DScrapePos::s_TypeInfo = {static_cast<int>(AUDIO_CONTROLLER_KEY_SPATIAL_SCRAPE_POS), const_cast<char*>("SFXCTL_3DScrapePos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DScrapePos::CreateObject};

SndBase::TypeInfo* SFXCTL_3DScrapePos::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXCTL_3DScrapePos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase* SFXCTL_3DColPos::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_3DColPos;
}

SndBase* SFXCTL_3DScrapePos::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_3DScrapePos;
}
