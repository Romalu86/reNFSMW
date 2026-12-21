#pragma once
namespace AnimationSceneRuntime { struct Bindings; }
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bList.hpp"
// Exact original ICEScene declarations. Dedicated header placement remains
// pending because ICEAnimScene.hpp is absent from the debug source tree.
class ICEScene {
public:
    virtual unsigned int GetSceneHash()=0;
    virtual int GetCameraTrackNumber()=0;
    virtual bool IsControllingCamera()=0;
    virtual bool IsCameraFixingElevation()=0;
    virtual void SetTime(float)=0;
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
    static CAnimSceneData* FindAnimSceneData(unsigned int);
    CAnimSceneData(bChunk*);
    virtual ~CAnimSceneData();
    void EndianSwapHeaderData();
    void InitHeaderData(void*,int);
    void AddEntityData(void*,int);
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
CAnimSceneData* CreateAnimSceneData(bChunk*,bChunk*);
int LoaderAnimSceneData(bChunk*);
int UnloaderAnimSceneData(bChunk*);
class CAnimProperty : public bTNode<CAnimProperty> {
    friend class CAnimScene;
    friend class CAnimPlayer;
public:
    CAnimProperty(eAnimProperty,bool);
    virtual ~CAnimProperty();
    eAnimProperty GetType();
    void SetEnabled(bool);
    bool IsEnabled();
private:
    eAnimProperty mType;
    int mEnabled;
};
// Original two bases and all named fields. PC primary-vptr/node layout and
// matrices at50/90/D0 are recorded; modern compiler byte equality is pending.
class CAnimScene : public ICEScene, public bTNode<CAnimScene> {
    friend struct AnimationSceneRuntime::Bindings;
public:
    enum ePlayStatus { Stopped=0,Paused=1,Playing=2,MaxPlayStatus=3 };
    CAnimScene(CAnimSceneData*,int,int,int);
    virtual ~CAnimScene();
    bool Init();
    bool Purge();
    AnimHandle GetHandle();
    unsigned int GetAnimID();
    int GetSceneType();
    void GetSceneName(char*);
    const char* GetAnimDescription();
    bool SetPropertyEnabled(eAnimProperty,bool);
    bool IsPropertyEnabled(eAnimProperty);
    bool IsBoundToGame();
    bool BindToGame();
    bool UnBindToGame();
    void ResetTime();
    void GetTime(float&);
    void UpdateTime(float);
    void JumpToEnd();
    void RenderEffects(eView*,int);
    bool Cue();
    bool Play();
    bool Stop();
    bool IsCued();
    bool IsStopped();
    bool IsPaused();
    bool GetTimeMarker(unsigned int,float&);
    IAnimEntity* GetAnimEntityWithModelName(const char*);
    void AnimatedCars_Update(float);
    bool IsPastThisTime(float);
    bool IsFinished() { float elapsed=GetTimeElapsed(); float length=GetTimeTotalLength(); return elapsed>length; }
    void SetCameraControl(bool enable) { mControllingCamera=enable; }
    bPList<IAnimEntity>* GetAnimEntityList();
    void SetSceneRotationMatrix(bMatrix4&);
    void SetSceneTranslationMatrix(bMatrix4&);
    void SetSceneTransformMatrix(bMatrix4&);
    const bMatrix4& GetSceneTranslationMatrix();
    virtual unsigned int GetSceneHash();
    virtual int GetCameraTrackNumber();
    virtual void SetTime(float);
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
    // Host access for the complete original player cleanup sequence.
    friend class CAnimPlayer;
    static int mHandleCounter;
    int GenerateHandle();
    void ChangePlayStatus(ePlayStatus);
    void AddProperty(eAnimProperty,bool);
    void RemoveProperties();
    CAnimProperty* FindProperty(eAnimProperty);
    void ForceCarToAnimCarPosition(class Car*,int);
    void ForcePlayerToAnimCarPosition(int,int);
    void ClearCarAnimStates();
    void InitCarAnimStatesFromStartingPositions();
    void InitCarAnimStatesFromNIS();
    int FindCurrentWorldCarIndex(class Car*);
    void SetCarAnimationPositions();
    void CreateCarAnimationControllers();
    void ClearCarAnimationControllers();
    void AnimatedCars_SetMainAndWheels(int,CAnimCtrl*,float);
    void AnimatedCars_ResetToBeginning();
    void AnimatedCars_ClearLastPose();
    void AnimatedCars_SetTime(float);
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
// Original matrices at20/60 and native allocationA0 require the first matrix
// to retain its16-byte member alignment. The shared bMatrix4 type is unchanged.
class CAnimMomentScene : public ICEScene {
public:
    CAnimMomentScene(unsigned int,int,bMatrix4&,bMatrix4&);
    virtual ~CAnimMomentScene();
    virtual unsigned int GetSceneHash();
    virtual int GetCameraTrackNumber();
    virtual bool IsControllingCamera();
    virtual bool IsCameraFixingElevation();
    virtual void SetTime(float);
    virtual bool Pause();
    virtual bool UnPause();
    virtual bool IsPlaying();
    void Update(float);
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

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(CAnimMomentScene)==0xA0,"Native moment scene extent");
static_assert(__alignof(CAnimMomentScene)==16,"Native moment scene alignment");
#endif
