#pragma once
namespace AnimationSceneRuntime { struct Bindings; }
#include "AnimEntity.hpp"
#include "AnimCtrl.hpp"
#include "../ecstasy/Ecstasy.hpp"
struct BasicCharacterAnimEntityInfo {
    unsigned int mTypeID,mThisInstanceNameHash,mParentInstanceNameHash,mPlayFlags;
    bMatrix4 mLocalMatrix;
    unsigned int mLODNameHash[4];
    unsigned int mTransAnimNameHash,mQuatsAnimNameHash,mScaleAnimNameHash,mSkelAnimNameHash,mSkelNameHash;
    float mPlaySpeed,mPlayDelay;
    unsigned int mWorldObjectTypeNameHash,mLoopRangeStart,mLoopRangeEnd,mPad1,mPad2;
};

class CBasicCharacterAnimEntity : public IAnimEntity {
    friend struct AnimationSceneRuntime::Bindings;
public:
    CBasicCharacterAnimEntity()
        : mTypeID(0),mThisInstanceNameHash(0),mSpaceNode(0),mWorldModel(0),mAnimCtrl(0),
          mKeepOnGround(true),mHavePreviousElevation(false),mDrawShadow(true),mBoneMapType(-1)
    {
    }
    virtual ~CBasicCharacterAnimEntity();
    static void EndianSwapEntityData(void* data,int size);
    virtual bool Init(void* init_data,SpaceNode* parent_space_node);
    virtual void Purge();
    virtual unsigned int GetTypeID() { return mTypeID; }
    virtual unsigned int GetInstanceNameHash() { return mThisInstanceNameHash; }
    virtual SpaceNode* GetSpaceNode() { return mSpaceNode; }
    virtual WorldModel* GetWorldModel() { return mWorldModel; }
    CAnimCtrl* GetAnimCtrl();
    void Play();
    void Stop();
    bool IsPlaying();
    virtual void SetTime(float timeValue);
    virtual void UpdateTimeStep(float time_step);
    virtual void RenderEffects(eView* view,int is_reflection);
    void SetCurrentEvalTime(float timeValue,bool in_seconds);
    float GetCurrentEvalTime(bool in_seconds);
    float GetNumSecondsUntilThisFrame(float frame_number);
    float GetNumSecondsBetweenFrames(float start_frame,float end_frame);
    void FindWorldBonePosition(int bone,bVector3* position);
private:
    unsigned int mTypeID,mThisInstanceNameHash;
    SpaceNode* mSpaceNode;
    WorldModel* mWorldModel;
    CAnimCtrl* mAnimCtrl;
    bool mKeepOnGround,mHavePreviousElevation,mDrawShadow;
    float mPreviousElevation;
    int mBoneMapType;
    eReplacementTextureTable mReplacementTextureTable;
};
void InitCharacterEffects();
void CloseCharacterEffects();
