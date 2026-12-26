#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include <stddef.h>
#include "SpaceNode.hpp"
#include "Scenery.hpp"

class eModel;
struct eLightMaterial;
struct eReplacementTextureTable;
class eView;
extern SlotPool* WorldModelSlotPool;
struct ModelHeirarchy;
class SpaceNode;

class WorldModel : public bTNode<WorldModel>
{
    friend struct WorldMemberBindings;
public:
    WorldModel(unsigned int name_hash,bMatrix4* matrix,bool add_lighting);
    WorldModel(unsigned int* lod_name_hash,bMatrix4* matrix,bool add_lighting);
    WorldModel(SpaceNode* spacenode,unsigned int* lod_name_hash,bool add_lighting);
    WorldModel(const ModelHeirarchy* heirarchy,unsigned int heirarchy_index,bool add_lighting);
    ~WorldModel();
    static void* operator new(size_t size) { return bOMalloc(WorldModelSlotPool); }
    static void operator delete(void* memory) { bFree(WorldModelSlotPool,memory); }

    void SetMatrix(bMatrix4* matrix)
    {
        if (matrix)
        {
            mEnabled = true;
            if (pSpaceNode)
                pSpaceNode->SetLocalMatrix(matrix);
            else
                PcCopyMatrix4(&mMatrix, matrix);
        }
        else
            mEnabled = false;
    }
    bMatrix4* GetMatrix() { return pSpaceNode?pSpaceNode->GetLocalMatrix():&mMatrix; }
    bVector3* GetPosition() { return reinterpret_cast<bVector3*>(pSpaceNode?&pSpaceNode->GetLocalMatrix()->v3:&mMatrix.v3); }
    bool IsEnabled() { return mEnabled; }
    bool CanRenderInSplitScreen() { return mRenderInSplitScreen; }
    bool InvisibleInside() { return mInvisibleInside; }
    float DistanceToGameView() const { return mDistanceToGameView; }
    unsigned int GetLastVisibleFrame() const { return mLastVisibleFrame; }
    unsigned int GetLastRenderFrame() const { return mLastRenderFrame; }
    void SetChildVisibility(unsigned int state) { mChildVisibility=state; }
    void AttachLightMaterial(eLightMaterial* material,unsigned int skin) { mLightMaterial=material;mLightMaterialSkinHash=skin; }
    eModel* GetModel();
    unsigned int GetNameHash();
    const char* GetName();
    void GetLocalBoundingBox(bVector3* min_ext,bVector3* max_ext);
    void AttachReplacementTextureTable(eReplacementTextureTable* replacement_texture_table,int num_textures);
    void RenderNode(const ModelHeirarchy* heirarchy,unsigned int nodeIndex,eView* view,int exc_flag,bMatrix4* blended_matrices,const bMatrix4* matrix);
    void RenderModel(eModel* render_model,eView* view,int exc_flag,bMatrix4* blended_matrices,const bMatrix4* matrix);
    void Render(eView* view,int exc_flag);
    void SetEnabledFlag(bool enabled) { mEnabled = enabled; }
    void SetAddLighting(bool enabled) { mAddLighting = enabled; }
private:

    void Construct(SpaceNode* spacenode,bMatrix4* matrix,const ModelHeirarchy* heirarchy,unsigned int heirarchy_index,bool add_lighting);
    eModel* pModel;
    eModel* pReflectionModel;
    const ModelHeirarchy* GetHeirarchy() const { return mHeirarchy; }
    const ModelHeirarchy* mHeirarchy;
    unsigned int mHeirarchyIndex;
    unsigned int mChildVisibility;
    unsigned int mLastVisibleFrame;
    unsigned int mLastRenderFrame;
    float mDistanceToGameView;
    bool mEnabled;
    bool mRenderInSplitScreen;
    bool mInvisibleInside;
    bool mAddLighting;
    unsigned char mDamageLevel;
public:

    bool pcFlag2D;
private:
    SpaceNode* pSpaceNode;
    __declspec(align(16)) bMatrix4 mMatrix;
    eLightMaterial* mLightMaterial;
    unsigned int mLightMaterialSkinHash;
};

extern bTList<WorldModel> WorldModelList;
void InitWorldModels();
void CloseWorldModels();
void RenderWorldModels(eView* view,int exc_flag);
