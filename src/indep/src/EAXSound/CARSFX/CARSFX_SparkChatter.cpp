#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include "../EAXSound.hpp"
#include "../EAXTunerCar.hpp"
#include "../eaxcar.hpp"
#include "../SND_GEN/ENGINES_AEMS2.h"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../carsfx/CARSFX_SparkChatter.hpp"

SndBase::TypeInfo CARSFX_SparkChatter::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_SPARK_CHATTER), const_cast<char*>("CARSFX_SparkChatter"), &SndBase::s_TypeInfo, &CARSFX_SparkChatter::CreateObject};
#pragma data_seg()

SndBase::TypeInfo* CARSFX_SparkChatter::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_SparkChatter::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

int CARSFX_SparkChatter::GetController(int index)
{
    switch (index)
    {
        case 0: return 2;
        case 1: return 7;
        default: return -1;
    }
}

void CARSFX_SparkChatter::AttachController(SFXCTL* psfxctl)
{
    switch (psfxctl->GetObjectIndex())
    {
    case 2: m_pShiftingCTL = static_cast<SFXCTL_Shifting*>(psfxctl); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(psfxctl); break;
    }
}

void CARSFX_SparkChatter::Destroy()
{
    if (m_pSparkChatterControl)
    {
        delete m_pSparkChatterControl;
        m_pSparkChatterControl = 0;
    }
    m_pShiftingCTL = 0;
    m_pSparkChatterOutput = 0;
}

void CARSFX_SparkChatter::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_UGL = m_pEAXCar->GetEngineUpgradeLevel();
    m_pSweetnersData = &m_pEAXCar->GetAttributes();
}

void CARSFX_SparkChatter::UpdateMixerOutputs()
{
    if (BlipVol) {
        SetDMIX_Input(2, AUDIO_Q15_FULL_LEVEL);
        SetDMIX_Input(0, BlipVol);
    } else {
        SetDMIX_Input(2, 0);
    }
}

CARSFX_SparkChatter::~CARSFX_SparkChatter()
{
    Destroy();
}

void CARSFX_SparkChatter::UpdateParams(float t )
{
    if (!IsEnabled() || m_pStateBase->m_eStateType!=eMM_PLAYERCAR) return;
    EAXTunerCar* car=static_cast<EAXTunerCar*>(m_pEAXCar);
    if (car->PlayBackFire && m_pSparkChatterControl &&
        (car->GetCurGear()==static_cast<Gear>(2) || car->GetCurGear()==static_cast<Gear>(1))) {
        if (m_pSparkChatterControl->GetForce_Trigger()==1) {
            m_pSparkChatterControl->SetForce_Trigger(0);
            m_pSparkChatterControl->CommitMemberData();
        } else {
            car->PlayBackFire=false;
            m_pSparkChatterControl->SetForce_Trigger(1);
            m_pSparkChatterControl->CommitMemberData();
        }
    }
}

CARSFX_SparkChatter::CARSFX_SparkChatter()
{
    m_pSparkChatterControl=0;
    m_pSparkChatterOutput=0;
    m_pShiftingCTL=0;
    SparkChatOutputClients.m_pThis=this;
    SparkChatOutputClients.CreateClient.pClientData=&SparkChatOutputClients;
    SparkChatOutputClients.UpdateClient.pClientData=&SparkChatOutputClients;
    SparkChatOutputClients.DestroyClient.pClientData=&SparkChatOutputClients;
    SparkChatOutputClients.CreateClient.pClientFunc=SparkChatCreateCallBack;
    SparkChatOutputClients.DestroyClient.pClientFunc=SparkChatDestroyCallBack;
    m_pSweetnersData=0;
    BlipVol=0;
}

void CARSFX_SparkChatter::InitSFX()
{
    SndBase::InitSFX();
    g_pEAXSound->SetCsisName(this);
    m_pSparkChatterControl=new Csis::CAR_Sputter(m_pEAXCar->GetAttributes().CarID(),reinterpret_cast<int>(this),0,0,0,0,0,0,0,0,0);
     static int tmp_refCnt=m_pSparkChatterControl->GetRefCount();
}

void CARSFX_SparkChatter::SparkChatCreateCallBack(Csis::Class* pSparkChatClass, Csis::Parameter* pParameters, void* pClientData)
{
    SparkChatOutputInstance* pSparkChatInstance=static_cast<SparkChatOutputInstance*>(pClientData);
    Csis::CAR_SputOutputStruct* pSparkData=reinterpret_cast<Csis::CAR_SputOutputStruct*>(pParameters);
    if (pSparkData->car_id==reinterpret_cast<int>(pSparkChatInstance->m_pThis)) {
        Csis::Class::UnsubscribeConstructor(&Csis::gCAR_SputOutputHandle,&pSparkChatInstance->CreateClient);
        pSparkChatInstance->UpdateClient.pClientFunc=SparkChatUpdateCallBack;
        pSparkChatClass->SubscribeMemberData(&pSparkChatInstance->UpdateClient);
        pSparkChatClass->SubscribeDestructor(&pSparkChatInstance->DestroyClient);
    }
}

void CARSFX_SparkChatter::SparkChatUpdateCallBack(Csis::Parameter* pParameters, void* pClientData)
{
    SparkChatOutputInstance* pSparkChatInstance=static_cast<SparkChatOutputInstance*>(pClientData);
    pSparkChatInstance->m_pThis->ReceiveSparkChatterInputs(reinterpret_cast<Csis::CAR_SputOutputStruct*>(pParameters));
}

void CARSFX_SparkChatter::ReceiveSparkChatterInputs(Csis::CAR_SputOutputStruct* pInputs)
{
    BlipVol=pInputs->volume;
}

void CARSFX_SparkChatter::SparkChatDestroyCallBack(Csis::Class* pSparkChatClass, void* pClientData)
{
    SparkChatOutputInstance* pSparkChatInstance=static_cast<SparkChatOutputInstance*>(pClientData);
    pSparkChatInstance->m_pThis->UpdateMixerOutputs();
    pSparkChatClass->UnsubscribeMemberData(&pSparkChatInstance->UpdateClient);
    pSparkChatClass->UnsubscribeDestructor(&pSparkChatInstance->DestroyClient);
}

void CARSFX_SparkChatter::ProcessUpdate()
{
    if (m_pSparkChatterControl) {
        int mix=GetDMixOutput(1,DMX_VOL);
        int TmpVol=(mix*m_pSweetnersData->Vol_Sputters())>>15;
        m_pSparkChatterControl->SetCOMMON_PARAMETERS_AZIMUTH(GetDMixOutput(0,DMX_AZIM));
        m_pSparkChatterControl->SetCOMMON_PARAMETERS_PITCH_OFFSET(0);
        m_pSparkChatterControl->SetCOMMON_PARAMETERS_ROTATION(0);
        m_pSparkChatterControl->SetForce_Trigger(0);
        m_pSparkChatterControl->SetRPM(static_cast<int>(m_pEAXCar->GetPhysRPM()));
        m_pSparkChatterControl->SetTORQUE(static_cast<int>((m_pEAXCar->GetPhysTRQ())*10.24f));
        m_pSparkChatterControl->SetVOL(TmpVol);
        m_pSparkChatterControl->SetAccel_true(static_cast<int>(m_pEAXCar->IsAccelerating()));
        m_pSparkChatterControl->SetShifting_true(static_cast<int>(m_pShiftingCTL->IsActive()));
        m_pSparkChatterControl->CommitMemberData();
    }
}

SndBase* CARSFX_SparkChatter::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) CARSFX_SparkChatter;
    return new (s_TypeInfo.typeName, true) CARSFX_SparkChatter;
}
