#include "WorldModel.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eMath.hpp"
#include "../ecstasy/eLight.hpp"
#include <cmath>

class AABBAdjustor
{
    bVector4* mMin;
    bVector4* mMax;
    bVector4* mAdjustment;
public:
    void Adjust(float scaler)
    {
        mMin->x+=mAdjustment->x*scaler;
        mMax->x+=mAdjustment->x*scaler;
        mMin->y+=mAdjustment->y*scaler;
        mMax->y+=mAdjustment->y*scaler;
        mMin->z+=mAdjustment->z*scaler;
        mMax->z+=mAdjustment->z*scaler;
    }
    AABBAdjustor(eModel* model,bMatrix4* adjustment)
    {
        if (adjustment)
        {
            mMin=reinterpret_cast<bVector4*>(&model->Solid->AABBMinX);
            mMax=reinterpret_cast<bVector4*>(&model->Solid->AABBMaxX);
            mAdjustment=&adjustment[1].v3;
            Adjust(1.0f);
        }
        else { mMin=0;mMax=0;mAdjustment=0; }
    }
    ~AABBAdjustor() { if (mAdjustment) Adjust(-1.0f); }
};

#pragma bss_seg(push, ".bss$W65")
bTList<WorldModel> WorldModelList;
#pragma bss_seg(pop)
SlotPool* WorldModelSlotPool=0;

// PC0075A130; SetMatrix retains its independently named original call boundary.
WorldModel::WorldModel(unsigned int name_hash,bMatrix4* matrix,bool add_lighting)
{
    pModel=new eModel(name_hash);
    pReflectionModel=0;
    mDistanceToGameView=0.0f;
    mLastRenderFrame=0;
    mLastVisibleFrame=0;
    mLightMaterial=0;
    mLightMaterialSkinHash=0;
    mChildVisibility=0;
    mHeirarchyIndex=0;
    mHeirarchy=0;
    mEnabled=true;
    mRenderInSplitScreen=true;
    mInvisibleInside=false;
    pcFlag2D=true;
    pSpaceNode=0;
    if (matrix) SetMatrix(matrix);
    WorldModelList.AddTail(this);
    mAddLighting=add_lighting;
}

// PC0075A200. The behavior and receiver geometry are recovered; the original
// constructor/address association is provisional and recorded in the name journal.
WorldModel::WorldModel(unsigned int* lod_name_hash,bMatrix4* matrix,bool add_lighting)
{
    pModel=new eModel(lod_name_hash[0]);
    pReflectionModel=lod_name_hash[3]?new eModel(lod_name_hash[3]):0;
    mDistanceToGameView=0.0f;
    mLastRenderFrame=0;
    mLastVisibleFrame=0;
    mLightMaterial=0;
    mLightMaterialSkinHash=0;
    mChildVisibility=0;
    mHeirarchyIndex=0;
    mHeirarchy=0;
    mEnabled=true;
    mRenderInSplitScreen=true;
    mInvisibleInside=false;
    pcFlag2D=true;
    pSpaceNode=0;
    if (matrix) SetMatrix(matrix);
    WorldModelList.AddTail(this);
    mAddLighting=add_lighting;
}

// PC00757670. This complete initializer uses the candidate original name
// Construct; its independent original name/address binding remains unconfirmed.
void WorldModel::Construct(SpaceNode* spacenode,bMatrix4* matrix,const ModelHeirarchy* heirarchy,unsigned int heirarchy_index,bool add_lighting)
{
    mDistanceToGameView=0.0f;
    mLastRenderFrame=0;
    mLastVisibleFrame=0;
    mLightMaterial=0;
    mLightMaterialSkinHash=0;
    if (heirarchy && heirarchy_index<heirarchy->mNumNodes)
    {
        mChildVisibility=0x00ffffffu;
        mHeirarchyIndex=heirarchy_index;
        mHeirarchy=heirarchy;
    }
    else
    {
        mChildVisibility=0;
        mHeirarchyIndex=0;
        mHeirarchy=0;
    }
    mEnabled=true;
    mRenderInSplitScreen=true;
    pcFlag2D=true;
    mInvisibleInside=false;
    pSpaceNode=spacenode;
    if (pSpaceNode) pSpaceNode->Lock();
    if (matrix) SetMatrix(matrix);
    WorldModelList.AddTail(this);
    mAddLighting=add_lighting;
}

// PC0075A400; complete original constructor operations, damage/matrix untouched.
WorldModel::WorldModel(SpaceNode* spacenode,unsigned int* lod_name_hash,bool add_lighting)
{
    pModel=new eModel(lod_name_hash[0]);
    pReflectionModel=lod_name_hash[3]?new eModel(lod_name_hash[3]):0;
    mDistanceToGameView=0.0f;
    mLastRenderFrame=0;
    mLastVisibleFrame=0;
    mLightMaterial=0;
    mLightMaterialSkinHash=0;
    mChildVisibility=0;
    mHeirarchyIndex=0;
    mHeirarchy=0;
    mEnabled=true;
    mRenderInSplitScreen=true;
    mInvisibleInside=false;
    pcFlag2D=true;
    pSpaceNode=spacenode;
    if (pSpaceNode) pSpaceNode->Lock();
    WorldModelList.AddTail(this);
    mAddLighting=add_lighting;
}

// PC0075A520; invalid or absent hierarchy clears all three hierarchy fields.
WorldModel::WorldModel(const ModelHeirarchy* heirarchy,unsigned int heirarchy_index,bool add_lighting)
{
    pModel=0;
    pReflectionModel=0;
    mDistanceToGameView=0.0f;
    mLastRenderFrame=0;
    mLastVisibleFrame=0;
    mLightMaterial=0;
    mLightMaterialSkinHash=0;
    if (heirarchy && heirarchy_index<heirarchy->mNumNodes)
    {
        mChildVisibility=0x00ffffffu;
        mHeirarchyIndex=heirarchy_index;
        mHeirarchy=heirarchy;
    }
    else
    {
        mChildVisibility=0;
        mHeirarchyIndex=0;
        mHeirarchy=0;
    }
    mEnabled=true;
    mRenderInSplitScreen=true;
    pcFlag2D=true;
    mInvisibleInside=false;
    pSpaceNode=0;
    WorldModelList.AddTail(this);
    mAddLighting=add_lighting;
}

__declspec(noinline) WorldModel::~WorldModel()
{
    delete pModel;
    delete pReflectionModel;
    if (pSpaceNode) pSpaceNode->Unlock();
    Remove();
}
eModel* WorldModel::GetModel()
{
    if (pModel) return pModel;
    if (mHeirarchy) return mHeirarchy->GetNodes()[mHeirarchyIndex].mModel;
    return 0;
}
void WorldModel::AttachReplacementTextureTable(eReplacementTextureTable* table,int count)
{
    if (pModel) pModel->AttachReplacementTextureTable(table,count,0);
    if (pReflectionModel) pReflectionModel->AttachReplacementTextureTable(table,count,0);
}
unsigned int WorldModel::GetNameHash()
{
    eModel* model=GetModel();
    return model?model->NameHash:0;
}
const char* WorldModel::GetName()
{
    eModel* model=GetModel();
    if (model) return model->GetName();
    return 0;
}
#pragma optimize("y", off)
void WorldModel::GetLocalBoundingBox(bVector3* minimum,bVector3* maximum)
{
    eModel* model=GetModel();
    if (model) model->GetBoundingBox(minimum,maximum);
    else
    {
        minimum->x=0.0f;minimum->y=0.0f;minimum->z=0.0f;
        maximum->x=0.0f;maximum->y=0.0f;maximum->z=0.0f;
    }
}
#pragma optimize("", on)
void WorldModel::RenderNode(const ModelHeirarchy* heirarchy,unsigned int nodeIndex,eView* view,int exc_flag,bMatrix4* blended_matrices,const bMatrix4* matrix)
{
    const ModelHeirarchy::Node* node=&heirarchy->GetNodes()[nodeIndex];
    if (node->mModel && node->mModel->Solid)
        RenderModel(node->mModel,view,exc_flag,blended_matrices,matrix);
    for (unsigned int i=0;i<node->mNumChildren;++i)
    {
        if (mHeirarchyIndex!=nodeIndex || (mChildVisibility&(1u<<i)))
        {
            if (!(heirarchy->GetNodes()[node->mChildIndex+i].mFlags&ModelHeirarchy::F_INTERNAL))
                RenderNode(heirarchy,node->mChildIndex+i,view,exc_flag,blended_matrices,matrix);
        }
    }
}
void InitWorldModels()
{
    WorldModelSlotPool=bNewSlotPool(144,128,"WorldModelSlotPool",0);
}
void CloseWorldModels()
{
    while (WorldModelList.HeadNode.Next!=&WorldModelList.HeadNode)
        delete static_cast<WorldModel*>(WorldModelList.HeadNode.Next);
    bDeleteSlotPool(WorldModelSlotPool);
    WorldModelSlotPool=0;
}

extern unsigned int eFrameCounter;
extern unsigned int pcVideoSettingsWords[33];
extern unsigned char *CurrentBufferPos,*CurrentBufferEnd;
extern unsigned int FrameMallocFailed,FrameMallocFailAmount;
extern eShaperLightRig ShaperLightsCarsInGame,ShaperLightsCharacters;
int elSetupLightContext(eDynamicLightContext*,eShaperLightRig*,bMatrix4*,bMatrix4*,bVector4*,eView*);
void AdjustQuickDynamicLight(eShaperLightRig*,bVector3*);
void RenderAnimSceneEffects(eView*,int);

// PC0073B9C0..0073BBF1. The original adjustment guard is unwound on every
// allocation failure and exception. The matrix allocation rejects exact-end.
#pragma inline_depth(0)
void WorldModel::RenderModel(eModel* render_model,eView* view,int exc_flag,
    bMatrix4* blended_matrices,const bMatrix4* matrix)
{
    AABBAdjustor adjustor(render_model,blended_matrices);
    unsigned char* next=CurrentBufferPos+64;
    bMatrix4* frame_matrix;
    if (next>=CurrentBufferEnd)
    {
        FrameMallocFailed=1;
        FrameMallocFailAmount+=64;
        return;
    }
    frame_matrix=reinterpret_cast<bMatrix4*>(CurrentBufferPos);
    CurrentBufferPos=next;
    if (!frame_matrix)
        return;
    PcCopyMatrix4(frame_matrix,matrix);
    if (exc_flag&0x800)
        frame_matrix->v2.z=-frame_matrix->v2.z;
    eDynamicLightContext* light_context=0;
    if (mAddLighting)
    {
        light_context=static_cast<eDynamicLightContext*>(AllocateFrameMemory(304));
        if (!light_context)
            return;
        Camera* camera=view->pCamera;
        bVector4 camera_world_position;
        camera_world_position.x=camera->GetPosition()->x;
        camera_world_position.y=camera->GetPosition()->y;
        camera_world_position.z=camera->GetPosition()->z;
        camera_world_position.w=1.0f;
        if (blended_matrices)
        {
            bVector4 pelvis_pos=blended_matrices[1].v3;
            eMulVector(&pelvis_pos,frame_matrix,&pelvis_pos);
            bMatrix4 moved_frame_matrix;
            PcCopyMatrix4(&moved_frame_matrix,frame_matrix);
            moved_frame_matrix.v3=pelvis_pos;
            AdjustQuickDynamicLight(&ShaperLightsCharacters,
                reinterpret_cast<bVector3*>(&camera_world_position));
            elSetupLightContext(light_context,&ShaperLightsCharacters,&moved_frame_matrix,
                camera->GetCameraMatrix(),&camera_world_position,view);
            ShaperLightsCharacters.NumOverideSlots=0;
        }
        else
            elSetupLightContext(light_context,&ShaperLightsCarsInGame,frame_matrix,
                camera->GetCameraMatrix(),&camera_world_position,view);
    }
    if (mLightMaterial)
        render_model->ReplaceLightMaterial(mLightMaterialSkinHash,mLightMaterial);
    view->Render(render_model,frame_matrix,light_context,0,blended_matrices);
}
#pragma inline_depth()

// PC007536B0..007538C9. LastRenderFrame is written before visibility tests;
// LastVisibleFrame changes only after the actual model/hierarchy submission.
void WorldModel::Render(eView* view,int exc_flag)
{
    if (mLastRenderFrame!=eFrameCounter)
    {
        mDistanceToGameView=999999.0f;
        mLastRenderFrame=eFrameCounter;
    }
    CameraMover* mover=view->GetCameraMover();
    if (mover && (view->ID==1 || view->ID==2 || view->ID==3))
    {
        const bMatrix4* matrix=pSpaceNode ? pSpaceNode->GetLocalMatrix() : &mMatrix;
        const bVector3* position=mover->GetPosition();
        const float x=position->x-matrix->v3.x;
        const float y=position->y-matrix->v3.y;
        const float z=position->z-matrix->v3.z;
        const float distance=std::sqrt(z*z+y*y+x*x);
        if (!(mDistanceToGameView<distance))
            mDistanceToGameView=static_cast<float>(distance);
    }
    eModel* render_model=pModel;
    if (!render_model && mHeirarchy)
        render_model=mHeirarchy->GetNodes()[mHeirarchyIndex].mModel;
    if (exc_flag&0x800)
    {
        if (!pReflectionModel)
            return;
        render_model=pReflectionModel;
    }
    if (!render_model || !render_model->Solid)
        return;
    if (exc_flag&0x200000)
    {
        if (!pcFlag2D)
            return;
        if (exc_flag&0x2000)
        {
            if (render_model->Solid->NumBones)
                return;
        }
        else if (!render_model->Solid->NumBones)
            return;
    }
    bMatrix4* blended_matrices=0;
    bMatrix4* matrix;
    bMatrix4 clip_matrix;
    if (pSpaceNode)
    {
        matrix=pSpaceNode->GetWorldMatrix();
        blended_matrices=pSpaceNode->GetBlendingMatrices();
        if (!pcVideoSettingsWords[8])
        {
            if (blended_matrices)
                return;
            PcCopyMatrix4(&clip_matrix,matrix);
        }
        else if (blended_matrices)
            bMulMatrix(&clip_matrix,matrix,blended_matrices+1);
        else
            PcCopyMatrix4(&clip_matrix,matrix);
    }
    else
    {
        matrix=&mMatrix;
        PcCopyMatrix4(&clip_matrix,matrix);
    }
    const int pixel_min_size=view->PixelMinSize;
    if (view->GetPixelSize(reinterpret_cast<const bVector3*>(&clip_matrix.v3),35.0f)<pixel_min_size)
        return;
    if (view->GetVisibleState(render_model,&clip_matrix)==EVISIBLESTATE_NOT)
        return;
    if (mHeirarchy)
        RenderNode(mHeirarchy,mHeirarchyIndex,view,exc_flag,blended_matrices,matrix);
    else
        RenderModel(render_model,view,exc_flag,blended_matrices,matrix);
    mLastVisibleFrame=eFrameCounter;
}

// PC007538D0..007539CB. Original split-screen and inside-box filters run
// before each model's Render, followed by the original animation-effects call.
#pragma auto_inline(off)
void RenderWorldModels(eView* view,int exc_flag)
{
    const bool split_screen=eGetCurrentViewMode()==static_cast<EVIEWMODE>(3);
    for (WorldModel* w=WorldModelList.GetHead();w!=WorldModelList.EndOfList();w=w->GetNext())
    {
        if (!w->IsEnabled() || (split_screen && !w->CanRenderInSplitScreen()))
            continue;
        if (w->InvisibleInside())
        {
            bMatrix4 matrix;
            PcCopyBasisAndPositionMatrix4(&matrix,w->GetMatrix(),w->GetPosition());
            eInvertTransformationMatrix(&matrix,&matrix);
            bVector3 camera_pos,box_min,box_max;
            w->GetLocalBoundingBox(&box_min,&box_max);
            eMulVector(&camera_pos,&matrix,view->pCamera->GetPosition());
            if (bBoundingBoxIsInside(&box_min,&box_max,&camera_pos,0.0f))
                continue;
        }
        w->Render(view,exc_flag);
    }
    RenderAnimSceneEffects(view,exc_flag);
}
#pragma auto_inline(on)
