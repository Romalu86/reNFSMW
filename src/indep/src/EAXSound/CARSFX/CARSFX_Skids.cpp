#include <DMixInputs.hpp>
#include <cmath>
#include "../../world/RaceParameters.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include "../SFXCTL/SFXCTL_Wheel.hpp"
#include "../SND_GEN/MAIN_AEMS.h"
#include "../carsfx/CARSFX_Skids.hpp"

// PC TypeInfo 0x8efadc; all four original fields traced.
SndBase::TypeInfo CARSFX_Skids::s_TypeInfo = {static_cast<int>(0x20070u), const_cast<char*>("CARSFX_Skids"), &SndBase::s_TypeInfo, &CARSFX_Skids::CreateObject};


SndBase::TypeInfo* CARSFX_Skids::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_Skids::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efaec; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DRightWheelPos::s_TypeInfo = {static_cast<int>(0x200b0u), const_cast<char*>("SFXCTL_3DRightWheelPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DRightWheelPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DRightWheelPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DRightWheelPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efafc; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DLeftWheelPos::s_TypeInfo = {static_cast<int>(0x200c0u), const_cast<char*>("SFXCTL_3DLeftWheelPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DLeftWheelPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DLeftWheelPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DLeftWheelPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efb0c; all four original fields traced.
SndBase::TypeInfo CARSFX_TrafficSkids::s_TypeInfo = {static_cast<int>(0x50030u), const_cast<char*>("CARSFX_TrafficSkids"), &CARSFX_Skids::s_TypeInfo, &CARSFX_TrafficSkids::CreateObject};


SndBase::TypeInfo* CARSFX_TrafficSkids::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_TrafficSkids::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_Skids::GetController(int index)
{
    switch (index)
    {
        case 0: return 1;
        case 1: return 11;
        case 2: return 12;
        default: return -1;
    }
}


int CARSFX_TrafficSkids::GetController(int index)
{
    return index == 0 ? 1 : -1;
}


void CARSFX_Skids::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_Skids::Destroy()
{
    if (m_pSkidControl)
    {
        delete m_pSkidControl;
        m_pSkidControl = 0;
    }
    Disable();
}


void CARSFX_Skids::Detach()
{
    delete m_pSkidControl;
    m_pSkidControl = 0;
}


void CARSFX_TrafficSkids::Detach()
{
    CARSFX_Skids::Detach();
}


void CARSFX_Skids::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 1: m_pWheelCtl = static_cast<SFXCTL_Wheel*>(control); break;
    case 11:
        m_pRightWheelPos = static_cast<SFXCTL_3DRightWheelPos*>(control);
        m_pRightWheelPos->AssignPositionVector(m_pWheelCtl->GetWheelPos(1, 2));
        m_pRightWheelPos->AssignVelocityVector(0);
        break;
    case 12:
        m_pLeftWheelPos = static_cast<SFXCTL_3DLeftWheelPos*>(control);
        m_pLeftWheelPos->AssignPositionVector(m_pWheelCtl->GetWheelPos(0, 2));
        m_pLeftWheelPos->AssignVelocityVector(0);
        break;
    }
}


CARSFX_Skids::~CARSFX_Skids()
{
    Destroy();
}


CARSFX_Skids::CARSFX_Skids()
{
    m_pSkidControl=0;
    m_SkidAzimuth[0]=0;
    m_SkidAzimuth[1]=0;
}


CARSFX_TrafficSkids::CARSFX_TrafficSkids()
{

}


void CARSFX_Skids::UpdateMixerOutputs()
{
    if (!m_pSkidControl) return;
    int backward=m_pSkidControl->GetBack_FB();
    if (backward<0) backward=static_cast<int>(0u-static_cast<unsigned int>(backward));
    int forward=m_pSkidControl->GetFront_FB();
    if (forward<0) forward=static_cast<int>(0u-static_cast<unsigned int>(forward));
    if (forward>backward) backward=forward;
    int longitudinal=static_cast<int>(static_cast<unsigned int>(backward)<<5);
    if (longitudinal<=0) longitudinal=0;
    else if (longitudinal>32767) longitudinal=32767;
    GetOutputBlockPtr()[0]=longitudinal;
    GetOutputBlockPtr()[2]=longitudinal;
    backward=m_pSkidControl->GetBack_LR();
    if (backward<0) backward=static_cast<int>(0u-static_cast<unsigned int>(backward));
    forward=m_pSkidControl->GetFront_LR();
    if (forward<0) forward=static_cast<int>(0u-static_cast<unsigned int>(forward));
    if (forward>backward) backward=forward;
    int lateral=static_cast<int>(static_cast<unsigned int>(backward)<<5);
    if (lateral<=0) lateral=0;
    else if (lateral>32767) lateral=32767;
    int previous=GetOutputBlockPtr()[1];
    int smoothed=static_cast<int>(static_cast<unsigned int>(previous)+500u);
    if (lateral<=smoothed) {
        smoothed=static_cast<int>(static_cast<unsigned int>(previous)-500u);
        if (lateral>=smoothed) smoothed=lateral;
    }
    GetOutputBlockPtr()[1]=smoothed;
    if (longitudinal>lateral) lateral=longitudinal;
    previous=GetOutputBlockPtr()[3];
    int upper=static_cast<int>(static_cast<unsigned int>(previous)+3000u);
    if (lateral>upper) lateral=upper;
    else {
        int lower=static_cast<int>(static_cast<unsigned int>(previous)-3000u);
        if (lateral<lower) lateral=lower;
    }
    GetOutputBlockPtr()[3]=lateral;
}

extern RaceParameters TheRaceParameters;


void CARSFX_Skids::InitSFX()
{
    if (!GetPhysCar()) return;
    SndBase::InitSFX();
    SkidType=TheRaceParameters.IsDriftRace()?1:0;
    delete m_pSkidControl;
    g_pEAXSound->SetCsisName(this);
    m_pSkidControl=new Csis::FX_SKID(0,0,0,0,SkidType,0,0,0,0,0,0,0,0,0,0,0,0,0,25000,0,32767,0);
    m_pSkidControl->GetRefCount();
    Enable();
}


void CARSFX_Skids::ProcessUpdate()
{
    if (!IsEnabled() || !m_pSkidControl) return;
    m_pSkidControl->SetVOL_Fwd(GetDMixLevelOutput(5));
    m_pSkidControl->SetVOL_Side(GetDMixLevelOutput(7));
    m_pSkidControl->SetVOL_Back(GetDMixLevelOutput(6));
    m_pSkidControl->SetFilter_Effects_Wet_FX(GetDMixLevelOutput(9));
    m_pSkidControl->SetPITCH_OFFSET(GetDMixPitchOutput(8));
    m_pSkidControl->SetAzimuth(GetDMixAzimuthOutput(1));
    const unsigned int& right=m_pWheelCtl->RightSideTerrain.Aud_Skid_Type();
    const unsigned int& left=m_pWheelCtl->LeftSideTerrain.Aud_Skid_Type();
    unsigned int skid_type=left>right?left:right;
    m_pSkidControl->SetSurface(static_cast<int>(skid_type));
    const bVector3* velocity=GetPhysCar()->GetVelocity();
    float Speed=std::sqrt(static_cast<float>(velocity->x)*velocity->x+
                                static_cast<float>(velocity->y)*velocity->y+
                                static_cast<float>(velocity->z)*velocity->z);
    Speed*=2.236989974975586f;
    m_pSkidControl->SetSPEED(static_cast<int>(Speed));
    m_pSkidControl->SetUNDERSTEER(static_cast<int>(GetPhysCar()->CalculateUndersteerFactor()));
    m_pSkidControl->SetOVERSTEER(static_cast<int>(GetPhysCar()->CalculateOversteerFactor()));
    if (m_pWheelCtl->RightSideTouchingGround || m_pWheelCtl->LeftSideTouchingGround) {
        m_pSkidControl->SetFront_FB(static_cast<int>(((m_pWheelCtl->m_NormWheelSlip[1].x)+m_pWheelCtl->m_NormWheelSlip[0].x)*0.5f));
        m_pSkidControl->SetFront_LR(static_cast<int>(((m_pWheelCtl->m_NormWheelSlip[1].y)+m_pWheelCtl->m_NormWheelSlip[0].y)*0.5f));
        m_pSkidControl->SetFront_Load(static_cast<int>((static_cast<float>(m_pWheelCtl->m_fLoad[1])+m_pWheelCtl->m_fLoad[0])*0.5f));
        m_pSkidControl->SetBack_FB(static_cast<int>(((m_pWheelCtl->m_NormWheelSlip[3].x)+m_pWheelCtl->m_NormWheelSlip[2].x)*0.5f));
        m_pSkidControl->SetBack_LR(static_cast<int>(((m_pWheelCtl->m_NormWheelSlip[3].y)+m_pWheelCtl->m_NormWheelSlip[2].y)*0.5f));
        m_pSkidControl->SetBack_Load(static_cast<int>((static_cast<float>(m_pWheelCtl->m_fLoad[3])+m_pWheelCtl->m_fLoad[2])*0.5f));
    } else {
        m_pSkidControl->SetFront_FB(0);
        m_pSkidControl->SetFront_LR(0);
        m_pSkidControl->SetFront_Load(0);
        m_pSkidControl->SetBack_FB(0);
        m_pSkidControl->SetBack_LR(0);
        m_pSkidControl->SetBack_Load(0);
    }
    m_pSkidControl->CommitMemberData();
}


CARSFX_TrafficSkids::~CARSFX_TrafficSkids()
{

}


SndBase* SFXCTL_3DLeftWheelPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DLeftWheelPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DLeftWheelPos;
}


SndBase* SFXCTL_3DRightWheelPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DRightWheelPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DRightWheelPos;
}


SndBase* CARSFX_Skids::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_Skids;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_Skids;
}


SndBase* CARSFX_TrafficSkids::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TrafficSkids;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TrafficSkids;
}
