#pragma once
#include "WCollisionSTL.h"
#include "../../libs/support/utility/UListable.h"
#include "../../libs/support/utility/FastMem.h"
#include "../world/WCollisionMgr.h"
class WWorldPos;
// PC98-byte original named layout; embedded historical STL representations
// remain an ABI dependency. No guessed payload fields or padding are present.
class WCollider : public UTL::Collections::Listable<WCollider,100>
{
    friend struct VC71Stage18EmissionAccess;
public:
    enum eColliderShape { kColliderShape_Sphere=0,kColliderShape_Cylinder=1,kColliderShape_FORCE_INT=2147483647 };
    static void* operator new(std::size_t n) { return gFastMem.Alloc(static_cast<unsigned int>(n),0); }
    static void operator delete(void* p,std::size_t n) { if(p)gFastMem.Free(p,static_cast<unsigned int>(n),0); }
    static WCollider* Get(unsigned int);
    static WCollider* Create(unsigned int,eColliderShape,unsigned int,unsigned int);
    static void Destroy(WCollider*);
    unsigned int GetTypeMask() const;
    void Refresh(const UMath::Vector4*);
    void Refresh(const UMath::Vector3&,float,bool);
    static void InvalidateAllCachedData();
    static void InvalidateIntersectingColliders(const UMath::Vector4&);
    bool GetWorldNormal(const UMath::Vector4*,WCollisionMgr::WorldCollisionInfo&) const;
    bool FindClosestFace(const UMath::Vector3&,WWorldPos&,bool) const;
    unsigned int CalcMinGapToImpact(const UMath::Vector3&,UMath::Vector3&,float,float) const;
    WCollisionBarrierList& GetBarrierList() { return fBarrierList; }
    const WCollisionBarrierList& GetBarrierList() const;
    WCollisionInstanceCacheList& GetInstanceList() { return fInstanceCacheList; }
    const WCollisionInstanceCacheList& GetInstanceList() const;
    WCollisionTriList& GetTriList();
    const WCollisionTriList& GetTriList() const { return fTriList; }
    WCollisionObjectList& GetObbList() { return fObbList; }
    const WCollisionObjectList& GetObbList() const;
    void Clear(); void EmptyLists(unsigned int);bool IsEmpty() const;
private:
    WCollider(eColliderShape,unsigned int,unsigned int);~WCollider();
    void AddRef() { ++fRefCount; } void RemoveRef() { --fRefCount; }
    unsigned int GetUpdateMask(const UMath::Vector4*);
    unsigned int GetUpdateMask(const UMath::Vector3&,float);
    bool Validate() const;
    bool InRegion(const UMath::Vector4*) const;
    bool InRegion(const UMath::Vector3&,float) const;
    void PrepareRegion(unsigned int);void ClearLists(unsigned int);void ReserveLists(unsigned int);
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
