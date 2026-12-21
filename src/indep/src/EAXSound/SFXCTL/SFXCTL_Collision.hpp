#pragma once
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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

static_assert(sizeof(SFXCTL_3DColPos) == 0x5c, "PC SFXCTL_3DColPos size");
static_assert(__alignof(SFXCTL_3DColPos) == 4, "PC SFXCTL_3DColPos alignment");

static_assert(sizeof(SFXCTL_3DScrapePos) == 0x5c, "PC SFXCTL_3DScrapePos size");
static_assert(__alignof(SFXCTL_3DScrapePos) == 4, "PC SFXCTL_3DScrapePos alignment");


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
