#pragma once
class cStichWrapper;
class MAudioReflection;
#include "../../misc/Hermes.h"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "../EAXSndUtil.h"
#include "../SFX_base.hpp"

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

inline SndBase::TypeInfo* CARSFX_PreColWoosh::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
