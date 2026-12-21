#pragma once
class cStichWrapper;
class MAudioReflection;
#include "../../misc/Hermes.h"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "../EAXSndUtil.h"
#include "../SFX_base.hpp"

// Original fields in the order observed by the PC constructor and all consumers.

class CARSFX_PreColWoosh : public CARSFX
{
public:
    CARSFX_PreColWoosh();
    virtual ~CARSFX_PreColWoosh();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void Destroy() ;
    void Detach() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    bool bBarrierDetected;
    bool bGoingToCollide;
    bool bBailOnAll;
    float mDurationActive;
    float mResetTime;
    cInterpLine WooshFadeOut;
    cStichWrapper* m_pWoosh;
    Hermes::HHANDLER mMsgBarrier;
    Hermes::HHANDLER mMsgBarrierHit;

    void InitSFX();
    void ProcessUpdate();
    void UpdateParams(float t) ;
    void BailOnWoosh();
    void MsgBarrier(const MAudioReflection& message);
    void MsgBarrierHit(const MAudioReflection& message);
};

static_assert(sizeof(CARSFX_PreColWoosh) == 0x5C, "PC CARSFX_PreColWoosh size");
static_assert(offsetof(CARSFX_PreColWoosh, bBarrierDetected) == 0x28, "PC barrier flag");
static_assert(offsetof(CARSFX_PreColWoosh, bGoingToCollide) == 0x29, "PC collision flag");
static_assert(offsetof(CARSFX_PreColWoosh, bBailOnAll) == 0x2A, "PC bail flag");
static_assert(offsetof(CARSFX_PreColWoosh, mDurationActive) == 0x2C, "PC active duration");
static_assert(offsetof(CARSFX_PreColWoosh, mResetTime) == 0x30, "PC reset time");
static_assert(offsetof(CARSFX_PreColWoosh, WooshFadeOut) == 0x34, "PC fade line");
static_assert(offsetof(CARSFX_PreColWoosh, m_pWoosh) == 0x50, "PC woosh player");
static_assert(offsetof(CARSFX_PreColWoosh, mMsgBarrier) == 0x54, "PC barrier handler");
static_assert(offsetof(CARSFX_PreColWoosh, mMsgBarrierHit) == 0x58, "PC barrier hit handler");


inline SndBase::TypeInfo* CARSFX_PreColWoosh::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
