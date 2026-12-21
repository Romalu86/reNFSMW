#pragma once
#include "ICEData.hpp"
class eView; class bChunk;
namespace ICE { struct Matrix4; }
// Original names; PC bools are one byte: bSmoothExit+72, nMarkerIndex+74,
// bUseRealTime+78. No PS2 four-byte bool layout is carried into Win32.
class ICEManager
{
public:
    ICEManager(); ~ICEManager();
    bool IsEditorOn(); bool IsEditorOff(); int GetState();
    float GetParameter(); float GetParameterLength();
    void MaybeAllocate(); void Init(); void Update(); void Resolve(); void Render(eView*);
    void LoadCameraSet(bChunk*); void UnloadCameraSet(bChunk*);
    void LoadCameraShakes(bChunk*); void UnloadCameraShakes(bChunk*);
    ICEData* GetCameraData(ICETrack**,float*,float*);
    ICEData* GetCameraData(unsigned int,int);
    void GetSlope(ICE::Vector3*,ICE::Vector3*,float*,float*,ICEData*,int,ICETrack*);
    bool RefreshCameraSplines();
    void FixAnimElevation(ICE::Vector3*); void SetupAnimElevation(); float GetAnimElevationFixup(ICE::Vector3*);
    void SetGenericCameraToPlay(const char*,const char*); bool IsGenericCameraPlaying();
    ICEGroup* GetCurrentGroup(); ICETrack* GetCurrentTrack(); ICETrack* GetPlaybackTrack();
    ICEShakeTrack* GetShakeTrack(unsigned int); char* GetShakeTypeName(unsigned int);
    unsigned int GetRelativeShakeType(unsigned int,int); float GetTrackLengthByName(char*);
    void ChooseReplayCamera(); bool ChooseCameraPlaybackTrack();
    int GetNumSceneCameraTrack(unsigned int); int GetCameraIndex(float,ICETrack*);
    void SetSmoothExit(bool); bool IsSmoothExit();
    int ChooseGoodSceneCameraTrackIndex(unsigned int,const ICE::Matrix4*);
    void SetUseRealTime(bool); float IsUsingRealTime(); float GetTimerSeconds();
private:
    float GetParameter(int,ICETrack*); float GetIntervalSize(int); float GetIntervalSize(ICEData*,ICETrack*);
    ICEData* GetNeighbour(ICEData*,int,ICETrack*); ICETrack* ChooseGenericCamera();
    ICEGroup* GetNisCameraGroup(unsigned int); ICEGroup* GetFmvCameraGroup(unsigned int);
    ICEGroup* GetReplayCameraGroup(unsigned int); ICEGroup* GetGenericCameraGroup(unsigned int);
    ICEGroup* AddCameraGroup(ICEContext,unsigned int); ICEGroup* GetCameraGroup(ICEContext,unsigned int);
    int GetNumGroupsWithData(ICEContext); int GetNumGroups(); int GetNumTracks();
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
int LoaderICECameras(bChunk*); int UnloaderICECameras(bChunk*);


inline bool ICEManager::IsEditorOn() { return nState>0; }

// Complete native inline store754FB8; original public method and private field.
inline void ICEManager::SetUseRealTime(bool enabled) { bUseRealTime=enabled; }

#include "../../../bware/inc/bware.hpp"
// PC-only global identity shared by this boundary and ENISMotionBlur.
// Original identifier/definition owner remain pending; registered temporary.
extern bool NISMotionBlurEnabled;

// Original header line189; native standalone instance 0046E2D0.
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
