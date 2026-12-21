#include <DMixInputs.hpp>
#include "../../../bware/inc/bMath.hpp"
#include "../EAXTunerCar.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include "../EAXSndUtil.h"
#include "../STICH_Playback.h"
#include "../carsfx/CARSFX_BottomOut.hpp"

// PC TypeInfo 0x8efc70; all four original fields traced.
SndBase::TypeInfo CARSFX_BottomOut::s_TypeInfo = {static_cast<int>(0x200d0u), const_cast<char*>("CARSFX_BottomOut"), &SndBase::s_TypeInfo, &CARSFX_BottomOut::CreateObject};


SndBase::TypeInfo* CARSFX_BottomOut::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_BottomOut::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void CARSFX_BottomOut::InitSFX()
{
    SndBase::InitSFX();
}


CARSFX_BottomOut::~CARSFX_BottomOut()
{
    Destroy();
}


CARSFX_BottomOut::CARSFX_BottomOut()
{
    m_pBottomOut = 0;
    for (int index=0; index<3; ++index) {
        m_pStichLandJump[index] = 0;
        mPcLandingIntensity[index] = 0.0f;
    }
    m_pJumpCamCrash = 0;
    FrontWheelsTouched = true;
    RearWheelsTouched = true;
    RearHangTime = 0.0f;
    FrontHangTime = 0.0f;
    IsCarLeaningHeavily = false;
}


void CARSFX_BottomOut::Destroy()
{
    for (int index=0; index<3; ++index) {
        delete m_pStichLandJump[index];
        m_pStichLandJump[index] = 0;
    }
    delete m_pBottomOut;
    cStichWrapper* camera = m_pJumpCamCrash;
    m_pBottomOut = 0;
    delete camera;
    m_pJumpCamCrash = 0;
}


void CARSFX_BottomOut::Detach()
{
    for (int index=0; index<3; ++index) {
        delete m_pStichLandJump[index];
        m_pStichLandJump[index] = 0;
    }
    delete m_pBottomOut;
    cStichWrapper* camera = m_pJumpCamCrash;
    m_pBottomOut = 0;
    delete camera;
    m_pJumpCamCrash = 0;
}

// Native CRT initializer00885CB0 supplies these exact float32 bits.
Slope JumpLandingIntensity(0.0f,1.0f,0.0f,0.6499999761581421f);
#pragma data_seg(push, ".data$41$B")
float DOT_PROD_FOR_HEAVY_LEAN=0.8f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$X70")
int pcLandingVolumes[4]={13000,15000,24000,32767};
#pragma data_seg(pop)


void CARSFX_BottomOut::LandJumpPlay(float Intensity, bool HardLanding)
{
    int Index=-1;
    for (int n=0;n<3;++n) if (!m_pStichLandJump[n]) Index=n;
    if (Index==-1) return;
    float fIntensity=Intensity>0.0f?Intensity:0.0f;
    if (127.0f<fIntensity) fIntensity=127.0f;
    int sampleOffset;
    if (HardLanding) {
        static int LastRandom=0;
        int cycle=LastRandom%4;
        sampleOffset=cycle-static_cast<int>(fIntensity*-0.0078125f)*4+93;
        LastRandom=cycle+1;
    } else {
        static int LastRandom=0;
        int cycle=LastRandom%4;
        sampleOffset=cycle-static_cast<int>(fIntensity*-0.03125f)*4+81;
        LastRandom=cycle+1;
    }
    const SND_Stich& StichData=g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_COLLISION,sampleOffset);
    m_pStichLandJump[Index]=new cStichWrapper(StichData);
    m_pStichLandJump[Index]->Play(0,0,0);
    mPcLandingIntensity[Index]=Intensity;
    SetDMIX_Input(1,32767);
    SetDMIX_Input(3,static_cast<int>(static_cast<unsigned int>(static_cast<int>(Intensity))<<8));
}


void CARSFX_BottomOut::BottomOutPlay(unsigned int Intensity)
{
    if (m_pBottomOut) return;
    float fIntensity=static_cast<float>(Intensity);
    float clamped=fIntensity>0.0f?fIntensity:0.0f;
    if (127.0f<clamped) clamped=127.0f;
    static int LastRandom=0;
    int cycle=LastRandom%4;
    int sampleOffset=cycle-static_cast<int>(clamped*-0.03125f)*4+81;
    LastRandom=cycle+1;
    const SND_Stich& StichData=g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_COLLISION,sampleOffset);
    m_pBottomOut=new cStichWrapper(StichData);
    m_pBottomOut->Play(0,0,0);
    SetDMIX_Input(2,32767);
}


void CARSFX_BottomOut::UpdateParams(float t)
{
    EAX_CarState* car=GetPhysCar();
    if (!car) return;
    bool TmpFrontTouched=car->IsWheelTouchingGround(0) && car->IsWheelTouchingGround(1);
    bool TmpRightTouched=car->IsWheelTouchingGround(1) && car->IsWheelTouchingGround(2);
    bool TmpBackTouched=car->IsWheelTouchingGround(2) && car->IsWheelTouchingGround(3);
    bool TmpLeftTouched=car->IsWheelTouchingGround(3) && car->IsWheelTouchingGround(0);
    if (car->IsLocalPlayerCar()) {
        EAXTunerCar* pTunerCar=static_cast<EAXTunerCar*>(m_pEAXCar);
        if (pTunerCar->BottomOutPlay) {
            pTunerCar->BottomOutPlay=false;
            BottomOutPlay(static_cast<unsigned int>(pTunerCar->BottomOutIntensity));
        }
    }
    if (!IsCarLeaningHeavily) {
        const bVector3* up=GetPhysCar()->GetUpVector();
        long double DotProd=(static_cast<float>(up->y)+up->x)*0.0f+up->z;
        if (DotProd<DOT_PROD_FOR_HEAVY_LEAN && GetPhysCar()->GetWheelsOnGround()<1) IsCarLeaningHeavily=true;
    }
    car=GetPhysCar();
    bool FrontTouching=car->IsWheelTouchingGround(0) && car->IsWheelTouchingGround(1) && FrontHangTime>0.12f && !FrontWheelsTouched;
    bool BackTouching=car->IsWheelTouchingGround(2) && car->IsWheelTouchingGround(3) && RearHangTime>0.12f && !RearWheelsTouched;
    bool PlayJumpLanding=false;
    bool IsHardLanding=false;
    if (FrontTouching || (BackTouching && !IsCarLeaningHeavily)) {
        PlayJumpLanding=true;
        IsHardLanding=(FrontTouching && FrontHangTime>0.7f) || (BackTouching && RearHangTime>0.7f);
    }
    if (IsCarLeaningHeavily && ((TmpFrontTouched && !FrontWheelsTouched) || (TmpBackTouched && !RearWheelsTouched) || (TmpRightTouched && !RightWheelsTouched) || (TmpLeftTouched && !LeftWheelsTouched))) {
        PlayJumpLanding=true;
        IsHardLanding=true;
    }
    if (PlayJumpLanding) {
        float LandingIntensity=0.0f;
        if (car->IsLocalPlayerCar()) {
            for (int i=0;i<4;++i) {
                float ZForce;
                if (FrontTouching) ZForce=GetPhysCar()->GetWheelZForce(1)+GetPhysCar()->GetWheelZForce(0);
                else ZForce=GetPhysCar()->GetWheelZForce(3)+GetPhysCar()->GetWheelZForce(2);
                LandingIntensity=static_cast<float>((JumpLandingIntensity.GetValue(ZForce))+LandingIntensity);
            }
            LandJumpPlay(LandingIntensity*63.5f,IsHardLanding);
        } else LandJumpPlay(127.0f,IsHardLanding);
    }
    if (GetPhysCar()->GetWheelsOnGround()==1 && IsCarLeaningHeavily) IsCarLeaningHeavily=false;
    if (GetPhysCar()->IsWheelTouchingGround(0) && GetPhysCar()->IsWheelTouchingGround(1)) { FrontWheelsTouched=true; FrontHangTime=0.0f; }
    else { FrontWheelsTouched=false; FrontHangTime=t+FrontHangTime; }
    if (GetPhysCar()->IsWheelTouchingGround(2) && GetPhysCar()->IsWheelTouchingGround(3)) { RearWheelsTouched=true; RearHangTime=0.0f; }
    else { RearWheelsTouched=false; RearHangTime=t+RearHangTime; }
    if (GetPhysCar()->IsWheelTouchingGround(1) && GetPhysCar()->IsWheelTouchingGround(2)) { RightWheelsTouched=true; RightHangTime=0.0f; }
    else { RightWheelsTouched=false; RightHangTime=t+RightHangTime; }
    if (GetPhysCar()->IsWheelTouchingGround(0) && GetPhysCar()->IsWheelTouchingGround(3)) { LeftWheelsTouched=true; LeftHangTime=0.0f; }
    else { LeftWheelsTouched=false; LeftHangTime=t+LeftHangTime; }
}


void CARSFX_BottomOut::ProcessUpdate()
{
    SetDMIX_Input(2,0);
    SetDMIX_Input(1,0);
    if (m_pBottomOut) {
        SND_Params TmpParams;
        TmpParams.Az=GetDMixAzimuthOutput(1);
        TmpParams.Vol=GetDMixLevelOutput(1);
        TmpParams.Pitch=4096;
        m_pBottomOut->Update(&TmpParams);
        if (!m_pBottomOut->IsPlaying()) { delete m_pBottomOut; m_pBottomOut=0; }
    }
    if (m_pJumpCamCrash) {
        SND_Params TmpParams;
        TmpParams.Az=GetDMixAzimuthOutput(0);
        TmpParams.Vol=GetDMixLevelOutput(3);
        TmpParams.Pitch=4096;
        m_pJumpCamCrash->Update(&TmpParams);
        if (!m_pJumpCamCrash->IsPlaying()) { delete m_pJumpCamCrash; m_pJumpCamCrash=0; }
    }
    for (int n=0;n<3;++n) {
        if (!m_pStichLandJump[n]) continue;
        SND_Params TmpParams;
        TmpParams.Az=GetDMixAzimuthOutput(0);
        TmpParams.Vol=GetDMixLevelOutput(1);
        int VolToUse=static_cast<int>(mPcLandingIntensity[n])>>5;
        if (VolToUse<=0) VolToUse=0;
        else if (VolToUse>3) VolToUse=3;
        TmpParams.Pitch=4096;
        TmpParams.Vol=(pcLandingVolumes[VolToUse]*TmpParams.Vol)>>15;
        m_pStichLandJump[n]->Update(&TmpParams);
        if (!m_pStichLandJump[n]->IsPlaying() || g_EAXIsPaused()) { delete m_pStichLandJump[n]; m_pStichLandJump[n]=0; }
    }
}


SndBase* CARSFX_BottomOut::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_BottomOut;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_BottomOut;
}
