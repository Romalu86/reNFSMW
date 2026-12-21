#include "../WCollider.h"
#include "../WWorld.h"
#include <new>

// Original map9B3A08: native C-init88D480 and destructor88EF40 own
// the same12-byte tree used by Get/Create/Destroy. The provider owns its nodes.
UTL::Std::map<unsigned int,WCollider*> WCollider::fWuidMap;
static_assert(sizeof(UTL::Std::map<unsigned int,WCollider*>)==12,"Native collider world-ID map");
extern "C" float rsqrt(float);
// Original free function own WCollider.cpp scope; R26 closes its native normalization dependency.
static void CalcNewRegionSizeFromRequested(bool,const UMath::Vector3&,float,
    const UMath::Vector3&,float,const UMath::Vector3&,UMath::Vector3&,float&);

// PC00787420. Original member constructors and ReserveLists are preserved.
WCollider::WCollider(eColliderShape shape,unsigned int mask,unsigned int exclusion)
    : fRequestedPosition(UMath::Vector3::kZero),fRequestedRadius(0),
      fLastRequestedPosition(UMath::Vector3::kZero),fLastRequestedRadius(0),
      fPosition(UMath::Vector3::kZero),fRadius(0),fLastRefreshedPosition(UMath::Vector3::kZero),
      fRegionInitialized(false),fColliderShape(shape),fTypeMask(mask),fRefCount(0),fWorldID(0),fExclusionFlags(exclusion)
{ ReserveLists(mask); }
// PC00783730; remaining operations are original member/base destruction.
WCollider::~WCollider() { Clear(); }
// PC00762F70.
bool WCollider::Validate() const { return (fRegionInitialized) ? true : false; }
// PC00762F80. Both endpoint comparisons are strict; unordered fails.
#pragma optimize("s", on)
bool WCollider::InRegion(const UMath::Vector4* segment) const
{
    float r2=fRadius*fRadius;
    float x=segment[0].x-fPosition.x,y=segment[0].y-fPosition.y,z=segment[0].z-fPosition.z;
    if(!((x*x+y*y)+z*z<r2))return false;
    x=segment[1].x-fPosition.x;y=segment[1].y-fPosition.y;z=segment[1].z-fPosition.z;
    return (x*x+y*y)+z*z<r2;
}
#pragma optimize("", on)
// PC00763000.
bool WCollider::InRegion(const UMath::Vector3& point,float radius) const
{
    float available=fRadius-radius;
    if(available<0.0f)return false;
    float z=point.z-fPosition.z;
    float y=point.y-fPosition.y;
    float x=point.x-fPosition.x;
    return (x*x+y*y)+z*z<available*available;
}
// PC in00789DCD and00789EFD. Object list updates every time.
unsigned int WCollider::GetUpdateMask(const UMath::Vector4* segment)
{
    unsigned int mask=fTypeMask&0x10;
    if(!fRegionInitialized||!InRegion(segment))mask|=fTypeMask&0xC;
    return mask;
}
unsigned int WCollider::GetUpdateMask(const UMath::Vector3& point,float radius)
{
    unsigned int mask=fTypeMask&0x10;
    if(!fRegionInitialized||!InRegion(point,radius))mask|=fTypeMask&0xC;
    return mask;
}
// PC00789EC0. R26 supplies the full named predictive-region dependency.
#pragma inline_depth(0)
void WCollider::Refresh(const UMath::Vector3& point,float radius,bool predictive)
{
    if(!WWorld::Get().IsValid()) { EmptyLists(28);return; }
    unsigned int mask=GetUpdateMask(point,radius);
    if(mask)
    {
        EmptyLists(mask);ReserveLists(mask);
        if(mask==fTypeMask)
        {
            fRequestedPosition=point;fRequestedRadius=radius;
            if(predictive)
                CalcNewRegionSizeFromRequested(fRegionInitialized,fRequestedPosition,radius,
                    fLastRequestedPosition,fLastRequestedRadius,fLastRefreshedPosition,fPosition,fRadius);
            else { fPosition=fRequestedPosition;fRadius=fRequestedRadius*1.1f; }
        }
        PrepareRegion(mask);
    }
    if(predictive)
    {
        fLastRefreshedPosition=point;fLastRequestedPosition=point;fLastRequestedRadius=radius;
    }
}
#pragma inline_depth()
// PC00782A30: original ClearLists is inlined in this entry, own named boundary.
#pragma auto_inline(off)
void WCollider::Clear()
{
    if(fRegionInitialized)
    {
        // Native inlined ClearLists(28) releases capacity before zeroing each container.
        fInstanceCacheList.~WCollisionInstanceCacheList();
        ::new(&fInstanceCacheList) WCollisionInstanceCacheList;
        fTriList.Clear();
        fBarrierList.~WCollisionBarrierList();
        ::new(&fBarrierList) WCollisionBarrierList;
        fObbList.~WCollisionObjectList();
        ::new(&fObbList) WCollisionObjectList;
        fRegionInitialized=false;
    }
}
#pragma auto_inline(on)
// PC007729D0 only tests these two lists; no object-list test is present.
bool WCollider::IsEmpty() const { return fInstanceCacheList.empty()&&fBarrierList.empty(); }
// PC00782B00: end iterator captured before traversal; explicit flag store retained.
void WCollider::InvalidateAllCachedData()
{
    WCollider* const* i=GetList().begin();
    WCollider* const* end=GetList().end();
    for(;i!=end;++i) { (*i)->Clear();(*i)->fRegionInitialized=false; }
}
// PC00783820: squared-distance summation order x,z,y and original rsqrt call.
void WCollider::InvalidateIntersectingColliders(const UMath::Vector4& sphere)
{
    for(WCollider* const* i=GetList().begin();i!=GetList().end();++i)
    {
        WCollider& c=**i;
        float x=c.fPosition.x-sphere.x,y=c.fPosition.y-sphere.y,z=c.fPosition.z-sphere.z;
        float distance=rsqrt((x*x+z*z)+y*y);
        if(c.fRadius+sphere.w>distance)c.Clear();
    }
}

// PC 00785270; full original destruction owner, no new allocation ABI claim.
#pragma inline_depth(1)
void WCollider::Destroy(WCollider* col)
{
    if(--col->fRefCount) return;
    UTL::Std::map<unsigned int,WCollider*>::iterator iter=fWuidMap.find(col->fWorldID);
    if(iter!=fWuidMap.end()) fWuidMap.erase(iter);
    delete col;
}
#pragma inline_depth()

// PC0077CCD0..0077CD01. Lookup does not increment a reference count.
WCollider* WCollider::Get(unsigned int wuid)
{
    if(wuid)
    {
        UTL::Std::map<unsigned int,WCollider*>::iterator iter=fWuidMap.find(wuid);
        if(iter!=fWuidMap.end()) return iter->second;
    }
    return 0;
}

// PC00787580..00787667. Zero world IDs bypass both lookup and insertion.
WCollider* WCollider::Create(unsigned int wuid,eColliderShape shape,unsigned int typeCheckMask,unsigned int exclusionMask)
{
    if(wuid)
    {
        UTL::Std::map<unsigned int,WCollider*>::iterator iter=fWuidMap.find(wuid);
        if(iter!=fWuidMap.end() && iter->second)
        {
            ++iter->second->fRefCount;
            return iter->second;
        }
    }
    WCollider* col=new WCollider(shape,typeCheckMask,exclusionMask);
    ++col->fRefCount;
    col->fWorldID=wuid;
    if(wuid) fWuidMap[wuid]=col;
    return col;
}

// PC0076C500..0076C620; native optimized-register ABI is kept in the audit.
static void CalcNewRegionSizeFromRequested(bool useLastData,const UMath::Vector3& reqPos,float reqRad,
    const UMath::Vector3& oldPos,float oldRad ,const UMath::Vector3& lastPos,UMath::Vector3& pos,float& rad)
{
    float displacement=0.0f;
    bool reset=!useLastData;
    if(useLastData)
    {
        const float x=static_cast<float>(reqPos.x)-oldPos.x;
        const float y=static_cast<float>(reqPos.y)-oldPos.y;
        const float z=static_cast<float>(reqPos.z)-oldPos.z;
        const float distance=rsqrt(static_cast<float>((x*x+z*z)+y*y));
        displacement=static_cast<float>(distance);
        reset=distance>5.0f;
    }
    if(reset)
    {
        pos=reqPos;
        rad=static_cast<float>(static_cast<float>(reqRad)*1.1f);
        return;
    }
    UMath::Vector3 moveVec; moveVec.x=reqPos.x-lastPos.x; moveVec.y=reqPos.y-lastPos.y; moveVec.z=reqPos.z-lastPos.z;
    PcNormalizeUMathVector3Threshold(moveVec,moveVec);
    const float lifeFactor=static_cast<float>(displacement)*2.5f;
    const float x=static_cast<float>(moveVec.x)*lifeFactor;
    const float y=static_cast<float>(moveVec.y)*lifeFactor;
    const float z=static_cast<float>(moveVec.z)*lifeFactor;
    pos.x=static_cast<float>(x+reqPos.x);
    pos.y=static_cast<float>(y+reqPos.y);
    pos.z=static_cast<float>(z+reqPos.z);
    float pc_radius=static_cast<float>(rsqrt(static_cast<float>((z*z+y*y)+x*x)))+reqRad+0.1f;
    rad=static_cast<float>(pc_radius);
    if(pc_radius>25.0f) pc_radius=25.0f;
    rad=static_cast<float>(pc_radius);
}

// PC00782AB0..00782AF6. Ordinary vectors retain capacity; the triangle list releases its blocks.
void WCollider::EmptyLists(unsigned int typeMask)
{
    if(typeMask&8u) { fInstanceCacheList.resize(0,0);fTriList.Clear(); }
    if(typeMask&4u) fBarrierList.resize(0);
    if(typeMask&16u) fObbList.resize(0,0);
}

// PC00781670..007816B4.
void WCollider::ReserveLists(unsigned int typeMask)
{
    if(typeMask&8u) { fInstanceCacheList.reserve(100);fTriList.reserve(8); }
    if(typeMask&4u) fBarrierList.reserve(25);
    if(typeMask&16u) fObbList.reserve(25);
}

// PC00789D90..00789EBA. Each midpoint sum is rounded before multiplication by one half.
#pragma inline_depth(0)
void WCollider::Refresh(const UMath::Vector4* seg)
{
    if(!WWorld::Get().IsValid()) { EmptyLists(28);return; }
    unsigned int updateMask=GetUpdateMask(seg);
    if(updateMask)
    {
        EmptyLists(updateMask);
        ReserveLists(updateMask);
        if(updateMask==fTypeMask)
        {
            fRequestedPosition.x=seg[1].x+seg[0].x;
            fRequestedPosition.y=seg[1].y+seg[0].y;
            fRequestedPosition.z=seg[1].z+seg[0].z;
            fRequestedPosition.x*=0.5f;
            fRequestedPosition.y*=0.5f;
            fRequestedPosition.z*=0.5f;
            const float distance=PcDistanceUMathVector3(fRequestedPosition,*reinterpret_cast<const UMath::Vector3*>(seg));
            fRequestedRadius=distance;
            fLastRequestedRadius=distance;
            fLastRequestedPosition=fRequestedPosition;
            fPosition=fRequestedPosition;
            fRadius=static_cast<float>(static_cast<long double>(distance)*1.1f);
        }
        PrepareRegion(updateMask);
    }
    fLastRefreshedPosition=*reinterpret_cast<const UMath::Vector3*>(seg);
}
#pragma inline_depth()

// Native00789320..007893E0. The original private-list access relationship
// is reconstructed in WCollisionMgr without changing method visibility.
void WCollider::PrepareRegion(unsigned int updateMask)
{
    if (updateMask&12u)
    {
        const bool cullStrips=fColliderShape==kColliderShape_Cylinder;
        WCollisionMgr manager(fExclusionFlags,3);
        manager.GetInstanceList(fInstanceCacheList,fPosition,fRadius,cullStrips);
        if (updateMask&8u)
            manager.GetTriList(fInstanceCacheList,fPosition,fRadius,fTriList);
    }
    if (updateMask&4u)
    {
        fBarrierList.reserve(21);
        WCollisionMgr manager(fExclusionFlags,3);
        manager.GetBarrierList(fBarrierList,fInstanceCacheList,fPosition,fRadius);
    }
    if (updateMask&16u)
    {
        WCollisionMgr manager(fExclusionFlags,3);
        manager.GetObjectList(fObbList,fPosition,fRadius);
    }
    fRegionInitialized=true;
}
