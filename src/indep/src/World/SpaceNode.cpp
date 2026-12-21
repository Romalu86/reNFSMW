#include <new>
#include "SpaceNode.hpp"
#include "../../bware/inc/bware.hpp"

SlotPool* SpaceNodeSlotPool=0;
bTList<SpaceNode> SpaceNodeTrashList;

SpaceNode::~SpaceNode()
{
    RemoveAllChildren();
    RemoveFromParent();
}
void SpaceNode::SetName(const char* name)
{
    if (name)
    {
        unsigned int hash=bStringHash(name);
        Name=name;NameHash=hash;
    }
    else { Name=0;NameHash=0; }
}
void SpaceNode::SetParent(SpaceNode* new_parent)
{
    if (new_parent!=Parent)
    {
        RemoveFromParent();
        if (new_parent) new_parent->AddChild(this);
    }
}
void SpaceNode::AddChild(SpaceNode* child)
{
    ChildrenList.AddTail(child);
    child->Parent=this;
    Lock();
}
void SpaceNode::RemoveAllChildren()
{
    while (!ChildrenList.IsEmpty())
        RemoveChild(static_cast<SpaceNode*>(ChildrenList.HeadNode.Next));
}
void SpaceNode::Unlock()
{
    if (--ReferenceCount==0)
    {
        RemoveFromParent();
        SpaceNodeTrashList.AddTail(this);
    }
}
void SpaceNode::ReallySetDirty()
{
    Dirty=1;
    bNode* end=&ChildrenList.HeadNode;
    for (SpaceNode* node=static_cast<SpaceNode*>(ChildrenList.HeadNode.Next);
         node!=static_cast<SpaceNode*>(end);
         node=static_cast<SpaceNode*>(node->Next))
        node->SetDirty();
}
void SpaceNode::SetWorldVelocity(bVector3* velocity)
{
    bVector3* out=&WorldVelocity;
    float y=velocity->y,z=velocity->z;
    out->x=velocity->x;out->y=y;out->z=z;
    SetDirty();
}
#pragma optimize("y", off)
void DeleteSpaceNode(SpaceNode* space_node) { space_node->Unlock(); }
#pragma optimize("", on)
void ServiceSpaceNodes()
{
    while (SpaceNodeTrashList.HeadNode.Next!=&SpaceNodeTrashList.HeadNode)
        delete static_cast<SpaceNode*>(SpaceNodeTrashList.RemoveHead());
}
void InitSpaceNodes()
{
    SpaceNodeSlotPool=bNewSlotPool(256,80,"SpaceNodeSlotPool",0);
}
void CloseSpaceNodes()
{
    bDeleteSlotPool(SpaceNodeSlotPool);
    SpaceNodeSlotPool=0;
}

// PC007477F0..00747946. Parent getters deliberately retain their dirty
// checks at each native use. Angular velocities and timestamps are untouched.
void SpaceNode::Update()
{
    if (Parent)
    {
        bMulMatrix(&WorldMatrix,Parent->GetWorldMatrix(),&LocalMatrix);
        __declspec(align(16)) bVector3 rotated_velocity;
        bMulMatrix(&rotated_velocity,Parent->GetWorldMatrix(),&LocalVelocity);
        const bMatrix4* parent_matrix=Parent->GetWorldMatrix();
        const float parent_y=parent_matrix->v3.y,parent_z=parent_matrix->v3.z;
        rotated_velocity.x-=parent_matrix->v3.x;
        rotated_velocity.y-=parent_y;
        rotated_velocity.z-=parent_z;
        const bVector3* parent_velocity=Parent->GetWorldVelocity();
        const long double x=static_cast<float>(rotated_velocity.x)+parent_velocity->x;
        const long double y=static_cast<float>(rotated_velocity.y)+parent_velocity->y;
        static_cast<volatile bVector3&>(rotated_velocity).z=rotated_velocity.z+parent_velocity->z;
        static_cast<volatile SpaceNode*>(this)->WorldVelocity.z=static_cast<volatile bVector3&>(rotated_velocity).z;
        static_cast<volatile SpaceNode*>(this)->WorldVelocity.x=static_cast<float>(x);
        static_cast<volatile SpaceNode*>(this)->WorldVelocity.y=static_cast<float>(y);
    }
    else
    {
        PcCopyMatrix4(&WorldMatrix,&LocalMatrix);
        const double y=static_cast<volatile SpaceNode*>(this)->LocalVelocity.y,z=static_cast<volatile SpaceNode*>(this)->LocalVelocity.z;
        const float x=LocalVelocity.x;
        static_cast<volatile SpaceNode*>(this)->WorldVelocity.x=x;
        WorldVelocity.y=y;
        WorldVelocity.z=z;
    }
    static_cast<volatile SpaceNode*>(this)->Dirty=0;
}

// Whole PC007592E0..007593D7. Do not initialize fields untouched by the
// original constructor (name/hash/timestamp/pad/world matrix/velocity).
SpaceNode::SpaceNode(SpaceNode* parent)
{
    ReferenceCount=0;
    Dirty=1;
    bNode* end=&ChildrenList.HeadNode;
    { const bVector4 row = {1.0f,0.0f,0.0f,0.0f}; LocalMatrix.v0 = row; }
    { const bVector4 row = {0.0f,1.0f,0.0f,0.0f}; LocalMatrix.v1 = row; }
    { const bVector4 row = {0.0f,0.0f,1.0f,0.0f}; LocalMatrix.v2 = row; }
    { const bVector4 row = {0.0f,0.0f,0.0f,1.0f}; LocalMatrix.v3 = row; }
    LocalVelocity.x=LocalVelocity.y=LocalVelocity.z=0.0f;
    LocalAngularVelocity.x=LocalAngularVelocity.y=LocalAngularVelocity.z=0.0f;
    WorldAngularVelocity.x=WorldAngularVelocity.y=WorldAngularVelocity.z=0.0f;
    Parent=0;
    SetParent(parent);
    BlendingMatrices=0;
}

// Whole PC00759410..00759468. Native null allocation still reaches Lock;
// retain that original failure behavior rather than adding a fallback.
SpaceNode* CreateSpaceNode(SpaceNode* parent)
{
    SpaceNode* node=new SpaceNode(parent);
    node->Lock();
    return node;
}
