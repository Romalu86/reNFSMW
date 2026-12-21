#pragma once
#include "../camera/Camera.hpp"
#include "../eaxsound/Dynamic_Mixer/NFSMixMap.hpp"
#include "../eaxsound/eaxcar.hpp"
#include "../ecstasy/Ecstasy.hpp"
// Original static class; only named, independently traced array declarations.
class SndCamera {
public:
    static void InitializeCameras();
    static void UpdateCameras();
    static Camera* GetCam(int nPlayer);
    static int NumPlayers;
    static Attrib::StringKey m_CamAction[2],m_NewCamAction[2];
    static bVector3* GetCamPos(int nPlayer);
    static bVector3* GetCamDir(int nPlayer);
    static bVector2* GetNormCamDir(int nPlayer);
    static bVector2* GetNormCarDir(int nPlayer);
    static bVector2* GetWorldCamPos(int nPlayer);
    static bVector2* GetAvgCamDir(int nPlayer);
    static bVector2* GetWorldCarPos(int nPlayer);
    static bVector2* GetAveragedCamPos(int nPlayer);
    static bVector2* GetCenteredCarPos(int nPlayer);
    static bVector3* GetV3WorldCarPos(int nPlayer);
    static bVector3* GetV3WorldCarVel(int nPlayer);
    static bVector3* GetWorldCamVel(int nPlayer);
    static eCamStates GetCurCamState(int nPlayer);
    static bVector3* GetWorldCarPos3(int nPlayer);
    static EAXCar* GetPlayerCar(int nPlayer);
    static bVector3* GetCamPos3(int nPlayer);
    static float GetWorldCarVel(int nPlayer);
    static bVector3* GetNormCarDir3(int nPlayer);
private:
    static Camera* m_pCams[2];
    static eCamStates m_CurCamState[2];
    static eCamStates m_PrevCamState[2];
    static bVector3 m_CurCamPos[2];
    static bVector3 m_CurCamDir[2];
    static bVector3 m_CurCamTarget[2];
    static bVector2 m_NormCamDir[2];
    static bVector2 m_WorldCamPos[2];
    static bVector2 m_WorldCarPos[2];
    static bVector2 m_AvergeCamDir[2];
    static bVector2 m_AveragedCamPos[2];
    static bVector2 m_CenteredCarPos[2];
    static bVector2 m_NormCarDir[2];
    static bVector3 m_v3WorldCarVel[2];
    static bVector3 m_v3WorldCamVel[2];
    static bVector3 m_v3WorldCarPos[2];
    static bVector3 m_v3WorldCarDir[2];
    static float m_WorldCarVel[2];
    static EAXCar* m_PLayerCars[2];
};
void SetNewSndCamAction(Attrib::StringKey camtype,EVIEW_ID viewID);


inline bVector3* SndCamera::GetCamPos(int nPlayer)
{
    return &m_CurCamPos[nPlayer];
}

// Original header line23 in TestSmackableForWoosh; PC004E5F2A..004E5F3A.
inline bVector3* SndCamera::GetCamDir(int nPlayer)
{
    return &m_CurCamDir[nPlayer];
}


inline bVector2* SndCamera::GetNormCamDir(int nPlayer)
{
    return &m_NormCamDir[nPlayer];
}


inline bVector2* SndCamera::GetNormCarDir(int nPlayer)
{
    return &m_NormCarDir[nPlayer];
}


inline bVector2* SndCamera::GetWorldCamPos(int nPlayer)
{
    return &m_WorldCamPos[nPlayer];
}


inline bVector2* SndCamera::GetAvgCamDir(int nPlayer)
{
    return &m_AvergeCamDir[nPlayer];
}


inline bVector2* SndCamera::GetWorldCarPos(int nPlayer)
{
    return &m_WorldCarPos[nPlayer];
}


inline bVector2* SndCamera::GetAveragedCamPos(int nPlayer)
{
    return &m_AveragedCamPos[nPlayer];
}


inline bVector2* SndCamera::GetCenteredCarPos(int nPlayer)
{
    return &m_CenteredCarPos[nPlayer];
}


inline bVector3* SndCamera::GetV3WorldCarPos(int nPlayer)
{
    return &m_v3WorldCarPos[nPlayer];
}


inline bVector3* SndCamera::GetV3WorldCarVel(int nPlayer)
{
    return &m_v3WorldCarVel[nPlayer];
}


inline bVector3* SndCamera::GetWorldCamVel(int nPlayer)
{
    return &m_v3WorldCamVel[nPlayer];
}


inline eCamStates SndCamera::GetCurCamState(int nPlayer)
{
    return m_CurCamState[nPlayer];
}


inline bVector3* SndCamera::GetWorldCarPos3(int nPlayer)
{
    return &m_v3WorldCarPos[nPlayer];
}


inline EAXCar* SndCamera::GetPlayerCar(int nPlayer)
{
    return m_PLayerCars[nPlayer];
}


inline bVector3* SndCamera::GetCamPos3(int nPlayer)
{
    return &m_CurCamPos[nPlayer];
}


inline float SndCamera::GetWorldCarVel(int nPlayer)
{
    return m_WorldCarVel[nPlayer];
}


inline bVector3* SndCamera::GetNormCarDir3(int nPlayer)
{
    return &m_v3WorldCarDir[nPlayer];
}
