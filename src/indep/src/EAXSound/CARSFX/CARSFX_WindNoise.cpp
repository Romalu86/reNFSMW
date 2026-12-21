#include <DMixInputs.hpp>
#include "../../../bware/inc/bware.hpp"
#include "../../ecstasy/Ecstasy.hpp"
#include "../EAXSndUtil.h"
#include "../EAXSound.hpp"
extern int IsSoundEnabled;
// Native CRT initializer00885B90 supplies these exact float32 bits.
Slope WeatherWindVolSlope(1.0f,0.25f,0.0f,70.0f);
#include "../../Misc/Table.hpp"
#include "../EAXCarState.hpp"
#include "../eaxcar.hpp"
#include "../SND_GEN/ENVIRO_AEMS.h"
#include "../carsfx/CARSFX_WindNoise.hpp"

// PC TypeInfo 0x8efa9c; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DLeftWindPos::s_TypeInfo = {static_cast<int>(0x200d0u), const_cast<char*>("SFXCTL_3DLeftWindPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DLeftWindPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DLeftWindPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DLeftWindPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efaac; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DRightWindPos::s_TypeInfo = {static_cast<int>(0x200e0u), const_cast<char*>("SFXCTL_3DRightWindPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DRightWindPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DRightWindPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DRightWindPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efabc; all four original fields traced.
SndBase::TypeInfo CARSFX_WindNoise::s_TypeInfo = {static_cast<int>(0x20090u), const_cast<char*>("CARSFX_WindNoise"), &SndBase::s_TypeInfo, &CARSFX_WindNoise::CreateObject};


SndBase::TypeInfo* CARSFX_WindNoise::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_WindNoise::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efacc; all four original fields traced.
SndBase::TypeInfo CARSFX_WindWeather::s_TypeInfo = {static_cast<int>(0x200c0u), const_cast<char*>("CARSFX_WindWeather"), &SndBase::s_TypeInfo, &CARSFX_WindWeather::CreateObject};


SndBase::TypeInfo* CARSFX_WindWeather::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_WindWeather::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_WindNoise::GetController(int index)
{
    if (index == 0) return 14;
    return index == 1 ? 13 : -1;
}


void CARSFX_WindWeather::InitSFX()
{
    SndBase::InitSFX();
}


void CARSFX_WindWeather::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_WindNoise::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 13: m_p3DLeftWindPos = static_cast<SFXCTL_3DLeftWindPos*>(control); break;
    case 14: m_p3DRightWindPos = static_cast<SFXCTL_3DRightWindPos*>(control); break;
    }
}


int CARSFX_WindNoise::UpdateMasterVolume()
{
    return 0;
}


void CARSFX_WindNoise::Destroy()
{
    if (m_pCsisWind)
    {
        delete m_pCsisWind;
        m_pCsisWind = 0;
    }
}


void CARSFX_WindWeather::Destroy()
{
    delete m_pcsisWind;
    m_pcsisWind = 0;
}


void CARSFX_WindNoise::ProcessUpdate()
{
    if (IsEnabled() && m_pCsisWind) UpdateCSISParams();
}


CARSFX_WindNoise::CARSFX_WindNoise()
{
    IsInitialized = false;
    m_pCsisWind = 0;
    m_pEAXCar = 0;
    m_v3CarBaseLeftPos.x = 0.0f;
    m_v3CarBaseLeftPos.y = 0.0f;
    m_v3CarBaseLeftPos.z = 0.0f;
    m_v3CarBaseRightPos.x = 0.0f;
    m_v3CarBaseRightPos.y = 0.0f;
    m_v3CarBaseRightPos.z = 0.0f;
}


CARSFX_WindNoise::~CARSFX_WindNoise()
{
    Destroy();
}


void CARSFX_WindNoise::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_stWindParams[0].nCurrentChannel = 0;
    m_stWindParams[1].nCurrentChannel = 1;
}


CARSFX_WindWeather::~CARSFX_WindWeather()
{
    Destroy();
}


CARSFX_WindWeather::CARSFX_WindWeather()
{
    refCnt=0;
    m_pcsisWind=0;
}


void CARSFX_WindWeather::UpdateParams(float t )
{
    if (!m_pcsisWind) Play();
    WeatherSpeedScale=WeatherWindVolSlope.GetValue(m_pEAXCar->GetPhysCar()->GetVelocityMagnitudeMPH());
}


void CARSFX_WindWeather::ProcessUpdate()
{
    if (!m_pcsisWind) return;
    const int x=(GetInputBlockPtr() != 0)?(GetInputBlockPtr()[0]&0x7fff):0;
    int volume=static_cast<int>(static_cast<float>(x)*WeatherSpeedScale);
    m_pcsisWind->SetVolume(volume);
    m_pcsisWind->SetWidth(4000);
    m_pcsisWind->SetIntensity(0);
    m_pcsisWind->CommitMemberData();
}


void CARSFX_WindWeather::Play()
{
    g_pEAXSound->SetCsisName(const_cast<char*>("SND: Csis WindWeather"));
    m_pcsisWind=new Csis::FX_WIND_Weather(0,0,0,0);
    refCnt=m_pcsisWind->GetRefCount();
}


void CARSFX_WindNoise::InitSFX()
{
    if (!IsSoundEnabled) return;
    SndBase::InitSFX();
    IsInitialized=true;
    m_nLastTickUpdate=bGetTicker();
    m_bIsInSpacialTranslation=false;
    g_pEAXSound->SetCsisName(this);
    m_pCsisWind=new Csis::FX_WIND(4096,0,0,0,0,0,0,0,0,25000,0,32767,0,15);
    m_p3DLeftWindPos->AssignPositionVector(&m_v3CarBaseLeftPos);
    m_p3DLeftWindPos->AssignDirectionVector(0);
    m_p3DRightWindPos->AssignPositionVector(&m_v3CarBaseRightPos);
    m_p3DRightWindPos->AssignDirectionVector(0);
    Enable();
}


void CARSFX_WindNoise::UpdateParams(float t )
{
    if (!IsEnabled()) return;
    m_fmsTickDiff=bGetTickerDifference(m_nLastTickUpdate,bGetTicker());
    m_nLastTickUpdate=bGetTicker();
    Camera* pcam=eGetView(1,false)->GetCamera();
    if (!pcam) return;
    EAX_CarState* pcar=GetPhysCar();
    long double fcurvel=pcar->GetVelocityMagnitude();
    if (fcurvel<2.0f) fcurvel=2.0f;
    else if (fcurvel>40.0f) fcurvel=39.95f;
    const bVector3* pv3CarDir=pcar->GetForwardVector();
    const bVector3* pv3CarPos=pcar->GetPosition();
    long double fratio=fcurvel*0.025f;
    m_stWindParams[0].nCrossFadeWeight=static_cast<int>(fratio*1040.0f);
    int nAngleSep=1280-static_cast<int>(fratio*-12288.0f);
    m_nVelocityWeightedVolume=static_cast<int>(fratio*32767.0f);
    long double radius=(1.0f-fratio)*65.0f;
    m_fcurwindradius=static_cast<float>(radius);
    if (radius<m_pEAXCar->m_fSphereRadius) m_fcurwindradius=m_pEAXCar->m_fSphereRadius*1.01f;
    float leftCosX=bCos(static_cast<unsigned short>(nAngleSep))*pv3CarDir->x;
    float leftX=static_cast<float>((static_cast<long double>(leftCosX)-static_cast<long double>(bSin(static_cast<unsigned short>(nAngleSep)))*pv3CarDir->y)*m_fcurwindradius);
    float leftCosY=bCos(static_cast<unsigned short>(nAngleSep))*pv3CarDir->y;
    float leftY=static_cast<float>((static_cast<long double>(bSin(static_cast<unsigned short>(nAngleSep)))*pv3CarDir->x+leftCosY)*m_fcurwindradius);
    int rightAngle=65535-nAngleSep;
    float rightCosX=bCos(static_cast<unsigned short>(rightAngle))*pv3CarDir->x;
    float rightX=static_cast<float>((static_cast<long double>(rightCosX)-static_cast<long double>(bSin(static_cast<unsigned short>(rightAngle)))*pv3CarDir->y)*m_fcurwindradius);
    float rightCosY=bCos(static_cast<unsigned short>(rightAngle))*pv3CarDir->y;
    long double rightY=(static_cast<long double>(bSin(static_cast<unsigned short>(rightAngle)))*pv3CarDir->x+rightCosY)*m_fcurwindradius;
    for (int i=0;i<2;++i) {
        if (m_stWindParams[i].nCurrentChannel==0) {
            m_v3CarBaseLeftPos.x=leftX+pv3CarPos->x;
            m_v3CarBaseLeftPos.y=leftY+pv3CarPos->y;
            m_v3CarBaseLeftPos.z=pv3CarPos->z;
        } else {
            m_v3CarBaseRightPos.x=rightX+pv3CarPos->x;
            m_v3CarBaseRightPos.y=static_cast<float>(rightY+pv3CarPos->y);
            m_v3CarBaseRightPos.z=pv3CarPos->z;
        }
    }
}


void CARSFX_WindNoise::UpdateCSISParams()
{
    int nLeftVolume=(GetDMixLevelOutput(2)*m_nVelocityWeightedVolume)>>15;
    int nRightVolume=(GetDMixLevelOutput(3)*m_nVelocityWeightedVolume)>>15;
    int nRumbleVolume=(GetDMixLevelOutput(4)*m_nVelocityWeightedVolume)>>15;
    m_pCsisWind->GetRefCount();
    m_pCsisWind->SetVolume_left(nLeftVolume);
    m_pCsisWind->SetVolume_right(nRightVolume);
    m_pCsisWind->SetRumble_Volume(nRumbleVolume);
    m_pCsisWind->SetPitch(GetDMixPitchOutput(5));
    m_pCsisWind->SetAzimuth_left(GetDMixAzimuthOutput(0));
    m_pCsisWind->SetAzimuth_right(GetDMixAzimuthOutput(1));
    m_pCsisWind->SetIntensity(m_stWindParams[0].nCrossFadeWeight);
    m_pCsisWind->SetFX_Dry(32767);
    m_pCsisWind->CommitMemberData();
}


SndBase* SFXCTL_3DRightWindPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DRightWindPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DRightWindPos;
}


SndBase* SFXCTL_3DLeftWindPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DLeftWindPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DLeftWindPos;
}


SndBase* CARSFX_WindWeather::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_WindWeather;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_WindWeather;
}


SndBase* CARSFX_WindNoise::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_WindNoise;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_WindNoise;
}
