#include "AnimEntity_WorldEntity.hpp"
#include "WorldAnimInstanceDirectory.hpp"
#include "../world/WorldModel.hpp"
#include "../../bware/inc/bware.hpp"
#include "../../bware/inc/bChunk.hpp"
#include <cstring>
#include <cfloat>
#include <new>
extern int AnimCfg_DisableWorldAnimations;
#pragma bss_seg(".bss$143")
bool DisableWorldAnimations;
#pragma bss_seg(MW_ZERO_SECTION)
int NumWorldAnimEntities=0,MaxNumWorldAnimEntities=0;
int NumWorldAnimEntityTrees=0,MaxNumWorldAnimEntityTrees=0;
static int NumWorldAnimEntityTreeInfos=0,MaxNumWorldAnimEntityTreeInfos=0;
bPList<WorldAnimEntityInfo> temp_loaded_world_anim_entity_chunks;

int GetMaxWorldAnimEntities()
{
    return MaxNumWorldAnimEntities;
}

void* CWorldAnimEntity::operator new(std::size_t,const char*)
{
    ++NumWorldAnimEntities;
    if (NumWorldAnimEntities>MaxNumWorldAnimEntities) MaxNumWorldAnimEntities=NumWorldAnimEntities;
    return bOMalloc(TheWorldAnimInstanceDirectory.GetWorldAnimEntitySlotPool());
}

void CWorldAnimEntity::operator delete(void* ptr)
{
    --NumWorldAnimEntities;
    bFree(TheWorldAnimInstanceDirectory.GetWorldAnimEntitySlotPool(),ptr);
}

int GetMaxNumWorldAnimEntityTrees()
{
    return MaxNumWorldAnimEntityTrees;
}

void* CWorldAnimEntityTree::operator new(std::size_t,const char*)
{
    ++NumWorldAnimEntityTrees;
    if (NumWorldAnimEntityTrees>MaxNumWorldAnimEntityTrees) MaxNumWorldAnimEntityTrees=NumWorldAnimEntityTrees;
    return bOMalloc(TheWorldAnimInstanceDirectory.GetWorldAnimEntityTreeSlotPool());
}

void CWorldAnimEntityTree::operator delete(void* ptr)
{
    --NumWorldAnimEntityTrees;
    bFree(TheWorldAnimInstanceDirectory.GetWorldAnimEntityTreeSlotPool(),ptr);
}

int GetMaxNumWorldAnimEntityTreeInfos()
{
    return MaxNumWorldAnimEntityTreeInfos;
}

void* WorldAnimEntityTreeInfo::operator new(std::size_t,const char*)
{
    ++NumWorldAnimEntityTreeInfos;
    if (NumWorldAnimEntityTreeInfos>MaxNumWorldAnimEntityTreeInfos) MaxNumWorldAnimEntityTreeInfos=NumWorldAnimEntityTreeInfos;
    return bOMalloc(TheWorldAnimInstanceDirectory.GetWorldAnimEntityTreeInfoSlotPool());
}

void WorldAnimEntityTreeInfo::operator delete(void* ptr)
{
    --NumWorldAnimEntityTreeInfos;
    bFree(TheWorldAnimInstanceDirectory.GetWorldAnimEntityTreeInfoSlotPool(),ptr);
}

CWorldAnimEntity::CWorldAnimEntity()
{
    mTypeID=0; mThisInstanceNameHash=0; mSpaceNode=0; mWorldModel=0; mAnimCtrl=0; mParentInstanceNameHash=0;
}

CWorldAnimEntity::~CWorldAnimEntity()
{
    Purge();
}

unsigned int GetAnimChannelHash(unsigned int hash,unsigned int dof)
{
    if (dof==0) return bStringHash("_t",static_cast<int>(hash));
    if (dof==1) return bStringHash("_q",static_cast<int>(hash));
    if (dof==2) return bStringHash("_s",static_cast<int>(hash));
    return 0;
}

bool CWorldAnimEntity::Init(void* data,SpaceNode* parent)
{
    Purge();
    WorldAnimEntityInfo* info=static_cast<WorldAnimEntityInfo*>(data);
    mEntityInfo=info; mTypeID=info->mTypeID;
    mThisInstanceNameHash=info->mThisInstanceNameHash;
    mParentInstanceNameHash=info->mParentInstanceNameHash;
    mSpaceNode=CreateSpaceNode(0);
    mSpaceNode->SetParent(parent);
    mSpaceNode->SetNameHash(mThisInstanceNameHash);
    mSpaceNode->SetLocalMatrix(&info->mLocalMatrix);
    if (info->mModelHash && info->mAnimTreeHash!=info->mThisInstanceNameHash) {
        unsigned int lods[4]={info->mModelHash,info->mLODB,0,info->mLODZ};
        mWorldModel=new WorldModel(mSpaceNode,lods,false);
    } else mWorldModel=0;
    mAnimCtrl=new ("CWorldAnimCtrl") CWorldAnimCtrl;
    mAnimCtrl->SetNameHash(mSpaceNode->GetNameHash());
    mAnimCtrl->SetTimeScale(info->instance_data->speed);
    if (mAnimCtrl->GetTimeScale()==0.0f) mAnimCtrl->SetTimeScale(1.0f);
    mAnimCtrl->SetMasterDelayTime(info->instance_data->master_delay);
    mAnimCtrl->SetLocalDelayTime(info->instance_data->loop_delay);
    CAnimPart* part=mAnimCtrl->GetAnimPart();
    CAnimSkeleton* skeleton=GetSkeletonFromList(bStringHash("ROOT"));
    unsigned int flags=info->instance_data->play_flags;
    part->Init(skeleton);
    mAnimCtrl->SetFlags(flags?flags:0x28);
    if (info->mAnimContentFlags&1) mAnimCtrl->CreateFnAnimFromNamehash(GetAnimChannelHash(info->mAnimNameHash,0),0);
    if (info->mAnimContentFlags&2) mAnimCtrl->CreateFnAnimFromNamehash(GetAnimChannelHash(info->mAnimNameHash,1),1);
    if (info->mAnimContentFlags&4) mAnimCtrl->CreateFnAnimFromNamehash(GetAnimChannelHash(info->mAnimNameHash,2),2);
    if (!mAnimCtrl->GetAllocated() || !skeleton) {
        mAnimCtrl->GetAnimPart()->Purge();
        mAnimCtrl->Cleanup();
        if (mAnimCtrl) delete mAnimCtrl;
        mAnimCtrl=0;
    }
    if (mAnimCtrl) {
        if (info->instance_data->play_flags&0x40) mAnimCtrl->SetLoopRange(info->instance_data->begin_range,info->instance_data->end_range);
        if (info->instance_data->play_flags&0x200) {
            unsigned int seed=0x69BABE69;
            float delay=bRandom(mAnimCtrl->GetAnimLengthInSeconds()*0.5f,&seed);
            mAnimCtrl->SetLocalDelayTime(delay);
        }
        if (info->instance_data->play_flags&0x400) {
            unsigned int seed=0x69BABE69;
            float start=bRandom(mAnimCtrl->GetAnimLength(),&seed);
            mAnimCtrl->SetEvalTime(start);
        }
        if (info->instance_data->start_trigger_hash || info->instance_data->stop_trigger_hash) {
            mAnimCtrl->ClearFlags(8);
            mAnimCtrl->SetFlags(0x810);
        }
    }
    return true;
}

void CWorldAnimEntity::Purge()
{
    if (mAnimCtrl) {
        mAnimCtrl->GetAnimPart()->Purge();
        mAnimCtrl->Cleanup();
        delete mAnimCtrl;
        mAnimCtrl=0;
    }
    if (mWorldModel) { delete mWorldModel; mWorldModel=0; }
    if (mSpaceNode) DeleteSpaceNode(mSpaceNode);
}

void CWorldAnimEntity::Play()
{
    if (mAnimCtrl) mAnimCtrl->Play();
}

void CWorldAnimEntity::Pause()
{
    if (mAnimCtrl) mAnimCtrl->Pause();
}

void CWorldAnimEntity::Stop()
{
    if (mAnimCtrl) mAnimCtrl->Stop();
}

bool CWorldAnimEntity::IsPlaying()
{
    if (mAnimCtrl) return static_cast<bool>(mAnimCtrl->IsPlaying()!=0);
    return false;
}

// PC 0044BAB0 stays out of line in this translation unit. VC7 can
// preserve EDX across the call at 0044C9EB and tail-call UpdateTimeStep.
__declspec(noinline) void CWorldAnimCtrl::SetEvalTime(float time)
{
    m_evalTime=time; PlayDirection=eACPD_FWD; LocalDelayElapsed=0.0f;
    if (m_flags&0x10) {
        float end=(m_flags&0x40)?((static_cast<float>(m_loop_range_end)*m_timeScale)*m_f_speed_modifier):m_animLength;
        if (time>end) { PlayDirection=eACPD_REV; m_evalTime=end-(time-end); }
    }
}
void CWorldAnimEntity::SetTime(float time)
{
    if (mAnimCtrl) mAnimCtrl->SetEvalTime(0.0f);
    UpdateTimeStep(time);
}

void CWorldAnimEntity::SetCurrentEvalTime(float time,bool in_seconds)
{
    if (mAnimCtrl) {
        if (in_seconds) mAnimCtrl->SetEvalTimeInSeconds(time);
        else mAnimCtrl->SetEvalTime(time);
    }
}

float CWorldAnimEntity::GetCurrentEvalTime(bool in_seconds)
{
    if (mAnimCtrl) {
        if (in_seconds) return mAnimCtrl->GetEvalTimeInSeconds();
        return mAnimCtrl->GetEvalTime();
    }
    return 0.0f;
}

float CWorldAnimEntity::GetNumSecondsUntilThisFrame(float frame)
{
    float seconds=1.0e13f;
    if (IsPlaying())
        seconds=GetNumSecondsBetweenFrames(mAnimCtrl->GetEvalTime(),frame);
    return seconds;
}

__declspec(noinline) float CWorldAnimEntity::GetNumSecondsBetweenFrames(float start,float end)
{
    float seconds=9999999.0f;
    if (mAnimCtrl) {
        if (start>mAnimCtrl->GetAnimLength() || end>mAnimCtrl->GetAnimLength()) return 9999999.0f;
        seconds=((end-start)/mAnimCtrl->GetTimeScale())*0.0333333350718021392822265625f;
    }
    return seconds;
}

int CompareParentIndex(bPNode* before,bPNode* after)
{
    return static_cast<WorldAnimEntityInfo*>(before->GetObject())->mParentIndex>=static_cast<WorldAnimEntityInfo*>(after->GetObject())->mParentIndex;
}

WorldAnimEntityTreeInfo::WorldAnimEntityTreeInfo(unsigned int hash,bPList<WorldAnimEntityInfo>& temporary,WorldAnimNamedRange* ranges)
{
    tree_name_hash=hash;
    while (!temporary.IsEmpty()) {
        bPNode* node=temporary.GetTail();
        WorldAnimEntityInfo* info=static_cast<WorldAnimEntityInfo*>(node->GetObject());
        temporary.Remove(node);
        loaded_world_anim_entity_chunks.AddSorted(CompareParentIndex,new bPNode(info));
    }
    std::memcpy(named_ranges,ranges,64);
}

CWorldAnimEntityTree::CWorldAnimEntityTree()
{
    tree_name_hash=0; root_entity=0; start_trigger_hash=0; stop_trigger_hash=0;
}

CWorldAnimEntityTree::~CWorldAnimEntityTree()
{
    while (!instantiated_world_anim_entities.IsEmpty()) {
        bPNode* node=instantiated_world_anim_entities.GetTail();
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        instantiated_world_anim_entities.Remove(node);
        entity->Purge();
        delete entity;
    }
}

WorldAnimEntityTreeInfo::~WorldAnimEntityTreeInfo()
{
    while (!loaded_world_anim_entity_chunks.IsEmpty())
        loaded_world_anim_entity_chunks.Remove(loaded_world_anim_entity_chunks.GetTail());
}

CWorldAnimEntity* CWorldAnimEntityTree::GetEntityByNameHash(unsigned int hash)
{
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        if (entity->GetInstanceNameHash()==hash) return entity;
    }
    return 0;
}

void CWorldAnimEntityTree::SetTime(float time)
{
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext())
        static_cast<CWorldAnimEntity*>(node->GetObject())->SetTime(time);
}

void CWorldAnimEntityTree::Pause()
{
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        entity->Pause();
        if (entity->GetWorldModel()) entity->GetWorldModel()->SetEnabledFlag(true);
    }
}

void CWorldAnimEntityTree::Play()
{
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        if (!entity->IsPlaying()) entity->Play();
        if (entity->GetWorldModel()) entity->GetWorldModel()->SetEnabledFlag(true);
    }
}

void CWorldAnimEntityTree::Stop()
{
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        entity->Stop();
        if (entity->GetWorldModel()) entity->GetWorldModel()->SetEnabledFlag(false);
    }
}

float CWorldAnimEntityTree::GetAnimLengthInSeconds()
{
    float longest=-FLT_MAX;
    for (bPNode* node=instantiated_world_anim_entities.GetHead();node!=instantiated_world_anim_entities.EndOfList();node=node->GetNext()) {
        CWorldAnimEntity* entity=static_cast<CWorldAnimEntity*>(node->GetObject());
        if (entity->GetAnimCtrl()) {
            float length=entity->GetAnimCtrl()->GetAnimLengthInSeconds();
            if (length>longest) longest=length;
        }
    }
    return longest<0.0f?0.0f:longest;
}

// PC 0044F730..0044F941. The constructor consumes the temporary list; the
// following native traversal and cleanup still re-read it after that call.
int LoaderWorldAnimTreeMarker(bChunk* chunk)
{
    if (chunk->GetID()!=0x37110u) return 0;
    if (!TheWorldAnimInstanceDirectory.IsInitialized())
    {
        DisableWorldAnimations=true;
        return 1;
    }
    if (DisableWorldAnimations || AnimCfg_DisableWorldAnimations) return 1;
    WorldAnimEntityTreeMarker* marker=
        reinterpret_cast<WorldAnimEntityTreeMarker*>(chunk->GetAlignedData(16));
    unsigned int tree_name_hash=marker->anim_tree_name_hash;
    if (temp_loaded_world_anim_entity_chunks.IsEmpty()) return 1;
    unsigned int allocation_size=
        static_cast<unsigned int>(temp_loaded_world_anim_entity_chunks.CountElements())*4u;
    WorldAnimEntityInfo** arr_of_ptrs=
        static_cast<WorldAnimEntityInfo**>(::operator new[](allocation_size));
    std::memset(arr_of_ptrs,0,allocation_size);
    int ix=0;
    for (bPNode* node=temp_loaded_world_anim_entity_chunks.GetHead();
         node!=temp_loaded_world_anim_entity_chunks.EndOfList();node=node->GetNext())
        arr_of_ptrs[ix++]=static_cast<WorldAnimEntityInfo*>(node->GetObject());
    for (bPNode* node=temp_loaded_world_anim_entity_chunks.GetHead();
         node!=temp_loaded_world_anim_entity_chunks.EndOfList();node=node->GetNext())
    {
        WorldAnimEntityInfo* waei=static_cast<WorldAnimEntityInfo*>(node->GetObject());
        waei->mParentEntityInfo=waei->mParentIndex<0?0:arr_of_ptrs[waei->mParentIndex];
    }
    void* memory=WorldAnimEntityTreeInfo::operator new(sizeof(WorldAnimEntityTreeInfo),0);
    WorldAnimEntityTreeInfo* tree=memory?::new (memory) WorldAnimEntityTreeInfo(
        tree_name_hash,temp_loaded_world_anim_entity_chunks,marker->named_ranges):0;
    TheWorldAnimInstanceDirectory.AddLoadedAnimTreeInfo(tree);
    for (bPNode* node=temp_loaded_world_anim_entity_chunks.GetHead();
         node!=temp_loaded_world_anim_entity_chunks.EndOfList();node=node->GetNext())
        TheWorldAnimInstanceDirectory.AddLoadedAnimEntityInfo(
            static_cast<WorldAnimEntityInfo*>(node->GetObject()));
    while (!temp_loaded_world_anim_entity_chunks.IsEmpty())
        temp_loaded_world_anim_entity_chunks.RemoveTail();
    ::operator delete[](arr_of_ptrs);
    return 1;
}

int UnloaderWorldAnimTreeMarker(bChunk* chunk)
{
    if (chunk->GetID() == 0x37110) {
        if (!DisableWorldAnimations && !AnimCfg_DisableWorldAnimations)
            TheWorldAnimInstanceDirectory.RemoveAndDeleteAnimTreeInfo(reinterpret_cast<WorldAnimEntityTreeMarker*>(chunk->GetAlignedData(16))->anim_tree_name_hash);
        return 1;
    }
    return 0;
}

int LoaderWorldAnimEntityData(bChunk* chunk)
{
    if (chunk->GetID()!=0x37080) return 0;
    WorldAnimEntityInfo* items=reinterpret_cast<WorldAnimEntityInfo*>(chunk->GetAlignedData(16));
    int count=static_cast<int>(static_cast<unsigned int>(chunk->GetAlignedSize(16))/sizeof(WorldAnimEntityInfo));
    for (int i=0;i<count;++i) {
        if (DisableWorldAnimations || AnimCfg_DisableWorldAnimations) break;
        WorldAnimEntityInfo* item=&items[i];
        temp_loaded_world_anim_entity_chunks.AddTail(item);
    }
    return 1;
}

int UnloaderWorldAnimEntityData(bChunk* chunk)
{
    if (chunk->GetID()!=0x37080) return 0;
    WorldAnimEntityInfo* items=reinterpret_cast<WorldAnimEntityInfo*>(chunk->GetAlignedData(16));
    int count=static_cast<int>(static_cast<unsigned int>(chunk->GetAlignedSize(16))/sizeof(WorldAnimEntityInfo));
    for (int i=0;i<count;++i) {
        if (DisableWorldAnimations || AnimCfg_DisableWorldAnimations) continue;
        WorldAnimEntityInfo* item=&items[i];
        TheWorldAnimInstanceDirectory.RemoveEntityInfo(item);
    }
    return 1;
}

int LoaderWorldAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID()!=0x37090) return 0;
    WorldAnimInstance* items=reinterpret_cast<WorldAnimInstance*>(chunk->GetAlignedData(16));
    int count=static_cast<int>(static_cast<unsigned int>(chunk->GetAlignedSize(16))/sizeof(WorldAnimInstance));
    for (int i=0;i<count;++i) {
        if (DisableWorldAnimations || AnimCfg_DisableWorldAnimations) break;
        WorldAnimInstance* item=&items[i];
        TheWorldAnimInstanceDirectory.AddLoadedAnimInstance(item);
    }
    return 1;
}

int UnloaderWorldAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID()!=0x37090) return 0;
    WorldAnimInstance* items=reinterpret_cast<WorldAnimInstance*>(chunk->GetAlignedData(16));
    int count=static_cast<int>(static_cast<unsigned int>(chunk->GetAlignedSize(16))/sizeof(WorldAnimInstance));
    for (int i=0;i<count;++i) {
        if (DisableWorldAnimations || AnimCfg_DisableWorldAnimations) continue;
        WorldAnimInstance* item=&items[i];
        TheWorldAnimInstanceDirectory.RemoveAnimInstance(item);
    }
    return 1;
}


// Complete native scene and character providers
#include "AnimationSceneBindings.hpp"
#include "../world/TrackStreamer.hpp"
#include "../world/VisibleSection.hpp"
#include "../ecstasy/eMath.hpp"
#include "AnimPlayer.hpp"
using namespace EAGL4Internal;


void CWorldAnimEntity::UpdateTimeStep(float delta)
{
    bool visible=true;
    if(mAnimTree && mAnimTree->mInstanceData)
        visible=static_cast<bool>(TheTrackStreamer.CurrentVisibleSectionTable.IsSet(mAnimTree->mInstanceData->section_number));
    if(!visible) {
        if(mWorldModel) mWorldModel->SetEnabledFlag(false);
        return;
    }
    if(mWorldModel && mAnimCtrl->PlayState!=CWorldAnimCtrl::eACPS_STOPPED) mWorldModel->SetEnabledFlag(true);
    if(!mAnimCtrl) return;
    mAnimCtrl->AdvanceAnimTime(delta);
    if(mAnimTree && mAnimTree->mInstanceData) {
        mAnimCtrl->UpdateAnimPose();
        EAGL4::Transform* pose=mAnimCtrl->GetAnimPart()->GetGlobalMatrices();
        __declspec(align(16)) bMatrix4 previousLocalMatrix;
        previousLocalMatrix=*mSpaceNode->GetLocalMatrix();
        mSpaceNode->SetBlendingMatrices(0);
        mSpaceNode->SetLocalMatrix(reinterpret_cast<bMatrix4*>(&pose[1].m));
    }
}
