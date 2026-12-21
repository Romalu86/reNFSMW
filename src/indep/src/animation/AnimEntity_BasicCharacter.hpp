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
// Original fields; PC packs the three bools at18/19/1A, versus PS2 bool32.
class CBasicCharacterAnimEntity : public IAnimEntity {
    friend struct AnimationSceneRuntime::Bindings;
public:
    CBasicCharacterAnimEntity()
        : mTypeID(0),mThisInstanceNameHash(0),mSpaceNode(0),mWorldModel(0),mAnimCtrl(0),
          mKeepOnGround(true),mHavePreviousElevation(false),mDrawShadow(true),mBoneMapType(-1)
    {
    }
    virtual ~CBasicCharacterAnimEntity();
    static void EndianSwapEntityData(void*,int);
    virtual bool Init(void*,SpaceNode*);
    virtual void Purge();
    virtual unsigned int GetTypeID() { return mTypeID; }
    virtual unsigned int GetInstanceNameHash() { return mThisInstanceNameHash; }
    virtual SpaceNode* GetSpaceNode() { return mSpaceNode; }
    virtual WorldModel* GetWorldModel() { return mWorldModel; }
    CAnimCtrl* GetAnimCtrl();
    void Play();
    void Stop();
    bool IsPlaying();
    virtual void SetTime(float);
    virtual void UpdateTimeStep(float);
    virtual void RenderEffects(eView*,int);
    void SetCurrentEvalTime(float,bool);
    float GetCurrentEvalTime(bool);
    float GetNumSecondsUntilThisFrame(float);
    float GetNumSecondsBetweenFrames(float,float);
    void FindWorldBonePosition(int,bVector3*);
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
