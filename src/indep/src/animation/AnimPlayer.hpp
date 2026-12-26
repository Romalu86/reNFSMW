#pragma once
#include "AnimScene.hpp"
class IVehicle;
class CAnimWorldScene;

class CAnimMarker : public bTNode<CAnimMarker> {
public:
    CAnimMarker(unsigned int name_hash,float markerTime); virtual ~CAnimMarker();
    unsigned int GetNameHash(); float GetTime();
    static unsigned int mMarkerHash_StartCountdown;
private:
    unsigned int mNameHash; float mTime;
};
class CAnimSettings {
public:
    static void SetDebugPrintEnabled(bool enable); static bool IsDebugPrintEnabled();
private:
    static bool mDebugPrintEnabled;
};
enum eAnimCategory { eAnimCategory_None=0,eAnimCategory_Race=1,eAnimCategory_MaxAnimCategory=2 };
class CAnimPlayer {
public:
    CAnimPlayer(); virtual ~CAnimPlayer();
    bool Load(unsigned int anim_id,int camera_track_number,bool DisableZoneSwitching); bool Unload(unsigned int anim_id);
    bool UnloadAll(); bool UnloadCategory(eAnimCategory category_id); bool IsLoaded(unsigned int anim_id);
    int CreateAnimInstance(unsigned int anim_id,int camera_track_number,int anim_candidate_type,int anim_candidate_index); void DeleteAnimInstance(int anim_handle);
    bTList<CAnimScene>* GetInstancedAnimSceneList();
    int CreateAndPlayAnim(unsigned int anim_id,int camera_track_number,int anim_candidate_type,int anim_candidate_index);
    CAnimScene* FindAnimScene(int anim_handle); int FindHandle(eAnimCategory category_id); int GetSceneType(int anim_handle);
    bool SetPropertyEnabled(int anim_handle,eAnimProperty property_id,bool enable); bool IsPropertyEnabled(int anim_handle,eAnimProperty property_id);
    bool AreAnyWithThisPropertyEnabled(eAnimProperty property_id); bool AreAnyControllingCamera();
    bool SetTime(int anim_handle,float duration); bool GetTime(int anim_handle,float& outTime); void UpdateTime(float time_step);
    bool Cue(int anim_handle); bool Play(int anim_handle); bool Stop(int anim_handle,bool delete_instance); bool Pause(int anim_handle); bool UnPause(int anim_handle);
    bool StopAll(bool delete_instances); bool StopCategory(eAnimCategory category_id,bool delete_instances); bool PauseAll(); bool UnPauseAll();
    bool IsCued(int anim_handle); bool IsPlaying(int anim_handle); bool IsStopped(int anim_handle); bool IsPaused(int anim_handle); bool IsFinished(int anim_handle);
    bool AreAllPlaying(); bool AreAllStopped(); bool AreAllPaused();
    void BeginOnlinePause(); void EndOnlinePause(); bool Init(); void Purge();
    void InitWorldAnimScene(); CAnimWorldScene* GetWorldAnimScene();
    void KillWorldAnimScene(bool full_unload,bool quickrace_drag_restart); bool GetWorlAnim(unsigned int name_hash);
private:
    int CreateAnimScene(CAnimSceneData* anim_scene_data,int camera_track_number,int anim_candidate_type,int anim_candidate_index); void DestroyAnimScene(int anim_handle);
    static void StreamCued(); static bool m_audioQueued;
    bTList<CAnimScene> mInstancedAnimSceneList;
    CAnimWorldScene* mWorldAnimScene;
};
struct CarAnimationState {
    CarAnimationState(); CAnimCtrl* AnimCtrl; IVehicle* mIVehicle;
    int HaveLastCarPosition,CarIndex;
};
extern CAnimPlayer TheAnimPlayer;
extern CarAnimationState gCarAnimationStates[16];

inline CAnimWorldScene* CAnimPlayer::GetWorldAnimScene()
{
    return mWorldAnimScene;
}
