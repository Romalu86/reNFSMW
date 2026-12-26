#pragma once
#include "../sfxctl/SFXCTL.hpp"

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

    void UpdateParams(float t);
};

class SFXCTL_GameState : public SFXCTL
{
public:
    SFXCTL_GameState();

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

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

inline SFXCTL_GameState::SFXCTL_GameState()
{

}
