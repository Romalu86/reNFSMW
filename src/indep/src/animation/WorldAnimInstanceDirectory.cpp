#include "WorldAnimInstanceDirectory.hpp"
#include "AnimEntity_WorldEntity.hpp"
#include "ControlScenario.hpp"
#include "../../bware/inc/bChunk.hpp"
extern int AnimCfg_DisableWorldAnimations;
WorldAnimInstanceDirectory TheWorldAnimInstanceDirectory;
static int NumWorldAnimInstanceEntries=0;
static int MaxWorldAnimInstances=0;

int GetMaxSlotPoolSizes_ForInstances() { return MaxWorldAnimInstances; }
void* WorldAnimInstanceEntry::operator new(std::size_t,const char*)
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
WorldAnimEntityTreeInfo* WorldAnimInstanceDirectory::GetAnimTreeInfo(unsigned int hash)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if (!mInitialized) Init();
    for (WorldAnimEntityTreeInfo* tree=mLoadedWorldAnimTrees.GetHead();tree!=mLoadedWorldAnimTrees.EndOfList();tree=tree->GetNext())
        if (tree->tree_name_hash==hash) return tree;
    return 0;
}
void WorldAnimInstanceDirectory::AddLoadedAnimTreeInfo(WorldAnimEntityTreeInfo* tree)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mLoadedWorldAnimTrees.AddTail(tree);
}
WorldAnimEntityInfo* WorldAnimInstanceDirectory::GetAnimEntityInfo(unsigned int hash)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if (!mInitialized) Init();
    for (bPNode* node=mLoadedWorldAnimEntityInfos.GetHead();node!=mLoadedWorldAnimEntityInfos.EndOfList();node=node->GetNext()) {
        WorldAnimEntityInfo* info=static_cast<WorldAnimEntityInfo*>(node->GetObject());
        if (info->mThisInstanceNameHash==hash) return info;
    }
    return 0;
}
#pragma inline_depth(0)
void WorldAnimInstanceDirectory::AddLoadedAnimEntityInfo(WorldAnimEntityInfo* info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mLoadedWorldAnimEntityInfos.AddTail(info);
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
void WorldAnimInstanceDirectory::RemoveEntityInfo(WorldAnimEntityInfo* info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (bPNode* node=mLoadedWorldAnimEntityInfos.GetHead();node!=mLoadedWorldAnimEntityInfos.EndOfList();node=node->GetNext()) {
        if (node->GetObject()==info) { mLoadedWorldAnimEntityInfos.Remove(node); return; }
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
void WorldAnimInstanceDirectory::AddInstanceEntryFromInfo(WorldAnimInstanceEntryInfo* info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    if (!mInitialized) Init();
    mResidentWorldAnimInstanceEntryInfos.AddTail(info);
    WorldAnimInstanceEntry* entry=new ("WorldAnimInstanceEntry") WorldAnimInstanceEntry;
    entry->mInstanceEntryInfo=info;
    entry->mAnimInstance=0;
    mResidentWorldAnimInstanceEntries.AddTail(entry);
}
#pragma inline_depth()
void WorldAnimInstanceDirectory::RemoveInstanceEntryAndInfo(WorldAnimInstanceEntryInfo* info)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return;
    for (WorldAnimInstanceEntry* entry=mResidentWorldAnimInstanceEntries.GetHead();entry!=mResidentWorldAnimInstanceEntries.EndOfList();entry=entry->GetNext()) {
        if (entry->mInstanceEntryInfo==info) { entry->Remove(); delete entry; break; }
    }
    for (bPNode* node=mResidentWorldAnimInstanceEntryInfos.GetHead();node!=mResidentWorldAnimInstanceEntryInfos.EndOfList();node=node->GetNext()) {
        if (node->GetObject()==info) { mResidentWorldAnimInstanceEntryInfos.Remove(node); break; }
    }
}
void WorldAnimInstanceDirectory::Init()
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations || mInitialized || mDeInitializing) return;
    InitAnimControlScenarios(mAnimControlScenarios);
    mInitialized=true;
    WorldAnimEntitySlotPool=bNewSlotPool(0x24,0xD5,"WorldAnimEntity_SlotPool",0);
    WorldAnimEntityTreeSlotPool=bNewSlotPool(0x2C,0x42,"WorldAnimEntityTree_SlotPool",0);
    WorldAnimEntityTreeInfoSlotPool=bNewSlotPool(0x58,0x27,"WorldAnimEntityTreeInfo_SlotPool",0);
    WorldAnimCtrlSlotPool=bNewSlotPool(0x74,0x95,"WorldAnimCtrl_SlotPool",0);
    WorldAnimInstanceEntrySlotPool=bNewSlotPool(0x10,0x42,"WorldAnimInstanceEntry_SlotPool",0);
}
void WorldAnimInstanceDirectory::DeInit(bool full,bool dragRestart)
{
    if (AnimCfg_DisableWorldAnimations || DisableWorldAnimations || !full) return;
    mDeInitializing=true;
    CleanControlScenarios(mAnimControlScenarios);
    if (!dragRestart) { RemoveAndDeleteAllAnimTreeInfos(); RemoveAndDeleteAllInstanceEntries(); }
    if (WorldAnimCtrlSlotPool) { bDeleteSlotPool(WorldAnimCtrlSlotPool); WorldAnimCtrlSlotPool=0; }
    if (WorldAnimEntitySlotPool) { bDeleteSlotPool(WorldAnimEntitySlotPool); WorldAnimEntitySlotPool=0; }
    if (WorldAnimEntityTreeInfoSlotPool) { bDeleteSlotPool(WorldAnimEntityTreeInfoSlotPool); WorldAnimEntityTreeInfoSlotPool=0; }
    if (WorldAnimEntityTreeSlotPool) { bDeleteSlotPool(WorldAnimEntityTreeSlotPool); WorldAnimEntityTreeSlotPool=0; }
    if (WorldAnimInstanceEntrySlotPool) { bDeleteSlotPool(WorldAnimInstanceEntrySlotPool); WorldAnimInstanceEntrySlotPool=0; }
    mInitialized=false; mDeInitializing=false;
}
int LoaderWorldAnimInstanceEntry(bChunk* chunk)
{
    if (chunk->GetID()!=0x37150) return 0;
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
    if (chunk->GetID()!=0x37150) return 0;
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
    void ClearAllAnimations(); CWorldAnimEntityTree* GetAnimTree(int);
    CWorldAnimEntityTree* GetAnimTreeFromHash(unsigned int); void UpdateTime(float);
    bMatrix4* GetAnimLocation(int); CWorldAnimEntityTree* InstantiateAnimTree(WorldAnimInstance*);
    void DoSnapshot(ReplaySnapshot*);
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


IControlScenario* WorldAnimInstanceDirectory::GetControlScenario(eControlScenarioType type)
{
    if(AnimCfg_DisableWorldAnimations || DisableWorldAnimations) return 0;
    if(!mInitialized) Init();
    return type>-1 && type<3?mAnimControlScenarios[type]:0;
}


bool GetAnimPosition(int instanceID,unsigned int entityHash,bVector3* position,bool* delaying)
{
    TheWorldAnimInstanceDirectory.GetAnimTreeInfo(instanceID);
    CAnimWorldScene* world=TheAnimPlayer.GetWorldAnimScene();
    if(!world) return false;
    CWorldAnimEntityTree* tree=world->GetAnimTree(instanceID);
    if(!tree) return false;
    CWorldAnimEntity* entity=0;
    if(tree->root_entity->GetInstanceNameHash()==entityHash) entity=tree->root_entity;
    else {
        bPNode* node=tree->instantiated_world_anim_entities.GetHead();
        while(!entity && node!=tree->instantiated_world_anim_entities.EndOfList()) {
            CWorldAnimEntity* candidate=static_cast<CWorldAnimEntity*>(node->GetObject());
            if(candidate->GetInstanceNameHash()==entityHash) entity=candidate;
            node=node->GetNext();
        }
    }
    if(!entity) return false;
    bMatrix4* matrix=entity->GetSpaceNode()->GetWorldMatrix();
    position->x=matrix->v3.x;
    position->y=matrix->v3.y;
    position->z=matrix->v3.z;
    if(delaying) {
        *delaying=false;
        CWorldAnimCtrl* ctrl=entity->GetAnimCtrl();
        if(ctrl) *delaying=ctrl->IsCurrentlyDelayingBeforeWorldStart() || ctrl->IsCurrentlyDelayingBetweenLoops();
    }
    return true;
}

// Destruction of the node base only. Pool counters/free belong to operator delete.
WorldAnimInstanceEntry::~WorldAnimInstanceEntry() {}

// Original name013632C8; PC9260D8 is BSS int0. Historical definition owner
// unproved: this existing world animation consumer owns the single cell.
#pragma bss_seg(".bss$384")
int AnimCfg_DisableWorldAnimations;
#pragma bss_seg(MW_ZERO_SECTION)
