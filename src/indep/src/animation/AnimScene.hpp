#pragma once
namespace AnimationSceneRuntime { struct Bindings; }
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"

class ICEScene {
public:
    virtual unsigned int GetSceneHash()=0;
    virtual int GetCameraTrackNumber()=0;
    virtual bool IsControllingCamera()=0;
    virtual bool IsCameraFixingElevation()=0;
    virtual void SetTime(float timeValue)=0;
    virtual bool Pause()=0;
    virtual bool UnPause()=0;
    virtual bool IsPlaying()=0;
    virtual float GetTimeStart()=0;
    virtual float GetTimeTotalLength()=0;
    virtual float GetTimeElapsed()=0;
    virtual const bMatrix4& GetSceneRotationMatrix()=0;
    virtual const bMatrix4& GetSceneTransformMatrix()=0;
};
#include "AnimEntity.hpp"
#include "AnimCtrl.hpp"
#include "../../bware/inc/bChunk.hpp"
enum eAnimProperty { eAnimProp_ControlRaceCountdown=0,eAnimProp_ControlRaceCars=1,eAnimProp_UnBindRaceCars=2,eAnimProp_MaxAnimProperty=3 };
typedef int AnimHandle;
class NisScene {
public:
    static const int MaxSceneNameLength;
    unsigned int mSceneNameHash;
    char mSceneName[16];
    char* Description;
    int SceneType,HaveLayout,HaveCarAnimation,NumberOfCars,StartFrame,VanishFrame;
    char SeeulatorOverlayName[16];
};
class CAnimEntityData : public bTNode<CAnimEntityData> {
public:
    CAnimEntityData(unsigned int type,void* data,int size) : mType(type),mData(data),mSize(size) {}
    ~CAnimEntityData();
    int GetType() { return mType; }
    void* GetData() { return mData; }
    int GetSize();
private:
    int mType;
    void* mData;
    int mSize;
};
class CAnimSceneData : public bTNode<CAnimSceneData> {
public:
    static CAnimSceneData* FindAnimSceneData(unsigned int anim_id);
    CAnimSceneData(bChunk* chunk);
    virtual ~CAnimSceneData();
    void EndianSwapHeaderData();
    void InitHeaderData(void* data,int size);
    void AddEntityData(void* data,int size);
    void RemoveAllEntityData();
    bChunk* GetChunk() { return mChunk; }
    unsigned int GetAnimID() { return mNisScene->mSceneNameHash; }
    NisScene* GetSceneInfo() { return mNisScene; }
    bTList<CAnimEntityData>* GetAnimEntityDataList() { return &mAnimEntityDataList; }
private:
    bChunk* mChunk;
    NisScene* mNisScene;
    bTList<CAnimEntityData> mAnimEntityDataList;
};
CAnimSceneData* CreateAnimSceneData(bChunk* nested_chunk,bChunk* sub_chunk);
int LoaderAnimSceneData(bChunk* chunk);
int UnloaderAnimSceneData(bChunk* chunk);
class CAnimProperty : public bTNode<CAnimProperty> {
    friend class CAnimScene;
    friend class CAnimPlayer;
public:
    CAnimProperty(eAnimProperty type,bool enabled);
    virtual ~CAnimProperty();
    eAnimProperty GetType();
    void SetEnabled(bool enabled);
    bool IsEnabled();
private:
    eAnimProperty mType;
    int mEnabled;
};

class CAnimScene : public ICEScene, public bTNode<CAnimScene> {
    friend struct AnimationSceneRuntime::Bindings;
public:
    enum ePlayStatus { Stopped=0,Paused=1,Playing=2,MaxPlayStatus=3 };
    CAnimScene(CAnimSceneData* anim_scene_data,int camera_track_number,int anim_candidate_type,int anim_candidate_index);
    virtual ~CAnimScene();
    bool Init();
    bool Purge();
    AnimHandle GetHandle();
    unsigned int GetAnimID();
    int GetSceneType();
    void GetSceneName(char* ret_name);
    const char* GetAnimDescription();
    bool SetPropertyEnabled(eAnimProperty property_id,bool enable);
    bool IsPropertyEnabled(eAnimProperty property_id);
    bool IsBoundToGame();
    bool BindToGame();
    bool UnBindToGame();
    void ResetTime();
    void GetTime(float& timeValue);
    void UpdateTime(float time_step);
    void JumpToEnd();
    void RenderEffects(eView* view,int is_reflection);
    bool Cue();
    bool Play();
    bool Stop();
    bool IsCued();
    bool IsStopped();
    bool IsPaused();
    bool GetTimeMarker(unsigned int markerHash,float& outTime);
    IAnimEntity* GetAnimEntityWithModelName(const char* name);
    void AnimatedCars_Update(float time_step);
    bool IsPastThisTime(float timeValue);
    bool IsFinished() { float elapsed=GetTimeElapsed(); float length=GetTimeTotalLength(); return elapsed>length; }
    void SetCameraControl(bool enable) { mControllingCamera=enable; }
    bPList<IAnimEntity>* GetAnimEntityList();
    void SetSceneRotationMatrix(bMatrix4& scene_rotation_matrix);
    void SetSceneTranslationMatrix(bMatrix4& scene_translation_matrix);
    void SetSceneTransformMatrix(bMatrix4& scene_transform_matrix);
    const bMatrix4& GetSceneTranslationMatrix();
    virtual unsigned int GetSceneHash();
    virtual int GetCameraTrackNumber();
    virtual void SetTime(float timeValue);
    virtual bool Pause();
    virtual bool UnPause();
    virtual bool IsPlaying();
    virtual float GetTimeElapsed() { return mTimeElapsed; }
    virtual float GetTimeStart() { return mTimeStart; }
    virtual float GetTimeTotalLength() { return mTimeTotalLength; }
    virtual bool IsControllingCamera() { return mControllingCamera; }
    virtual bool IsCameraFixingElevation() { return true; }
    virtual const bMatrix4& GetSceneRotationMatrix() { return mSceneRotationMatrix; }
    virtual const bMatrix4& GetSceneTransformMatrix() { return mSceneTransformMatrix; }
private:

    friend class CAnimPlayer;
    static int mHandleCounter;
    int GenerateHandle();
    void ChangePlayStatus(ePlayStatus new_status);
    void AddProperty(eAnimProperty property_id,bool enabled);
    void RemoveProperties();
    CAnimProperty* FindProperty(eAnimProperty property_id);
    void ForceCarToAnimCarPosition(class Car* car,int car_num);
    void ForcePlayerToAnimCarPosition(int player_num,int car_num);
    void ClearCarAnimStates();
    void InitCarAnimStatesFromStartingPositions();
    void InitCarAnimStatesFromNIS();
    int FindCurrentWorldCarIndex(class Car* car);
    void SetCarAnimationPositions();
    void CreateCarAnimationControllers();
    void ClearCarAnimationControllers();
    void AnimatedCars_SetMainAndWheels(int current_car,CAnimCtrl* main_anim_ctrl,float time_step);
    void AnimatedCars_ResetToBeginning();
    void AnimatedCars_ClearLastPose();
    void AnimatedCars_SetTime(float timeValue);
    void AnimatedCars_Bind();
    void AnimatedCars_UnBind();
    void CreateAnimEntities();
    void ClearAnimEntities();
    AnimHandle mHandle;
    CAnimSceneData* mAnimSceneData;
    bPList<IAnimEntity> mInstancedAnimEntityList;
    ePlayStatus mPlayStatus;
    float mTimeElapsed,mTimeDelta,mTimeStart,mTimeTotalLength;
    bTList<CAnimProperty> mAnimPropertyList;
    bool mIsBoundToGame;
    int mCameraTrackNumber;
    bool mControllingCamera;
    __declspec(align(16)) bMatrix4 mSceneRotationMatrix;
    bMatrix4 mSceneTranslationMatrix,mSceneTransformMatrix;
    SpaceNode* mSpaceNode;
    int mAnimCandidateType,mAnimCandidateIndex;
};

class CAnimMomentScene : public ICEScene {
public:
    CAnimMomentScene(unsigned int hash,int camera,bMatrix4& rotation,bMatrix4& transform);
    virtual ~CAnimMomentScene();
    virtual unsigned int GetSceneHash();
    virtual int GetCameraTrackNumber();
    virtual bool IsControllingCamera();
    virtual bool IsCameraFixingElevation();
    virtual void SetTime(float timeValue);
    virtual bool Pause();
    virtual bool UnPause();
    virtual bool IsPlaying();
    void Update(float step);
    bool IsFinished();
    virtual float GetTimeStart();
    virtual float GetTimeTotalLength();
    virtual float GetTimeElapsed();
    virtual const bMatrix4& GetSceneRotationMatrix();
    virtual const bMatrix4& GetSceneTransformMatrix();
    unsigned int mSceneHash;
    int mCamera_track_number;
    float mTimeElapsed;
    float mTotalTime;
    __declspec(align(16)) bMatrix4 mSceneRotationMatrix;
    bMatrix4 mSceneTransformMatrix;
};
