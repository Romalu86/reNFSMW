#pragma once
#include "AnimEntity.hpp"
#include "AnimWorldTypes.hpp"
#include "WorldAnimCtrl.hpp"
class CWorldAnimEntityTree;
class CWorldAnimEntity : public IAnimEntity {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* ptr);
    static void operator delete(void* memory, const char* allocationName) noexcept { operator delete(memory); }
    static void EndianSwapEntityData(void* data,int size);
    CWorldAnimEntity();
    virtual ~CWorldAnimEntity();
    virtual bool Init(void* init_data,SpaceNode* parent_space_node);
    virtual void Purge();
    virtual unsigned int GetTypeID() { return mTypeID; }
    virtual unsigned int GetInstanceNameHash() { return mThisInstanceNameHash; }
    virtual SpaceNode* GetSpaceNode() { return mSpaceNode; }
    virtual void SetTime(float timeValue);
    virtual void UpdateTimeStep(float time_step);
    virtual WorldModel* GetWorldModel() { return mWorldModel; }
    CWorldAnimCtrl* GetAnimCtrl() { return mAnimCtrl; }
    unsigned int GetParentInstanceNameHash();
    CWorldAnimEntityTree* GetAnimTree();
    void Play();
    void Pause();
    void Stop();
    bool IsPlaying();
    void SetCurrentEvalTime(float timeValue,bool in_seconds);
    float GetCurrentEvalTime(bool in_seconds);
    float GetNumSecondsUntilThisFrame(float frame_number);
    float GetNumSecondsBetweenFrames(float start_frame,float end_frame);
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
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* ptr);
    static void operator delete(void* memory, const char* allocationName) noexcept { operator delete(memory); }
    CWorldAnimEntityTree();
    virtual ~CWorldAnimEntityTree();
    CWorldAnimEntity* GetEntityByNameHash(unsigned int namehash);
    void SetTime(float timeValue);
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
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* ptr);
    WorldAnimEntityTreeInfo(unsigned int treenamehash,bPList<WorldAnimEntityInfo>& temporary,WorldAnimNamedRange* ranges);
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
unsigned int GetAnimChannelHash(unsigned int anim_hash,unsigned int dof);
extern bPList<WorldAnimEntityInfo> temp_loaded_world_anim_entity_chunks;
