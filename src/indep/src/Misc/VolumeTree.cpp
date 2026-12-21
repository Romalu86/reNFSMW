#include "../world/EventManager.hpp"
#include <cmath>
// PC00651030; independent typed callers LoaderEventManager and LoaderLight.
void vAABBTree::SwapEndian() {}
// Whole original Contains body is inline in QueryLeaf/Helper. Dead leaf00650E70 is support only.
int vAABB::Contains(float x,float y,float z)
{
    if (std::fabs(static_cast<long double>(x)-PositionX)>=ExtentX) return 0;
    if (std::fabs(static_cast<long double>(y)-PositionY)>=ExtentY) return 0;
    if (std::fabs(static_cast<long double>(z)-PositionZ)>=ExtentZ) return 0;
    return 1;
}
// PC00651040; signed child count andindices, first matching leaf, recursive traversal.
vAABB* vAABBTree::QueryLeafHelper(vAABB* aabb,float x,float y,float z)
{
    int num_children=aabb->NumChildren;
    for (int i=0;i<num_children;++i) {
        vAABB* child=&NodeArray[aabb->ChildrenIndicies[i]];
        if (!(std::fabs(x-child->PositionX)>=child->ExtentX)
            && !(std::fabs(y-child->PositionY)>=child->ExtentY)
            && !(std::fabs(z-child->PositionZ)>=child->ExtentZ)) {
            if (child->NumChildren<=0) return child;
            vAABB* result=QueryLeafHelper(child,x,y,z);
            if (result) return result;
        }
    }
    return 0;
}
// PC006510F0. Inclusive NaN path in Contains follows native C0 tests.
vAABB* vAABBTree::QueryLeaf(float x,float y,float z)
{
    if (!NodeArray) return 0;
    if (std::fabs(x-NodeArray->PositionX)>=NodeArray->ExtentX) return 0;
    if (std::fabs(y-NodeArray->PositionY)>=NodeArray->ExtentY) return 0;
    if (std::fabs(z-NodeArray->PositionZ)>=NodeArray->ExtentZ) return 0;
    if (NodeArray->NumChildren<=0) return NodeArray;
    return QueryLeafHelper(NodeArray,x,y,z);
}


void vAABB::Empty()
{
    PositionX=0.0f;PositionY=0.0f;PositionZ=0.0f;
    ExtentX=0.0f;ExtentY=0.0f;ExtentZ=0.0f;
    ParentIndex=0;NumChildren=0;
    for(int i=0;i<10;++i)ChildrenIndicies[i]=0;
}


void vAABB::Create(bVector3* position,bVector3* extent)
{
    const float position_x = position->x, position_y = position->y, position_z = position->z;
    const float extent_x = extent->x, extent_y = extent->y, extent_z = extent->z;
    PositionX = position_x;
    PositionY = position_y;
    PositionZ = position_z;
    ExtentX = extent_x;
    ExtentY = extent_y;
    ParentIndex = 0;
    NumChildren = 0;
    ExtentZ = extent_z;
    for(int i=0;i<10;++i)ChildrenIndicies[i]=0;
}


void vAABB::Create(vSphere* vsphere)
{
    const float position_x = vsphere->PositionX, position_y = vsphere->PositionY, position_z = vsphere->PositionZ;
    const float extent = vsphere->Radius;
    PositionX = position_x;
    PositionY = position_y;
    PositionZ = position_z;
    ExtentX = extent;
    ExtentY = extent;
    ExtentZ = extent;
    ParentIndex = 0;
    NumChildren = 0;
    for(int i=0;i<10;++i)ChildrenIndicies[i]=0;
}


float vAABB::GetVolume()
{ return static_cast<float>(((ExtentZ*ExtentY)*ExtentX)*8.0f); }


int vAABB::Encloses(vAABB* test_aabb)
{
    if(std::fabs(test_aabb->PositionX-PositionX)+test_aabb->ExtentX>=ExtentX)return 0;
    if(std::fabs(test_aabb->PositionY-PositionY)+test_aabb->ExtentY>=ExtentY)return 0;
    if (!(std::fabs(test_aabb->PositionZ-PositionZ)+test_aabb->ExtentZ>=ExtentZ)) return 1;
    return 0;
}


int vAABB::Intersects(vAABB* test_aabb)
{
    const float position_x=PositionX,position_y=PositionY,position_z=PositionZ;
    const float extent_x=ExtentX,extent_y=ExtentY,extent_z=ExtentZ;
    const float tposition_x=test_aabb->PositionX,tposition_y=test_aabb->PositionY,tposition_z=test_aabb->PositionZ;
    const float textent_x=test_aabb->ExtentX,textent_y=test_aabb->ExtentY,textent_z=test_aabb->ExtentZ;
    if(position_x+extent_x<tposition_x-textent_x)return 0;
    if(position_x-extent_x>tposition_x+textent_x)return 0;
    if(position_y+extent_y<tposition_y-textent_y)return 0;
    if(position_y-extent_y>tposition_y+textent_y)return 0;
    if(position_z+extent_z<tposition_z-textent_z)return 0;
    if(position_z-extent_z>tposition_z+textent_z)return 0;
    if(test_aabb->Encloses(this))return 0;
    return !Encloses(test_aabb);
}
