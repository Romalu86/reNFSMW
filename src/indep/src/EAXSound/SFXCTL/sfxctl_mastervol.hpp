#pragma once
#include "../sfxctl/SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_MasterVol : public SFXCTL
{
public:
    SFXCTL_MasterVol();
    virtual ~SFXCTL_MasterVol();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
};

class SFXCTL_GameState : public SFXCTL
{
public:
    SFXCTL_GameState();
    // Original implicit destructor is compiler-generated; zero source credit.
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs() ;
};


inline SndBase::TypeInfo* SFXCTL_MasterVol::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_GameState::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_MasterVol) == 0x28, "PC SFXCTL_MasterVol size");
static_assert(__alignof(SFXCTL_MasterVol) == 4, "PC SFXCTL_MasterVol alignment");

static_assert(sizeof(SFXCTL_GameState) == 0x28, "PC SFXCTL_GameState size");
static_assert(__alignof(SFXCTL_GameState) == 4, "PC SFXCTL_GameState alignment");


inline SFXCTL_GameState::SFXCTL_GameState()
{

}
