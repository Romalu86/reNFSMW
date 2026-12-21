#pragma once
#include "AnimEntity.hpp"
#include "../../bware/inc/bMath.hpp"
struct PropAnimEntityInfo {
    unsigned int mTypeID,mThisInstanceNameHash,mParentInstanceNameHash,mPlayFlags;
    bMatrix4 mLocalMatrix;
    unsigned int mLODNameHash[4];
};
class CPropAnimEntity : public IAnimEntity {
public:
    CPropAnimEntity()
    {
        mTypeID=0; mThisInstanceNameHash=0; mSpaceNode=0; mWorldModel=0; mKeepOnGround=true;
    }
    virtual ~CPropAnimEntity();
    static void EndianSwapEntityData(void*,int);
    virtual bool Init(void*,SpaceNode*);
    virtual void Purge();
    virtual unsigned int GetTypeID() { return mTypeID; }
    virtual unsigned int GetInstanceNameHash() { return mThisInstanceNameHash; }
    virtual SpaceNode* GetSpaceNode() { return mSpaceNode; }
    virtual WorldModel* GetWorldModel() { return mWorldModel; }
    virtual void SetTime(float);
    virtual void UpdateTimeStep(float);
private:
    unsigned int mTypeID,mThisInstanceNameHash;
    SpaceNode* mSpaceNode;
    WorldModel* mWorldModel;
    bool mKeepOnGround;
};
