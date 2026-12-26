#pragma once
#include "../../misc/Timer.hpp"
#include "../EAXSoundTypes.h"
namespace Csis { class SIREN; }
#include "../SFX_base.hpp"

class CARSFX_Siren : public CARSFX
{
public:
    CARSFX_Siren();
    virtual ~CARSFX_Siren();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void AttachController(SFXCTL* psfxctl) ;
    void Detach() ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void Destroy();
public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

    void UpdateParams(float time);
public:

    Sound::SirenState UpdateSirenState(float t);
public:

    void ProcessUpdate();
public:

    Csis::SIREN* mSiren;
    float tSirenState;
    bool bIgnoreHealth;
    Timer mT_death;
    Sound::SirenState m_SirenState;
    Sound::SirenState m_PrevSirenState;
};

inline SndBase::TypeInfo* CARSFX_Siren::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
