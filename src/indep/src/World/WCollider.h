#pragma once
#include "WCollisionSTL.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include "../world/WCollisionMgr.h"
class WWorldPos;

class WCollider : public UTL::Collections::Listable<WCollider,100>
{
    friend struct WorldMemberBindings;
public:
    enum eColliderShape { kColliderShape_Sphere=0,kColliderShape_Cylinder=1,kColliderShape_FORCE_INT=2147483647 };
    static void* operator new(std::size_t n) { return gFastMem.Alloc(static_cast<unsigned int>(n),0); }
    static void operator delete(void* p,std::size_t n) { if(p)gFastMem.Free(p,static_cast<unsigned int>(n),0); }
    static WCollider* Get(unsigned int wuid);
    static WCollider* Create(unsigned int wuid,eColliderShape shape,unsigned int typeCheckMask,unsigned int exclusionMask);
    static void Destroy(WCollider* col);
    unsigned int GetTypeMask() const;
    void Refresh(const UMath::Vector4* seg);
    void Refresh(const UMath::Vector3& point,float radius,bool predictiveSizing);
    static void InvalidateAllCachedData();
    static void InvalidateIntersectingColliders(const UMath::Vector4& posRad);
    bool GetWorldNormal(const UMath::Vector4* seg,WCollisionMgr::WorldCollisionInfo& cInfo) const;
    bool FindClosestFace(const UMath::Vector3& vector,WWorldPos& wWorldPos,bool includeBackfaces) const;
    unsigned int CalcMinGapToImpact(const UMath::Vector3& pos,UMath::Vector3& adjustVec,float minWallDist,float minTerrainDist) const;
    WCollisionBarrierList& GetBarrierList() { return fBarrierList; }
    const WCollisionBarrierList& GetBarrierList() const;
    WCollisionInstanceCacheList& GetInstanceList() { return fInstanceCacheList; }
    const WCollisionInstanceCacheList& GetInstanceList() const;
    WCollisionTriList& GetTriList();
    const WCollisionTriList& GetTriList() const { return fTriList; }
    WCollisionObjectList& GetObbList() { return fObbList; }
    const WCollisionObjectList& GetObbList() const;
    void Clear(); void EmptyLists(unsigned int typeMask);bool IsEmpty() const;
private:
    WCollider(eColliderShape colliderShape,unsigned int typeMask,unsigned int exclusionMask);~WCollider();
    void AddRef() { ++fRefCount; } void RemoveRef() { --fRefCount; }
    unsigned int GetUpdateMask(const UMath::Vector4* segment);
    unsigned int GetUpdateMask(const UMath::Vector3& point,float radius);
    bool Validate() const;
    bool InRegion(const UMath::Vector4* segment) const;
    bool InRegion(const UMath::Vector3& point,float radius) const;
    void PrepareRegion(unsigned int updateMask);void ClearLists(unsigned int typeMask);void ReserveLists(unsigned int typeMask);
    UMath::Vector3 fRequestedPosition;float fRequestedRadius;
    UMath::Vector3 fLastRequestedPosition;float fLastRequestedRadius;
    UMath::Vector3 fPosition;float fRadius;
    UMath::Vector3 fLastRefreshedPosition;
    WCollisionInstanceCacheList fInstanceCacheList;
    WCollisionBarrierList fBarrierList;
    WCollisionTriList fTriList;
    WCollisionObjectList fObbList;
    bool fRegionInitialized;
    eColliderShape fColliderShape;
    unsigned int fTypeMask,fRefCount,fWorldID,fExclusionFlags;
    static UTL::Std::map<unsigned int,WCollider*> fWuidMap;
};
