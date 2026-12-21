#include "../STICH_Playback.h"
#include "../States/STATE_DriveBy.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"
#include "../carsfx/SFXObj_Woosh.hpp"

// PC TypeInfo 0x8efb9c; all four original fields traced.
SndBase::TypeInfo SFXObj_Woosh::s_TypeInfo = {static_cast<int>(0x80000u), const_cast<char*>("SFXObj_Woosh"), &SndBase::s_TypeInfo, &SFXObj_Woosh::CreateObject};


SndBase::TypeInfo* SFXObj_Woosh::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_Woosh::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efbac; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DWooshPos::s_TypeInfo = {static_cast<int>(0x80000u), const_cast<char*>("SFXCTL_3DWooshPos"), &SFXCTL_3DObjPos::s_TypeInfo, &SFXCTL_3DWooshPos::CreateObject};
#pragma data_seg()


SndBase::TypeInfo* SFXCTL_3DWooshPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DWooshPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_Woosh::GetController(int index)
{
    return index == 0 ? 0 : -1;
}


void SFXObj_Woosh::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 0: m_p3DPos = static_cast<SFXCTL_3DObjPos*>(control); break;
    }
}


void SFXObj_Woosh::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
    m_pDriveByState = static_cast<CSTATE_DriveBy*>(m_pStateBase);
}


void SFXObj_Woosh::Destroy()
{
    delete m_pWooshStich;
    m_pWooshStich = 0;
}


void SFXObj_Woosh::Detach()
{
    delete m_pWooshStich;
    m_pWooshStich = 0;
}


void SFXObj_Woosh::UpdateParams(float t )
{
    if (m_pDriveByState->IsAttached() && m_pWooshStich && !m_pWooshStich->IsPlaying()) {
        delete m_pWooshStich;
        m_pWooshStich = 0;
        m_pDriveByState->Detach();
    }
}


SFXObj_Woosh::~SFXObj_Woosh()
{
    Detach();
}


SFXObj_Woosh::SFXObj_Woosh()
{
    m_pDriveByState=0;
    m_pStitchData=0;
    m_pWooshStich=0;
}


void SFXObj_Woosh::ProcessUpdate()
{
    SetDMIX_Input(11,0);
    SetDMIX_Input(13,0);
    if (!m_pDriveByState->IsAttached() || !m_pWooshStich) return;
    int Pitch=GetDMixOutput(14,DMX_PITCH);
    int channel;
    switch (static_cast<int>(m_pDriveByState->m_DriveByInfo.eDriveByType)) {
    case 2: channel=2; break;
    case 3: channel=8; break;
    case 4: channel=4; break;
    case 5: channel=5; break;
    case 6: channel=6; break;
    case 7: channel=7; break;
    case 8: channel=3; break;
    case 10: channel=9; break;
    case 12: channel=10; break;
    default: channel=1; break;
    }
    m_SndParams.Az=GetDMixOutput(0,DMX_AZIM);
    m_SndParams.Vol=GetDMixOutput(channel,DMX_VOL);
    m_SndParams.Pitch=Pitch;
    m_SndParams.RVerb=GetDMixOutput(15,DMX_VOL);
    m_pWooshStich->Update(&m_SndParams);
}


SndBase* SFXCTL_3DWooshPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DWooshPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DWooshPos;
}


SndBase* SFXObj_Woosh::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_TypeInfo.typeName, false) SFXObj_Woosh;
    return new (s_TypeInfo.typeName, true) SFXObj_Woosh;
}

enum STICH_WHOOSH_TYPE;

// PC 004DD540; R24 independent native audit in evidence.
void GetWooshBlockSizeParams(eDRIVE_BY_TYPE type, STICH_WHOOSH_TYPE& base, int& numblocks, int& sizeperblock)
{
    switch (static_cast<int>(type)) {
    case 1: base=static_cast<STICH_WHOOSH_TYPE>(57); numblocks=3; sizeperblock=6; return;
    case 2: base=static_cast<STICH_WHOOSH_TYPE>(9); numblocks=3; sizeperblock=6; return;
    case 3: base=static_cast<STICH_WHOOSH_TYPE>(33); numblocks=2; sizeperblock=6; return;
    case 4: base=static_cast<STICH_WHOOSH_TYPE>(75); numblocks=3; sizeperblock=3; return;
    case 5: case 7: base=static_cast<STICH_WHOOSH_TYPE>(84); numblocks=2; sizeperblock=3; return;
    case 8: case 9: base=static_cast<STICH_WHOOSH_TYPE>(45); numblocks=2; sizeperblock=6; return;
    case 11: base=static_cast<STICH_WHOOSH_TYPE>(27); numblocks=2; sizeperblock=3; return;
    case 12: base=static_cast<STICH_WHOOSH_TYPE>(21); numblocks=1; sizeperblock=6; return;
    default: base=static_cast<STICH_WHOOSH_TYPE>(0); numblocks=3; sizeperblock=3; return;
    }
}

extern Slope g_WooshVol_vs_Vel;

// PC 004DD6F0; R24 independent native audit in evidence.
void SFXObj_Woosh::InitSFX()
{
    SndBase::InitSFX();
    m_p3DPos->AssignPositionVector(&m_pDriveByState->m_DriveByInfo.vLocation);
    m_p3DPos->AssignVelocityVector(0);
    float fVelInensity = g_WooshVol_vs_Vel.GetValue(m_pDriveByState->m_DriveByInfo.ClosingVelocity);
    if (!(fVelInensity > 0.0f)) fVelInensity = 0.0f;
    else if (fVelInensity > 0.99f) fVelInensity = 0.99f;
    const long double nativeIntensity = static_cast<long double>(fVelInensity) * 127.0f;
    fVelInensity = static_cast<float>(nativeIntensity);
    if (!(nativeIntensity > 0.0f)) fVelInensity = 0.0f;
    else if (fVelInensity > 127.0f) fVelInensity = 127.0f;
    if (g_pEAXSound->GetSndGameMode() == SND_PURSUITBREAKER) fVelInensity = 60.0f;
    int numblocks;
    int sizeperblock;
    STICH_WHOOSH_TYPE base;
    const eDRIVE_BY_TYPE nativeDriveType = m_pDriveByState->m_DriveByInfo.eDriveByType;
    GetWooshBlockSizeParams(nativeDriveType, base, numblocks, sizeperblock);
    switch (static_cast<int>(nativeDriveType)) {
    case 4: case 6: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 5: case 7: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 2: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 8: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 3: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 9: {
        static int LastRandom = 0;
        LastRandom = LastRandom % sizeperblock + 1;
    }
        
    case 12: {
        SetDMIX_Input(13, 32767);
        static int nativeType12LastRandom = 0;
        nativeType12LastRandom = nativeType12LastRandom % sizeperblock + 1;
    }
        
    default: {
        static int LastRandom = 0;
        const int nativeRemainder = LastRandom % sizeperblock;
        const int nativeBlock = static_cast<int>((static_cast<float>(numblocks) * fVelInensity) * -0.0078125f);
        const int nativeStitchIndex = nativeRemainder - nativeBlock * sizeperblock + static_cast<int>(base);
        LastRandom = nativeRemainder + 1;
        m_pStitchData = &g_pEAXSound->GetStichPlayer()->GetStich(STICH_TYPE_WOOSH, nativeStitchIndex);
    }
        break;
    }
    m_SndParams.Az = 0;
    m_SndParams.Pitch = 0;
    m_SndParams.Vol = 0;
    m_pWooshStich = new cStichWrapper(*m_pStitchData);
    m_pWooshStich->Play(&m_SndParams);
    SetDMIX_Input(11, 32767);
    int nativeMixMagnitude = static_cast<int>(fVelInensity) << 8;
    if (nativeMixMagnitude <= 0) nativeMixMagnitude = 0;
    else if (nativeMixMagnitude > 32767) nativeMixMagnitude = 32767;
    SetDMIX_Input(12, nativeMixMagnitude >> 15);
}
