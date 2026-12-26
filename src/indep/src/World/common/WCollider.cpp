#include "../../Identifiers/WorldFlags.hpp"
#include "../WCollider.h"
#include "../WWorld.h"
#include <new>

UTL::Std::map<unsigned int,WCollider*> WCollider::fWuidMap;

extern "C" float rsqrt(float x);

static void CalcNewRegionSizeFromRequested(bool useLastData,const UMath::Vector3& reqPos,float reqRad,
    const UMath::Vector3& oldPos,float oldRad,const UMath::Vector3& lastPos,UMath::Vector3& pos,float& rad);

WCollider::WCollider(eColliderShape colliderShape,unsigned int typeMask,unsigned int exclusionMask)
    : fRequestedPosition(UMath::Vector3::kZero),fRequestedRadius(0),
      fLastRequestedPosition(UMath::Vector3::kZero),fLastRequestedRadius(0),
      fPosition(UMath::Vector3::kZero),fRadius(0),fLastRefreshedPosition(UMath::Vector3::kZero),
      fRegionInitialized(false),fColliderShape(colliderShape),fTypeMask(typeMask),fRefCount(0),fWorldID(0),fExclusionFlags(exclusionMask)
{ ReserveLists(typeMask); }

WCollider::~WCollider() { Clear(); }

bool WCollider::Validate() const { return (fRegionInitialized) ? true : false; }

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

bool WCollider::InRegion(const UMath::Vector3& point,float radius) const
{
    float available=fRadius-radius;
    if(available<0.0f)return false;
    float z=point.z-fPosition.z;
    float y=point.y-fPosition.y;
    float x=point.x-fPosition.x;
    return (x*x+y*y)+z*z<available*available;
}

unsigned int WCollider::GetUpdateMask(const UMath::Vector4* segment)
{
    unsigned int mask=fTypeMask&WORLD_COLLIDER_ALWAYS_UPDATE;
    if(!fRegionInitialized||!InRegion(segment))mask|=fTypeMask&WORLD_COLLIDER_REGION_UPDATE;
    return mask;
}
unsigned int WCollider::GetUpdateMask(const UMath::Vector3& point,float radius)
{
    unsigned int mask=fTypeMask&WORLD_COLLIDER_ALWAYS_UPDATE;
    if(!fRegionInitialized||!InRegion(point,radius))mask|=fTypeMask&WORLD_COLLIDER_REGION_UPDATE;
    return mask;
}

#pragma inline_depth(0)
void WCollider::Refresh(const UMath::Vector3& point,float radius,bool predictiveSizing)
{
    if(!WWorld::Get().IsValid()) { EmptyLists(28);return; }
    unsigned int mask=GetUpdateMask(point,radius);
    if(mask)
    {
        EmptyLists(mask);ReserveLists(mask);
        if(mask==fTypeMask)
        {
            fRequestedPosition=point;fRequestedRadius=radius;
            if(predictiveSizing)
                CalcNewRegionSizeFromRequested(fRegionInitialized,fRequestedPosition,radius,
                    fLastRequestedPosition,fLastRequestedRadius,fLastRefreshedPosition,fPosition,fRadius);
            else { fPosition=fRequestedPosition;fRadius=fRequestedRadius*1.1f; }
        }
        PrepareRegion(mask);
    }
    if(predictiveSizing)
    {
        fLastRefreshedPosition=point;fLastRequestedPosition=point;fLastRequestedRadius=radius;
    }
}
#pragma inline_depth()

#pragma auto_inline(off)
void WCollider::Clear()
{
    if(fRegionInitialized)
    {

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

bool WCollider::IsEmpty() const { return fInstanceCacheList.empty()&&fBarrierList.empty(); }

void WCollider::InvalidateAllCachedData()
{
    WCollider* const* i=GetList().begin();
    WCollider* const* end=GetList().end();
    for(;i!=end;++i) { (*i)->Clear();(*i)->fRegionInitialized=false; }
}

void WCollider::InvalidateIntersectingColliders(const UMath::Vector4& posRad)
{
    for(WCollider* const* i=GetList().begin();i!=GetList().end();++i)
    {
        WCollider& c=**i;
        float x=c.fPosition.x-posRad.x,y=c.fPosition.y-posRad.y,z=c.fPosition.z-posRad.z;
        float distance=rsqrt((x*x+z*z)+y*y);
        if(c.fRadius+posRad.w>distance)c.Clear();
    }
}

#pragma inline_depth(1)
void WCollider::Destroy(WCollider* col)
{
    if(--col->fRefCount) return;
    UTL::Std::map<unsigned int,WCollider*>::iterator iter=fWuidMap.find(col->fWorldID);
    if(iter!=fWuidMap.end()) fWuidMap.erase(iter);
    delete col;
}
#pragma inline_depth()

WCollider* WCollider::Get(unsigned int wuid)
{
    if(wuid)
    {
        UTL::Std::map<unsigned int,WCollider*>::iterator iter=fWuidMap.find(wuid);
        if(iter!=fWuidMap.end()) return iter->second;
    }
    return 0;
}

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

void WCollider::EmptyLists(unsigned int typeMask)
{
    if(typeMask&8u) { fInstanceCacheList.resize(0,0);fTriList.Clear(); }
    if(typeMask&4u) fBarrierList.resize(0);
    if(typeMask&16u) fObbList.resize(0,0);
}

void WCollider::ReserveLists(unsigned int typeMask)
{
    if(typeMask&8u) { fInstanceCacheList.reserve(100);fTriList.reserve(8); }
    if(typeMask&4u) fBarrierList.reserve(25);
    if(typeMask&16u) fObbList.reserve(25);
}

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
