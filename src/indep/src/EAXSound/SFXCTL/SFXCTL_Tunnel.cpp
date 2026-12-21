#include "../../world/TrackPath.hpp"
#include "../../world/ParameterMaps.hpp"
#include "../Data/SND_REVERBFXPARAMS.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../States/Managers/STATEMGR_Base.hpp"
#include "../EAXSound.hpp"
#include "../States/STATE_Base.hpp"
#include "../EAXCarState.hpp"
#include "../eaxcar.hpp"
#include "../sfxctl/SFXCTL_Tunnel.hpp"
#include "../../generated/messages/MMiscSound.h"
#include "../States/STATE_DriveBy.hpp"
#include "../../EAXSound/SndCamera.hpp"
#include "../../world/WCollisionMgr.h"
// Original12-entry table008EFC90..008EFCC0; actual consumers index DWORDs.
#pragma data_seg(push, ".data$W82")
eREVERBFX ReverbZoneCrossMap[12] = {
    static_cast<eREVERBFX>(0),static_cast<eREVERBFX>(1),static_cast<eREVERBFX>(2),
    static_cast<eREVERBFX>(3),static_cast<eREVERBFX>(4),static_cast<eREVERBFX>(5),
    static_cast<eREVERBFX>(6),static_cast<eREVERBFX>(7),static_cast<eREVERBFX>(8),
    static_cast<eREVERBFX>(9),static_cast<eREVERBFX>(10),static_cast<eREVERBFX>(11)
};
#pragma data_seg(pop)

// Original24-byte records008F2140..008F2260, static DATA rather than a CRT callback.
stREVERB_PARAMS g_REVERBFXMODULES[12] = {
    {-300,0,-300,0,120,120},{-300,0,-300,0,120,120},{-300,0,-300,0,120,120},
    {-300,0,-300,0,120,120},{-300,0,-300,0,120,120},{0,-200,0,-200,300,120},
    {0,-200,0,-200,120,120},{-900,0,-900,0,120,120},{-1200,0,-1200,0,120,120},
    {-900,0,-900,0,120,120},{-900,0,-900,0,120,120},{-300,0,-300,0,120,120}
};
extern Slope g_WooshVol_vs_Vel;

// Original static field FDR9/0x00B18C24; native zero-filled storage 0x00912120.
eTrackPathZoneType SFXCTL_Tunnel::m_PlayerZoneType = static_cast<eTrackPathZoneType>(0);

// PC TypeInfo 0x8ee754; all four original fields traced.
#pragma data_seg(push, ".data$459")
SndBase::TypeInfo SFXCTL_Tunnel::s_TypeInfo = {static_cast<int>(0x20060u), const_cast<char*>("SFXCTL_Tunnel"), &SFXCTL::s_TypeInfo, &SFXCTL_Tunnel::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXCTL_Tunnel::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Tunnel::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXCTL_Tunnel::GetController(int index )
{
    return -1;
}


void SFXCTL_Tunnel::AttachController(SFXCTL* control )
{

}


void SFXCTL_Tunnel::SetupSFX(CSTATE_Base* state)
{
    SndBase::SetupSFX(state);
}


void SFXCTL_Tunnel::Destroy()
{

}


void SFXCTL_Tunnel::InitSFX()
{
    m_bIsInTunnel = false;
    m_bWasInTunnel = false;
    if (GetPhysCar()->GetContext() == Sound::CONTEXT_PLAYER && m_pStateBase->m_InstNum == 0)
        m_IsLeadCar = true;
    else
        m_IsLeadCar = false;
    IsOccluded = false;
}


void SFXCTL_Tunnel::UpdateParams(float t)
{
    if (EAXSound::m_pStateMgr[eMM_PLAYERCAR])
        EAXSound::m_pStateMgr[eMM_PLAYERCAR]->GetStateObj(m_pStateBase->m_InstNum);
    UpdateIsInTunnel(t);
    UpdateDriveBySnds(t);
    UpdateCityVerb(t);
    UpdateReflectionParams(t);
    const Sound::Context context = GetPhysCar()->GetContext();
    if (context == Sound::CONTEXT_AIRACER || context == Sound::CONTEXT_COP)
        UpdateOcclusion(t);
}


void SFXCTL_Tunnel::UpdateMixerOutputs()
{
    GetOutputBlockPtr()[0]=0;
    GetOutputBlockPtr()[1]=0;
    GetOutputBlockPtr()[2]=0;
    GetOutputBlockPtr()[3]=0;
    GetOutputBlockPtr()[4]=IsOccluded ? 32767 : 0;
    if (GetPhysCar()->GetContext()==Sound::CONTEXT_PLAYER) {
        GetOutputBlockPtr()[5]=m_AEMSDryVol;
        GetOutputBlockPtr()[6]=m_AEMSWetVol;
    }
    if (!m_bIsInTunnel) return;
    switch (CurZoneType)
    {
    case TRACK_PATH_ZONE_GARAGE: GetOutputBlockPtr()[2]=32767; break;
    case TRACK_PATH_ZONE_OVERPASS:
    case TRACK_PATH_ZONE_OVERPASS_SMALL: GetOutputBlockPtr()[1]=32767; break;
    default: GetOutputBlockPtr()[0]=32767; break;
    }
    GetOutputBlockPtr()[3]=32767;
}

unsigned int TickerTimeStart=0;
unsigned int TickerTimeAccum=0;


#pragma optimize("s", on)
#pragma inline_depth(1)
SFXCTL_Tunnel::SFXCTL_Tunnel()
{
    m_GinsuWetVol=0;
    m_GinsuDryVol=127;
    m_AEMSWetVol=0;
    m_AEMSDryVol=0;
    m_CurWetGinsu=0.0f;
    m_CurWetAems=0.0f;
    m_CurWetGinsuTarget=0.0f;
    m_CurWetAemsTarget=0.0f;
    m_PrevReverbZone=0;
    m_CurReverbZone=-1;
    m_fIntensity=0.0f;
    m_ReverbType=static_cast<eREVERBFX>(5);
    m_TargetType=static_cast<eREVERBFX>(5);
    m_CurDryGinsu=1.0f;
    m_CurDryAems=1.0f;
    m_CurDryGinsuTarget=1.0f;
    m_CurDryAemsTarget=1.0f;
    vDriveByLoc.x=0.0f; vDriveByLoc.y=0.0f; vDriveByLoc.z=0.0f;
    bPlayDriveBy=false;
    tTimeToWaitBeforeAnotherDriveBy=0.0f;
    tTimeToWaitBeforeAnotherExitDriveBy=0.0f;
    pLastZoneWePlayedWooshFor=0;
    pLastZoneWePlayedExitWooshFor=0;
    bFadingOut=false;
    bFadingIn=false;
    bIsReadyForSwitch=false;
    ReflRamp.Initialize(0.0f,0.0f,1,LINEAR);
    bToggleOffset=false;
    m_IsLeadCar=false;
    m_LastOcclusionTest=g_pEAXSound->Random(1.0f);
    TickerTimeStart=bGetTicker();
    TickerTimeAccum=0;
}
#pragma inline_depth()
#pragma optimize("", on)


SFXCTL_Tunnel::~SFXCTL_Tunnel()
{

}


SndBase* SFXCTL_Tunnel::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Tunnel;
}

// PC 004BEB20; R24 independent native audit in evidence.
void SFXCTL_Tunnel::EndTunnelVerb()
{
    eREVERBFX currentverb=ReverbZoneCrossMap[m_CurReverbZone];
    if (currentverb>=static_cast<eREVERBFX>(12)) currentverb=static_cast<eREVERBFX>(9);
    SetCurrentReverbType(currentverb,0);
}

// PC 004B57E0; R24 independent native audit in evidence.
void SFXCTL_Tunnel::SetCurrentReverbType(eREVERBFX ereverbtype, int reverboffset)
{
    m_TargetType=ereverbtype;
    m_ReverbOffset=static_cast<float>(reverboffset);
    bFadingOut=true;
    ReflRamp.Initialize(0.0f,1.0f,g_REVERBFXMODULES[m_ReverbType].FadeOut,LINEAR);
    m_CurWetGinsuTarget=0.0f;
    m_CurWetAemsTarget=0.0f;
    m_CurDryGinsuTarget=1.0f;
    m_CurDryAemsTarget=1.0f;
}

// PC 004B5750; R24 independent native audit in evidence.
void SFXCTL_Tunnel::AdjustReverbOffset(int reverboffset)
{
    if (bFadingOut || bFadingIn) return;
    m_ReverbOffset=static_cast<float>(reverboffset);
    int nQGinWetTarget=g_REVERBFXMODULES[m_ReverbType].GinsuWet+reverboffset;
    if (nQGinWetTarget<=-10000) nQGinWetTarget=-10000;
    else if (nQGinWetTarget>0) nQGinWetTarget=0;
    int nQAemsWetTarget=g_REVERBFXMODULES[m_ReverbType].AemsWet+reverboffset;
    if (nQAemsWetTarget<=-10000) nQAemsWetTarget=-10000;
    else if (nQAemsWetTarget>0) nQAemsWetTarget=0;
    m_CurWetGinsuTarget=NFSMixShape::GetFloatFromHundredthsdB(nQGinWetTarget);
    m_CurWetAemsTarget=NFSMixShape::GetFloatFromHundredthsdB(nQAemsWetTarget);
}

// Original global declaration00BD680C, native accessor914A84.
// C-init00885CE0 and destructor0088E2A0: exact original layer string.
ParameterAccessor ReverbAccessor("Reverb"); // native00914A84

// PC 004B5620; R24 independent native audit in evidence.
TrackPathZone* SFXCTL_Tunnel::GetTunnelType(bVector3& pos, eTrackPathZoneType zonetype)
{
    TrackPathZone* zone=TheTrackPathManager.FindZone(reinterpret_cast<const bVector2*>(&pos),zonetype,0);
    while (zone) {
        if (zone->Elevation==0.0f || zone->Elevation>=GetPhysCar()->GetPosition()->z) return zone;
        zone=TheTrackPathManager.FindZone(reinterpret_cast<const bVector2*>(&pos),zonetype,zone);
    }
    return 0;
}

// PC 004BEA70; R24 independent native audit in evidence.
void SFXCTL_Tunnel::UpdateCityVerb(float t )
{
    m_PrevReverbZone=m_CurReverbZone;
    int ncurrentoffset=0;
    if (ReverbAccessor.IsValid() && m_pEAXCar && GetGroupID()==2 && m_pEAXCar->GetPhysCar()) {
        ReverbAccessor.CaptureData(m_pEAXCar->GetPhysCar()->GetPosition2D()->x,
                                   m_pEAXCar->GetPhysCar()->GetPosition2D()->y);
        m_CurReverbZone=ReverbAccessor.GetDataInt(0);
        ncurrentoffset=ReverbAccessor.GetDataInt(2);
    }
    if (m_CurReverbZone<0 || m_CurReverbZone>=12)
        m_CurReverbZone=g_pEAXSound->GetSndGameMode()==SND_FRONTEND ? 0 : 9;
    eREVERBFX currentverb=ReverbZoneCrossMap[m_CurReverbZone];
    if (currentverb>=static_cast<eREVERBFX>(12)) currentverb=static_cast<eREVERBFX>(9);
    if (m_CurReverbZone!=m_PrevReverbZone && !IsInTunnel())
        SetCurrentReverbType(currentverb,ncurrentoffset);
    else AdjustReverbOffset(ncurrentoffset);
}

// PC 004BEB40; R24 independent native audit in evidence.
void SFXCTL_Tunnel::UpdateReflectionParams(float t)
{
    bIsReadyForSwitch=false;
    ReflRamp.Update(t);
    if (bFadingOut) {
        if (ReflRamp.IsFinished() && !bIsTunnelRamping) {
            if (m_IsLeadCar) bIsReadyForSwitch=true;
            bFadingIn=true;
            bFadingOut=false;
            m_ReverbType=m_TargetType;
            ReflRamp.Initialize(0.0f,1.0f,g_REVERBFXMODULES[m_TargetType].FadeIn,LINEAR);
            m_CurWetGinsu=m_CurWetGinsuTarget;
            m_CurDryAems=m_CurDryAemsTarget;
            m_CurDryGinsu=m_CurDryGinsuTarget;
            m_CurWetAems=m_CurWetAemsTarget;
            int nQGinWetTarget=g_REVERBFXMODULES[m_ReverbType].GinsuWet+static_cast<int>(m_ReverbOffset);
            if (nQGinWetTarget<=-10000) nQGinWetTarget=-10000;
            else if (nQGinWetTarget>0) nQGinWetTarget=0;
            int nQAemsWetTarget=g_REVERBFXMODULES[m_ReverbType].AemsWet+static_cast<int>(m_ReverbOffset);
            if (nQAemsWetTarget<=-10000) nQAemsWetTarget=-10000;
            else if (nQAemsWetTarget>0) nQAemsWetTarget=0;
            m_CurWetGinsuTarget=NFSMixShape::GetFloatFromHundredthsdB(nQGinWetTarget);
            m_CurWetAemsTarget=NFSMixShape::GetFloatFromHundredthsdB(nQAemsWetTarget);
            m_CurDryGinsuTarget=NFSMixShape::GetFloatFromHundredthsdB(g_REVERBFXMODULES[m_ReverbType].GinsuDry);
            m_CurDryAemsTarget=NFSMixShape::GetFloatFromHundredthsdB(g_REVERBFXMODULES[m_ReverbType].AemsDry);
        }
    } else if (bFadingIn && ReflRamp.IsFinished()) {
        m_CurWetGinsu=m_CurWetGinsuTarget;
        bFadingIn=false;
        m_CurDryGinsu=m_CurDryGinsuTarget;
        m_CurWetAems=m_CurWetAemsTarget;
        m_CurDryAems=m_CurDryAemsTarget;
    }
    if (!bFadingOut && !bFadingIn) {
        float wetGinsu=m_CurWetGinsu;
        if (m_CurWetGinsuTarget>wetGinsu+0.25f) wetGinsu+=0.25f;
        else if (m_CurWetGinsuTarget<wetGinsu-0.25f) wetGinsu-=0.25f;
        else wetGinsu=m_CurWetGinsuTarget;
        m_CurWetGinsu=static_cast<float>(wetGinsu);
        float dryGinsu=m_CurDryGinsu;
        if (m_CurDryGinsuTarget>dryGinsu+0.25f) dryGinsu+=0.25f;
        else if (m_CurDryGinsuTarget<dryGinsu-0.25f) dryGinsu-=0.25f;
        else dryGinsu=m_CurDryGinsuTarget;
        m_CurDryGinsu=static_cast<float>(dryGinsu);
        float wetAems=m_CurWetAems;
        if (m_CurWetAemsTarget>wetAems+0.25f) wetAems+=0.25f;
        else if (m_CurWetAemsTarget<wetAems-0.25f) wetAems-=0.25f;
        else wetAems=m_CurWetAemsTarget;
        m_CurWetAems=static_cast<float>(wetAems);
        float dryAems=m_CurDryAems;
        if (m_CurDryAemsTarget>dryAems+0.25f) dryAems+=0.25f;
        else if (m_CurDryAemsTarget<dryAems-0.25f) dryAems-=0.25f;
        else dryAems=m_CurDryAemsTarget;
        m_CurDryAems=static_cast<float>(dryAems);
        m_GinsuWetVol=static_cast<int>(wetGinsu*32767.0f);
        m_GinsuDryVol=static_cast<int>(dryGinsu*32767.0f);
        m_AEMSWetVol=static_cast<int>(wetAems*32767.0f);
        m_AEMSDryVol=static_cast<int>(dryAems*32767.0f);
    } else {
        m_GinsuWetVol=static_cast<int>(((static_cast<float>(m_CurWetGinsuTarget)-m_CurWetGinsu)*ReflRamp.GetValue()+m_CurWetGinsu)*32767.0f);
        m_GinsuDryVol=static_cast<int>(((static_cast<float>(m_CurDryGinsuTarget)-m_CurDryGinsu)*ReflRamp.GetValue()+m_CurDryGinsu)*32767.0f);
        m_AEMSWetVol=static_cast<int>(((static_cast<float>(m_CurWetAemsTarget)-m_CurWetAems)*ReflRamp.GetValue()+m_CurWetAems)*32767.0f);
        m_AEMSDryVol=static_cast<int>(((static_cast<float>(m_CurDryAemsTarget)-m_CurDryAems)*ReflRamp.GetValue()+m_CurDryAems)*32767.0f);
    }
    if (bToggleOffset) {
        ++m_AEMSWetVol;
        if (m_AEMSWetVol<=0) m_AEMSWetVol=0;
        else if (m_AEMSWetVol>32767) m_AEMSWetVol=32767;
        ++m_GinsuWetVol;
        if (m_GinsuWetVol<=0) m_GinsuWetVol=0;
        else if (m_GinsuWetVol>32767) m_GinsuWetVol=32767;
        bToggleOffset=false;
    } else bToggleOffset=true;
    bIsTunnelRamping=!ReflRamp.IsFinished();
}

// PC 004C5C00; R24 independent native audit in evidence.
void SFXCTL_Tunnel::UpdateIsInTunnel(float t )
{
    CurZoneType = static_cast<eTrackPathZoneType>(3);
    TrackPathZone* zone = GetTunnelType(*GetPhysCar()->GetPosition(), CurZoneType);
    if (!zone) {
        CurZoneType = static_cast<eTrackPathZoneType>(4);
        zone = GetTunnelType(*GetPhysCar()->GetPosition(), CurZoneType);
    }
    if (!zone) {
        CurZoneType = static_cast<eTrackPathZoneType>(5);
        zone = GetTunnelType(*GetPhysCar()->GetPosition(), CurZoneType);
    }
    if (!zone) {
        CurZoneType = static_cast<eTrackPathZoneType>(7);
        zone = GetTunnelType(*GetPhysCar()->GetPosition(), CurZoneType);
    }
    if (!zone) {
        CurZoneType = static_cast<eTrackPathZoneType>(10);
        zone = GetTunnelType(*GetPhysCar()->GetPosition(), CurZoneType);
    }
    bool InTunnel = zone && (CurZoneType != static_cast<eTrackPathZoneType>(10) || zone->VisitInfo != 1);
    if (InTunnel) {
        if (!m_bIsInTunnel) {
            m_bIsInTunnel = true;
            if (GetPhysCar()->GetContext() == Sound::CONTEXT_PLAYER) {
                const UCrc32 kind("TunnelUpdate");
                MMiscSound(1).Send(kind);
                eREVERBFX NewVerbType;
                if (CurZoneType == static_cast<eTrackPathZoneType>(3)) NewVerbType = static_cast<eREVERBFX>(5);
                else if (CurZoneType == static_cast<eTrackPathZoneType>(4) ||
                         CurZoneType == static_cast<eTrackPathZoneType>(5)) NewVerbType = static_cast<eREVERBFX>(6);
                else NewVerbType = static_cast<eREVERBFX>(3);
                SetCurrentReverbType(NewVerbType, 0);
            }
        }
    } else {
        CurZoneType = static_cast<eTrackPathZoneType>(0);
        if (m_bIsInTunnel) {
            m_bIsInTunnel = false;
            if (GetPhysCar()->GetContext() == Sound::CONTEXT_PLAYER) {
                const UCrc32 kind("TunnelUpdate");
                MMiscSound(0).Send(kind);
                EndTunnelVerb();
            }
        }
    }
    m_bWasInTunnel = m_bIsInTunnel;
    if (GetPhysCar()->GetContext() == Sound::CONTEXT_PLAYER) m_PlayerZoneType = CurZoneType;
}

// PC 004BE4A0; R24 independent native audit in evidence.
void SFXCTL_Tunnel::UpdateDriveBySnds(float t)
{
    const long double nativeDriveByWait = static_cast<long double>(tTimeToWaitBeforeAnotherDriveBy) - t;
    bPlayDriveBy = false;
    bPlayTunnelExit = false;
    tTimeToWaitBeforeAnotherDriveBy = static_cast<float>(nativeDriveByWait);
    if (nativeDriveByWait < 0.0f) tTimeToWaitBeforeAnotherDriveBy = 0.0f;
    const long double nativeExitWait = static_cast<long double>(tTimeToWaitBeforeAnotherExitDriveBy) - t;
    tTimeToWaitBeforeAnotherExitDriveBy = static_cast<float>(nativeExitWait);
    if (nativeExitWait < 0.0f) tTimeToWaitBeforeAnotherExitDriveBy = 0.0f;
    FutureZoneType = static_cast<eTrackPathZoneType>(0);
    EAX_CarState* nativeProjectionCar = m_pEAXCar->GetPhysCar();
    bVector2 UnNormalCurCarDir;
    UnNormalCurCarDir.y = nativeProjectionCar->GetForwardVector()->y;
    UnNormalCurCarDir.x = nativeProjectionCar->GetForwardVector()->x;
    bVector2 CurCarDir;
    bNormalize(&CurCarDir, &UnNormalCurCarDir);
    const long double nativeProjectionDistance = static_cast<long double>(m_pEAXCar->GetPhysCar()->GetForwardSpeed()) * 0.4f;
    bVector2 FutureCarDir;
    FutureCarDir.x = static_cast<float>((CurCarDir.x) * nativeProjectionDistance);
    FutureCarDir.y = static_cast<float>((CurCarDir.y) * nativeProjectionDistance);
    bVector2 FutureCar2dPos;
    FutureCar2dPos.x = FutureCarDir.x + nativeProjectionCar->GetPosition()->x;
    FutureCar2dPos.y = FutureCarDir.y + nativeProjectionCar->GetPosition()->y;
    bVector3 FutureCarPos;
    FutureCarPos.z = GetPhysCar()->GetPosition()->z;
    FutureCarPos.x = FutureCar2dPos.x;
    FutureCarPos.y = FutureCar2dPos.y;
    FutureZoneType = static_cast<eTrackPathZoneType>(3);
    TrackPathZone* zone = GetTunnelType(FutureCarPos, FutureZoneType);
    if (!zone) {
        FutureZoneType = static_cast<eTrackPathZoneType>(4);
        zone = GetTunnelType(FutureCarPos, FutureZoneType);
    }
    if (!zone) {
        FutureZoneType = static_cast<eTrackPathZoneType>(5);
        zone = GetTunnelType(FutureCarPos, FutureZoneType);
    }
    if (!zone) FutureZoneType = static_cast<eTrackPathZoneType>(0);
    if (!m_bIsInTunnel && FutureZoneType != static_cast<eTrackPathZoneType>(0) &&
        (tTimeToWaitBeforeAnotherDriveBy < 0.01f || pLastZoneWePlayedWooshFor != zone) &&
        g_WooshVol_vs_Vel.GetValue(m_pEAXCar->GetPhysCar()->GetVelocityMagnitude()) > 0.01f) {
        bPlayDriveBy = true;
        pLastZoneWePlayedWooshFor = zone;
        tTimeToWaitBeforeAnotherDriveBy = 3.0f;
        vDriveByLoc.x = FutureCarPos.x;
        vDriveByLoc.y = FutureCarPos.y;
        vDriveByLoc.z = m_pEAXCar->GetPhysCar()->GetPosition()->z + 10.0f;
        m_fIntensity = g_WooshVol_vs_Vel.GetValue(m_pEAXCar->GetPhysCar()->GetVelocityMagnitude());
        stDriveByInfo tmpdrivebypackage;
        tmpdrivebypackage.ClosingVelocity = 0.0f;
        tmpdrivebypackage.vLocation.x = 0.0f;
        tmpdrivebypackage.vLocation.y = 0.0f;
        tmpdrivebypackage.vLocation.z = 0.0f;
        tmpdrivebypackage.UniqueID = 0;
        tmpdrivebypackage.pEAXCar = m_pEAXCar;
        tmpdrivebypackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(4);
        tmpdrivebypackage.UniqueID = reinterpret_cast<unsigned int>(pLastZoneWePlayedWooshFor);
        tmpdrivebypackage.vLocation.y = vDriveByLoc.y;
        tmpdrivebypackage.vLocation.z = vDriveByLoc.z;
        tmpdrivebypackage.vLocation.x = vDriveByLoc.x;
        tmpdrivebypackage.ClosingVelocity = GetPhysCar()->GetVelocityMagnitude();
        CSTATE_Base* ReturnedObj = EAXSound::m_pStateMgr[eMM_DRIVEBY]->GetFreeState(&tmpdrivebypackage);
        if (ReturnedObj) ReturnedObj->Attach(&tmpdrivebypackage);
    }
    if (m_bIsInTunnel && FutureZoneType == static_cast<eTrackPathZoneType>(0) &&
        CurZoneType == static_cast<eTrackPathZoneType>(3) &&
        (tTimeToWaitBeforeAnotherExitDriveBy < 0.01f || pLastZoneWePlayedExitWooshFor != zone) &&
        g_WooshVol_vs_Vel.GetValue(m_pEAXCar->GetPhysCar()->GetVelocityMagnitude()) > 0.01f) {
        bPlayTunnelExit = true;
        tTimeToWaitBeforeAnotherExitDriveBy = 3.0f;
        pLastZoneWePlayedExitWooshFor = zone;
        vDriveByLoc.x = FutureCarPos.x;
        vDriveByLoc.y = FutureCarPos.y;
        vDriveByLoc.z = m_pEAXCar->GetPhysCar()->GetPosition()->z + 10.0f;
        m_fExitIntensity = g_WooshVol_vs_Vel.GetValue(m_pEAXCar->GetPhysCar()->GetVelocityMagnitude());
        stDriveByInfo tmpdrivebypackage;
        tmpdrivebypackage.ClosingVelocity = 0.0f;
        tmpdrivebypackage.vLocation.x = 0.0f;
        tmpdrivebypackage.vLocation.y = 0.0f;
        tmpdrivebypackage.vLocation.z = 0.0f;
        tmpdrivebypackage.UniqueID = 0;
        tmpdrivebypackage.eDriveByType = static_cast<eDRIVE_BY_TYPE>(5);
        tmpdrivebypackage.pEAXCar = m_pEAXCar;
        tmpdrivebypackage.ClosingVelocity = GetPhysCar()->GetVelocityMagnitude();
        tmpdrivebypackage.vLocation.y = vDriveByLoc.y;
        tmpdrivebypackage.vLocation.z = vDriveByLoc.z;
        tmpdrivebypackage.UniqueID = 0;
        tmpdrivebypackage.vLocation.x = vDriveByLoc.x;
        CSTATE_Base* ReturnedObj = EAXSound::m_pStateMgr[eMM_DRIVEBY]->GetFreeState(&tmpdrivebypackage);
        if (ReturnedObj) ReturnedObj->Attach(&tmpdrivebypackage);
    }
}

// Native initialized tune storage; original symbol binding is not claimed.
float gPcOcclusionTestInterval = 0.5f;
float gPcOcclusionMaxTestDistance = 100.0f;

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_Tunnel::UpdateOcclusion(float t)
{
    if (SndCamera::NumPlayers > 1) return;
    const float nativeTimer = static_cast<float>(m_LastOcclusionTest) - t;
    m_LastOcclusionTest = static_cast<float>(nativeTimer);
    if (nativeTimer > 0.0f) return;
    m_LastOcclusionTest = gPcOcclusionTestInterval;
    if (m_PlayerZoneType == CurZoneType ||
        (m_PlayerZoneType != static_cast<eTrackPathZoneType>(3) &&
         CurZoneType != static_cast<eTrackPathZoneType>(3))) {
        IsOccluded = false;
        return;
    }
    UMath::Vector4 originToBarrier[2];
    const float nativePlayerY = SndCamera::GetWorldCarPos3(0)->y;
    CSTATE_Base* nativeState = m_pStateBase;
    const float nativePlayerX = SndCamera::GetWorldCarPos3(0)->x;
    const float nativePlayerZ = SndCamera::GetWorldCarPos3(0)->z;
    originToBarrier[0].x = -nativePlayerY;
    originToBarrier[0].z = nativePlayerX;
    originToBarrier[0].y = nativePlayerZ;
    originToBarrier[1].z = nativeState->GetPhysCar()->GetPosition()->x;
    originToBarrier[1].x = -nativeState->GetPhysCar()->GetPosition()->y;
    originToBarrier[1].y = nativeState->GetPhysCar()->GetPosition()->z;
    const float nativeDistance = PcDistanceUMathVector3(
        reinterpret_cast<const UMath::Vector3&>(originToBarrier[0]),
        reinterpret_cast<const UMath::Vector3&>(originToBarrier[1]));
    float fTestDist = static_cast<float>(nativeDistance);
    if (nativeDistance > gPcOcclusionMaxTestDistance)
        fTestDist = gPcOcclusionMaxTestDistance;
    originToBarrier[0].y = static_cast<float>((originToBarrier[0].y) + 2.0f);
    UMath::Vector4 DirectionVec;
    DirectionVec.x = static_cast<float>((originToBarrier[0].x) - originToBarrier[1].x);
    DirectionVec.y = static_cast<float>((originToBarrier[0].y) - originToBarrier[1].y);
    DirectionVec.z = static_cast<float>((originToBarrier[0].z) - originToBarrier[1].z);
    DirectionVec.w = static_cast<float>((originToBarrier[0].w) - originToBarrier[1].w);
    PcNormalizeUMathVector4(DirectionVec, DirectionVec);
    WCollisionMgr::WorldCollisionInfo cInfo;
    if (WCollisionMgr(0, 3).CheckHitWorld(originToBarrier, cInfo, 2)) {
        const float nativeHitDistanceSquared = PcDistanceSquaredUMathVector3(
            reinterpret_cast<const UMath::Vector3&>(originToBarrier[0]),
            reinterpret_cast<const UMath::Vector3&>(cInfo.fCollidePt));
        const float nativeLimitSquared = (fTestDist) * fTestDist - 9.0f;
        IsOccluded = nativeLimitSquared > nativeHitDistanceSquared;
    } else {
        IsOccluded = false;
    }
}
