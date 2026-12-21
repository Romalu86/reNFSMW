#include "SFXCTL_Collision.hpp"

// PC TypeInfo 0x8ee7a0; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DColPos::s_TypeInfo = {static_cast<int>(0x70000u), const_cast<char*>("SFXCTL_3DColPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DColPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DColPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DColPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8ee7b0; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DScrapePos::s_TypeInfo = {static_cast<int>(0x70010u), const_cast<char*>("SFXCTL_3DScrapePos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DScrapePos::CreateObject};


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
