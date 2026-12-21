class MMiscSound;
#pragma once
namespace Csis { class FX_UVES; }
namespace Csis { class FX_Camera; }
#include "../misc/Hermes.h"
#include "SND_GEN/MAIN_AEMS.h"
#include "SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFX_Common : public SFX_Base
{
public:
    SFX_Common();
    virtual ~SFX_Common();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void AttachController(SFXCTL* control) ;
    void InitSFX() 
    {
    }
    void Destroy() ;
    void UpdateParams(float t) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    Csis::FX_Camera* m_pcsisCameraShot;
public:
    // Original named declaration subset; complete derived ABI remains open.
    Csis::FX_UVES* m_pUves;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    Csis::FX_UVES* m_pPursuitBreakStart;
    Csis::FX_UVES* m_pPursuitBreakEnd;
    Hermes::HHANDLER mMsgMiscSound;
    void MsgPlayMiscSound(const MMiscSound&);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
};


inline SndBase::TypeInfo* SFX_Common::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFX_Common) == 0x38, "PC SFX_Common allocation size");
static_assert(offsetof(SFX_Common, mMsgMiscSound) == 0x34, "PC SFX_Common message handler");
