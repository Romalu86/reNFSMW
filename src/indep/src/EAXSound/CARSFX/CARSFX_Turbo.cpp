#include <DMixInputs.hpp>
extern int IsSoundEnabled;
extern int g_nArrayCosTable[513];
// PC008EFA64, float32 41A00000; compared by004ECF56/CF/ED01B.
float MIN_TORQUE_FOR_BLOWOFF = 20.0f;
#include "../EAXSound.hpp"
#include "../SND_GEN/TURBO.h"
#include "../EAXCarState.hpp"
#include "../eaxcar.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../SFXCTL/SFXCTL_Engine.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../carsfx/CARSFX_Turbo.hpp"

// PC TypeInfo 0x8efa68; all four original fields traced.
SndBase::TypeInfo CARSFX_Turbo::s_TypeInfo = {static_cast<int>(0x20040u), const_cast<char*>("CARSFX_Turbo"), &SndBase::s_TypeInfo, &CARSFX_Turbo::CreateObject};


SndBase::TypeInfo* CARSFX_Turbo::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_Turbo::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_Turbo::GetController(int index)
{
    switch (index)
    {
        case 0: return 2;
        case 1: return 7;
        case 2: return 4;
        default: return -1;
    }
}


void CARSFX_Turbo::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftingCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void CARSFX_Turbo::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_pTurboData = &m_pEAXCar->GetTurboInfo();
    eTurboState = static_cast<eSFX_TURBO>(0);
}


void CARSFX_Turbo::InitSFX()
{
    SndBase::InitSFX();
    m_MaxTurbo = 1.0f;
    m_fTurbo = 0.0f;
    if (m_pTurboData->GetCollection() == 0xeec2271au) {
        Disable();
        return;
    }
    Enable();
    m_fDeltaTurbo.Flush(0.0f);
    eTurboState = static_cast<eSFX_TURBO>(0);
    if (!m_pTurboSplControl) PlaySpl(0, 0, 0, 0, 0);
    bStopBlowoff = false;
    bReachedPeak = false;
    tLastBlowoffTime = 0.0f;
    m_fTurbo = 0.0f;
}

int gnMemLeakTurboBLOWOFFCountTest = 0;

int gnMemLeakTurboSPOOLCountTest = 0;


void CARSFX_Turbo::Destroy()
{
    if (m_pTurboBlowoffControl) {
        delete m_pTurboBlowoffControl;
        m_pTurboBlowoffControl = 0;
        --gnMemLeakTurboBLOWOFFCountTest;
    }
    if (m_pTurboSplControl) {
        delete m_pTurboSplControl;
        m_pTurboSplControl = 0;
        --gnMemLeakTurboSPOOLCountTest;
    }
}


CARSFX_Turbo::~CARSFX_Turbo()
{
    Destroy();
}


CARSFX_Turbo::CARSFX_Turbo()
    : m_fDeltaTurbo(3)
{
    m_pTurboBlowoffControl=0;
    m_pTurboSplControl=0;
    bStopBlowoff=false;
    bReachedPeak=false;
    tLastBlowoffTime=0.0f;
    m_pShiftingCtl=0;
    m_pEngineCtl=0;
    eTurboState=static_cast<eSFX_TURBO>(0);
    m_pTurboData=0;
}


int CARSFX_Turbo::PlayBlowoff(int id , int volume , int psi , int azimuth , int rotation)
{
    if (IsEnabled() && IsSoundEnabled==1 && !m_pTurboBlowoffControl) {
        BlowoffID=1;
        if (SpoolPercent>0.75f) BlowoffID=g_pEAXSound->Random(2)+2;
        unsigned int amount=(BlowoffID==1)?m_pTurboData->Vol_Blowoff1():m_pTurboData->Vol_Blowoff2();
        BlowoffVol=static_cast<int>(static_cast<float>(amount)*SpoolPercent);
        g_pEAXSound->SetCsisName("SND: Turbo");
        m_pTurboBlowoffControl=new Csis::FX_TURBO_01(BlowoffID,0,static_cast<int>(static_cast<float>(SpoolPercent)*1024.0f),0,rotation,static_cast<int>(m_pEAXCar->GetPhysRPM()));
        ++gnMemLeakTurboBLOWOFFCountTest;
        m_refCount=static_cast<unsigned short>(m_pTurboBlowoffControl?m_pTurboBlowoffControl->GetRefCount():0);
        tLastBlowoffTime=m_pEAXCar->GetCurTime();
        m_BlowoffRampDown.Initialize(1.0f,1.0f,1,static_cast<eCURVETYPE>(0));
    }
    return 0;
}


bool CARSFX_Turbo::IsBlowOffDone()
{
    if (!m_pTurboBlowoffControl) return true;
    return m_pTurboBlowoffControl->GetRefCount()==1 || m_BlowoffRampDown.GetValue()==0.0f;
}


void CARSFX_Turbo::StopBlowOff()
{
    if (m_pTurboBlowoffControl) {
        delete m_pTurboBlowoffControl;
        m_pTurboBlowoffControl=0;
        --gnMemLeakTurboBLOWOFFCountTest;
    }
}


void CARSFX_Turbo::ResetSpool()
{
    SpoolCharge=0.0f;
}


void CARSFX_Turbo::UpdateBlowOff(float t)
{
    if (m_pTurboBlowoffControl) {
        m_BlowoffRampDown.Update(t);
        if (m_pEAXCar->GetThrottle()>MIN_TORQUE_FOR_BLOWOFF && m_BlowoffRampDown.GetValue()==1.0f && !m_pShiftingCtl->IsActive())
            m_BlowoffRampDown.Initialize(1.0f,0.0f,150,static_cast<eCURVETYPE>(0));
        if (IsBlowOffDone()) StopBlowOff();
    }
}


int CARSFX_Turbo::PlaySpl(int id, int volume, int psi, int azimuth , int rotation)
{
    if (IsSoundEnabled==1) {
        int nDMixOut=(volume*GetDMixLevelOutput(1))>>15;
        g_pEAXSound->SetCsisName("SND:Turbo Spool");
        m_pTurboSplControl=new Csis::FX_TURBO_01(id,nDMixOut,psi,GetDMixAzimuthOutput(0),rotation,static_cast<int>(m_pEAXCar->GetPhysRPM()));
        ++gnMemLeakTurboSPOOLCountTest;
    }
    return 0;
}


int CARSFX_Turbo::UpdateSpool(float t)
{
    if (!g_EAXIsPaused()) {
        if (m_fTurbo>0.01f) SpoolCharge=static_cast<float>(static_cast<long double>(m_fTurbo)+SpoolCharge);
        else SpoolCharge=static_cast<float>(static_cast<long double>(SpoolCharge)-m_pTurboData->Leak_Rate());
    }
    long double charge=SpoolCharge;
    float chargeTime=m_pTurboData->ChargeTime();
    if (!(charge>0.0f)) charge=0.0f;
    if (chargeTime<charge) charge=chargeTime;
    SpoolCharge=static_cast<float>(charge);
    int RPM=static_cast<int>(m_pEAXCar->GetPhysRPM())-1000;
    long double scaledRPM=static_cast<long double>(RPM)*0.01f;
    float roundedRPM=static_cast<float>(scaledRPM);
    long double rpmScale;
    if (!(scaledRPM>0.0f)) rpmScale=0.0f;
    else rpmScale=roundedRPM>1.0f?1.0f:roundedRPM;
    float SpoolChargeRPMScale=static_cast<float>(rpmScale*0.6f+0.4f);
    float SpoolChargeScale=static_cast<float>((SpoolChargeRPMScale)*m_pTurboData->ChargeTime());
    if (!(charge>0.0f)) charge=0.0f;
    if (SpoolChargeScale<charge) charge=SpoolChargeScale;
    SpoolCharge=static_cast<float>(charge);
    if (charge==(SpoolChargeRPMScale)*m_pTurboData->ChargeTime() && !bReachedPeak) {
        bReachedPeak=true;
        m_SpoolDuck.ClearStages();
        m_SpoolDuck.AddStage(0.0f,0.0f,1000,static_cast<eCURVETYPE>(0));
        m_SpoolDuck.AddStage(0.0f,307.2f,2000,static_cast<eCURVETYPE>(0));
    } else if (charge!=m_pTurboData->ChargeTime() && bReachedPeak) bReachedPeak=false;
    SpoolPercent=SpoolCharge/m_pTurboData->ChargeTime();
    vol_Spool=m_pTurboData->Vol_Spool();
    if (bReachedPeak) {
        m_SpoolDuck.Update(t);
        vol_Spool=(vol_Spool*g_nArrayCosTable[m_SpoolDuck.iGetValue()])>>15;
    }
    return 0;
}


void CARSFX_Turbo::UpdateParams(float t)
{
    if (!IsEnabled()) return;
    if (m_pEngineCtl->GetEngTorque()>MIN_TORQUE_FOR_BLOWOFF) m_fTurbo=m_pEngineCtl->GetEngTorque()*0.01f;
    else m_fTurbo=0.0f;
    UpdateBlowOff(t);
    UpdateSpool(t);
    switch (static_cast<int>(eTurboState)) {
    case 0:
        if (m_pEngineCtl->GetEngTorque()>MIN_TORQUE_FOR_BLOWOFF) eTurboState=static_cast<eSFX_TURBO>(1);
        break;
    case 1:
        if (m_pEngineCtl->GetEngTorque()<MIN_TORQUE_FOR_BLOWOFF) {
            eTurboState=static_cast<eSFX_TURBO>(2);
            PlayBlowoff(0,0,0,0,m_pEAXCar->GetRotation());
            ResetSpool();
            UpdateSpool(t);
        }
        break;
    case 2:
        if (IsBlowOffDone()) eTurboState=static_cast<eSFX_TURBO>(0);
        break;
    }

}


void CARSFX_Turbo::ProcessUpdate()
{
    if (m_pTurboBlowoffControl) {
        int nDMixOut=GetDMixLevelOutput(BlowoffID==1?2:3);
        int Az=GetDMixAzimuthOutput(0);
        int TmpBlowoffVol=(BlowoffVol*nDMixOut)>>15;
        TmpBlowoffVol=static_cast<int>(static_cast<float>(TmpBlowoffVol)*m_BlowoffRampDown.GetValue());
        m_pTurboBlowoffControl->SetAzimuth(Az);
        m_pTurboBlowoffControl->SetVolume(TmpBlowoffVol);
        m_pTurboBlowoffControl->CommitMemberData();
    }
    if (m_pTurboSplControl) {
        int Az=GetDMixAzimuthOutput(0);
        int nDMixOut=GetDMixLevelOutput(1);
        int Tmpvol_Spool=(vol_Spool*nDMixOut)>>15;
        m_pTurboSplControl->SetVolume(Tmpvol_Spool);
        m_pTurboSplControl->SetPSI(static_cast<int>(static_cast<float>(SpoolPercent)*1024.0f));
        m_pTurboSplControl->SetAzimuth(Az);
        m_pTurboSplControl->SetRotation(static_cast<int>((m_pEAXCar->GetPhysTRQ())*10.24f));
        m_pTurboSplControl->SetRPM(static_cast<int>(m_pEAXCar->GetPhysRPM()));
        m_pTurboSplControl->CommitMemberData();
    }
}


SndBase* CARSFX_Turbo::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_Turbo;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_Turbo;
}

// R25 complete PC reconstruction; see lane/evidence audit.
void CARSFX_Turbo::Detach()
{
    Destroy();
    Disable();
}
