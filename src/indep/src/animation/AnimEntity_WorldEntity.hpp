#pragma once
#include "AnimEntity.hpp"
#include "AnimWorldTypes.hpp"
#include "WorldAnimCtrl.hpp"
class CWorldAnimEntityTree;
class CWorldAnimEntity : public IAnimEntity {
public:
    static void* operator new(std::size_t,const char*);
    static void operator delete(void*);
    static void operator delete(void* memory, const char*) noexcept { operator delete(memory); }
    static void EndianSwapEntityData(void*,int);
    CWorldAnimEntity();
    virtual ~CWorldAnimEntity();
    virtual bool Init(void*,SpaceNode*);
    virtual void Purge();
    virtual unsigned int GetTypeID() { return mTypeID; }
    virtual unsigned int GetInstanceNameHash() { return mThisInstanceNameHash; }
    virtual SpaceNode* GetSpaceNode() { return mSpaceNode; }
    virtual void SetTime(float);
    virtual void UpdateTimeStep(float);
    virtual WorldModel* GetWorldModel() { return mWorldModel; }
    CWorldAnimCtrl* GetAnimCtrl() { return mAnimCtrl; }
    unsigned int GetParentInstanceNameHash();
    CWorldAnimEntityTree* GetAnimTree();
    void Play();
    void Pause();
    void Stop();
    bool IsPlaying();
    void SetCurrentEvalTime(float,bool);
    float GetCurrentEvalTime(bool);
    float GetNumSecondsUntilThisFrame(float);
    float GetNumSecondsBetweenFrames(float,float);
private:
    friend class CAnimWorldScene;
    unsigned int mTypeID,mThisInstanceNameHash;
    SpaceNode* mSpaceNode;
    WorldModel* mWorldModel;
    CWorldAnimCtrl* mAnimCtrl;
    WorldAnimEntityInfo* mEntityInfo;
    unsigned int mParentInstanceNameHash;
    CWorldAnimEntityTree* mAnimTree;
};
class CWorldAnimEntityTree : public bTNode<CWorldAnimEntityTree> {
public:
    static void* operator new(std::size_t,const char*);
    static void operator delete(void*);
    static void operator delete(void* memory, const char*) noexcept { operator delete(memory); }
    CWorldAnimEntityTree();
    virtual ~CWorldAnimEntityTree();
    CWorldAnimEntity* GetEntityByNameHash(unsigned int);
    void SetTime(float);
    void Pause();
    void Play();
    void Stop();
    float GetAnimLengthInSeconds();
    unsigned int tree_name_hash;
    CWorldAnimEntity* root_entity;
    bPList<CWorldAnimEntity> instantiated_world_anim_entities;
    unsigned int start_trigger_hash,stop_trigger_hash;
    WorldAnimInstance* mInstanceData;
    eControlScenarioType mControlScenarioType;
};
class WorldAnimEntityTreeInfo : public bTNode<WorldAnimEntityTreeInfo> {
public:
    static void* operator new(std::size_t,const char*);
    static void operator delete(void*);
    WorldAnimEntityTreeInfo(unsigned int,bPList<WorldAnimEntityInfo>&,WorldAnimNamedRange*);
    virtual ~WorldAnimEntityTreeInfo();
private:
    WorldAnimEntityTreeInfo();
    friend class WorldAnimInstanceDirectory;
    friend class CAnimWorldScene;
    unsigned int tree_name_hash;
    bPList<WorldAnimEntityInfo> loaded_world_anim_entity_chunks;
    WorldAnimNamedRange named_ranges[4];
};
struct WorldAnimEntityTreeMarker {
    unsigned int anim_tree_name_hash,pad0,pad1,pad2;
    WorldAnimNamedRange named_ranges[4];
};

int GetMaxWorldAnimEntities();
int GetMaxNumWorldAnimEntityTrees();
int GetMaxNumWorldAnimEntityTreeInfos();
unsigned int GetAnimChannelHash(unsigned int,unsigned int);
extern bPList<WorldAnimEntityInfo> temp_loaded_world_anim_entity_chunks;
