#pragma once
#include "AnimScene.hpp"
class IVehicle;
class CAnimWorldScene;
// Original named declarations; full historical list/base ABI remains open.
class CAnimMarker : public bTNode<CAnimMarker> {
public:
    CAnimMarker(unsigned int,float); virtual ~CAnimMarker();
    unsigned int GetNameHash(); float GetTime();
    static unsigned int mMarkerHash_StartCountdown;
private:
    unsigned int mNameHash; float mTime;
};
class CAnimSettings {
public:
    static void SetDebugPrintEnabled(bool); static bool IsDebugPrintEnabled();
private:
    static bool mDebugPrintEnabled;
};
enum eAnimCategory { eAnimCategory_None=0,eAnimCategory_Race=1,eAnimCategory_MaxAnimCategory=2 };
class CAnimPlayer {
public:
    CAnimPlayer(); virtual ~CAnimPlayer();
    bool Load(unsigned int,int,bool); bool Unload(unsigned int);
    bool UnloadAll(); bool UnloadCategory(eAnimCategory); bool IsLoaded(unsigned int);
    int CreateAnimInstance(unsigned int,int,int,int); void DeleteAnimInstance(int);
    bTList<CAnimScene>* GetInstancedAnimSceneList();
    int CreateAndPlayAnim(unsigned int,int,int,int);
    CAnimScene* FindAnimScene(int); int FindHandle(eAnimCategory); int GetSceneType(int);
    bool SetPropertyEnabled(int,eAnimProperty,bool); bool IsPropertyEnabled(int,eAnimProperty);
    bool AreAnyWithThisPropertyEnabled(eAnimProperty); bool AreAnyControllingCamera();
    bool SetTime(int,float); bool GetTime(int,float&); void UpdateTime(float);
    bool Cue(int); bool Play(int); bool Stop(int,bool); bool Pause(int); bool UnPause(int);
    bool StopAll(bool); bool StopCategory(eAnimCategory,bool); bool PauseAll(); bool UnPauseAll();
    bool IsCued(int); bool IsPlaying(int); bool IsStopped(int); bool IsPaused(int); bool IsFinished(int);
    bool AreAllPlaying(); bool AreAllStopped(); bool AreAllPaused();
    void BeginOnlinePause(); void EndOnlinePause(); bool Init(); void Purge();
    void InitWorldAnimScene(); CAnimWorldScene* GetWorldAnimScene();
    void KillWorldAnimScene(bool,bool); bool GetWorlAnim(unsigned int);
private:
    int CreateAnimScene(CAnimSceneData*,int,int,int); void DestroyAnimScene(int);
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
