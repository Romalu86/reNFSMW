#pragma once
#include "../SND_GEN/MAIN_AEMS.h"
namespace Csis { class FX_Helicopter; }
class SFXCTL_Helicopter;
#include "../SFX_base.hpp"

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

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    void Destroy();
public:

public:

    void InitSFX();
public:

    void ProcessUpdate();
public:

    Csis::FX_HelicopterStruct m_HeliAemsData;
    Csis::FX_Helicopter* m_pCsisHeli;
    SFXCTL_Helicopter* m_pHeliCtl;
};

inline SndBase::TypeInfo* SFXObj_Helicopter::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
