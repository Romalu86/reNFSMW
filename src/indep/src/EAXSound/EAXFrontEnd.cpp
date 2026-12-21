extern int IsSoundEnabled;
// PC 0091208C: observed static storage and original initial bytes 00000000.
int Debug_Common_FE_OFF = 0;
extern float g_SliderValue;
// Original parameter records; dedicated header is not attested in ORIGINAL_TREE.
struct PlayFrontEndSampleSt { int nHack, id, volume, pitch, azimuth; };
struct PlayCommonSampleSt { int nHack, id, volume, pitch, azimuth; };
#include "../generated/messages/MMiscSound.h"
#include "SND_GEN/FE_AEMS.h"
#include "EAXSound.hpp"
#include "SFX_base.hpp"
#include "SND_GEN/MAIN_AEMS.h"


char* GetFESoundName(eMenuSoundTriggers trigger )
{
    return 0;
}


int GetDriveOnIndexOffsetForCarType(CarType type )
{
    return 0;
}


void EAXFrontEnd::Initialize()
{

}


void* EAXFrontEnd::GetEventPointer(int event )
{
    return 0;
}


void EAXFrontEnd::UpdateDriveOn()
{

}


void EAXFrontEnd::SetFEDrivingCarState(bVector3* position , bVector3* velocity , Camera* camera , int view )
{

}


void EAXFrontEnd::PlayDriveOnSnd(eMenuSoundTriggers trigger , int view , CarType type )
{

}


void EAXFrontEnd::EndDriveOnSnd(eMenuSoundTriggers trigger , int view )
{

}


void EAXFrontEnd::DestroyDriveOn(DRIVE_ON_STATE state , DRIVE_ON_CAR_INDEX car )
{

}


void EAXFrontEnd::DestroyAllDriveOnSnds()
{

}


void EAXFrontEnd::Update(void* event )
{

}


void EAXCommon::Initialize()
{

}


void EAXCommon::Stop(eMenuSoundTriggers trigger )
{

}


void* EAXCommon::GetEventPointer(int event )
{
    return 0;
}


void EAXCommon::Reset()
{

}


void EAXFrontEnd::AttachSFXOBJ(SFX_Base* sound, eSFXOBJ_MAIN_TYPES type)
{
    if (type == SFXOBJ_FEHUD) m_pSFXOBJ_FEHUD = sound;
}


void EAXCommon::AttachSFXOBJ(SFX_Base* sound, eSFXOBJ_MAIN_TYPES type)
{
    if (type == SFXOBJ_FEHUD) m_pSFXOBJ_FEHUD = sound;
}


EAXCommon::~EAXCommon()
{
    if (mMsgMiscSound) Hermes::Handler::Destroy(mMsgMiscSound);
}


void EAXCommon::Update(void* event )
{
    if (m_pRadar && m_pRadar->GetRefCount() <= 1)
    {
        delete m_pRadar;
        m_pRadar = 0;
    }
    if (m_pSFXOBJ_FEHUD) m_pSFXOBJ_FEHUD->SetDMIX_Input(4, 0);
}


int EAXFrontEnd::Play(void* pEvent)
{
    if (!IsSoundEnabled || !m_pSFXOBJ_FEHUD) return -1;
    if (!m_pSFXOBJ_FEHUD->GetOutputBlockPtr()) return 0;
    if (pEvent) {
        PlayFrontEndSampleSt* pst=static_cast<PlayFrontEndSampleSt*>(pEvent);
        int Vol=pst->volume;
        int nvol=m_pSFXOBJ_FEHUD->GetDMixOutput(2,DMX_VOL);
        Vol=(nvol*Vol)>>15;
        g_pEAXSound->SetCsisName(m_pSFXOBJ_FEHUD);
        m_pPlayFrontEndSampleHandle=new Csis::PlayFrontEndSample(pst->id,Vol,pst->pitch,pst->azimuth);
        delete m_pPlayFrontEndSampleHandle;
        m_pPlayFrontEndSampleHandle=0;
    }
    return -1;
}


int EAXCommon::Play(void* pEvent)
{
    if (!IsSoundEnabled || !m_pSFXOBJ_FEHUD) return -1;
    if (!m_pSFXOBJ_FEHUD->GetOutputBlockPtr()) return 0;
    if (pEvent) {
        PlayCommonSampleSt* pst=static_cast<PlayCommonSampleSt*>(pEvent);
        int Vol=pst->volume;
        int nvol=m_pSFXOBJ_FEHUD->GetDMixOutput(1,DMX_VOL);
        Vol=(nvol*Vol)>>15;
        g_pEAXSound->SetCsisName(m_pSFXOBJ_FEHUD);
        m_pPlayCommonSampleHandle=new Csis::PlayCommonSample(pst->id,Vol,pst->pitch,pst->azimuth);
        delete m_pPlayCommonSampleHandle;
        m_pPlayCommonSampleHandle=0;
    }
    return -1;
}


int EAXCommon::Play(eMenuSoundTriggers trigger)
{
    if (!IsSoundEnabled) return -1;
    if (Debug_Common_FE_OFF) return -1;
    if (!m_pSFXOBJ_FEHUD) return -1;
    if (!m_pSFXOBJ_FEHUD->GetOutputBlockPtr()) return 0;
    int nvol=m_pSFXOBJ_FEHUD->GetDMixOutput(1,DMX_VOL);
    if (g_SliderValue>-1.0f) {
        int CurSliderVol=static_cast<int>(g_SliderValue * 32767.0f);
        if (CurSliderVol<=0) CurSliderVol=0;
        else if (CurSliderVol>32767) CurSliderVol=32767;
        nvol=(CurSliderVol*nvol)>>15;
        g_SliderValue=-1.0f;
    }
    if (static_cast<int>(trigger)==19) m_pSFXOBJ_FEHUD->SetDMIX_Input(4,32767);
    g_pEAXSound->SetCsisName(m_pSFXOBJ_FEHUD);
    m_pPlayCommonSampleHandle=new Csis::PlayCommonSample(trigger,nvol,4096,0);
    delete m_pPlayCommonSampleHandle;
    m_pPlayCommonSampleHandle=0;
    return 0;
}


void EAXCommon::MsgPlayMiscSound(const MMiscSound& message)
{
    if (message.GetSoundID()==0) {
        delete m_pRadar;
        g_pEAXSound->SetCsisName("FE Radar");
        m_pRadar=new Csis::FX_Radar(0,m_pSFXOBJ_FEHUD->GetDMixOutput(3,DMX_VOL),0,0,0);
    }
}


EAXFrontEnd::EAXFrontEnd()
{
    for (int view = 0; view < 2; ++view) {
        for (int state = 0; state < 3; ++state) {
            m_pDriveOnOffSampleHandle[view][state] = 0;
            DriveOnFadeOut[view][state].Initialize(1.0f, 1.0f, 100, LINEAR);
            IsEnding[view][state] = false;
        }
        DriveONCarState[view] = DRIVE_ON_NONE;
    }
    m_pSFXOBJ_FEHUD = 0;
    for (int wheel = 0; wheel < 4; ++wheel) {
        m_hydraulicsControls[wheel] = 0;
        m_hydraulicsBounce[wheel] = 0;
    }
    mPcAdditionalSampleHandle = 0;
}

// R25 complete PC reconstruction; see lane/evidence audit.
EAXCommon::EAXCommon()
    : mMsgMiscSound(Hermes::Handler::PcCreateMember<MMiscSound>(this, &EAXCommon::MsgPlayMiscSound, UCrc32("Snd"), 0))
{
    m_pSFXOBJ_FEHUD = 0;
    m_pRadar = 0;
}

// R26 complete native restricted-sample lifecycle. The native stop retains the
// released pointer; preserve that behavior rather than inserting a null store.
void EAXFrontEnd::Stop(eMenuSoundTriggers trigger)
{
    if (!IsSoundEnabled) return;
    if (mPcAdditionalSampleHandle && mPcAdditionalSampleHandle->GetId() == static_cast<int>(trigger))
        delete mPcAdditionalSampleHandle;
}

int EAXFrontEnd::Play(eMenuSoundTriggers trigger)
{
    if (!IsSoundEnabled) return -1;
    if (m_pSFXOBJ_FEHUD) {
        const int volume = m_pSFXOBJ_FEHUD->GetDMixOutput(2, DMX_VOL);
        g_pEAXSound->SetCsisName(m_pSFXOBJ_FEHUD);
        const int shiftedTrigger = static_cast<int>(static_cast<unsigned int>(trigger) + 23u);
        if (shiftedTrigger >= 103 && shiftedTrigger <= 118 && shiftedTrigger != 110 && shiftedTrigger != 111) {
            delete mPcAdditionalSampleHandle;
            mPcAdditionalSampleHandle = new Csis::PcPlayFrontEndSampleRs(static_cast<int>(trigger), volume, 4096, 0);
        } else {
            m_pPlayFrontEndSampleHandle = new Csis::PlayFrontEndSample(static_cast<int>(trigger), volume, 4096, 0);
            m_pPlayFrontEndSampleHandle->GetRefCount();
            delete m_pPlayFrontEndSampleHandle;
            m_pPlayFrontEndSampleHandle = 0;
        }
    }
    return 0;
}

EAXFrontEnd::~EAXFrontEnd()
{
    for (int wheel = 0; wheel < 4; ++wheel) {
        // Both native loads address the controls array. The intervening store
        // clears the bounce array. Preserve the observed repeated deletion.
        delete m_hydraulicsControls[wheel];
        m_hydraulicsBounce[wheel] = 0;
        delete m_hydraulicsControls[wheel];
        m_hydraulicsControls[wheel] = 0;
    }
    delete mPcAdditionalSampleHandle;
    mPcAdditionalSampleHandle = 0;
}

extern const char* g_pcsCSISAllocString;

void EAXFrontEnd::PlayHydraulics(HydraulicState eType, int iWheel)
{
    if (!m_hydraulicsControls[iWheel]) {
        int Type = 1;
        if (static_cast<int>(eType) == 2) Type = 1;
        else if (static_cast<int>(eType) == 3) Type = 2;
        g_pcsCSISAllocString = const_cast<char*>("SND: FE Hydraulics");
        m_hydraulicsControls[iWheel] = new Csis::FX_Hydraulic(0, 0, 0, Type, 0, 0);
    }
}

void EAXFrontEnd::StopHydraulics(int iWheel)
{
    if (m_hydraulicsControls[iWheel]) m_hydraulicsControls[iWheel]->SetHYD_STOP(1);
}

void EAXFrontEnd::PlayBounce(int iWheel)
{
    if (!m_hydraulicsBounce[iWheel]) {
        g_pcsCSISAllocString = const_cast<char*>("SND: FE Bounce");
        m_hydraulicsBounce[iWheel] = new Csis::FX_Hydr_Bounce(0, 0, 0, 0);
    }
}
