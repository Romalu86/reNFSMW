#include <new>
#include "EAXCarState.hpp"
#include "eaxcar.hpp"

// PC StateInfo 0x8ef988; all four original fields traced.
CSTATE_Base::StateInfo EAXCar::s_StateInfo = {static_cast<int>(0x20000u), "EAXCar", 0, &EAXCar::CreateState};


CSTATE_Base::StateInfo* EAXCar::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXCar::GetStateName() const
{
    return s_StateInfo.stateName;
}


float EAXCar::GetVelocityMagnitudeMPH()
{
    return GetPhysCar()->GetVelocityMagnitudeMPH();
}



int EAXCar::UpdateRotation()
{
    m_Rotation = 0x200;
    return 0;
}




bool EAXCar::IsRearCameraOn()
{
    if (m_IsDriveCamera != 0 && m_PovType != 0) return true;
    return false;
}


void EAXCar::UpdatePov()
{
    m_IsDriveCamera = 0;
}


int EAXCar::SFXMessage(eSFXMessageType message , unsigned int first , unsigned int second )
{
    switch (static_cast<int>(message)) {
    case 1: return 0;
    }
    return 0;
}


void EAXCar::ProcessUpdate()
{
    if (!GetPhysCar()) return;
    for (SndBase* object = m_pHeadSFXObj; object; object = object->m_pNextSFX)
        object->ProcessUpdate();
}


void EAXCar::UpdateParams(float time)
{
    if (GetPhysCar()) {
        UpdateCarPhysics();
        CSTATE_Base::UpdateParams(time);
    }
}

Attrib::Gen::shiftpattern* EAXCar::g_ShiftInfo = 0;

Attrib::Gen::turbosfx* EAXCar::g_TurboInfo = 0;


EAXCar::EAXCar()
    : m_FEEngineAttribs((m_nHornState=0, static_cast<const Attrib::Collection*>(0)),0,0),
      mEngineInfo((m_pPhysicsCTL=0, t_CurTime=0.0f, t_DeltaTime=0.0f,
                   m_bIsInSoundSphere=false, m_IsDriveCamera=0,
                   static_cast<const Attrib::Collection*>(0)),0,0),
      mShiftInfo(static_cast<const Attrib::Collection*>(0),0,0),
      mTurboInfo(static_cast<const Attrib::Collection*>(0),0,0),
      mAccelInfo(static_cast<const Attrib::Collection*>(0),0,0)
{
    m_EngUGL=static_cast<eAemsUpgradeLevel>(2);
    m_nTrueEngineUpgradeLevel=static_cast<eAemsUpgradeLevel>(2);
    m_nHornState=0;
    t_CurTime=0.0f; t_DeltaTime=0.0f;
    m_IsDriveCamera=0;
    m_pPhysicsCTL=0;
    m_fAudioRPM=0.0f;
    m_TurboUGL=static_cast<eAemsUpgradeLevel>(0);
    m_NOSUGL=static_cast<eAemsUpgradeLevel>(0);
    m_TireUGL=static_cast<eAemsUpgradeLevel>(0);
    m_TransmissionUGL=static_cast<eAemsUpgradeLevel>(0);
}


EAXCar::~EAXCar()
{
    CSTATE_Base::Destroy();
}


bool EAXCar::Detach()
{
    m_pCar = 0;
    return CSTATE_Base::Detach();
}

// PC 004D5A10; R24 independent native audit in evidence.
int UpgradeIntervals(int phys_cur_upgrade, int phys_num_upgrades, int aud_num_upgrades)
{
    phys_num_upgrades=4-phys_num_upgrades;
    if (phys_num_upgrades<=0) phys_num_upgrades=0;
    else if (phys_num_upgrades>4) phys_num_upgrades=4;
    if (phys_cur_upgrade<=0) phys_cur_upgrade=0;
    else if (phys_cur_upgrade>4) phys_cur_upgrade=4;
    int aud_engine_upgrade=0;
    if (phys_num_upgrades<3) {
        if (phys_num_upgrades>=1) {
            if (phys_num_upgrades+phys_cur_upgrade>=3) aud_engine_upgrade=1;
        } else {
            if (phys_num_upgrades+phys_cur_upgrade>=3) aud_engine_upgrade=2;
            else if (phys_num_upgrades+phys_cur_upgrade>=1) aud_engine_upgrade=1;
        }
    }
    if (aud_engine_upgrade<=0) aud_engine_upgrade=0;
    return aud_num_upgrades-1<aud_engine_upgrade ? aud_num_upgrades-1 : aud_engine_upgrade;
}

// PC 004F26D0; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXCar::CreateState(unsigned int allocator )
{
    const char* debug_name = s_StateInfo.stateName;
    return new (debug_name) EAXCar;
}

#include "SndBase.hpp"

// PC 004E4FD0..004E5280. The data lookups retain their reference snapshots
// across the actual attribute queries and use the original typed accessors.
void EAXCar::Attach(void* attachment)
{
    m_pCar=static_cast<EAX_CarState*>(attachment);
    if (GetSFXObject(2)) m_EngineType=eGINSU_ENG_DUAL;
    else if (GetSFXObject(1)) m_EngineType=eGINSU_ENG_SINGLE;
    else m_EngineType=eGINSU_ENG_AEMS;

    mEngineInfo.ChangeWithDefault(m_pCar->mEngineInfo.GetCollection());
    if (mEngineInfo.IsValid())
        mAccelInfo.ChangeWithDefault(mEngineInfo.acceltrans());

    int& transmissionUpgrades=m_pCar->mAttributes.transmission_upgrades();
    const int transmissionCurrent=m_pCar->mAttributes.transmission_current();
    const int transmissionLevel=static_cast<int>(static_cast<unsigned int>(transmissionCurrent)-
        static_cast<unsigned int>(transmissionUpgrades)+4u);
    int shiftIndex=0;
    for (int index=0; index<static_cast<int>(m_pCar->mAttributes.Num_ShiftSND()); ++index) {
        if (static_cast<int>(m_pCar->mAttributes.ShiftSND(index).Level)>transmissionLevel) break;
        shiftIndex=index;
    }
    mShiftInfo.ChangeWithDefault(m_pCar->mAttributes.ShiftSND(shiftIndex).Item);
    if (!g_ShiftInfo) g_ShiftInfo=&mShiftInfo;

    Attrib::Gen::turbosfx* turboInfo=g_TurboInfo;
    if (turboInfo) {
        mTurboInfo.ChangeWithDefault(turboInfo->GetCollection());
    } else {
        int& inductionUpgrades=m_pCar->mAttributes.induction_upgrades();
        const int inductionCurrent=m_pCar->mAttributes.induction_current();
        const int inductionLevel=static_cast<int>(static_cast<unsigned int>(inductionCurrent)-
            static_cast<unsigned int>(inductionUpgrades)+4u);
        int turboIndex=0;
        for (int index=0; index<static_cast<int>(m_pCar->mAttributes.Num_TurboSND()); ++index) {
            if (static_cast<int>(m_pCar->mAttributes.TurboSND(index).Level)>inductionLevel) break;
            turboIndex=index;
        }
        mTurboInfo.ChangeWithDefault(m_pCar->mAttributes.TurboSND(turboIndex).Item);
        if (!g_TurboInfo) g_TurboInfo=&mTurboInfo;
    }
    CSTATE_Base::Attach(attachment);
}

// PC 004D5A90..004D5BB7. The PC caller supplies the player engine upgrade
// level as a second argument; the PS2 own procedure has the one-argument form.
unsigned int GenerateUpgradedEngine(EAX_CarState* car, int engineUpgradeLevel)
{
    Attrib::Gen::pvehicle attributes(car->mAttributes);
    const int availableEngineUpgrades=attributes.engine_upgrades();
    int currentEngineUpgrade=attributes.engine_current();
    if (car->mContext==Sound::CONTEXT_AIRACER) {
        int minimumUpgrade=static_cast<int>(4u-static_cast<unsigned int>(availableEngineUpgrades));
        if (minimumUpgrade<=0) minimumUpgrade=0;
        else if (minimumUpgrade>4) minimumUpgrade=4;
        currentEngineUpgrade=static_cast<int>(static_cast<unsigned int>(engineUpgradeLevel)-
            static_cast<unsigned int>(minimumUpgrade));
        if (currentEngineUpgrade<0) currentEngineUpgrade=0;
    }
    int& engineUpgrades=attributes.engine_upgrades();
    const int numAudioUpgrades=static_cast<int>(attributes.Num_engineaudio());
    const int audioUpgrade=UpgradeIntervals(currentEngineUpgrade, engineUpgrades, numAudioUpgrades);
    Attrib::Gen::engineaudio engine(attributes.engineaudio(audioUpgrade), 0, 0);
    return engine.GetCollection();
}

// Native retail no-op virtuals remain defined once in eaxcar.hpp.
