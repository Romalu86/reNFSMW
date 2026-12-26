class MMiscSound;
#pragma once
namespace Csis { class FX_UVES; }
namespace Csis { class FX_Camera; }
#include "../misc/Hermes.h"
#include "SND_GEN/MAIN_AEMS.h"
#include "SFX_base.hpp"

class SFX_Common : public SFX_Base
{
public:
    SFX_Common();
    virtual ~SFX_Common();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void AttachController(SFXCTL* psfxctl) ;
    void InitSFX()
    {
    }
    void Destroy() ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupLoadData();
public:

    Csis::FX_Camera* m_pcsisCameraShot;
public:

    Csis::FX_UVES* m_pUves;
public:

public:

    Csis::FX_UVES* m_pPursuitBreakStart;
    Csis::FX_UVES* m_pPursuitBreakEnd;
    Hermes::HHANDLER mMsgMiscSound;
    void MsgPlayMiscSound(const MMiscSound& message);
public:

    void ProcessUpdate();
};

inline SndBase::TypeInfo* SFX_Common::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
