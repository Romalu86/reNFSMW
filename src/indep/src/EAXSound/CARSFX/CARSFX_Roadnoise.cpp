#include <DMixInputs.hpp>
#include "../SND_GEN/ENVIRO_AEMS.h"
#include "../EAXSndUtil.h"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include "../carsfx/CARSFX_Skids.hpp"
#include "../SFXCTL/SFXCTL_Wheel.hpp"
#include "../carsfx/CARSFX_RoadNoise.hpp"
#include "../STICH_Playback.h"
#include "../../../bware/inc/bware.hpp"
#include "../../Misc/Table.hpp"
// Native885B40 builds this graph from exactly5 pairs at8F1F24.
#pragma bss_seg(push)
#pragma data_seg(push)
#pragma bss_seg()
#pragma data_seg()
static bVector2 RoadNoiseVolumePoints[5]= {bVector2(0.0f, 0.0f),bVector2(60.0f, 28000.0f),bVector2(100.0f, 32500.0f),bVector2(150.0f, 24500.0f),bVector2(175.0f, 18000.0f)};
#pragma data_seg(pop)
#pragma bss_seg(pop)

Graph RoadNoiseVolGraph(RoadNoiseVolumePoints,5);
// Native CRT initializer00885B60 supplies these exact float32 bits.
Slope RoadNoiseSpeedToPitch(1500.0f,4500.0f,0.0f,100.0f);
extern int RoadNoiseVolumes[9];

// PC TypeInfo 0x8efa8c; all four original fields traced.
#pragma data_seg(push, ".data$462")
SndBase::TypeInfo CARSFX_RoadNoise::s_TypeInfo = {static_cast<int>(0x20080u), const_cast<char*>("CARSFX_RoadNoise"), &SndBase::s_TypeInfo, &CARSFX_RoadNoise::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* CARSFX_RoadNoise::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_RoadNoise::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_RoadNoise::GetController(int index)
{
    switch (index)
    {
        case 0: return 1;
        case 1: return 11;
        case 2: return 12;
        default: return -1;
    }
}


void CARSFX_RoadNoise::Detach()
{
    Destroy();
}


void CARSFX_RoadNoise::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_RoadNoise::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 1: m_pWheelCtl = static_cast<SFXCTL_Wheel*>(control); break;
    case 11: m_pRightWheelPos = static_cast<SFXCTL_3DRightWheelPos*>(control); break;
    case 12: m_pLeftWheelPos = static_cast<SFXCTL_3DLeftWheelPos*>(control); break;
    }
}


void CARSFX_RoadNoise::UpdateParams(float t )
{
    GenerateRoadNoise();
}


CARSFX_RoadNoise::CARSFX_RoadNoise()
{
    for (int n = 0; n < 2; ++n) {
        m_pWetRoad[n] = 0;
        m_pRoadNoiseControl[n] = 0;
        m_pStitchLoopControl[n] = 0;
        m_pTransition[n] = 0;
        m_pStitchTransition[n] = 0;
        LoopID[n] = static_cast<FXROADNOISE_LOOP>(-1);
    }
    m_pWheelCtl = 0;
}


CARSFX_RoadNoise::~CARSFX_RoadNoise()
{
    Destroy();
}


eVOL_ROADNOISE CARSFX_RoadNoise::MapLoopToVolume(FXROADNOISE_LOOP loop)
{
    switch (loop) {
    case 0: return static_cast<eVOL_ROADNOISE>(5);
    case 1: return static_cast<eVOL_ROADNOISE>(6);
    case 2: return static_cast<eVOL_ROADNOISE>(7);
    case 3: return static_cast<eVOL_ROADNOISE>(8);
    case 4: return static_cast<eVOL_ROADNOISE>(9);
    case 7: return static_cast<eVOL_ROADNOISE>(11);
    case 8: return static_cast<eVOL_ROADNOISE>(12);
    default: return static_cast<eVOL_ROADNOISE>(10);
    }
}


void CARSFX_RoadNoise::InitSFX()
{
    SndBase::InitSFX();
    if (!m_pWheelCtl) { Disable(); return; }
    if (m_pLeftWheelPos) {
        m_pLeftWheelPos->AssignPositionVector(m_pWheelCtl->GetWheelPos(0,2));
        m_pLeftWheelPos->AssignVelocityVector(0);
    }
    if (m_pRightWheelPos) {
        m_pRightWheelPos->AssignPositionVector(m_pWheelCtl->GetWheelPos(1,2));
        m_pRightWheelPos->AssignVelocityVector(0);
    }
    for (int n=0;n<2;++n) {
        g_pEAXSound->SetCsisName(this);
        m_pWetRoad[n]=new Csis::FX_ROADNOISE(4,0,0,0,static_cast<Csis::FXROADNOISETypeType>(0),0,0,25000,0,32767,0);
    }
}

// Native CRT initializer00885B10 supplies these exact float32 bits.
Slope RoadNoiseTransitionPitchSlope(3600.0f,4400.0f,12.0f,60.0f);
int GetRoadNoiseTransitionVol(FXROADNOISE_TRANSITION ID);


void CARSFX_RoadNoise::PlayTransition(FXROADNOISE_TRANSITION ID, int side)
{
    float Speed=GetPhysCar()->GetVelocityMagnitudeMPH();
    int Vol=(GetRoadNoiseTransitionVol(ID)*32767)>>15;
    if (static_cast<int>(ID)==2) Vol=(Vol*GetDMixLevelOutput(13))>>15;
    else if (static_cast<int>(ID)==3) Vol=(Vol*GetDMixLevelOutput(14))>>15;
    else Vol=(Vol*GetDMixLevelOutput(2))>>15;
    TransitionVol[side]=Vol;
    int Pitch=static_cast<int>(RoadNoiseTransitionPitchSlope.GetValue(Speed));
    g_pEAXSound->SetCsisName(this);
    delete m_pTransition[side];
    m_pTransition[side]=new Csis::FX_ROADNOISE_TRANS(static_cast<int>(ID),Vol,Pitch,GetDMixAzimuthOutput(side!=0?1:0),static_cast<Csis::FXROADNOISETRANSTypeType>(1),0,0,25000,0,32767,GetDMixLevelOutput(15));
}


SndBase* CARSFX_RoadNoise::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_RoadNoise;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_RoadNoise;
}

// PC 004E6790; R24 independent native audit in evidence.
void CARSFX_RoadNoise::Destroy()
{
    for (int n = 0; n < 2; ++n) {
        delete m_pWetRoad[n];
        m_pWetRoad[n] = 0;
        delete m_pRoadNoiseControl[n];
        m_pRoadNoiseControl[n] = 0;
        ::delete m_pStitchLoopControl[n];
        m_pStitchLoopControl[n] = 0;
        delete m_pTransition[n];
        m_pTransition[n] = 0;
        delete m_pStitchTransition[n];
        m_pStitchTransition[n] = 0;
    }
}

// PC 004DB000; R24 independent native audit in evidence.
void CARSFX_RoadNoise::Play(FXROADNOISE_LOOP ID, int side)
{
    delete m_pRoadNoiseControl[side];
    ::delete m_pStitchLoopControl[side];
    if (static_cast<int>(ID) >= 8) {
        m_pStitchLoopControl[side] = ::new (__FILE__, __LINE__) cStitchLoop(0x4B41DEC8u);
    } else {
        g_pEAXSound->SetCsisName(this);
        m_pRoadNoiseControl[side] = new Csis::FX_ROADNOISE(static_cast<int>(ID), 0, 4096, 0,
            static_cast<Csis::FXROADNOISETypeType>(0), 0, 0, 25000, 0, 32767, 0);
        m_pRoadNoiseControl[side]->GetRefCount();
    }
}

// PC 004DAD70; R24 independent native audit in evidence.
void CARSFX_RoadNoise::GenerateRoadNoise()
{
    const float nativeRoadSpeed = GetPhysCar()->GetVelocityMagnitudeMPH();
    const int nativeBaseVolume = static_cast<int>(static_cast<unsigned int>(
        static_cast<int>(RoadNoiseVolGraph.GetValue(nativeRoadSpeed))) * 32767u) >> 15;
    long double nativeRightSlip = std::sqrt(
        (m_pWheelCtl->m_bvTotalRightWheelSlip.y) * m_pWheelCtl->m_bvTotalRightWheelSlip.y +
        (m_pWheelCtl->m_bvTotalRightWheelSlip.x) * m_pWheelCtl->m_bvTotalRightWheelSlip.x) * 0.01f;
    if (nativeRightSlip > 0.15f) nativeRightSlip = 0.15f;
    float fRightVol = static_cast<float>((nativeRightSlip + 1.0f) * nativeBaseVolume * 1.1f);
    long double nativeLeftSlip = std::sqrt(
        (m_pWheelCtl->m_bvTotalLeftWheelSlip.y) * m_pWheelCtl->m_bvTotalLeftWheelSlip.y +
        (m_pWheelCtl->m_bvTotalLeftWheelSlip.x) * m_pWheelCtl->m_bvTotalLeftWheelSlip.x) * 0.01f;
    if (nativeLeftSlip > 0.15f) nativeLeftSlip = 0.15f;
    long double nativeLeftVolume = (nativeLeftSlip + 1.0f) * nativeBaseVolume;
    const volatile float wheelWeight = 0.5f;
    long double nativeTraction = (static_cast<long double>(m_pWheelCtl->m_fWheelTractionMag[3]) +
        m_pWheelCtl->m_fWheelTractionMag[0]) * wheelWeight * 0.1f;
    if (nativeTraction > 0.1f) nativeTraction = 0.1f;
    nativeLeftVolume *= nativeTraction + 1.0f;
    float fLeftVol = static_cast<float>(nativeLeftVolume);
    if (nativeLeftVolume > 32000.0f) fLeftVol = 32000.0f;
    if (fRightVol > 32000.0f) fRightVol = 32000.0f;
    float fRightPitch = RoadNoiseSpeedToPitch.GetValue(nativeRoadSpeed);
    nativeLeftSlip = std::sqrt(
        (m_pWheelCtl->m_bvTotalLeftWheelSlip.y) * m_pWheelCtl->m_bvTotalLeftWheelSlip.y +
        (m_pWheelCtl->m_bvTotalLeftWheelSlip.x) * m_pWheelCtl->m_bvTotalLeftWheelSlip.x) * 0.01f;
    if (nativeLeftSlip > 0.2f) nativeLeftSlip = 0.2f;
    long double nativeLeftPitch = (nativeLeftSlip + 1.0f) * fRightPitch;
    nativeTraction = (static_cast<long double>(m_pWheelCtl->m_fWheelTractionMag[3]) +
        m_pWheelCtl->m_fWheelTractionMag[0]) * wheelWeight * 0.15f;
    if (nativeTraction > 0.15f) nativeTraction = 0.15f;
    nativeLeftPitch *= nativeTraction + 1.0f;
    float fLeftPitch = static_cast<float>(nativeLeftPitch);
    if (nativeLeftPitch > 6000.0f) fLeftPitch = 6000.0f;
    nativeRightSlip = std::sqrt(
        (m_pWheelCtl->m_bvTotalRightWheelSlip.y) * m_pWheelCtl->m_bvTotalRightWheelSlip.y +
        (m_pWheelCtl->m_bvTotalRightWheelSlip.x) * m_pWheelCtl->m_bvTotalRightWheelSlip.x) * 0.01f;
    if (nativeRightSlip > 0.2f) nativeRightSlip = 0.2f;
    long double nativeRightPitch = (nativeRightSlip + 1.0f) * fRightPitch;
    nativeTraction = (static_cast<long double>(m_pWheelCtl->m_fWheelTractionMag[2]) +
        m_pWheelCtl->m_fWheelTractionMag[1]) * wheelWeight * 0.15f;
    if (nativeTraction > 0.15f) nativeTraction = 0.15f;
    nativeRightPitch *= nativeTraction + 1.0f;
    if (nativeRightPitch > 6000.0f) nativeRightPitch = 6000.0f;
    m_nLTRoadNoiseVol = static_cast<int>(fLeftVol);
    m_nRTRoadNoiseVol = static_cast<int>(fRightVol);
    m_nLTRoadNoisePitch = static_cast<int>(fLeftPitch);
    m_nRTRoadNoisePitch = static_cast<int>(nativeRightPitch);
}

// PC 004F3600; R24 independent native audit in evidence.
void CARSFX_RoadNoise::ProcessUpdate()
{
    SetDMIX_Input(0, 0);
    for (int n = 0; n < 2; ++n) {
        bool wheelstouchingground = true;
        const Attrib::Gen::simsurface& nativeCurrentTerrain = n == 0 ? m_pWheelCtl->LeftSideTerrain : m_pWheelCtl->RightSideTerrain;
        const Attrib::Gen::simsurface& nativePreviousTerrain = n == 0 ? m_pWheelCtl->PrevLeftSideTerrain : m_pWheelCtl->PrevRightSideTerrain;
        eVOL_ROADNOISE AzSlot = static_cast<eVOL_ROADNOISE>(0);
        int GeneratedVolume = 0;
        int GeneratedPitch = 0;
        bool bPuncturedTire = false;
        bool bBlownTire = false;
        int TireTransition = -1;
        if (n == 0) {
            wheelstouchingground = m_pWheelCtl->LeftSideTouchingGround;
            GeneratedVolume = m_nLTRoadNoiseVol;
            GeneratedPitch = m_nLTRoadNoisePitch;
            bPuncturedTire = GetPhysCar()->DidTireJustPucture(0) || GetPhysCar()->DidTireJustPucture(3);
            bBlownTire = GetPhysCar()->DidTireJustBlow(0) || GetPhysCar()->DidTireJustBlow(3);
        } else {
            wheelstouchingground = m_pWheelCtl->RightSideTouchingGround;
            GeneratedVolume = m_nRTRoadNoiseVol;
            GeneratedPitch = m_nRTRoadNoisePitch;
            AzSlot = static_cast<eVOL_ROADNOISE>(1);
            bPuncturedTire = GetPhysCar()->DidTireJustPucture(1) || GetPhysCar()->DidTireJustPucture(2);
            bBlownTire = GetPhysCar()->DidTireJustBlow(1) || GetPhysCar()->DidTireJustBlow(2);
        }
        for (int tire_num = n; tire_num <= (n == 0 ? 3 : 2); tire_num += n == 0 ? 3 : 1) {
            bool nativeTerrainChanged;
            {
                SimSurface nativeCurrent = GetPhysCar()->GetWheelTerrain(tire_num);
                SimSurface nativePrevious = GetPhysCar()->GetPrevWheelTerrain(tire_num);
                const unsigned int nativePreviousKey = nativePrevious.GetCollection();
                nativeTerrainChanged = nativeCurrent.GetCollection() != nativePreviousKey;
            }
            if (nativeTerrainChanged) {
                {
                    SimSurface nativeCurrent = GetPhysCar()->GetWheelTerrain(tire_num);
                    SimSurface nativePrevious = GetPhysCar()->GetPrevWheelTerrain(tire_num);
                    const FXROADNOISE_LOOP& nativeCurrentLoop = nativeCurrent.Aud_Roadnoise_LOOP();
                    const FXROADNOISE_LOOP& nativePreviousLoop = nativePrevious.Aud_Roadnoise_LOOP();
                    nativeTerrainChanged = nativeCurrentLoop != nativePreviousLoop;
                }
                if (nativeTerrainChanged) TireTransition = tire_num;
            }
        }
        const unsigned int nativePreviousKey = nativePreviousTerrain.GetCollection();
        if (nativePreviousKey != nativeCurrentTerrain.GetCollection()) {
            if (LoopID[n] == nativeCurrentTerrain.Aud_Roadnoise_LOOP()) return;
            LoopID[n] = nativeCurrentTerrain.Aud_Roadnoise_LOOP();
            SetDMIX_Input(0, 32767);
            if (static_cast<int>(LoopID[n]) != -1) Play(LoopID[n], n);
            else {
                delete m_pRoadNoiseControl[n];
                m_pRoadNoiseControl[n] = 0;
            }
        }
        if (wheelstouchingground && TireTransition != -1) {
            const FXROADNOISE_TRANSITION nativeOntoTransition = GetPhysCar()->GetWheelTerrain(TireTransition).Aud_RoadNoise_TransON();
            const FXROADNOISE_TRANSITION nativeOffTransition = GetPhysCar()->GetPrevWheelTerrain(TireTransition).Aud_RoadNoise_TransOFF();
            if (static_cast<int>(nativeOffTransition) != 4 && static_cast<int>(nativeOntoTransition) != 4) {
                if (static_cast<int>(nativeOntoTransition) != -1) PlayTransition(nativeOntoTransition, n);
                else if (static_cast<int>(nativeOffTransition) != -1) PlayTransition(nativeOffTransition, n);
            }
        }
        if (bPuncturedTire) PlayTransition(static_cast<FXROADNOISE_TRANSITION>(2), n);
        if (bBlownTire) PlayTransition(static_cast<FXROADNOISE_TRANSITION>(3), n);
        int tempVol = static_cast<int>(static_cast<unsigned int>(GeneratedVolume) *
            static_cast<unsigned int>(GetDMixLevelOutput(static_cast<int>(MapLoopToVolume(LoopID[n]))))) >> 15;
        if (!wheelstouchingground) tempVol = 0;
        if (m_pRoadNoiseControl[n]) {
            m_pRoadNoiseControl[n]->SetVolume(tempVol);
            m_pRoadNoiseControl[n]->SetPitch(GeneratedPitch);
            m_pRoadNoiseControl[n]->SetAzimuth(GetDMixAzimuthOutput(AzSlot));
            m_pRoadNoiseControl[n]->SetFilter_Effects_Wet_FX(GetDMixLevelOutput(15));
            if (nativeCurrentTerrain.GetCollection() == 0xD929E923u || nativeCurrentTerrain.GetCollection() == 0xC1C577D6u) {
                if (m_pRoadNoiseControl[n]) m_pRoadNoiseControl[n]->SetSecondaryNoise(1);
            }
            m_pRoadNoiseControl[n]->CommitMemberData();
        }
        if (m_pStitchLoopControl[n]) {
            const int nativeLoopVerb = GetDMixLevelOutput(15);
            const int nativeLoopAzimuth = GetDMixAzimuthOutput(AzSlot);
            SND_Params TmpParams(0, tempVol, 0, nativeLoopAzimuth, 0, nativeLoopVerb);
            m_pStitchLoopControl[n]->Update(&TmpParams, SndBase::m_fDeltaTime);
        }
        if (m_pWetRoad[n]) {
            tempVol = static_cast<int>(static_cast<unsigned int>(GeneratedVolume) * static_cast<unsigned int>(RoadNoiseVolumes[4])) >> 15;
            tempVol = static_cast<int>(static_cast<unsigned int>(tempVol) * static_cast<unsigned int>(GetDMixLevelOutput(3))) >> 15;
            m_pWetRoad[n]->SetVolume(tempVol);
            m_pWetRoad[n]->SetPitch(GeneratedPitch);
            m_pWetRoad[n]->SetAzimuth(GetDMixAzimuthOutput(AzSlot));
            m_pWetRoad[n]->CommitMemberData();
        }
        if (m_pTransition[n] && m_pTransition[n]->GetRefCount() > 1 && g_EAXIsPaused()) {
            m_pTransition[n]->SetVolume(0);
            m_pTransition[n]->SetPitch(4096);
            m_pTransition[n]->CommitMemberData();
        }
        if (m_pStitchTransition[n]) {
            if (!m_pStitchTransition[n]->IsPlaying()) {
                delete m_pStitchTransition[n];
                m_pStitchTransition[n] = 0;
            } else {
                const int nativeTransitionVerb = GetDMixLevelOutput(15);
                const int nativeTransitionAzimuth = GetDMixAzimuthOutput(AzSlot);
                const int nativeTransitionVolume = GetDMixLevelOutput(4);
                SND_Params TmpParams(0, nativeTransitionVolume, 0, nativeTransitionAzimuth, 0, nativeTransitionVerb);
                m_pStitchTransition[n]->Update(&TmpParams);
            }
        }
    }
}
