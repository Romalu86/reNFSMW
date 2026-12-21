#include <cmath>
#include "../EAXSound.hpp"
#include "../../EAXSound/SndCamera.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// PC TypeInfo 0x8ee790; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DObjPos::s_TypeInfo = {static_cast<int>(0x20090u), const_cast<char*>("SFXCTL_3DObjPos"), &SFXCTL::s_TypeInfo, &SFXCTL_3DObjPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DObjPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DObjPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXCTL_3DObjPos::AssignPositionVector(bVector3* vector)
{
    m_pV3ObjPos = vector;
}


void SFXCTL_3DObjPos::AssignDirectionVector(const bVector3* vector)
{
    m_pV3ObjDir = const_cast<bVector3*>(vector);
}


void SFXCTL_3DObjPos::AssignVelocityVector(const bVector3* vector)
{
    m_pV3ObjVel = const_cast<bVector3*>(vector);
}


void SFXCTL_3DObjPos::Detach()
{
    m_pV3ObjPos = 0;
    m_pV3ObjDir = 0;
}


void SFXCTL_3DObjPos::SetPlayerRef(int player)
{
    m_PlayerRef = player;
}


void SFXCTL_3DObjPos::GenerateTwoPlayerMix()
{

}


void SFXCTL_3DObjPos::GenerateTwoPlayerAzim(eTP3DPosInputs type )
{

}


SFXCTL_3DObjPos::SFXCTL_3DObjPos()
{
    m_pV3ObjPos=0;
    m_pV3ObjDir=0;
    m_pV3ObjVel=0;
    m_bIsInTwoPlayerTransitionZone=false;
    m_bDirectionClockwise=false;
    m_bIsOtherCamRightSide=false;
    m_PlayerRef=0;
    m_fDistToRef[0][0]=m_fDistToRef[0][1]=0.0f;
    m_fDistToRef[1][0]=m_fDistToRef[1][1]=0.0f;
}


void SFXCTL_3DObjPos::UpdateParams(float t)
{
    if (!m_pV3ObjPos) {
        GetOutputBlockPtr()[3]=0;
        GetOutputBlockPtr()[1]=-1;
        GetOutputBlockPtr()[2]=0;
        GetOutputBlockPtr()[0]=-1;
        GetOutputBlockPtr()[15]&=~1;
        return;
    }
    GetOutputBlockPtr()[15]|=1;
    GetOutputBlockPtr()[11]=m_PlayerRef;
    Generate3DParams(0);
    UpdateDoppler(m_PlayerRef,t);
}

enum ePOSMIXTYPE { SINGLE_PLAYER=0, TPMIX_AVE_CAM=1, TPMIX_AVE_CAR=2, TPMIX_AVE_CAM_CAR=3 };
#pragma bss_seg(push, ".bss$PCPM")
ePOSMIXTYPE POSMIXTYPE; // Static storage zero initialization is SINGLE_PLAYER.
#pragma bss_seg(pop)


void SFXCTL_3DObjPos::Generate3DParams(int nplayer)
{
    if (!m_pV3ObjPos) return;
    m_PlayerRef=nplayer;
    if (static_cast<int>(g_pEAXSound->GetPlayerMixMode())==0) {
        POSMIXTYPE=SINGLE_PLAYER;
        m_PlayerRef=0;
        GenerateSinglePlayerMix();
        return;
    }
    POSMIXTYPE=TPMIX_AVE_CAM;
    float dx0=static_cast<float>(static_cast<float>(m_pV3ObjPos->x)-SndCamera::GetWorldCarPos(0)->x);
    float dy0=static_cast<float>(static_cast<float>(m_pV3ObjPos->y)-SndCamera::GetWorldCarPos(0)->y);
    float dx1=static_cast<float>(static_cast<float>(m_pV3ObjPos->x)-SndCamera::GetWorldCarPos(1)->x);
    long double dy1=static_cast<float>(m_pV3ObjPos->y)-SndCamera::GetWorldCarPos(1)->y;
    long double fdisttoCar0=std::sqrt((dy0)*dy0+(dx0)*dx0);
    long double fdisttoCar1=std::sqrt(dy1*dy1+(dx1)*dx1);
    m_PlayerRef=fdisttoCar0<fdisttoCar1?0:1;
    GenerateSinglePlayerMix();
}


SndBase* SFXCTL_3DObjPos::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_3DObjPos;
}

// Original static fields; native zero-initialized storage at 912828/912130/912134/912138.
#pragma bss_seg(push, ".bss")
bVector2 SFXCTL_3DObjPos::m_v2ObjPosCopy;
#pragma bss_seg(pop)
bVector2* SFXCTL_3DObjPos::m_pv2AzimRefDir = 0;
bVector2* SFXCTL_3DObjPos::m_pv2AzimRefPos = 0;
unsigned short SFXCTL_3DObjPos::m_CameraAngle = 0;

// PC 004B5D70; R24 independent native audit in evidence.
void SFXCTL_3DObjPos::SetCameraAngle()
{
    bVector2 v2Pos;
    v2Pos.x = static_cast<float>((m_v2ObjPosCopy.x) - m_pv2AzimRefPos->x);
    v2Pos.y = static_cast<float>((m_v2ObjPosCopy.y) - m_pv2AzimRefPos->y);
    bVector2 v2NormPos(0.0f, 0.0f);
    bNormalize(&v2NormPos, &v2Pos);
    m_CameraAngle = static_cast<unsigned short>(0x4000u - bASin(static_cast<float>(
        (v2NormPos.y) * m_pv2AzimRefDir->y +
        (v2NormPos.x) * m_pv2AzimRefDir->x)));
    if ((v2NormPos.x) * m_pv2AzimRefDir->y -
        (v2NormPos.y) * m_pv2AzimRefDir->x < 0.0f)
        m_CameraAngle = static_cast<unsigned short>(0xFFFFu - m_CameraAngle);
}

// R25 complete PC reconstruction; see lane/evidence audit.
void SFXCTL_3DObjPos::UpdateDoppler(int PlayerNum , float t )
{
    const unsigned int nativeStates = g_ActiveCtlStates;
    if ((nativeStates & 0x3bu) || (nativeStates & 0x34800u) || !m_pV3ObjVel) return;
    __declspec(align(16)) bVector3 vel_to_car;
    __declspec(align(16)) bVector3 vel_to_cam;
    vel_to_car.x = m_pV3ObjVel->x - SndCamera::GetV3WorldCarVel(m_PlayerRef)->x;
    vel_to_car.y = m_pV3ObjVel->y - SndCamera::GetV3WorldCarVel(m_PlayerRef)->y;
    vel_to_car.z = m_pV3ObjVel->z - SndCamera::GetV3WorldCarVel(m_PlayerRef)->z;
    vel_to_cam.x = m_pV3ObjVel->x - SndCamera::GetWorldCamVel(m_PlayerRef)->x;
    vel_to_cam.y = m_pV3ObjVel->y - SndCamera::GetWorldCamVel(m_PlayerRef)->y;
    vel_to_cam.z = m_pV3ObjVel->z - SndCamera::GetWorldCamVel(m_PlayerRef)->z;
    m_fDistToRef[0][1] = m_fDistToRef[0][0];
    m_fDistToRef[0][0] = PcDistanceVector3(SndCamera::GetWorldCarPos3(m_PlayerRef), m_pV3ObjPos);
    m_fDistToRef[1][1] = m_fDistToRef[1][0];
    const float nativeCamDistance = PcDistanceVector3(SndCamera::GetCamPos3(m_PlayerRef), m_pV3ObjPos);
    m_fDistToRef[1][0] = static_cast<float>(nativeCamDistance);
    m_fdvelmag_car[1] = m_fdvelmag_car[0];
    m_fdvelmag_cam[1] = m_fdvelmag_cam[0];
    const float vfq = static_cast<float>(vel_to_car.y) * vel_to_car.y;
    const float nativeCarMagnitude = std::sqrt((vfq + static_cast<float>(vel_to_car.z) * vel_to_car.z) + static_cast<float>(vel_to_car.x) * vel_to_car.x);
    m_fdvelmag_car[0] = static_cast<float>(nativeCarMagnitude);
    const float nativeCamMagnitude = static_cast<float>(std::sqrt(
        (static_cast<float>(vel_to_cam.z) * vel_to_cam.z +
         static_cast<float>(vel_to_cam.y) * vel_to_cam.y) +
         static_cast<float>(vel_to_cam.x) * vel_to_cam.x));
    m_fdvelmag_cam[0] = nativeCamMagnitude;
    if (m_fDistToRef[0][1] > m_fDistToRef[0][0])
        m_fdvelmag_car[0] = static_cast<float>(nativeCarMagnitude * -1.0f);
    if (nativeCamDistance < m_fDistToRef[1][1])
        m_fdvelmag_cam[0] = nativeCamMagnitude * -1.0f;
    if ((m_fdvelmag_car[1] < 0.0f && m_fdvelmag_car[0] > 0.0f) ||
        (m_fdvelmag_car[1] > 0.0f && m_fdvelmag_car[0] < 0.0f))
        GetOutputBlockPtr()[15] |= static_cast<int>(0x80000000u);
    if ((m_fdvelmag_cam[1] < 0.0f && m_fdvelmag_cam[0] > 0.0f) ||
        (m_fdvelmag_cam[1] > 0.0f && m_fdvelmag_cam[0] < 0.0f))
        GetOutputBlockPtr()[15] |= 0x40000000;
    GetOutputBlockPtr()[13] = static_cast<int>(static_cast<long long>(static_cast<float>(m_fdvelmag_car[0]) * 100.0f));
    GetOutputBlockPtr()[14] = static_cast<int>(static_cast<long long>(static_cast<float>(m_fdvelmag_cam[0]) * 100.0f));
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma inline_depth(0)
void SFXCTL_3DObjPos::GenerateSinglePlayerMix()
{
    if (!SndCamera::GetCam(m_PlayerRef) || !m_pV3ObjPos) {
        GetOutputBlockPtr()[3] = 0;
        GetOutputBlockPtr()[1] = -1;
        GetOutputBlockPtr()[2] = 0;
        GetOutputBlockPtr()[0] = -1;
        return;
    }
    m_v2ObjPosCopy.x = m_pV3ObjPos->x;
    m_v2ObjPosCopy.y = m_pV3ObjPos->y;
    const ePOSMIXTYPE nativeMix = POSMIXTYPE;
    if (static_cast<unsigned int>(nativeMix) <= 3u) {
        if (nativeMix == SINGLE_PLAYER) {
            m_pv2AzimRefPos = SndCamera::GetWorldCamPos(m_PlayerRef);
            m_pv2AzimRefDir = SndCamera::GetAvgCamDir(m_PlayerRef);
        } else if (nativeMix == TPMIX_AVE_CAM) {
            m_pv2AzimRefPos = SndCamera::GetAveragedCamPos(m_PlayerRef);
            m_pv2AzimRefDir = SndCamera::GetNormCamDir(m_PlayerRef);
        } else {
            m_pv2AzimRefPos = SndCamera::GetCenteredCarPos(m_PlayerRef);
            m_pv2AzimRefDir = SndCamera::GetNormCamDir(m_PlayerRef);
        }
        if (nativeMix == SINGLE_PLAYER || nativeMix == TPMIX_AVE_CAM) {
            SetCameraAngle();
            GetOutputBlockPtr()[3] = m_CameraAngle;
            GetOutputBlockPtr()[1] = static_cast<int>(static_cast<long long>(
                (PcDistanceVector2(m_v2ObjPosCopy, *m_pv2AzimRefPos)) * 100.0f));
            m_pv2AzimRefPos = SndCamera::GetWorldCarPos(m_PlayerRef);
            m_pv2AzimRefDir = SndCamera::GetNormCarDir(m_PlayerRef);
        }
        SetCameraAngle();
        GetOutputBlockPtr()[2] = m_CameraAngle;
        GetOutputBlockPtr()[0] = static_cast<int>(static_cast<long long>(
            (PcDistanceVector2(m_v2ObjPosCopy, *m_pv2AzimRefPos)) * 100.0f));
    }
    if (!m_pV3ObjDir) {
        GetOutputBlockPtr()[5] = 0;
        GetOutputBlockPtr()[6] = 0;
        GetOutputBlockPtr()[10] = 0;
    }
}
#pragma inline_depth()
