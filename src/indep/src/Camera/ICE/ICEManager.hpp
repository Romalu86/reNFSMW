#pragma once
#include "ICEData.hpp"
class eView; class bChunk;
namespace ICE { struct Matrix4; }

class ICEManager
{
public:
    ICEManager(); ~ICEManager();
    bool IsEditorOn(); bool IsEditorOff(); int GetState();
    float GetParameter(); float GetParameterLength();
    void MaybeAllocate(); void Init(); void Update(); void Resolve(); void Render(eView* p_view);
    void LoadCameraSet(bChunk* set_chunk); void UnloadCameraSet(bChunk* set_chunk);
    void LoadCameraShakes(bChunk* set_chunk); void UnloadCameraShakes(bChunk* set_chunk);
    ICEData* GetCameraData(ICETrack** p_track,float* p_start,float* p_end);
    ICEData* GetCameraData(unsigned int scene_hash,int camTrack);
    void GetSlope(ICE::Vector3* p_eye_slope,ICE::Vector3* p_look_slope,float* p_dutch_slope,float* p_lens_slope,ICEData* p_camera,int n_key,ICETrack* p_track);
    bool RefreshCameraSplines();
    void FixAnimElevation(ICE::Vector3* position); void SetupAnimElevation(); float GetAnimElevationFixup(ICE::Vector3* position);
    void SetGenericCameraToPlay(const char* groupName,const char* trackName); bool IsGenericCameraPlaying();
    ICEGroup* GetCurrentGroup(); ICETrack* GetCurrentTrack(); ICETrack* GetPlaybackTrack();
    ICEShakeTrack* GetShakeTrack(unsigned int shake_type); char* GetShakeTypeName(unsigned int shake_type);
    unsigned int GetRelativeShakeType(unsigned int shake_type,int inc); float GetTrackLengthByName(char* trackName);
    void ChooseReplayCamera(); bool ChooseCameraPlaybackTrack();
    int GetNumSceneCameraTrack(unsigned int scene_hash); int GetCameraIndex(float f_param,ICETrack* track);
    void SetSmoothExit(bool value); bool IsSmoothExit();
    int ChooseGoodSceneCameraTrackIndex(unsigned int scene_hash,const ICE::Matrix4* scene_origin);
    void SetUseRealTime(bool enabled); float IsUsingRealTime(); float GetTimerSeconds();
private:
    float GetParameter(int i,ICETrack* track); float GetIntervalSize(int i); float GetIntervalSize(ICEData* data,ICETrack* track);
    ICEData* GetNeighbour(ICEData* data,int key,ICETrack* track); ICETrack* ChooseGenericCamera();
    ICEGroup* GetNisCameraGroup(unsigned int scene_hash); ICEGroup* GetFmvCameraGroup(unsigned int scene_hash);
    ICEGroup* GetReplayCameraGroup(unsigned int category_hash); ICEGroup* GetGenericCameraGroup(unsigned int name_hash);
    ICEGroup* AddCameraGroup(ICEContext context,unsigned int handle); ICEGroup* GetCameraGroup(ICEContext context,unsigned int handle);
    int GetNumGroupsWithData(ICEContext context); int GetNumGroups(); int GetNumTracks();
    ICEGroup *pNisCameras,*pFmvCameras,*pReplayCameras,*pGenericCameras;
    ICEShakeGroup* pShakeGroup;
    int nNisCameras,nFmvCameras,nReplayCameras,nGenericCameras;
    ICETrack* pPlaybackTrack;
    int nState,nTrack,nHandle,nOption,nSetting,nExitConfirmOption,nDeleteConfirmOption,nContext,nCopyMode;
    unsigned int nSceneHash;
    float fAnimElevation,fParameterStart,fParameterLength,fParameterLengthBackup;
    unsigned int nPlayGenericGroupHash;
    char nPlayGenericTrackName[14];
    bool bSmoothExit;
    int nMarkerIndex;
    bool bUseRealTime;
};
extern ICEManager TheICEManager;
int LoaderICECameras(bChunk* pChunk); int UnloaderICECameras(bChunk* pChunk);

inline bool ICEManager::IsEditorOn() { return nState>0; }

inline void ICEManager::SetUseRealTime(bool enabled) { bUseRealTime=enabled; }

#include "../../../bware/inc/bware.hpp"

extern bool NISMotionBlurEnabled;

inline void ICEManager::SetGenericCameraToPlay(const char* groupName,const char* trackName)
{
    nPlayGenericGroupHash=bStringHash(groupName);
    bStrNCpy(nPlayGenericTrackName,trackName,13);
    nPlayGenericTrackName[13]='\0';
    NISMotionBlurEnabled=trackName[0]=='\0';
}

inline bool ICEManager::IsGenericCameraPlaying()
{
    return nPlayGenericGroupHash!=bStringHash("");
}

inline bool ICEManager::IsSmoothExit() { return bSmoothExit; }
inline int ICEManager::GetState() { return nState; }
inline ICETrack* ICEManager::GetPlaybackTrack() { return pPlaybackTrack; }
inline void ICEManager::SetSmoothExit(bool value) { bSmoothExit=value; }
inline float ICEManager::GetParameterLength() { return fParameterLength; }
inline float ICEManager::IsUsingRealTime() { return bUseRealTime?1.0f:0.0f; }
