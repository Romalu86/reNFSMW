#pragma once
namespace AnimationSceneRuntime { struct Bindings; }
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <stddef.h>
class ReplaySnapshot;
extern SlotPool* SpaceNodeSlotPool;

#if defined(_MSC_VER)
class __declspec(align(16)) SpaceNodeVirtualBase
{
protected:
    virtual ~SpaceNodeVirtualBase() {}
};
class SpaceNode;

class __declspec(align(16)) SpaceNodeListBase : public bTNode<SpaceNode> {};
class SpaceNode : public SpaceNodeVirtualBase, public SpaceNodeListBase
#else
class SpaceNode : public bTNode<SpaceNode>
#endif
{
    friend struct SpaceNodeLayout;
    friend struct AnimationSceneRuntime::Bindings;
    bTList<SpaceNode> ChildrenList;
    __declspec(align(16)) bMatrix4 WorldMatrix;
    bMatrix4 LocalMatrix;
    bVector3 WorldVelocity,LocalVelocity,WorldAngularVelocity,LocalAngularVelocity;
    unsigned int NameHash;
    const char* Name;
    int ReferenceCount;
    unsigned int LastUpdateTimeStamp;
    SpaceNode* Parent;
    unsigned int Dirty;
    bMatrix4* BlendingMatrices;
    unsigned int pad1;
    void SetDirty() { if (!Dirty) ReallySetDirty(); }
    void ReallySetDirty();
    void Update();
public:
    static void* operator new(size_t size) { return bOMalloc(SpaceNodeSlotPool); }
    static void operator delete(void* memory) { bFree(SpaceNodeSlotPool,memory); }
    SpaceNode(SpaceNode* parent);
    virtual ~SpaceNode();
    void DoSnapshot(ReplaySnapshot* snapshot);
    void SetName(const char* name);
    void SetNameHash(unsigned int name_hash) { NameHash=name_hash; }
    unsigned int GetNameHash() { return NameHash; }
    const char* GetName();
    SpaceNode* GetParent() { return Parent; }
    void SetParent(SpaceNode* new_parent);
    void RemoveFromParent();
    void AddChild(SpaceNode* child);
    void RemoveChild(SpaceNode* child);
    void RemoveAllChildren();
    bMatrix4* GetWorldMatrix() { if (Dirty) Update();return &WorldMatrix; }
    bVector3* GetWorldVelocity() { if (Dirty) Update();return &WorldVelocity; }
    bVector3* GetWorldAngularVelocity();
    bMatrix4* GetLocalMatrix() { return &LocalMatrix; }
    bVector3* GetLocalVelocity();
    bVector3* GetLocalAngularVelocity();
    bMatrix4* GetBlendingMatrices() { return BlendingMatrices; }
    void SetBlendingMatrices(bMatrix4* matrix) { BlendingMatrices=matrix; }
    void SetWorldMatrix(bMatrix4* matrix);
    void SetWorldVelocity(bVector3* velocity);

    void SetLocalMatrix(bMatrix4* matrix)
    {
        PcCopyMatrix4(&LocalMatrix, matrix);
        SetDirty();
    }
    void SetLocalVelocity(bVector3* velocity)
    {
        bVector3* out=&LocalVelocity;
        float y=velocity->y,z=velocity->z;
        out->x=velocity->x;out->y=y;out->z=z;
        SetDirty();
    }
    void Lock();
    void Unlock();
};
#if defined(_MSC_VER) && defined(_M_IX86)
struct SpaceNodeLayout
{

};
#endif
extern bTList<SpaceNode> SpaceNodeTrashList;
void InitSpaceNodes();
void CloseSpaceNodes();
SpaceNode* CreateSpaceNode(SpaceNode* parent);
void DeleteSpaceNode(SpaceNode* space_node);
SpaceNode* FindSpaceNode(unsigned int name_hash,SpaceNode* parent);
void ServiceSpaceNodes();

inline void SpaceNode::Lock() { ++ReferenceCount; }

__forceinline void SpaceNode::RemoveChild(SpaceNode* child)
{
    child=static_cast<SpaceNode*>(child->Remove());
    child->Parent=0;
    Unlock();
}
__forceinline void SpaceNode::RemoveFromParent()
{
    if (Parent) Parent->RemoveChild(this);
}
