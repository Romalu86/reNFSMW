#include <DMixInputs.hpp>
#include "../EAXSound.hpp"
#include "../../Generated/Messages/MAudioReflection.h"
#include "../EAXCarState.hpp"
#include "../States/STATE_Base.hpp"
#include "../STICH_Playback.h"
#include "../carsfx/CARSFX_PreColWoosh.hpp"

// PC TypeInfo 0x8efb5c; all four original fields traced.
SndBase::TypeInfo CARSFX_PreColWoosh::s_TypeInfo = {static_cast<int>(0x20120u), const_cast<char*>("CARSFX_PreColWoosh"), &SndBase::s_TypeInfo, &CARSFX_PreColWoosh::CreateObject};

// PC 004F5E90; original own CARSFX_PreColWoosh.cpp constructor scope.
CARSFX_PreColWoosh::CARSFX_PreColWoosh()
    : mMsgBarrier(Hermes::Handler::PcCreateMember<MAudioReflection>(this,
          &CARSFX_PreColWoosh::MsgBarrier, UCrc32("FRONT_BARRIER"), 0)),
      mMsgBarrierHit(Hermes::Handler::PcCreateMember<MAudioReflection>(this,
          &CARSFX_PreColWoosh::MsgBarrierHit, UCrc32("FRONT_BARRIER_HIT"), 0))
{
    m_pWoosh = 0;
    mResetTime = 0.0f;
    mDurationActive = 0.0f;
}

// PC 004F7FA0; both allocation directions retain their matching unwind delete.
SndBase* CARSFX_PreColWoosh::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_PreColWoosh;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_PreColWoosh;
}


SndBase::TypeInfo* CARSFX_PreColWoosh::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_PreColWoosh::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void CARSFX_PreColWoosh::Destroy()
{

}


void CARSFX_PreColWoosh::Detach()
{

}


void CARSFX_PreColWoosh::InitSFX()
{
    SndBase::InitSFX();
    bGoingToCollide = false;
    bBailOnAll = false;
    bBarrierDetected = false;
    WooshFadeOut.Initialize(1.0f, 1.0f, 1, LINEAR);
}


CARSFX_PreColWoosh::~CARSFX_PreColWoosh()
{
    if (mMsgBarrier) Hermes::Handler::Destroy(mMsgBarrier);
    if (mMsgBarrierHit) Hermes::Handler::Destroy(mMsgBarrierHit);
    delete m_pWoosh;
    m_pWoosh = 0;
}


void CARSFX_PreColWoosh::ProcessUpdate()
{
    if (m_pWoosh) {
        if (!m_pWoosh->IsPlaying()) {
            delete m_pWoosh;
            m_pWoosh=0;
            bBarrierDetected=false;
            return;
        }
        SND_Params parameters;
        parameters.Vol=static_cast<int>(static_cast<float>(GetDMixLevelOutput(1))*WooshFadeOut.GetValue());
        parameters.Az=GetDMixAzimuthOutput(0);
        m_pWoosh->Update(&parameters);
    }
    bBarrierDetected=false;
}

// PC 004DC8A0; R24 independent native audit in evidence.
void CARSFX_PreColWoosh::BailOnWoosh()
{
    bBailOnAll=true;
    bGoingToCollide=false;
    WooshFadeOut.Initialize(WooshFadeOut.GetValue(),0.0f,130,LINEAR);
    mResetTime=0.4f;
}

// PC 004DC840; R24 independent native audit in evidence.
void CARSFX_PreColWoosh::MsgBarrier(const MAudioReflection& message)
{
    if (message.GetPlayerNum()!=GetStateBase()->m_InstNum) return;
    bBarrierDetected=true;
    if (!bGoingToCollide && !bBailOnAll && mResetTime==0.0f) {
        bGoingToCollide=true;
        bBailOnAll=false;
        mDurationActive=0.0f;
        WooshFadeOut.Initialize(1.0f,1.0f,1,LINEAR);
    }
}

// PC 004E69B0; R24 independent native audit in evidence.
void CARSFX_PreColWoosh::MsgBarrierHit(const MAudioReflection& message)
{
    if (GetPhysCar() && message.GetPlayerNum()==static_cast<int>(GetPhysCar()->mWorldID))
        BailOnWoosh();
}

enum STICH_WHOOSH_TYPE;
void GetWooshBlockSizeParams(eDRIVE_BY_TYPE, STICH_WHOOSH_TYPE&, int&, int&);
// Original global00BC64C8, native914900.
// Native CRT initializer00885C60 supplies these exact float32 bits.
Slope g_WooshVol_vs_Vel(0.0f,1.0f,18.0f,45.0f);

// PC 004DC8E0; R24 independent native audit in evidence.
void CARSFX_PreColWoosh::UpdateParams(float t)
{
    WooshFadeOut.Update(t);
    const float nativeResetTime=static_cast<float>(mResetTime)-t;
    mResetTime=static_cast<float>(nativeResetTime);
    if (nativeResetTime<0.0f) mResetTime=0.0f;
    SetDMIX_Input(2,0);
    if (bGoingToCollide) {
        SetDMIX_Input(2,32767);
        mDurationActive+=t;
        if (!m_pWoosh) {
            float fVelRatio=g_WooshVol_vs_Vel.GetValue(GetPhysCar()->GetVelocityMagnitude());
            if (!(fVelRatio>0.0f)) fVelRatio=0.0f;
            else if (!(fVelRatio<0.99f)) fVelRatio=0.99f;
            float fVelIntensity=fVelRatio*127.0f;
            if (!(fVelIntensity>0.0f)) fVelIntensity=0.0f;
            else if (!(fVelIntensity<127.0f)) fVelIntensity=127.0f;
            int numblocks;
            int sizeperblock;
            STICH_WHOOSH_TYPE base;
            GetWooshBlockSizeParams(static_cast<eDRIVE_BY_TYPE>(11),base,numblocks,sizeperblock);
            static int LastRandom=0;
            int StitchID=LastRandom%sizeperblock;
            LastRandom=StitchID+1;
            StitchID=static_cast<int>(base)+StitchID-
                static_cast<int>((static_cast<float>(numblocks)*fVelIntensity)*-0.0078125f)*sizeperblock;
            SND_Stich* stitchdata=&g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_WOOSH,StitchID);
            SND_Params sndparams;
            sndparams.ID=0; sndparams.Mag=0; sndparams.RVerb=0;
            sndparams.Az=0; sndparams.Pitch=0; sndparams.Vol=0;
            m_pWoosh=new cStichWrapper(*stitchdata);
            m_pWoosh->Play(&sndparams);
        }
        if (!bBarrierDetected || mDurationActive>0.4f) BailOnWoosh();
    }
    if (bBailOnAll && WooshFadeOut.GetValue()<0.01f) {
        delete m_pWoosh;
        m_pWoosh=0;
        bBailOnAll=false;
    }
}
