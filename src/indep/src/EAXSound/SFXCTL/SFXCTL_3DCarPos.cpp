#include "../sfxctl/SFXCTL_3DCarPos.hpp"

// PC TypeInfo 0x8ee7c0; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DCarPos::s_TypeInfo = {static_cast<int>(0x20070u), const_cast<char*>("SFXCTL_3DCarPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DCarPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DCarPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DCarPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


SndBase* SFXCTL_3DCarPos::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_3DCarPos;
}


SFXCTL_3DCarPos::SFXCTL_3DCarPos()
{

}


SFXCTL_3DCarPos::~SFXCTL_3DCarPos()
{

}
