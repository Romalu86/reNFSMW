#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../World/WCollision.h"
#include "../../libs/support/utility/UTLVector.h"
// Original nested interface: FDR0 006FB498. No invented virtual destructor.
// Collision payload remains forward declared; the original manager itself has two named words.
struct WCollisionInstanceCacheList;
struct WCollisionBarrierList;
struct WCollisionTriList;
struct WCollisionObjectList;
class WCollider;
namespace Dynamics { namespace Collision { class Geometry; }}
class WCollisionMgr
{
public:
    WCollisionMgr(unsigned int surface_mask,unsigned int primitive_mask)
        : fSurfaceExclusionMask(surface_mask),fPrimitiveMask(primitive_mask) {}
    
    void SetSurfaceExclusionMask(unsigned int);unsigned int GetSurfaceExclusionMask();
    void SetPrimitiveMask(unsigned int);
    bool SurfacePassesExclusion(const WSurface& surface) const
    { return (surface.Flags()&fSurfaceExclusionMask)==0; }
    bool StripPassesExclusion(const WCollisionStrip& strip) const
    { return (strip.Flags()&fSurfaceExclusionMask)==0; }
    bool InstancePassesExclusion(const WCollisionInstance& instance) const
    { return (instance.fFlags&fSurfaceExclusionMask)==0; }
    struct WorldCollisionInfo {
        UMath::Vector4 fCollidePt,fNormal;
        WCollisionBarrierListEntry fBle;
        const WCollisionObject* fObj;
        float fDist;
        unsigned char fAnimated,fType;
        unsigned short fPad;
        const WCollisionInstance* fCInst;
        WorldCollisionInfo(); // R25 native body004048C0; exact original definition binding provisional.
        bool HitSomething() const { return fType!=0; }
    };
    void ClosestCollisionInfo(const UMath::Vector4*,const WorldCollisionInfo&,const WorldCollisionInfo&,WorldCollisionInfo&);
    bool GetWorldHeightAtPoint(const UMath::Vector3& pt,float& height,UMath::Vector3* normal);
    bool GetWorldHeightAtPointRigorous(const UMath::Vector3& pt,float& height,UMath::Vector3* normal);
    void BuildGeomFromWorldObb(const WCollisionObject&,float,Dynamics::Collision::Geometry&,UMath::Vector3&,WSurface&);
    int CheckHitWorld(const UMath::Vector4*,WorldCollisionInfo&,unsigned int);
    void GetInstanceList(WCollisionInstanceCacheList&,const UMath::Vector3&,float,bool);
    void GetObjectList(WCollisionObjectList&,const UMath::Vector3&,float);
    void GetObjectList(WCollisionObjectList&,const UMath::Vector4*);
    bool FindFaceInCInst(const UMath::Vector3&,const WCollisionInstance&,WCollisionTri&,float&);
    bool FindFaceInCInst(const UMath::Matrix4&,const UMath::Vector3&,const WCollisionInstance&,WCollisionTri&,float&);
    class ICollisionHandler
    {
    public:
        
        virtual bool OnWCollide(const WorldCollisionInfo&, const UMath::Vector3&, void*) = 0;
    };
    // Original four-argument overload, distinct from the BarrierList overload with a fifth bool.
    bool Collide(Dynamics::Collision::Geometry*,const WCollisionInstanceCacheList*,ICollisionHandler*,void*);
    bool Collide(Dynamics::Collision::Geometry*,const WCollisionBarrierList*,ICollisionHandler*,void*,bool);
private:
    friend struct WorldQueryBindings;
    // PrepareRegion calls these private list builders in both supplied
    // binaries. A member-specific friend cannot be declared here because
    // WCollider itself needs the nested WorldCollisionInfo type above.
    // Restore that access relation; the original friend syntax is unproved.
    friend class WCollider;
    bool GetWorldNormal(const WCollisionInstanceCacheList*,const WCollisionBarrierList*,const UMath::Vector4*,WorldCollisionInfo&);
    // Own PS2 procedure01900838; distinct instance-cache overload7732B0.
    bool GetBarrierNormal(const WCollisionInstanceCacheList&,const UMath::Vector4*,WorldCollisionInfo&);
    bool FindFaceInTriStrip(const UMath::Matrix4&,const UMath::Vector3&,const WCollisionStripSphere*,const WCollisionStrip*,float&,WCollisionTri&);
    void GetBarrierList(WCollisionBarrierList&,const UMath::Vector3&,float);
    bool GetBarrierNormal(const WCollisionBarrierList&,const UMath::Vector4*,WorldCollisionInfo&);
    void GetObjectListGuts(const UTL::Vector<unsigned int,16>&,WCollisionObjectList&,const UMath::Vector3&,float);
    void GetInstanceListGuts(const UTL::Vector<unsigned int,16>&,WCollisionInstanceCacheList&,const UMath::Vector3&,float,bool);
    void GetInstanceListGuts(const UTL::Vector<unsigned int,16>&,WCollisionInstanceCacheList&,const UMath::Vector4*);
    void GetInstanceList(WCollisionInstanceCacheList&,const UMath::Vector4*);
    void GetTriList(const WCollisionInstanceCacheList&,const UMath::Vector3&,float,WCollisionTriList&);
    void GetBarrierList(WCollisionBarrierList&,const WCollisionInstanceCacheList&,const UMath::Vector3&,float);
    bool FindFaceInTriStrip(const UMath::Vector3&,const WCollisionStripSphere*,const WCollisionStrip*,WCollisionTri&);
    bool GetClosestIntersectingBarrier(const WCollisionBarrierList&,const UMath::Vector4*,WorldCollisionInfo&);
    unsigned int fSurfaceExclusionMask,fPrimitiveMask;
};

// R25: native004048C0..00404962. Both initial vectors are (0,0,0,1), not all-zero.
inline WCollisionMgr::WorldCollisionInfo::WorldCollisionInfo()
    : fBle(), fObj(0), fDist(0.0f), fAnimated(0), fType(0), fPad(0), fCInst(0)
{
    fCollidePt.x=0.0f; fCollidePt.y=0.0f; fCollidePt.z=0.0f; fCollidePt.w=1.0f;
    fNormal.x=0.0f; fNormal.y=0.0f; fNormal.z=0.0f; fNormal.w=1.0f;
}
