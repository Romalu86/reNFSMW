#include "../Identifiers/AnimationFlags.hpp"
#include "AnimPlayer.hpp"
#include "WorldAnimInstanceDirectory.hpp"
#include "../world/SpaceNode.hpp"
#include "../../bware/inc/bware.hpp"
extern int AnimCfg_DisableWorldAnimations;
#include "AnimEntity_WorldEntity.hpp"
#include "AnimScene.hpp"
class ReplaySnapshot;
class CAnimWorldScene : public bTNode<CAnimWorldScene> {
public:
    CAnimWorldScene(); virtual ~CAnimWorldScene();
    void ClearAllAnimations(); CWorldAnimEntityTree* GetAnimTree(int instance_id);
    CWorldAnimEntityTree* GetAnimTreeFromHash(unsigned int instanceHash); void UpdateTime(float time_step);
    bMatrix4* GetAnimLocation(int SceneID); CWorldAnimEntityTree* InstantiateAnimTree(WorldAnimInstance* instance);
    void DoSnapshot(ReplaySnapshot* snapshot);
private:
    AnimHandle mHandle;
    bTList<CWorldAnimEntityTree> mInstancedAnimTreeList;
};

CAnimWorldScene::CAnimWorldScene() : mHandle(0)
{
    mHandle=bStringHash("WorldAnimations");
}

void CAnimWorldScene::ClearAllAnimations()
{
    while(!mInstancedAnimTreeList.IsEmpty()) {
        CWorldAnimEntityTree* tree=mInstancedAnimTreeList.GetTail();
        tree->Remove();
        delete tree;
    }
}

CWorldAnimEntityTree* CAnimWorldScene::GetAnimTree(int instance_id)
{
    for(CWorldAnimEntityTree* tree=mInstancedAnimTreeList.GetHead();tree!=mInstancedAnimTreeList.EndOfList();tree=tree->GetNext())
        if(tree->mInstanceData->unique_instance_id==static_cast<unsigned int>(instance_id)) return tree;
    return 0;
}

CWorldAnimEntityTree* CAnimWorldScene::GetAnimTreeFromHash(unsigned int instanceHash)
{
    for(CWorldAnimEntityTree* tree=mInstancedAnimTreeList.GetHead();tree!=mInstancedAnimTreeList.EndOfList();tree=tree->GetNext())
        if(tree->tree_name_hash==instanceHash) return tree;
    return 0;
}

CAnimWorldScene::~CAnimWorldScene()
{
    ClearAllAnimations();
}

void CAnimWorldScene::UpdateTime(float time_step)
{
    if(AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for(CWorldAnimEntityTree* tree=mInstancedAnimTreeList.GetHead();tree!=mInstancedAnimTreeList.EndOfList();tree=tree->GetNext())
        for(bPNode* node=tree->instantiated_world_anim_entities.GetHead();node!=tree->instantiated_world_anim_entities.EndOfList();node=node->GetNext())
            static_cast<CWorldAnimEntity*>(node->GetObject())->UpdateTimeStep(time_step);
}

bMatrix4* CAnimWorldScene::GetAnimLocation(int SceneID)
{
    for(CWorldAnimEntityTree* tree=mInstancedAnimTreeList.GetHead();tree!=mInstancedAnimTreeList.EndOfList();tree=tree->GetNext()) {
        for(bPNode* node=tree->instantiated_world_anim_entities.GetHead();node!=tree->instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
            CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
            if(entity->GetInstanceNameHash()==static_cast<unsigned int>(SceneID)) return entity->GetSpaceNode()->GetLocalMatrix();
        }
    }
    return 0;
}

void ControlWorldAnim(unsigned int fAnimTreeNameHash,float fTimeSet,bool fAnimPause,bool fAnimHide)
{
    CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
    if(!world) return;
    CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(fAnimTreeNameHash);
    if(!tree) return;
    if(fTimeSet>=0.0f) tree->SetTime(fTimeSet);
    if(fAnimHide) tree->Stop();
    else if(fAnimPause) tree->Pause();
    else tree->Play();
}

void ResetWorldAnimations()
{
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_01");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_02");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_03");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_04");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
}

void CloseAllGarageDoors()
{
    {
        const unsigned int hash=bStringHash("EN_Chopshop_30");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_13");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_20");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_14");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_40");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_50");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_45");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_90");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_11");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_60");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_70");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_35");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_80");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_12");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_Chopshop_55");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Pause(); }
        }
    }
}

void StartWorldAnimations()
{
    if(DisableWorldAnimations || AnimCfg_DisableWorldAnimations) return;
    TheWorldAnimInstanceDirectory.Init();
    if(!TheAnimPlayer.GetWorldAnimScene()) TheAnimPlayer.InitWorldAnimScene();
    CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
    if(!world) return;
    bPList<WorldAnimInstance>& instances=TheWorldAnimInstanceDirectory.GetInstanceList();
    for(bPNode* node=instances.GetHead();node!=instances.EndOfList();node=node->GetNext())
        world->InstantiateAnimTree(static_cast<WorldAnimInstance*>(node->GetObject()));
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_01");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Stop(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_02");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Stop(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_03");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Stop(); }
        }
    }
    {
        const unsigned int hash=bStringHash("EN_TollBoothArm_04");
        CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
        if(world) {
            CWorldAnimEntityTree* tree=world->GetAnimTreeFromHash(hash);
            if(tree) { tree->SetTime(0.0f); tree->Stop(); }
        }
    }
}

#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;

extern unsigned int bDefaultSeed;
#pragma optimize("s", on)
#pragma inline_depth(1)
CWorldAnimEntityTree* CAnimWorldScene::InstantiateAnimTree(WorldAnimInstance* instance)
{
    if(AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    const unsigned int probability=instance->track_num;
    if(probability) {
        const int value=static_cast<int>(bDefaultSeed)%100;
        const int firstMinimum=(probability>>8)&255,firstMaximum=probability&255;
        const int secondMinimum=(probability>>24)&255,secondMaximum=(probability>>16)&255;
        if(!(value>=firstMinimum && value<=firstMaximum) && !(value>=secondMinimum && value<=secondMaximum)) return 0;
    }
    WorldAnimEntityTreeInfo* info=TheWorldAnimInstanceDirectory.GetAnimTreeInfo(instance->anim_tree_name_hash);
    if(!info) return 0;
    CWorldAnimEntityTree* tree=new ("CWorldAnimEntityTree") CWorldAnimEntityTree;
    tree->tree_name_hash=info->tree_name_hash;tree->mInstanceData=instance;tree->mControlScenarioType=eCST_ERROR;
    const int count=info->loaded_world_anim_entity_chunks.CountElements();
    CWorldAnimEntity** entities=new CWorldAnimEntity*[count]();
    if(instance->play_flags&WAC_START_FLAG_RANDOM_START_FRAME) bRandom(1.0f);
    if(instance->play_flags&WAC_START_FLAG_RANDOM_DELAY) bRandom(1.0f);
    CWorldAnimEntity* rootEntity=0;int index=0;
    for(bPNode* node=info->loaded_world_anim_entity_chunks.GetHead();node!=info->loaded_world_anim_entity_chunks.EndOfList();node=node->GetNext(),++index) {
        WorldAnimEntityInfo* entityInfo=static_cast<WorldAnimEntityInfo*>(node->GetObject());
        SpaceNode* parent=entityInfo->mParentIndex==-1?0:entities[entityInfo->mParentIndex]->GetSpaceNode();
        CWorldAnimEntity* entity=new ("CWorldAnimEntity") CWorldAnimEntity;
        entities[index]=entity;entity->mAnimTree=tree;
        __declspec(align(16)) WorldAnimEntityInfo local=*entityInfo;
        if(instance->named_range_hash) instance->play_flags|=WAC_PLAY_FLAG_RANGE;
        local.mLODB=instance->lodb_hash;local.mLODZ=instance->lodz_hash;local.instance_data=instance;
        tree->start_trigger_hash=instance->start_trigger_hash;tree->stop_trigger_hash=instance->stop_trigger_hash;
        if(instance->start_trigger_hash) tree->mControlScenarioType=eCST_TriggerZone;
        else if(instance->track_dir) tree->mControlScenarioType=eCST_FwdRevTrack;
        entity->Init(&local,parent);
        if(entityInfo->mThisInstanceNameHash==info->tree_name_hash) {
            rootEntity=entity;entity->GetSpaceNode()->SetLocalMatrix(&instance->instance_matrix);
        }
        tree->instantiated_world_anim_entities.AddTail(entity);
        if(!instance->start_trigger_hash && !instance->track_dir && entity->mAnimCtrl) entity->mAnimCtrl->PlayState=CWorldAnimCtrl::eACPS_PLAYING;
    }
    tree->root_entity=rootEntity;mInstancedAnimTreeList.AddTail(tree);delete[] entities;
    return tree;
}
#pragma inline_depth()
#pragma optimize("", on)
