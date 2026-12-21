#include "../EAXSound/SndCamera.hpp"
#include "EAXSound.hpp"
#include "EAXCarState.hpp"
int SndCamera::NumPlayers=1;
#pragma bss_seg(push, ".bss$SC01")
Attrib::StringKey SndCamera::m_CamAction[2]={Attrib::StringKey("CDActionDrive"),Attrib::StringKey("CDActionDrive")};
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC02")
Attrib::StringKey SndCamera::m_NewCamAction[2]={Attrib::StringKey("CDActionDrive"),Attrib::StringKey("CDActionDrive")};
#pragma bss_seg(pop)
#pragma bss_seg(".bss$053")
Camera* SndCamera::m_pCams[2];
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(push, ".bss$W05")
eCamStates SndCamera::m_CurCamState[2];
#pragma bss_seg(pop)
eCamStates SndCamera::m_PrevCamState[2]={};
#pragma bss_seg(push, ".bss$SC03")
bVector3 SndCamera::m_CurCamPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC04")
bVector3 SndCamera::m_CurCamDir[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC05")
bVector3 SndCamera::m_CurCamTarget[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC06")
bVector2 SndCamera::m_NormCamDir[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC07")
bVector2 SndCamera::m_WorldCamPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC08")
bVector2 SndCamera::m_WorldCarPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC09")
bVector2 SndCamera::m_AvergeCamDir[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC10")
bVector2 SndCamera::m_AveragedCamPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SV1")
bVector2 SndCamera::m_CenteredCarPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SV2")
bVector2 SndCamera::m_NormCarDir[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SV3")
bVector3 SndCamera::m_v3WorldCarVel[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SV4")
bVector3 SndCamera::m_v3WorldCamVel[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W09")
#pragma bss_seg(push, ".bss$SC11")
bVector3 SndCamera::m_v3WorldCarPos[2];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$SC12")
bVector3 SndCamera::m_v3WorldCarDir[2];
#pragma bss_seg(pop)
#pragma bss_seg(pop)
#pragma bss_seg(".bss$055")
float SndCamera::m_WorldCarVel[2];
#pragma bss_seg(MW_ZERO_SECTION)
#pragma bss_seg(".bss$056")
EAXCar* SndCamera::m_PLayerCars[2];
#pragma bss_seg(MW_ZERO_SECTION)


void SetNewSndCamAction(Attrib::StringKey camtype,EVIEW_ID viewID)
{
    if (viewID==EVIEW_PLAYER1) SndCamera::m_NewCamAction[0]=camtype;
    else if (viewID==EVIEW_PLAYER2) SndCamera::m_NewCamAction[1]=camtype;
}


void SndCamera::UpdateCameras()
{
    NumPlayers=0;
    for (int k=0;k<2;++k) {
        if (!g_pEAXSound->GetPlayerTunerCar(k)) continue;
        m_PLayerCars[k]=g_pEAXSound->GetPlayerTunerCar(k);
        if (!m_PLayerCars[k]) continue;
        EAX_CarState* pcar=m_PLayerCars[k]->GetPhysCar();
        if (!pcar) continue;
        ++NumPlayers;
        Camera* pcam=eGetView(k==0?EVIEW_PLAYER1:EVIEW_PLAYER2,false)->GetCamera();
        if (!pcam) continue;
        m_pCams[k]=pcam;
        m_CurCamPos[k].x=pcam->GetPosition()->x;
        m_CurCamPos[k].y=pcam->GetPosition()->y;
        m_CurCamPos[k].z=pcam->GetPosition()->z;
        m_CurCamDir[k].x=pcam->GetDirection()->x;
        m_CurCamDir[k].y=pcam->GetDirection()->y;
        m_CurCamDir[k].z=pcam->GetDirection()->z;
        m_CurCamTarget[k].x=pcam->GetTarget()->x;
        m_CurCamTarget[k].y=pcam->GetTarget()->y;
        m_CurCamTarget[k].z=pcam->GetTarget()->z;
        bVector2 v2Temp;
        v2Temp.x=m_CurCamDir[k].x;v2Temp.y=m_CurCamDir[k].y;
        bNormalize(&m_NormCamDir[k],&v2Temp);
        m_AvergeCamDir[k]=m_NormCamDir[k];
        m_WorldCamPos[k].x=m_CurCamPos[k].x;m_WorldCamPos[k].y=m_CurCamPos[k].y;
        m_AveragedCamPos[k]=m_WorldCamPos[k];
        m_WorldCarPos[k].x=pcar->GetPosition()->x;m_WorldCarPos[k].y=pcar->GetPosition()->y;
        m_v3WorldCarPos[k].x=pcar->GetPosition()->x;
        m_v3WorldCarPos[k].y=pcar->GetPosition()->y;
        m_v3WorldCarPos[k].z=pcar->GetPosition()->z;
        m_CenteredCarPos[k].x=m_WorldCarPos[k].x-m_WorldCamPos[k].x;
        m_CenteredCarPos[k].y=m_WorldCarPos[k].y-m_WorldCamPos[k].y;
        m_v3WorldCamVel[k].x=pcam->GetVelocityPosition()->x;
        m_v3WorldCamVel[k].y=pcam->GetVelocityPosition()->y;
        m_v3WorldCamVel[k].z=pcam->GetVelocityPosition()->z;
        m_v3WorldCarDir[k].x=pcar->GetForwardVector()->x;
        m_v3WorldCarDir[k].y=pcar->GetForwardVector()->y;
        m_v3WorldCarDir[k].z=pcar->GetForwardVector()->z;
        m_v3WorldCarPos[k].x=pcar->GetPosition()->x;
        m_v3WorldCarPos[k].y=pcar->GetPosition()->y;
        m_v3WorldCarPos[k].z=pcar->GetPosition()->z;
        m_v3WorldCarVel[k].x=pcar->GetVelocity()->x;
        m_v3WorldCarVel[k].y=pcar->GetVelocity()->y;
        m_v3WorldCarVel[k].z=pcar->GetVelocity()->z;
        m_WorldCarVel[k]=pcar->GetVelocityMagnitude();
        v2Temp.x=pcar->GetForwardVector()->x;v2Temp.y=pcar->GetForwardVector()->y;
        bNormalize(&m_NormCarDir[k],&v2Temp);
        m_PrevCamState[k]=m_CurCamState[k];
        if (m_CamAction[k].mHash64!=m_NewCamAction[k].mHash64) {
            m_CamAction[k]=m_NewCamAction[k];
            if (m_CamAction[k].mHash64==Attrib::StringKey("CDActionDrive").mHash64) {
                switch (g_pEAXSound->GetPlayerTunerCar(k)->GetPOV()) {
                case 0:m_CurCamState[k]=DMIX_NFS_BUMPER_CAM;break;
                case 1:m_CurCamState[k]=DMIX_NFS_INCAR_CAM;break;
                default:m_CurCamState[k]=DMIX_DEFAULT_CAM;break;
                }
            } else if (m_CamAction[k].mHash64==Attrib::StringKey("CDActionTrackCar").mHash64) {
                m_CurCamState[k]=pcar->GetHeath()==0.0f?DMIX_NFS_COLLISION_CAM:DMIX_NFS_JUMP_CAM;
            } else if (m_CamAction[k].mHash64==Attrib::StringKey("CDActionIce").mHash64) {
                m_CurCamState[k]=DMIX_NFS_NIS_CAM;
            }
        }
    }
}


Camera* SndCamera::GetCam(int nPlayer)
{
    Camera* pcam=m_pCams[nPlayer];
    return pcam?pcam:m_pCams[0];
}
