#include <DMixInputs.hpp>
#include "../EAXSound.hpp"
extern "C" {
int SNDvol(int, int);
int SND3dpos(int, int, int);
int SNDpitchmult(int, int);
int SNDCTRL_lowpass(int, int);
int SNDCTRL_drylevel(int, int);
int SNDfxlevel(int, int, int);
}
char* GetGinsuData(const char* filename);
#include "../Stream/SpeechModule.hpp"
#include "../EAXCarState.hpp"
#include "../EAXAemsManager.h"
#include "../eaxcar.hpp"
#include "../Ginsu/ginsu.h"
#include "../SND_GEN/ENGINES_AEMS2.h"
#include "../sfxctl/SFXCTL_Tunnel.hpp"
#include "../SFXCTL/SFXCTL_HybridMotor.hpp"
#include "../SFXCTL/SFXCTL_Shifting.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../SFXCTL/SFXCTL_Engine.hpp"
#include "../carsfx/CARSFX_Engine.hpp"

// PC TypeInfo 0x8efb2c; all four original fields traced.
SndBase::TypeInfo CARSFX_AEMSEngine::s_TypeInfo = {static_cast<int>(0x20000u), const_cast<char*>("CARSFX_AEMSEngine"), &SndBase::s_TypeInfo, &CARSFX_AEMSEngine::CreateObject};


SndBase::TypeInfo* CARSFX_AEMSEngine::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_AEMSEngine::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efb3c; all four original fields traced.
SndBase::TypeInfo CARSFX_SingleGinsuEng::s_TypeInfo = {static_cast<int>(0x20010u), const_cast<char*>("CARSFX_SingleGinsuEng"), &SndBase::s_TypeInfo, &CARSFX_SingleGinsuEng::CreateObject};


SndBase::TypeInfo* CARSFX_SingleGinsuEng::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_SingleGinsuEng::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efb4c; all four original fields traced.
SndBase::TypeInfo CARSFX_DualGinsuEng::s_TypeInfo = {static_cast<int>(0x20020u), const_cast<char*>("CARSFX_DualGinsuEng"), &SndBase::s_TypeInfo, &CARSFX_DualGinsuEng::CreateObject};


SndBase::TypeInfo* CARSFX_DualGinsuEng::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_DualGinsuEng::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int CARSFX_AEMSEngine::GetController(int index)
{
    switch (index)
    {
        case 0: return 4;
        case 1: return 7;
        default: return -1;
    }
}


void CARSFX_AEMSEngine::UpdateParams(float t )
{

}


void CARSFX_EngineBase::Destroy()
{

}


void CARSFX_EngineBase::UpdateParams(float t )
{

}


void CARSFX_EngineBase::InitializeEngine()
{

}


void CARSFX_EngineBase::SetEngineParams()
{

}


void CARSFX_EngineBase::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_AEMSEngine::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_GinsuEngine::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_EngineBase::InitSFX()
{
    SndBase::InitSFX();
}


void CARSFX_AEMSEngine::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void CARSFX_GinsuEngine::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 2: m_pShiftingCtl = static_cast<SFXCTL_Shifting*>(control); break;
    case 4: m_pEngineCtl = static_cast<SFXCTL_Engine*>(control); break;
    case 5: m_pHybridEngCtl = static_cast<SFXCTL_HybridMotor*>(control); break;
    case 6: m_pTunnelCtl = static_cast<SFXCTL_Tunnel*>(control); break;
    case 7: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void CARSFX_EngineBase::ProcessUpdate()
{
    SetEngineParams();
}


void CARSFX_EngineBase::Detach()
{
    if (m_pcsisCarCtrl)
    {
        delete m_pcsisCarCtrl;
        m_pcsisCarCtrl = 0;
    }
    if (m_pTranny)
    {
        delete m_pTranny;
        m_pTranny = 0;
    }
}

void CARSFX_GinsuEngine::Detach()
{
    int index = 0;
    while ((m_pEAXCar->m_EngineType == eGINSU_ENG_SINGLE && index < m_pEAXCar->m_EngineType) ||
           (m_pEAXCar->m_EngineType == eGINSU_ENG_DUAL && index < m_pEAXCar->m_EngineType))
    {
        stGinsuData& data = m_GinsuData[index];
        if (data.mSynth)
        {
            SNDSYS_entercritical();
            SNDvol(data.mSNDhandle, 0);
            SNDSYS_leavecritical();
        }
        ++index;
    }
    CARSFX_EngineBase::Detach();
}


void CARSFX_GinsuEngine::InitSFX()
{
    CARSFX_EngineBase::InitSFX();
    InitializeEngine();
    Enable();
}


int CARSFX_GinsuEngine::GetController(int index)
{
    switch (index) {
    case 0: return 4;
    case 1: return 5;
    case 2: return 6;
    case 3: return 7;
    case 4: return 2;
    default: return -1;
    }
}


CARSFX_EngineBase::~CARSFX_EngineBase()
{
    delete m_pcsisCarCtrl;
    delete m_pTranny;
}


CARSFX_EngineBase::CARSFX_EngineBase()
{
    m_pcsisCarCtrl=0;
    m_pTranny=0;
    m_pEngineCtl=0;
    m_p3DCarPosCtl=0;
    PitchMultipli=0.0f;
    SPU_or_EE=0;
}


CARSFX_GinsuEngine::CARSFX_GinsuEngine()
    : m_pHybridEngCtl(0)
{
    m_pEngineCtl=0;
    GinsuInitialized=false;
    InitCnt=0;
    m_pShiftingCtl=0;
}


CARSFX_SingleGinsuEng::CARSFX_SingleGinsuEng()
{

}


CARSFX_DualGinsuEng::CARSFX_DualGinsuEng()
{

}


CARSFX_AEMSEngine::CARSFX_AEMSEngine()
{
    static int AI_ENGINE_PITCH_OFFSET=0;
    AI_ENGINE_PITCH_OFFSET=(AI_ENGINE_PITCH_OFFSET+500)%3000;
    m_iAIPitchOffset=AI_ENGINE_PITCH_OFFSET-1500;
}


char* GetGinsuData(const char* filename)
{
    int index=gAEMSMgr.IsAssetInList(Attrib::StringKey(filename));
    if (index==-1) return 0;
    if (g_SndAssetList[index].mBankSlot) return g_SndAssetList[index].mBankSlot->MAINmemLocation;
    return static_cast<char*>(g_SndAssetList[index].pmem);
}


void CARSFX_GinsuEngine::StartupGinsu()
{
    int Index=0;
    while ((m_pEAXCar->m_EngineType==eGINSU_ENG_SINGLE && Index<1) || (m_pEAXCar->m_EngineType==eGINSU_ENG_DUAL && Index<2)) {
        const char* filename=0;
        if (Index==0) filename=m_pEAXCar->mEngineInfo.Filename_GinsuAccel().GetString();
        else if (Index==1) filename=m_pEAXCar->mEngineInfo.Filename_GinsuDecel().GetString();
        char* filedata=GetGinsuData(filename);
        if (!filedata) return;
        stGinsuData* pData=&m_GinsuData[Index];
        if (!pData->mSynthData) pData->mSynthData=new ("AUD: Ginsu synth data") GinsuSynthData();
        int blocksize=GinsuSynthesis::GetMemblockSize();
        if (!pData->mSynthBlock) pData->mSynthBlock=gAudioMemoryManager.AllocateMemory(blocksize,"AUD: Ginsu synth workspace",false);
        if (!pData->mSynth) pData->mSynth=new ("AUD: Ginsu synth object") GinsuSynthesis(pData->mSynthBlock,blocksize);
        if (pData->mSynthData->BindToData(filedata)) {
            pData->mSynth->SetSynthData(*pData->mSynthData);
            pData->mMaxFrequency=pData->mSynthData->GetMaxFrequency();
            pData->mMinFrequency=pData->mSynthData->GetMinFrequency();
            if (pData->mSNDhandle<0) pData->mSNDhandle=pData->mSynth->StartSynthesis(pData->mMinFrequency);
        }
        ++Index;
    }
    GinsuInitialized=true;
}


CARSFX_GinsuEngine::~CARSFX_GinsuEngine()
{
    int Index=0;
    while ((m_pEAXCar->m_EngineType==eGINSU_ENG_SINGLE && Index<1) || (m_pEAXCar->m_EngineType==eGINSU_ENG_DUAL && Index<2)) {
        stGinsuData* pData=&m_GinsuData[Index];
        if (pData->mSynth) pData->mSynth->StopSynthesis();
        delete pData->mSynth; pData->mSynth=0;
        delete pData->mSynthData; pData->mSynthData=0;
        if (pData->mSynthBlock) gAudioMemoryManager.FreeMemory(pData->mSynthBlock);
        pData->mSynthBlock=0;
        ++Index;
    }
}


void CARSFX_GinsuEngine::InitializeEngine()
{
    StartupGinsu();
    int UseEE=SPU_or_EE;
    m_pcsisCarCtrl=new Csis::CAR(m_pEAXCar->GetAttributes().CarID(),0,0,0,0,0,0,0,0,0,0,0,UseEE,0,0,0,0,0,0,0,0,0,0,0,0,0);
    m_refCount=static_cast<unsigned short>(m_pcsisCarCtrl->GetRefCount());
    if (GetPhysCar()->GetContext()==Sound::CONTEXT_PLAYER && m_pEAXCar->GetAttributes().Tranny()) {
        m_pTranny=new Csis::CAR_TRANNY(m_pEAXCar->GetAttributes().CarID(),0,0,0,0,25000,0,32767,0);
        int ref=m_pTranny->GetRefCount();
        (void)ref;
    }
}


void CARSFX_GinsuEngine::SetEngineParams()
{
    if (!IsEnabled()) return;
    m_GinsuRPM=m_pHybridEngCtl->m_GinsuScaledRPM;
    PitchMultipli=static_cast<float>(GetDMixPitchOutput(4))*0.000244140625f;
    SetGinsuParams();
    if (m_pcsisCarCtrl) {
        int nDMixOut=GetDMixLevelOutput(1);
        int TmpVol=(m_pHybridEngCtl->m_EngVolAEMS*nDMixOut)>>15;
        TmpVol=(TmpVol*32767)>>15;
        int nFXDryVol=m_pTunnelCtl->m_AEMSDryVol;
        int nFXWetVol=(m_pTunnelCtl->m_AEMSWetVol*nDMixOut)>>15;
        m_pcsisCarCtrl->SetVOL_ENG(TmpVol-32767);
        m_pcsisCarCtrl->SetVOL_EXH(TmpVol-32767);
        int TmpRpmVol=(m_pHybridEngCtl->m_EngVolRedLine*nDMixOut)>>15;
        m_pcsisCarCtrl->SetMAX_RPM(TmpRpmVol);
        m_pcsisCarCtrl->SetRPM(static_cast<int>(m_GinsuRPM));
        m_pcsisCarCtrl->SetCOMMON_PARAMETERS_PITCH_OFFSET(-16383-static_cast<int>(static_cast<float>(PitchMultipli)*-16383.0f));
        m_pcsisCarCtrl->SetTORQUE(static_cast<int>((m_pEngineCtl->GetEngTorque())*10.24f));
        m_pcsisCarCtrl->SetCOMMON_PARAMETERS_ROTATION(m_pEngineCtl->m_Rotation);
        m_pcsisCarCtrl->SetCOMMON_PARAMETERS_AZIMUTH(GetDMixAzimuthOutput(0));
        m_pcsisCarCtrl->SetFX_DRY(nFXDryVol-32767);
        m_pcsisCarCtrl->SetFX_AMOUNT(nFXWetVol);
        int cutoff=GetDMixLevelOutput(5);
        if (m_pEngineCtl->m_DistanceFltr<cutoff) cutoff=m_pEngineCtl->m_DistanceFltr;
        m_pcsisCarCtrl->SetFILTERS_FILTER(cutoff);
        m_pcsisCarCtrl->SetFILTERS_FILTER_RND(m_pHybridEngCtl->m_bAEMSLPF?11000:0);
        m_pcsisCarCtrl->SetFILTERS_FILTER_Trig(0);
        m_pcsisCarCtrl->CommitMemberData();
    }
    if (!m_pTranny) return;
    m_pTranny->SetMagnitude(static_cast<int>(static_cast<float>(GetPhysCar()->GetForwardSpeed())*15.0f));
    m_pTranny->SetVOL(GetDMixLevelOutput(3));
    m_pTranny->SetAZIMUTH(GetDMixAzimuthOutput(0));
    m_pTranny->SetPITCH_OFFSET(GetDMixPitchOutput(4));
    m_pTranny->SetREVERB_AND_FILTERS_LoPass(GetDMixLevelOutput(5));
    m_pTranny->SetREVERB_AND_FILTERS_Wet(m_pTunnelCtl->m_AEMSWetVol);
    m_pTranny->SetREVERB_AND_FILTERS_Dry(m_pTunnelCtl->m_AEMSDryVol);
    m_pTranny->SetSingle_Shot(m_pShiftingCtl && m_pShiftingCtl->IsActive()?1:0);
    m_pTranny->CommitMemberData();
}


void CARSFX_SingleGinsuEng::SetGinsuParams()
{
    if (!GinsuInitialized) return;
    int nDMixOut=GetDMixLevelOutput(2);
    int TmpVol=(m_pHybridEngCtl->m_EngVolAccelGinsu*nDMixOut)>>15;
    float freq=m_GinsuRPM, fPitchBelowMinFreq=1.0f;
    if (m_GinsuRPM<m_GinsuData[0].mMinFrequency) {
        freq=m_GinsuData[0].mMinFrequency;
        fPitchBelowMinFreq=m_GinsuRPM/freq;
    }
    int nFXDryVol=m_pTunnelCtl->m_GinsuDryVol>>8;
    if (nFXDryVol<0) nFXDryVol=0; else if (nFXDryVol>127) nFXDryVol=127;
    m_GinsuAccelVol=TmpVol>>8;
    if (m_GinsuAccelVol<0) m_GinsuAccelVol=0; else if (m_GinsuAccelVol>127) m_GinsuAccelVol=127;
    int nFXWetVol=(m_pTunnelCtl->m_GinsuWetVol*nDMixOut)>>23;
    if (nFXWetVol<0) nFXWetVol=0; else if (nFXWetVol>127) nFXWetVol=127;
    SNDSYS_entercritical();
    SNDvol(m_GinsuData[0].mSNDhandle,m_GinsuAccelVol);
    SND3dpos(m_GinsuData[0].mSNDhandle,GetDMixAzimuthOutput(0),0);
    SNDpitchmult(m_GinsuData[0].mSNDhandle,static_cast<int>((fPitchBelowMinFreq)*PitchMultipli*4096.0f));
    SNDCTRL_lowpass(m_GinsuData[0].mSNDhandle,static_cast<int>(m_pHybridEngCtl->m_GinsuLPFVal));
    SNDCTRL_drylevel(m_GinsuData[0].mSNDhandle,nFXDryVol);
    SNDfxlevel(m_GinsuData[0].mSNDhandle,0,nFXWetVol);
    SNDSYS_leavecritical();
    m_GinsuData[0].mSynth->UpdateFrequency(freq,60.0f);
    m_GinsuRPM=static_cast<float>(static_cast<float>(m_GinsuData[0].mSynth->GetCurrentPitch())*fPitchBelowMinFreq*120.0f);
}


void CARSFX_DualGinsuEng::SetGinsuParams()
{
    if (!GinsuInitialized) return;
    int nDMixOut=GetDMixLevelOutput(2);
    int TmpVol=(m_pHybridEngCtl->m_EngVolAccelGinsu*nDMixOut)>>15;
    int cutoff=GetDMixLevelOutput(5);
    int LowPassFilter=static_cast<int>(m_pHybridEngCtl->m_GinsuLPFVal);
    if (LowPassFilter>=cutoff) LowPassFilter=cutoff;
    float freq=m_GinsuRPM, fPitchBelowMinFreq=1.0f;
    if (m_GinsuRPM<m_GinsuData[0].mMinFrequency) {
        freq=m_GinsuData[0].mMinFrequency;
        fPitchBelowMinFreq=m_GinsuRPM/freq;
    }
    int nFXDryVol=m_pTunnelCtl->m_GinsuDryVol>>8;
    if (nFXDryVol<0) nFXDryVol=0; else if (nFXDryVol>127) nFXDryVol=127;
    m_GinsuAccelVol=TmpVol>>8;
    if (m_GinsuAccelVol<0) m_GinsuAccelVol=0; else if (m_GinsuAccelVol>127) m_GinsuAccelVol=127;
    int nFXWetVol=(m_pTunnelCtl->m_GinsuWetVol*nDMixOut)>>23;
    if (nFXWetVol<0) nFXWetVol=0; else if (nFXWetVol>127) nFXWetVol=127;
    SNDSYS_entercritical();
    SNDvol(m_GinsuData[0].mSNDhandle,m_GinsuAccelVol);
    SND3dpos(m_GinsuData[0].mSNDhandle,GetDMixAzimuthOutput(0),0);
    SNDpitchmult(m_GinsuData[0].mSNDhandle,static_cast<int>((fPitchBelowMinFreq)*PitchMultipli*4096.0f));
    SNDCTRL_lowpass(m_GinsuData[0].mSNDhandle,LowPassFilter);
    SNDCTRL_drylevel(m_GinsuData[0].mSNDhandle,nFXDryVol);
    SNDfxlevel(m_GinsuData[0].mSNDhandle,0,nFXWetVol);
    m_GinsuData[0].mSynth->UpdateFrequency(freq,60.0f);
    m_GinsuRPM=static_cast<float>(static_cast<float>(m_GinsuData[0].mSynth->GetCurrentPitch())*fPitchBelowMinFreq*120.0f);
    nFXDryVol=m_pTunnelCtl->m_GinsuDryVol>>8;
    TmpVol=(m_pHybridEngCtl->m_EngVolDecelGinsu*nDMixOut)>>15;
    if (nFXDryVol<0) nFXDryVol=0; else if (nFXDryVol>127) nFXDryVol=127;
    m_GinsuDecelVol=TmpVol>>8;
    if (m_GinsuDecelVol<0) m_GinsuDecelVol=0; else if (m_GinsuDecelVol>127) m_GinsuDecelVol=127;
    nFXWetVol=(m_pTunnelCtl->m_GinsuWetVol*nDMixOut)>>23;
    if (nFXWetVol<0) nFXWetVol=0; else if (nFXWetVol>127) nFXWetVol=127;
    SNDvol(m_GinsuData[1].mSNDhandle,m_GinsuDecelVol);
    SND3dpos(m_GinsuData[1].mSNDhandle,GetDMixAzimuthOutput(0),0);
    SNDpitchmult(m_GinsuData[1].mSNDhandle,static_cast<int>((fPitchBelowMinFreq)*PitchMultipli*4096.0f));
    SNDCTRL_lowpass(m_GinsuData[1].mSNDhandle,LowPassFilter);
    SNDCTRL_drylevel(m_GinsuData[1].mSNDhandle,nFXDryVol);
    SNDfxlevel(m_GinsuData[1].mSNDhandle,0,nFXWetVol);
    m_GinsuData[1].mSynth->UpdateFrequency(freq,60.0f);
    SNDSYS_leavecritical();
}

int ntestrefcount=0;


void CARSFX_AEMSEngine::InitSFX()
{
    CARSFX_EngineBase::InitSFX();
    g_pEAXSound->SetCsisName(this);
    m_pcsisCarCtrl=new Csis::CAR(m_pEAXCar->GetAttributes().CarID(),0,0,0,0,0,0,0,0,0,0,0,SPU_or_EE,0,0,0,0,0,0,0,0,0,0,0,0,0);
    ntestrefcount=m_pcsisCarCtrl?m_pcsisCarCtrl->GetRefCount():0;
}


void CARSFX_AEMSEngine::SetEngineParams()
{
    Attrib::Gen::engineaudio::_LayoutStruct* layout=static_cast<Attrib::Gen::engineaudio::_LayoutStruct*>(m_pEAXCar->GetAttributes().mLayoutPtr);
    float scaled=m_pEngineCtl->GetEngRPM()-1000.0f;
    scaled*=0.00011111111234640703f;
    scaled*=(static_cast<float>(layout->MaxRPM)-layout->MinRPM);
    float ScaledRPM=static_cast<float>(scaled+layout->MinRPM);
    if (!m_pcsisCarCtrl) return;
    int CurPitch=m_iAIPitchOffset+16000;
    float multiplier=static_cast<float>(GetDMixPitchOutput(4))*0.000244140625f;
    PitchMultipli=static_cast<float>(multiplier);
    CurPitch=static_cast<int>(CurPitch*multiplier-16000.0f);
    int nDMixOut=GetDMixLevelOutput(1);
    SetDMIX_Input(1,nDMixOut);
    int TmpVol=(m_pEngineCtl->m_iEngineVol*nDMixOut)>>15;
    TmpVol=(TmpVol*32767)>>15;
    m_pcsisCarCtrl->SetVOL_ENG(TmpVol-32767);
    m_pcsisCarCtrl->SetVOL_EXH(TmpVol-32767);
    m_pcsisCarCtrl->SetRPM(static_cast<int>(ScaledRPM));
    m_pcsisCarCtrl->SetCOMMON_PARAMETERS_PITCH_OFFSET(CurPitch);
    m_pcsisCarCtrl->SetTORQUE(static_cast<int>((m_pEngineCtl->GetEngTorque())*10.24f));
    m_pcsisCarCtrl->SetCOMMON_PARAMETERS_ROTATION(m_pEngineCtl->m_Rotation);
    m_pcsisCarCtrl->SetCOMMON_PARAMETERS_AZIMUTH(GetDMixAzimuthOutput(0));
    int filter=GetDMixLevelOutput(5);
    if (m_pEngineCtl->m_DistanceFltr<filter) filter=m_pEngineCtl->m_DistanceFltr;
    m_pcsisCarCtrl->SetFILTERS_FILTER(filter);
    m_pcsisCarCtrl->CommitMemberData();
    CARSFX_EngineBase::SetEngineParams();
}


CARSFX_AEMSEngine::~CARSFX_AEMSEngine()
{

}


CARSFX_SingleGinsuEng::~CARSFX_SingleGinsuEng()
{

}


CARSFX_DualGinsuEng::~CARSFX_DualGinsuEng()
{

}


SndBase* CARSFX_AEMSEngine::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_AEMSEngine;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_AEMSEngine;
}


SndBase* CARSFX_SingleGinsuEng::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_SingleGinsuEng;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_SingleGinsuEng;
}


SndBase* CARSFX_DualGinsuEng::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_DualGinsuEng;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_DualGinsuEng;
}
