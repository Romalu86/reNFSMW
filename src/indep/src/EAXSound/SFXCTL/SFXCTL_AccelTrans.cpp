#include "../EAXCarState.hpp"
#include "../../interfaces/simactivities/INIS.h"
#include "SFXCTL_Physics.hpp"
#include "../eaxcar.hpp"
#include "SFXCTL_Engine.hpp"
#include "SFXCTL_Shifting.hpp"
#include "SFXCTL_AccelTrans.hpp"

// PC TypeInfo 0x8ee704; all four original fields traced.
SndBase::TypeInfo SFXCTL_AccelTrans::s_TypeInfo = {static_cast<int>(0x20030u), const_cast<char*>("SFXCTL_AccelTrans"), &SFXCTL::s_TypeInfo, &SFXCTL_AccelTrans::CreateObject};


SndBase::TypeInfo* SFXCTL_AccelTrans::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_AccelTrans::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_AccelTrans::GetController(int index)
{
    switch (index)
    {
        case 0: return 4;
        case 1: return 2;
        default: return -1;
    }
}


void SFXCTL_AccelTrans::Destroy()
{

}


void SFXCTL_AccelTrans::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    }
}


void SFXCTL_AccelTrans::InitSFX()
{
    t_LastAccelTrans = 0.0f;
    eAccelTransFxState = static_cast<FX_ACCEL_STATE>(0);
    IsAccelerating = false;
    OldIsAccelerating = false;
    PlayEngOffSweet = false;
}


void SFXCTL_AccelTrans::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
    m_UGL = m_pEAXCar->GetEngineUpgradeLevel();
    m_pAccelTransDataSet = &m_pEAXCar->GetAccelInfo();
}


#pragma optimize("y", off)
SFXCTL_AccelTrans::SFXCTL_AccelTrans()
    : m_pEngineCtl(0), m_pShiftCtl(0), m_pAccelTransDataSet(0)
{

}
#pragma optimize("", on)


void SFXCTL_AccelTrans::UpdateParams(float t)
{
    if (m_pStateBase->m_eStateType==static_cast<eMAINMAPSTATES>(3)) return;
    PlayEngOffSweet=false;
    OldIsAccelerating=IsAccelerating;
    IsAccelerating=m_pEAXCar->IsAccelerating();
    PlayEngOffSweet=false;
    if (IsAccelerating && !OldIsAccelerating) {
        if (ShouldBeginAccelTrans_Idle()) BeginAccelTrans_Idle();
        else if (ShouldBeginAccelTrans()) BeginAccelTrans();
    }
    if (!IsAccelerating && OldIsAccelerating && ShouldPlayEngOffSweet()) m_pShiftCtl->m_bNeed_DeccelSnd=true;
    UpdateState(t);
}


#pragma inline_depth(0)
void SFXCTL_AccelTrans::BeginAccelTrans()
{
    m_InterpEngRPM.Initialize(m_pEAXCar->GetPhysRPM()+1000.0f,m_pEAXCar->GetPhysRPM(),500,static_cast<eCURVETYPE>(5));
    eAccelTransFxState=static_cast<FX_ACCEL_STATE>(1);
    m_InterpEngVol.Initialize(0.8f,0.0f,200,static_cast<eCURVETYPE>(0));
    m_pShiftCtl->m_bNeed_AccelSnd=true;
    m_InterpEngTorque.Initialize(100.0f,100.0f,10,static_cast<eCURVETYPE>(0));
    t_LastAccelTrans=m_fRunningTime;
}
#pragma inline_depth()


#pragma optimize("s", on)
#pragma inline_depth(0)
void SFXCTL_AccelTrans::BeginAccelTrans_Idle()
{
    t_LastAccelTrans=m_fRunningTime;
    eAccelTransFxState=static_cast<FX_ACCEL_STATE>(2);
    m_InterpEngRPM.Initialize(m_pEAXCar->GetPhysRPM(),m_pEAXCar->GetPhysRPM()+static_cast<float>(m_pAccelTransDataSet->AccelFromIdle_PEAK_RPM()),static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_PEAK_T()),static_cast<eCURVETYPE>(0));
    m_InterpEngVol.Initialize(0.0f,m_pAccelTransDataSet->AccelFromIdle_PEAK_VOL(),static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_PEAK_T()),static_cast<eCURVETYPE>(0));
    m_InterpEngTorque.Initialize(m_pEAXCar->GetPhysTRQ(),m_pEAXCar->GetPhysTRQ(),10,static_cast<eCURVETYPE>(0));
}
#pragma inline_depth()
#pragma optimize("", on)


bool SFXCTL_AccelTrans::ShouldBeginAccelTrans()
{
    if (m_pEAXCar->GetThrottle()-m_pEngineCtl->m_pPhysicsCtl->m_OldThrottle<30.0f) return false;
    if (eAccelTransFxState!=static_cast<FX_ACCEL_STATE>(0)) return false;
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) return false;
    if (m_pEAXCar->GetPhysRPM()<3000.0f) return false;
    if (m_fRunningTime-t_LastAccelTrans<2.0f) return false;
    if (GetPhysCar()->GetContext()!=Sound::CONTEXT_AIRACER && m_pEAXCar->GetCurGear()<static_cast<Gear>(3)) return false;
    return true;
}


bool SFXCTL_AccelTrans::ShouldPlayEngOffSweet()
{
    if (eAccelTransFxState!=static_cast<FX_ACCEL_STATE>(0)) return false;
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) return false;
    if (m_pEAXCar->GetPhysRPM()<6000.0f) return false;
    if (m_pEAXCar->GetCurGear()>=static_cast<Gear>(3)) return true;
    return false;
}


bool SFXCTL_AccelTrans::ShouldBeginAccelTrans_Idle()
{
    if (m_pEAXCar->GetVelocityMagnitudeMPH()>15.0f) return false;
    if (m_pEAXCar->GetThrottle()-m_pEngineCtl->m_pPhysicsCtl->m_OldThrottle<30.0f) return false;
    if (m_pEAXCar->GetPhysicsCTL()->NISRevingEnabled) return false;
    if (eAccelTransFxState!=static_cast<FX_ACCEL_STATE>(0)) return false;
    if (m_pShiftCtl && m_pShiftCtl->IsActive()) return false;
    if (m_pEAXCar->GetCurGear()!=static_cast<Gear>(2)) return false;
    if (m_pEAXCar->GetPhysRPM()>1500.0f) return false;
    if (INIS::Get() && INIS::Get()->IsPlaying()) return false;
    return true;
}


#pragma optimize("y", off)
void SFXCTL_AccelTrans::UpdateRPM(float t)
{
    switch (static_cast<int>(eAccelTransFxState)) {
    case static_cast<FX_ACCEL_STATE>(2): m_InterpEngRPM.Update(t); break;
    case static_cast<FX_ACCEL_STATE>(1):
    case static_cast<FX_ACCEL_STATE>(3):
    case static_cast<FX_ACCEL_STATE>(4): m_InterpEngRPM.Update(t,m_pEAXCar->GetPhysRPM()); break;
    default: break;
    }
}
#pragma optimize("", on)


#pragma optimize("s", on)
#pragma inline_depth(1)
void SFXCTL_AccelTrans::UpdateTRQ(float t)
{
    if (eAccelTransFxState>static_cast<FX_ACCEL_STATE>(0) && eAccelTransFxState<=static_cast<FX_ACCEL_STATE>(4)) {
        m_InterpEngTorque.Update(t,m_pEAXCar->GetPhysTRQ());
        if (m_InterpEngTorque.IsFinished()) m_InterpEngTorque.Initialize(m_pEAXCar->GetPhysTRQ(),m_pEAXCar->GetPhysTRQ(),0,static_cast<eCURVETYPE>(0));
    }
}
#pragma inline_depth()
#pragma optimize("", on)


#pragma optimize("s", on)
void SFXCTL_AccelTrans::UpdateState(float t)
{
    m_InterpEngVol.Update(t);
    UpdateRPM(t);
    UpdateTRQ(t);
    if (eAccelTransFxState==static_cast<FX_ACCEL_STATE>(0)) return;
    if (!m_pEAXCar->IsAccelerating() && eAccelTransFxState!=static_cast<FX_ACCEL_STATE>(4)) {
        int duration=static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_INTERUPT_T());
        float finish=m_pEAXCar->GetPhysRPM();
        float start=m_pEngineCtl->GetEngRPM();
        m_InterpEngRPM.Initialize(start,finish,duration,static_cast<eCURVETYPE>(5));
        eAccelTransFxState=static_cast<FX_ACCEL_STATE>(4);
        m_InterpEngVol.Initialize(m_InterpEngVol.GetValue(),0.0f,static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_INTERUPT_T()),static_cast<eCURVETYPE>(0));
    }
    if (!m_pEAXCar->IsAccelerating() && eAccelTransFxState!=static_cast<FX_ACCEL_STATE>(4)) {
        eAccelTransFxState=static_cast<FX_ACCEL_STATE>(4);
        float finish=m_pEAXCar->GetPhysRPM();
        float start=m_pEngineCtl->GetEngRPM();
        m_InterpEngRPM.Initialize(start,finish,100,static_cast<eCURVETYPE>(0));
        m_InterpEngVol.Initialize(m_InterpEngVol.GetValue(),0.0f,100,static_cast<eCURVETYPE>(0));
    }
    switch (static_cast<int>(eAccelTransFxState)) {
    case static_cast<FX_ACCEL_STATE>(2):
        if (m_InterpEngRPM.IsFinished()) {
            eAccelTransFxState=static_cast<FX_ACCEL_STATE>(3);
            m_InterpEngRPM.Initialize(m_InterpEngRPM.GetValue(),m_pEAXCar->GetPhysRPM(),static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_RESUME_T()),static_cast<eCURVETYPE>(0));
            m_InterpEngVol.Initialize(m_InterpEngVol.GetValue(),0.0f,static_cast<int>(m_pAccelTransDataSet->AccelFromIdle_RESUME_T()),static_cast<eCURVETYPE>(0));
        }
        break;
    case static_cast<FX_ACCEL_STATE>(1):
    case static_cast<FX_ACCEL_STATE>(3):
    case static_cast<FX_ACCEL_STATE>(4):
        if (m_InterpEngRPM.IsFinished()) eAccelTransFxState=static_cast<FX_ACCEL_STATE>(0);
        break;
    default: break;
    }
}
#pragma optimize("", on)



SFXCTL_AccelTrans::~SFXCTL_AccelTrans()
{

}


SndBase* SFXCTL_AccelTrans::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_AccelTrans;
}
