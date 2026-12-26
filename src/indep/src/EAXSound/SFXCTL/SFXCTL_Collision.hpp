#pragma once
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

class SFXCTL_3DColPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DColPos();
    __declspec(noinline) virtual ~SFXCTL_3DColPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class SFXCTL_3DScrapePos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DScrapePos();
    __declspec(noinline) virtual ~SFXCTL_3DScrapePos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline SndBase::TypeInfo* SFXCTL_3DColPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DScrapePos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SFXCTL_3DColPos::SFXCTL_3DColPos()
{

}

inline SFXCTL_3DColPos::~SFXCTL_3DColPos()
{

}

inline SFXCTL_3DScrapePos::SFXCTL_3DScrapePos()
{

}

inline SFXCTL_3DScrapePos::~SFXCTL_3DScrapePos()
{

}
