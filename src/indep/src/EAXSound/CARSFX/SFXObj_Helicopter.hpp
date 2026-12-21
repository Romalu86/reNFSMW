#pragma once
#include "../SND_GEN/MAIN_AEMS.h"
namespace Csis { class FX_Helicopter; }
class SFXCTL_Helicopter;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXObj_Helicopter : public CARSFX
{
public:
    SFXObj_Helicopter();
    virtual ~SFXObj_Helicopter();
    void Detach() ;
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    Csis::FX_HelicopterStruct m_HeliAemsData;
    Csis::FX_Helicopter* m_pCsisHeli;
    SFXCTL_Helicopter* m_pHeliCtl;
};


inline SndBase::TypeInfo* SFXObj_Helicopter::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXObj_Helicopter) == 0x60, "PC SFXObj_Helicopter size");
static_assert(__alignof(SFXObj_Helicopter) == 4, "PC SFXObj_Helicopter alignment");
static_assert(offsetof(SFXObj_Helicopter, m_HeliAemsData) == 0x28, "PC SFXObj_Helicopter m_HeliAemsData offset");
static_assert(offsetof(SFXObj_Helicopter, m_pCsisHeli) == 0x58, "PC SFXObj_Helicopter m_pCsisHeli offset");
static_assert(offsetof(SFXObj_Helicopter, m_pHeliCtl) == 0x5c, "PC SFXObj_Helicopter m_pHeliCtl offset");

static_assert(sizeof(Csis::FX_HelicopterStruct) == 0x30, "PC HELI data size");
