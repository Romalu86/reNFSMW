#pragma once
#include "../../misc/Timer.hpp"
#include "../EAXSoundTypes.h"
namespace Csis { class SIREN; }
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    void AttachController(SFXCTL* control) ;
    void Detach() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float time);
public:
    // Original named declaration subset; complete derived ABI remains open.
    Sound::SirenState UpdateSirenState(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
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

static_assert(sizeof(CARSFX_Siren) == 0x40, "PC CARSFX_Siren size");
static_assert(__alignof(CARSFX_Siren) == 4, "PC CARSFX_Siren alignment");
static_assert(offsetof(CARSFX_Siren, mSiren) == 0x28, "PC CARSFX_Siren mSiren offset");
static_assert(offsetof(CARSFX_Siren, tSirenState) == 0x2c, "PC CARSFX_Siren tSirenState offset");
static_assert(offsetof(CARSFX_Siren, bIgnoreHealth) == 0x30, "PC CARSFX_Siren bIgnoreHealth offset");
static_assert(offsetof(CARSFX_Siren, mT_death) == 0x34, "PC CARSFX_Siren mT_death offset");
static_assert(offsetof(CARSFX_Siren, m_SirenState) == 0x38, "PC CARSFX_Siren m_SirenState offset");
static_assert(offsetof(CARSFX_Siren, m_PrevSirenState) == 0x3c, "PC CARSFX_Siren m_PrevSirenState offset");
