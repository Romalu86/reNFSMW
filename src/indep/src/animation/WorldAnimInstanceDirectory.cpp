#include "../Identifiers/AnimationValues.hpp"
#include "../Identifiers/Resources.hpp"
#include "WorldAnimInstanceDirectory.hpp"
#include "AnimEntity_WorldEntity.hpp"
#include "ControlScenario.hpp"
#include "../../bware/inc/bChunk.hpp"
extern int AnimCfg_DisableWorldAnimations;
WorldAnimInstanceDirectory TheWorldAnimInstanceDirectory;
static int NumWorldAnimInstanceEntries=0;
static int MaxWorldAnimInstances=0;

int GetMaxSlotPoolSizes_ForInstances() { return MaxWorldAnimInstances; }
void* WorldAnimInstanceEntry::operator new(std::size_t size,const char* allocationName)
{
    ++NumWorldAnimInstanceEntries;
    if (NumWorldAnimInstanceEntries>MaxWorldAnimInstances) MaxWorldAnimInstances=NumWorldAnimInstanceEntries;
    return bOMalloc(TheWorldAnimInstanceDirectory.GetWorldAnimInstanceEntrySlotPool());
}
void WorldAnimInstanceEntry::operator delete(void* ptr)
{
    --NumWorldAnimInstanceEntries;
    bFree(TheWorldAnimInstanceDirectory.GetWorldAnimInstanceEntrySlotPool(),ptr);
}
WorldAnimInstanceEntry::WorldAnimInstanceEntry() { mAnimInstance=0; mInstanceEntryInfo=0; }
WorldAnimEntityTreeInfo* WorldAnimInstanceDirectory::GetAnimTreeInfo(unsigned int anim_tree_name_hash)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if (!mInitialized) Init();
    for (WorldAnimEntityTreeInfo* tree=mLoadedWorldAnimTrees.GetHead();tree!=mLoadedWorldAnimTrees.EndOfList();tree=tree->GetNext())
        if (tree->tree_name_hash==anim_tree_name_hash) return tree;
    return 0;
}
void WorldAnimInstanceDirectory::AddLoadedAnimTreeInfo(WorldAnimEntityTreeInfo* anim_tree_info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mLoadedWorldAnimTrees.AddTail(anim_tree_info);
}
WorldAnimEntityInfo* WorldAnimInstanceDirectory::GetAnimEntityInfo(unsigned int anim_entity_name_hash)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if (!mInitialized) Init();
    for (bPNode* node=mLoadedWorldAnimEntityInfos.GetHead();node!=mLoadedWorldAnimEntityInfos.EndOfList();node=node->GetNext()) {
        WorldAnimEntityInfo* info=static_cast<WorldAnimEntityInfo*>(node->GetObject());
        if (info->mThisInstanceNameHash==anim_entity_name_hash) return info;
    }
    return 0;
}
#pragma inline_depth(0)
void WorldAnimInstanceDirectory::AddLoadedAnimEntityInfo(WorldAnimEntityInfo* anim_entity_info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mLoadedWorldAnimEntityInfos.AddTail(anim_entity_info);
}
#pragma inline_depth()
void WorldAnimInstanceDirectory::RemoveAndDeleteAllAnimTreeInfos()
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    while (!mLoadedWorldAnimTrees.IsEmpty()) {
        WorldAnimEntityTreeInfo* tree=mLoadedWorldAnimTrees.GetTail();
        tree->Remove();
        delete tree;
    }
}
void WorldAnimInstanceDirectory::RemoveAndDeleteAnimTreeInfo(unsigned int hash)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (WorldAnimEntityTreeInfo* tree=mLoadedWorldAnimTrees.GetHead();tree!=mLoadedWorldAnimTrees.EndOfList();tree=tree->GetNext()) {
        if (tree->tree_name_hash==hash) { tree->Remove(); delete tree; break; }
    }
}
void WorldAnimInstanceDirectory::RemoveEntityInfo(WorldAnimEntityInfo* entity_info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (bPNode* node=mLoadedWorldAnimEntityInfos.GetHead();node!=mLoadedWorldAnimEntityInfos.EndOfList();node=node->GetNext()) {
        if (node->GetObject()==entity_info) { mLoadedWorldAnimEntityInfos.Remove(node); return; }
    }
}
#pragma inline_depth(0)
void WorldAnimInstanceDirectory::AddLoadedAnimInstance(WorldAnimInstance* instance)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mLoadedWorldAnimInstance.AddTail(instance);
}
#pragma inline_depth()
void WorldAnimInstanceDirectory::RemoveAnimInstance(WorldAnimInstance* instance)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (bPNode* node=mLoadedWorldAnimInstance.GetHead();node!=mLoadedWorldAnimInstance.EndOfList();node=node->GetNext()) {
        if (node->GetObject()==instance) { mLoadedWorldAnimInstance.Remove(node); return; }
    }
}
int WorldAnimInstanceDirectory::GetNumInstanceEntries()
{
    if (static_cast<const volatile int&>(AnimCfg_DisableWorldAnimations) || DisableWorldAnimations) return -1;
    return GetNumLoadedInstances();
}
int WorldAnimInstanceDirectory::GetNumLoadedInstances()
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return -1;
    return mLoadedWorldAnimInstance.CountElements();
}
void WorldAnimInstanceDirectory::RemoveAndDeleteAllInstanceEntries()
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    while (!mResidentWorldAnimInstanceEntries.IsEmpty()) {
        WorldAnimInstanceEntry* entry=mResidentWorldAnimInstanceEntries.GetTail();
        entry->Remove();
        delete entry;
    }
}
#pragma inline_depth(0)
void WorldAnimInstanceDirectory::AddInstanceEntryFromInfo(WorldAnimInstanceEntryInfo* entry_info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mResidentWorldAnimInstanceEntryInfos.AddTail(entry_info);
    WorldAnimInstanceEntry* entry=new ("WorldAnimInstanceEntry") WorldAnimInstanceEntry;
    entry->mInstanceEntryInfo=entry_info;
    entry->mAnimInstance=0;
    mResidentWorldAnimInstanceEntries.AddTail(entry);
}
#pragma inline_depth()
void WorldAnimInstanceDirectory::RemoveInstanceEntryAndInfo(WorldAnimInstanceEntryInfo* entry_info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (WorldAnimInstanceEntry* entry=mResidentWorldAnimInstanceEntries.GetHead();entry!=mResidentWorldAnimInstanceEntries.EndOfList();entry=entry->GetNext()) {
        if (entry->mInstanceEntryInfo==entry_info) { entry->Remove(); delete entry; break; }
    }
    for (bPNode* node=mResidentWorldAnimInstanceEntryInfos.GetHead();node!=mResidentWorldAnimInstanceEntryInfos.EndOfList();node=node->GetNext()) {
        if (node->GetObject()==entry_info) { mResidentWorldAnimInstanceEntryInfos.Remove(node); break; }
    }
}
void WorldAnimInstanceDirectory::Init()
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations || mInitialized || mDeInitializing) return;
    InitAnimControlScenarios(mAnimControlScenarios);
    mInitialized=true;
    WorldAnimEntitySlotPool=bNewSlotPool(WORLD_ANIM_ENTITY_SLOT_BYTES,WORLD_ANIM_ENTITY_SLOT_COUNT,"WorldAnimEntity_SlotPool",0);
    WorldAnimEntityTreeSlotPool=bNewSlotPool(WORLD_ANIM_ENTITY_TREE_SLOT_BYTES,WORLD_ANIM_ENTITY_TREE_SLOT_COUNT,"WorldAnimEntityTree_SlotPool",0);
    WorldAnimEntityTreeInfoSlotPool=bNewSlotPool(WORLD_ANIM_ENTITY_TREE_INFO_SLOT_BYTES,WORLD_ANIM_ENTITY_TREE_INFO_SLOT_COUNT,"WorldAnimEntityTreeInfo_SlotPool",0);
    WorldAnimCtrlSlotPool=bNewSlotPool(WORLD_ANIM_CTRL_SLOT_BYTES,WORLD_ANIM_CTRL_SLOT_COUNT,"WorldAnimCtrl_SlotPool",0);
    WorldAnimInstanceEntrySlotPool=bNewSlotPool(WORLD_ANIM_INSTANCE_ENTRY_SLOT_BYTES,WORLD_ANIM_INSTANCE_ENTRY_SLOT_COUNT,"WorldAnimInstanceEntry_SlotPool",0);
}
void WorldAnimInstanceDirectory::DeInit(bool full_unload,bool quickrace_drag_restart)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations || !full_unload) return;
    mDeInitializing=true;
    CleanControlScenarios(mAnimControlScenarios);
    if (!quickrace_drag_restart) { RemoveAndDeleteAllAnimTreeInfos(); RemoveAndDeleteAllInstanceEntries(); }
    if (WorldAnimCtrlSlotPool) { bDeleteSlotPool(WorldAnimCtrlSlotPool); WorldAnimCtrlSlotPool=0; }
    if (WorldAnimEntitySlotPool) { bDeleteSlotPool(WorldAnimEntitySlotPool); WorldAnimEntitySlotPool=0; }
    if (WorldAnimEntityTreeInfoSlotPool) { bDeleteSlotPool(WorldAnimEntityTreeInfoSlotPool); WorldAnimEntityTreeInfoSlotPool=0; }
    if (WorldAnimEntityTreeSlotPool) { bDeleteSlotPool(WorldAnimEntityTreeSlotPool); WorldAnimEntityTreeSlotPool=0; }
    if (WorldAnimInstanceEntrySlotPool) { bDeleteSlotPool(WorldAnimInstanceEntrySlotPool); WorldAnimInstanceEntrySlotPool=0; }
    mInitialized=false; mDeInitializing=false;
}
int LoaderWorldAnimInstanceEntry(bChunk* chunk)
{
    if (chunk->GetID()!=WORLD_CHUNK_WORLD_ANIMATION_INSTANCE_ENTRIES) return 0;
    int count=static_cast<unsigned int>(chunk->GetAlignedSize(16))/16u;
    for (int i=0;i<count;++i) {
        if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 1;
        WorldAnimInstanceEntryInfo* info=&reinterpret_cast<WorldAnimInstanceEntryInfo*>(chunk->GetAlignedData(16))[i];
        TheWorldAnimInstanceDirectory.AddInstanceEntryFromInfo(info);
    }
    return 1;
}
int UnloaderWorldAnimInstanceEntry(bChunk* chunk)
{
    if (chunk->GetID()!=WORLD_CHUNK_WORLD_ANIMATION_INSTANCE_ENTRIES) return 0;
    int count=static_cast<unsigned int>(chunk->GetAlignedSize(16))/16u;
    for (int i=0;i<count;++i) {
        if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 1;
        WorldAnimInstanceEntryInfo* info=&reinterpret_cast<WorldAnimInstanceEntryInfo*>(chunk->GetAlignedData(16))[i];
        TheWorldAnimInstanceDirectory.RemoveInstanceEntryAndInfo(info);
    }
    return 1;
}

#include "AnimPlayer.hpp"
#include "../world/SpaceNode.hpp"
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

WorldAnimInstanceDirectory::WorldAnimInstanceDirectory()
{
    mInitialized=false;
    mDeInitializing=false;
}

WorldAnimInstanceDirectory::~WorldAnimInstanceDirectory()
{
    DeInit(true,false);
}

IControlScenario* WorldAnimInstanceDirectory::GetControlScenario(eControlScenarioType cst)
{
    if(AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if(!mInitialized) Init();
    return cst>-1 && cst<3?mAnimControlScenarios[cst]:0;
}

bool GetAnimPosition(int instance_id,unsigned int entity_hash,bVector3* pos_out,bool* is_between_loops)
{
    TheWorldAnimInstanceDirectory.GetAnimTreeInfo(instance_id);
    CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
    if(!world) return false;
    CWorldAnimEntityTree* tree=world->GetAnimTree(instance_id);
    if(!tree) return false;
    CWorldAnimEntity* entity=0;
    if(tree->root_entity->GetInstanceNameHash()==entity_hash) entity=tree->root_entity;
    else {
        bPNode* node=tree->instantiated_world_anim_entities.GetHead();
        while(!entity && node!=tree->instantiated_world_anim_entities.EndOfList()) {
            CWorldAnimEntity* candidate=static_cast<CWorldAnimEntity*>(node->GetObject());
            if(candidate->GetInstanceNameHash()==entity_hash) entity=candidate;
            node=node->GetNext();
        }
    }
    if(!entity) return false;
    bMatrix4* matrix=entity->GetSpaceNode()->GetWorldMatrix();
    pos_out->x=matrix->v3.x;
    pos_out->y=matrix->v3.y;
    pos_out->z=matrix->v3.z;
    if(is_between_loops) {
        *is_between_loops=false;
        CWorldAnimCtrl* ctrl=entity->GetAnimCtrl();
        if(ctrl) *is_between_loops=ctrl->IsCurrentlyDelayingBeforeWorldStart() || ctrl->IsCurrentlyDelayingBetweenLoops();
    }
    return true;
}

WorldAnimInstanceEntry::~WorldAnimInstanceEntry() {}

#pragma bss_seg(".bss$384")
int AnimCfg_DisableWorldAnimations;
#pragma bss_seg(MW_ZERO_SECTION)
