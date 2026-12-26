#include "../../Identifiers/SoundFlags.hpp"
#include "../../Identifiers/Sound.hpp"
#include <DMixInputs.hpp>
#include <cmath>
#include <new>
#include "../EAXSound.hpp"
#include "../../EAXSound/SndCamera.hpp"
#include "../States/STATE_Base.hpp"
#include "../EAXSndUtil.h"
#include "../EAXCarState.hpp"
#include "../STICH_Playback.h"
#include "../SND_GEN/ENVIRO_AEMS.h"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../carsfx/CARSFX_TrafficFX.hpp"

SndBase::TypeInfo CARSFX_TrafficEngine::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_TRAFFIC_ENGINE), const_cast<char*>("CARSFX_TrafficEngine"), &SndBase::s_TypeInfo, &CARSFX_TrafficEngine::CreateObject};

SndBase::TypeInfo* CARSFX_TrafficEngine::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_TrafficEngine::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo SFXCTL_3DTrafficPos::s_TypeInfo = {static_cast<int>(AUDIO_CONTROLLER_KEY_SPATIAL_TRAFFIC_POS), const_cast<char*>("SFXCTL_3DTrafficPos"), &SFXCTL_3DCarPos::s_TypeInfo, &SFXCTL_3DTrafficPos::CreateObject};

SndBase::TypeInfo* SFXCTL_3DTrafficPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* SFXCTL_3DTrafficPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo CARSFX_TrafficHorn::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_TRAFFIC_HORN), const_cast<char*>("CARSFX_TrafficHorn"), &SndBase::s_TypeInfo, &CARSFX_TrafficHorn::CreateObject};

SndBase::TypeInfo* CARSFX_TrafficHorn::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_TrafficHorn::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo CARSFX_TruckHorn::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_TRUCK_HORN), const_cast<char*>("CARSFX_TruckHorn"), &CARSFX_TrafficHorn::s_TypeInfo, &CARSFX_TruckHorn::CreateObject};

SndBase::TypeInfo* CARSFX_TruckHorn::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_TruckHorn::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

SndBase::TypeInfo CARSFX_TrafficWoosh::s_TypeInfo = {static_cast<int>(AUDIO_EFFECT_KEY_TRAFFIC_WOOSH), const_cast<char*>("CARSFX_TrafficWoosh"), &SndBase::s_TypeInfo, &CARSFX_TrafficWoosh::CreateObject};

SndBase::TypeInfo* CARSFX_TrafficWoosh::GetTypeInfo() const
{
    return &s_TypeInfo;
}

const char* CARSFX_TrafficWoosh::GetTypeName() const
{
    return s_TypeInfo.typeName;
}

int CARSFX_TrafficEngine::GetController(int index)
{
    return index == 0 ? 0 : -1;
}

int CARSFX_TrafficHorn::GetController(int index)
{
    return index == 0 ? 0 : -1;
}

void CARSFX_TrafficHorn::StartHonkHorn()
{

}

void CARSFX_TrafficEngine::AttachController(SFXCTL* psfxctl)
{
    switch (psfxctl->GetObjectIndex())
    {
    case 0: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(psfxctl); break;
    }
}

void CARSFX_TrafficHorn::AttachController(SFXCTL* psfxctl)
{
    switch (psfxctl->GetObjectIndex())
    {
    case 0: m_p3DCarPosCtl = static_cast<SFXCTL_3DCarPos*>(psfxctl); break;
    }
}

bool CARSFX_TrafficHorn::IsHonking()
{
    return m_HornSound != 0;
}

void CARSFX_TrafficEngine::Destroy()
{
    delete m_pcsisTranfficEng;
    m_pcsisTranfficEng = 0;
    refCnt = 0;
}

void CARSFX_TrafficEngine::Detach()
{
    delete m_pcsisTranfficEng;
    SFXCTL_3DCarPos* positionControl = m_p3DCarPosCtl;
    m_pcsisTranfficEng = 0;
    positionControl->AssignPositionVector(0);
    m_p3DCarPosCtl->AssignDirectionVector(0);
    m_p3DCarPosCtl->AssignVelocityVector(0);
}

void CARSFX_TrafficWoosh::Destroy()
{
    delete m_DriveByWoosh;
    m_DriveByWoosh = 0;
}

void CARSFX_TrafficWoosh::Detach()
{
    delete m_DriveByWoosh;
    m_DriveByWoosh = 0;
}

void CARSFX_TrafficHorn::UpdateMixerOutputs()
{
    if (m_HornSound) SetDMIX_Input(2, AUDIO_Q15_FULL_LEVEL);
    else SetDMIX_Input(2, 0);
}

void CARSFX_TrafficHorn::ProcessUpdate()
{
    CSIS_UpdateHOnk();
}

void CARSFX_TrafficHorn::EndCarHonk()
{
    IsEndingHonk = true;
    HonkFadeOut.Initialize(1.0f, 0.0f, 150, static_cast<eCURVETYPE>(0));
}

void CARSFX_TrafficHorn::StopHonkHorn()
{
    if (AIPlayingHonk && !IsEndingHonk) EndCarHonk();
}

void CARSFX_TrafficEngine::InitSFX()
{
    SndBase::InitSFX();
    m_pcsisTranfficEng = 0;
    EngTypeID = GetPhysCar()->GetAttributes()->TrafficEngType();
    InitEngine();
}

bool CARSFX_TrafficWoosh::IsPlayerCarInRadius()
{
    return GetPlayerCarInRadius(*GetPhysCar()->GetPosition(), 10.0f) != 0;
}

eDRIVE_BY_TYPE CARSFX_TrafficWoosh::GetWooshSample()
{
    return GetPhysCar()->GetAttributes()->WooshType();
}

void CARSFX_TrafficHorn::CSIS_EndHonk()
{
    delete m_HornSound;
    m_HornSound = 0;
    AIPlayingHonk = false;
    SND_PlayingHonk = false;
    tSinceLastHorn = m_pStateBase->GetCurTime();
    IsEndingHonk = false;
}

void CARSFX_TrafficHorn::Destroy()
{
    CSIS_EndHonk();
}

void CARSFX_TrafficHorn::Detach()
{
    CSIS_EndHonk();
}

CARSFX_TrafficEngine::~CARSFX_TrafficEngine()
{
    Destroy();
}

CARSFX_TrafficHorn::~CARSFX_TrafficHorn()
{

}

CARSFX_TrafficWoosh::~CARSFX_TrafficWoosh()
{
    Destroy();
}

CARSFX_TrafficEngine::CARSFX_TrafficEngine()
{
    m_pcsisTranfficEng=0;
    m_p3DCarPosCtl=0;
    refCnt=0;
}

float g_LastTrafficHonkTime = 0.0f;
bool IsPlayerGoingFastEnough(float Speed, int nplayer);

bool IsPlayerGoingFastEnough(float Speed, int nplayer)
{
    if (nplayer>=SndCamera::NumPlayers) return false;
    if (!SndCamera::GetPlayerCar(nplayer)) return false;
    return SndCamera::GetPlayerCar(nplayer)->GetPhysCar()->GetForwardSpeed()>Speed;
}

void CARSFX_TrafficEngine::InitEngine()
{
    if (m_pcsisTranfficEng) return;
    g_pEAXSound->SetCsisName(this);
    m_pcsisTranfficEng=new Csis::FX_TRAFFIC(EngTypeID,0,0,0,0,25000,0,32767,0);
    refCnt=m_pcsisTranfficEng->GetRefCount();
    m_p3DCarPosCtl->AssignPositionVector(GetPhysCar()->GetPosition());
    m_p3DCarPosCtl->AssignDirectionVector(const_cast<bVector3*>(GetPhysCar()->GetForwardVector()));
    m_p3DCarPosCtl->AssignVelocityVector(const_cast<bVector3*>(GetPhysCar()->GetVelocity()));
}

void CARSFX_TrafficEngine::ProcessUpdate()
{
    SndBase::ProcessUpdate();
    if (!m_pStateBase->IsAttached()) return;
    if (GetPhysCar() && !GetPhysCar()->IsSimUpdating()) {
        if (m_pcsisTranfficEng) {
            m_pcsisTranfficEng->SetVolume(0);
            m_pcsisTranfficEng->SetAzimuth(0);
            m_pcsisTranfficEng->CommitMemberData();
        }
        return;
    }
    if (!m_pcsisTranfficEng) return;
    long double speed=static_cast<long double>(GetPhysCar()->GetVelocityMagnitudeMPH())*7.3142858f;
    float scaled=static_cast<float>(speed);
    if (!(speed>0.0f)) scaled=0.0f;
    else if (scaled>=1024.0f) scaled=1024.0f;
    int VelocityFactor=static_cast<int>(scaled);
    int PitchFactor=GetDMixPitchOutput(4)-4096;
    m_pcsisTranfficEng->SetVolume(GetDMixLevelOutput(1));
    m_pcsisTranfficEng->SetAzimuth(GetDMixAzimuthOutput(0));
    m_pcsisTranfficEng->SetRange(VelocityFactor);
    m_pcsisTranfficEng->SetPitch_OFFSET(PitchFactor);
    m_pcsisTranfficEng->CommitMemberData();
    refCnt=m_pcsisTranfficEng->GetRefCount();
}

CARSFX_TrafficHorn::CARSFX_TrafficHorn()
{
    static int HonkingCarCnt=0;
    HonkingCarCnt=(HonkingCarCnt+1)%2;
    ShouldHonk=true;
    tSinceLastAttemptedToHonk=0.0f;
    m_HornSound=0;
    AIPlayingHonk=false;
    SND_PlayingHonk=false;
    IsEndingHonk=false;
    HonkFadeOut.Initialize(1.0f,1.0f,1,LINEAR);
    tSinceLastHorn=0.0f;
    g_LastTrafficHonkTime=0.0f;
    pClosestCar=0;
}

void CARSFX_TrafficHorn::CSIS_BeginHonk(int ID)
{
    delete m_HornSound;
    m_HornSound=0;
    g_pEAXSound->SetCsisName(const_cast<char*>("AUD: Traffic Horn"));
    m_HornSound=new Csis::ENV_STATIC(ID,0,0,0,static_cast<Csis::ENVSTATICTYPEType>(0),25000,0,32767,0);
    g_LastTrafficHonkTime=m_pStateBase->GetCurTime();
    tHornBegin=m_pStateBase->GetCurTime();
    HonkFadeOut.Initialize(1.0f,1.0f,1,LINEAR);
    IsEndingHonk=false;
}

void CARSFX_TrafficHorn::UpdateParams(float t)
{
    if (!m_pStateBase->IsAttached()) return;
    HonkFadeOut.Update(t);
    if (!m_HornSound) {
        if (GetPhysCar()->IsSimUpdating() &&
            tSinceLastHorn+3.0f<m_pStateBase->GetCurTime() &&
            tSinceLastAttemptedToHonk+3.0f<m_pStateBase->GetCurTime() && ShouldHonk) {
            for (int n=0;n<SndCamera::NumPlayers;++n) {
                if (IsPlayerGoingFastEnough(10.0f,n) && IsPlayerCarInRange(n)) {
                    if (g_pEAXSound->Random(1.0f)<0.3f || g_LastTrafficHonkTime+5.0f<m_pStateBase->GetCurTime()) {
                        int ID=GetPhysCar()->GetAttributes()->HornType();
                        SND_PlayingHonk=true;
                        HornDuration=g_pEAXSound->Random(2.8f)+1.2f;
                        CSIS_BeginHonk(ID);
                    } else tSinceLastAttemptedToHonk=m_pStateBase->GetCurTime();
                }
            }
        }
    } else if ((HornDuration+tHornBegin<=m_pStateBase->GetCurTime() || !SND_PlayingHonk) && !AIPlayingHonk && !IsEndingHonk) {
        EndCarHonk();
    }
    if (IsEndingHonk && HonkFadeOut.IsFinished()) CSIS_EndHonk();
}

float CARSFX_TrafficWoosh::GetPlayerSpeedRelativeToUs()
{
    EAX_CarState* pPlayerCar=GetClosestPlayerCar(GetPhysCar()->GetPosition());
    if (!pPlayerCar) return 0.0f;
    bVector2 PlayerVel=*pPlayerCar->GetVelocity2D();
    bVector2 ObjVel=*GetPhysCar()->GetVelocity2D();
    bVector2 VelDif;
    VelDif = bVector2(PlayerVel.x - ObjVel.x, PlayerVel.y - ObjVel.y);
    return static_cast<float>(std::sqrt(VelDif.x*VelDif.x+VelDif.y*VelDif.y));
}

void CARSFX_TrafficWoosh::ProcessUpdate()
{
    SetDMIX_Input(3,0);
    if (!m_DriveByWoosh) return;
    SND_Params TmpParams;
    TmpParams.Az=GetDMixAzimuthOutput(0);
    TmpParams.Vol=GetDMixLevelOutput(3);
    TmpParams.Pitch=GetDMixLevelOutput(4);
    m_DriveByWoosh->Update(&TmpParams);
    bool FastEnough=GetPlayerSpeedRelativeToUs()>10.0f;
    if (!FastEnough || !m_DriveByWoosh->IsPlaying() || g_EAXIsPaused()) {
        delete m_DriveByWoosh;
        m_DriveByWoosh=0;
    }
}

SndBase* SFXCTL_3DTrafficPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DTrafficPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DTrafficPos;
}

SndBase* CARSFX_TrafficEngine::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TrafficEngine;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TrafficEngine;
}

SndBase* CARSFX_TrafficWoosh::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TrafficWoosh;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TrafficWoosh;
}

SndBase* CARSFX_TrafficHorn::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TrafficHorn;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TrafficHorn;
}

SndBase* CARSFX_TruckHorn::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TruckHorn;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TruckHorn;
}

void CARSFX_TrafficHorn::CSIS_UpdateHOnk()
{
    int x;
    Csis::ENV_STATIC* nativePitchTarget = m_HornSound;
    if (!nativePitchTarget) return;
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[2];
        x=NFSMixShape::GetIntPitchMultFromCents(x & MIXER_PITCH_CENTS_MASK);
    } else x=0;
    nativePitchTarget->SetPITCH(x);
    const int nativeVolume = static_cast<int>(static_cast<float>((GetInputBlockPtr() ? (GetInputBlockPtr()[1] & MIXER_LEVEL_MASK) : 0)) * HonkFadeOut.GetValue());
    m_HornSound->SetVOLUME(nativeVolume);
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[0];
        if (!(g_pEAXSound->GetCurAudioSettings()->AudioMode)) x=0;
        else x&=MIXER_AZIMUTH_MASK;
    } else x=0;
    m_HornSound->SetAZIMUTH(x);
    m_HornSound->CommitMemberData();
}

enum STICH_WHOOSH_TYPE;
void GetWooshBlockSizeParams(eDRIVE_BY_TYPE type, STICH_WHOOSH_TYPE& base, int& numblocks, int& sizeperblock);

void CARSFX_TrafficWoosh::UpdateParams(float t )
{
    if (!m_pStateBase->IsAttached() || m_DriveByWoosh || !GetPhysCar()->IsSimUpdating()) return;
    if (!IsPlayerCarInRadius()) return;
    const long double nativeSpeed = GetPlayerSpeedRelativeToUs();
    const float SpeedDiff = static_cast<float>(nativeSpeed);
    if (!(nativeSpeed > 10.0f)) return;
    if (static_cast<long double>(tSinceLastWoosh) + 3.0f > m_pStateBase->GetCurTime()) return;
    float fSpeedScale = PcClampScalar(static_cast<float>((static_cast<long double>(SpeedDiff) - 10.0f) * 0.02f), 0.0f, 1.0f);
    fSpeedScale = PcClampScalar(fSpeedScale, 0.0f, 0.99f);
    fSpeedScale = PcClampScalar(static_cast<float>(static_cast<long double>(fSpeedScale) * 127.0f), 0.0f, 127.0f);
    STICH_WHOOSH_TYPE base;
    int numblocks;
    int sizeperblock;
    GetWooshBlockSizeParams(GetWooshSample(), base, numblocks, sizeperblock);
    static int LastRandom = 0;
    const int nativeRemainder = LastRandom % sizeperblock;
    const int nativeBlock = static_cast<int>(static_cast<long long>((static_cast<long double>(numblocks) * fSpeedScale) * -0.0078125f));
    const int StitchID = static_cast<int>(static_cast<unsigned int>(nativeRemainder) -
        static_cast<unsigned int>(nativeBlock) * static_cast<unsigned int>(sizeperblock) + static_cast<unsigned int>(base));
    cSTICH_PlayBack* nativePlayback = g_pEAXSound->GetStichPlayer();
    LastRandom = static_cast<int>(static_cast<unsigned int>(nativeRemainder) + 1u);
    SND_Stich& nativeData = nativePlayback->GetStich(STICH_TYPE_WOOSH, StitchID);
    void* nativeStorage = cStichWrapper::operator new(sizeof(cStichWrapper));
    cStichWrapper* nativeWrapper = 0;
    if (nativeStorage) {
        try {
            nativeWrapper = ::new (nativeStorage) cStichWrapper(nativeData);
        } catch (...) {
            cStichWrapper::operator delete(nativeStorage);
            throw;
        }
    }
    m_DriveByWoosh = nativeWrapper;
    SND_Params TempParams;
    TempParams.Az = 0;
    TempParams.Pitch = 0;
    TempParams.ID = StitchID;
    TempParams.Vol = 0;
    nativeWrapper->Play(&TempParams);
    tSinceLastWoosh = m_pStateBase->GetCurTime();
    GetOutputBlockPtr()[3] = 32767;
}

bool gPcTrafficHornWideAngleEnabled = false;

int gPcTrafficHornWideAngleOverride = 0;

bool CARSFX_TrafficHorn::IsPlayerCarInRange(int nplayer)
{
    bVector3 m_pPlayerPosition;
    const bVector3* nativePlayerPosition = SndCamera::GetPlayerCar(nplayer)->GetPhysCar()->GetPosition();
    m_pPlayerPosition.x = nativePlayerPosition->x;
    m_pPlayerPosition.z = nativePlayerPosition->z;
    m_pPlayerPosition.y = nativePlayerPosition->y;
    bVector3 m_pObjectPosition;
    const bVector3* nativeObjectPosition = GetPhysCar()->GetPosition();
    m_pObjectPosition.x = nativeObjectPosition->x;
    m_pObjectPosition.y = nativeObjectPosition->y;
    m_pObjectPosition.z = nativeObjectPosition->z;
    bVector3 vPlayerDirection;
    vPlayerDirection.x = m_pPlayerPosition.x - m_pObjectPosition.x;
    vPlayerDirection.y = m_pPlayerPosition.y - m_pObjectPosition.y;
    const long double nativeDeltaZ = (m_pPlayerPosition.z) - m_pObjectPosition.z;
    const long double nativeDistance = std::sqrt(
        ((vPlayerDirection.y) * vPlayerDirection.y +
         (vPlayerDirection.x) * vPlayerDirection.x) + nativeDeltaZ * nativeDeltaZ);
    const float nativeStoredDistance = static_cast<float>(nativeDistance);
    if (nativeDistance > 20.0f) return false;
    if (nativeStoredDistance < 3.0f) return true;
    vPlayerDirection.z = 0.0f;
    bVector3 nativeNormalized;
    PcNormalizeVector3(&nativeNormalized, &vPlayerDirection);
    vPlayerDirection.x = nativeNormalized.x;
    vPlayerDirection.y = nativeNormalized.y;
    vPlayerDirection.z = nativeNormalized.z;
    bVector3 ObjFwdDirection;
    const bVector3* nativeForward = GetPhysCar()->GetForwardVector();
    ObjFwdDirection.y = nativeForward->y;
    ObjFwdDirection.x = nativeForward->x;
    ObjFwdDirection.z = 0.0f;
    PcNormalizeVector3(&nativeNormalized, &ObjFwdDirection);
    const float nativeDot = static_cast<float>(
        ((nativeNormalized.y) * vPlayerDirection.y +
         (nativeNormalized.x) * vPlayerDirection.x) +
        (nativeNormalized.z) * vPlayerDirection.z);
    if (gPcTrafficHornWideAngleEnabled) return !(bSin(3.577924966812134f) > nativeDot);
    if (gPcTrafficHornWideAngleOverride) return !(bSin(3.577924966812134f) > nativeDot);
    if (bSin(2.268928050994873f) < nativeDot) return true;
    if (!(-bSin(2.268928050994873f) > nativeDot)) return false;
    return nativeStoredDistance < 10.0f;
}
