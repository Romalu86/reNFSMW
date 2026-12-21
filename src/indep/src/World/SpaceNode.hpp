#pragma once
namespace AnimationSceneRuntime { struct Bindings; }
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <stddef.h>
class ReplaySnapshot;
extern SlotPool* SpaceNodeSlotPool;

// Host ABI adapter only, not an original game inheritance assertion. The old
// PC compiler reserves a16-byte primary polymorphic prefix: native7592E0 has
// vptr0, node10, children18 and matrices20/60. Keep the actual bTNode base and
// all original named fields; no invented game field or anonymous padding.
#if defined(_MSC_VER)
class __declspec(align(16)) SpaceNodeVirtualBase
{
protected:
    virtual ~SpaceNodeVirtualBase() {}
};
class SpaceNode;
// MSVC reuses the primary base's tail padding. Align the actual node base
// itself, so its placement is10h and its reused tail starts at18h. This host
// adapter adds no field and makes no original inheritance assertion.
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
    static void* operator new(size_t) { return bOMalloc(SpaceNodeSlotPool); }
    static void operator delete(void* memory) { bFree(SpaceNodeSlotPool,memory); }
    SpaceNode(SpaceNode*);
    virtual ~SpaceNode();
    void DoSnapshot(ReplaySnapshot*);
    void SetName(const char*);
    void SetNameHash(unsigned int hash) { NameHash=hash; }
    unsigned int GetNameHash() { return NameHash; }
    const char* GetName();
    SpaceNode* GetParent() { return Parent; }
    void SetParent(SpaceNode*);
    void RemoveFromParent();
    void AddChild(SpaceNode*);
    void RemoveChild(SpaceNode*);
    void RemoveAllChildren();
    bMatrix4* GetWorldMatrix() { if (Dirty) Update();return &WorldMatrix; }
    bVector3* GetWorldVelocity() { if (Dirty) Update();return &WorldVelocity; }
    bVector3* GetWorldAngularVelocity();
    bMatrix4* GetLocalMatrix() { return &LocalMatrix; }
    bVector3* GetLocalVelocity();
    bVector3* GetLocalAngularVelocity();
    bMatrix4* GetBlendingMatrices() { return BlendingMatrices; }
    void SetBlendingMatrices(bMatrix4* matrix) { BlendingMatrices=matrix; }
    void SetWorldMatrix(bMatrix4*);
    void SetWorldVelocity(bVector3*);
    // PC inline005E2A05..005E2A22; original-name binding provisional.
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
    static_assert(sizeof(SpaceNodeVirtualBase)==0x10,"Native polymorphic prefix extent");
    static_assert(__alignof(SpaceNodeListBase)==0x10,"Native node placement alignment");
    static_assert(sizeof(SpaceNode)==0x100,"Native slot allocation size");
    static_assert(offsetof(SpaceNode,Next)==0x10 && offsetof(SpaceNode,Prev)==0x14,"Native node base");
    static_assert(offsetof(SpaceNode,ChildrenList)==0x18,"Native child sentinel");
    static_assert(offsetof(SpaceNode,WorldMatrix)==0x20 && offsetof(SpaceNode,LocalMatrix)==0x60,"Native matrices");
    static_assert(offsetof(SpaceNode,WorldVelocity)==0xA0 && offsetof(SpaceNode,LocalVelocity)==0xB0,"Native velocities");
    static_assert(offsetof(SpaceNode,WorldAngularVelocity)==0xC0 && offsetof(SpaceNode,LocalAngularVelocity)==0xD0,"Native angular velocities");
    static_assert(offsetof(SpaceNode,NameHash)==0xE0 && offsetof(SpaceNode,Name)==0xE4,"Native name cells");
    static_assert(offsetof(SpaceNode,ReferenceCount)==0xE8 && offsetof(SpaceNode,LastUpdateTimeStamp)==0xEC,"Native reference/time cells");
    static_assert(offsetof(SpaceNode,Parent)==0xF0 && offsetof(SpaceNode,Dirty)==0xF4,"Native hierarchy/dirty cells");
    static_assert(offsetof(SpaceNode,BlendingMatrices)==0xF8 && offsetof(SpaceNode,pad1)==0xFC,"Original named tail fields");
};
#endif
extern bTList<SpaceNode> SpaceNodeTrashList;
void InitSpaceNodes();
void CloseSpaceNodes();
SpaceNode* CreateSpaceNode(SpaceNode*);
void DeleteSpaceNode(SpaceNode*);
SpaceNode* FindSpaceNode(unsigned int,SpaceNode*);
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
