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

// Original named layout plus the registered PC-only byte at+0x2D. Its original
// spelling remains unknown; pcFlag2D records the observed storage without a name claim.
class WorldModel : public bTNode<WorldModel>
{
    friend struct VC71Stage18EmissionAccess;
public:
    WorldModel(unsigned int name_hash,bMatrix4* matrix,bool add_lighting);
    WorldModel(unsigned int* lod_name_hash,bMatrix4* matrix,bool add_lighting);
    WorldModel(SpaceNode*,unsigned int*,bool);
    WorldModel(const ModelHeirarchy*,unsigned int,bool);
    ~WorldModel();
    static void* operator new(size_t) { return bOMalloc(WorldModelSlotPool); }
    static void operator delete(void* memory) { bFree(WorldModelSlotPool,memory); }
    // PC005E29F0..005E2A3D; original own definition in WorldModel.hpp.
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
    void GetLocalBoundingBox(bVector3*,bVector3*);
    void AttachReplacementTextureTable(eReplacementTextureTable*,int);
    void RenderNode(const ModelHeirarchy*,unsigned int,eView*,int,bMatrix4*,const bMatrix4*);
    void RenderModel(eModel*,eView*,int,bMatrix4*,const bMatrix4*);
    void Render(eView* view,int exc_flag);
    void SetEnabledFlag(bool enabled) { mEnabled = enabled; }
    void SetAddLighting(bool enabled) { mAddLighting = enabled; }
private:
    // PC implementation recovered; exact original name/address binding is provisional.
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
    // Provisional PC-only field: visibility was an unproved declaration choice.
    // Native GIcon construction writes this byte at+2D directly.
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
