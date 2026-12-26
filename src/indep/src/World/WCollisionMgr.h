#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../World/WCollision.h"
#include "../../libs/support/utility/UTLVector.h"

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

    void SetSurfaceExclusionMask(unsigned int surfaceExclusionMask);unsigned int GetSurfaceExclusionMask();
    void SetPrimitiveMask(unsigned int primitiveMask);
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
        WorldCollisionInfo();
        bool HitSomething() const { return fType!=0; }
    };
    void ClosestCollisionInfo(const UMath::Vector4* seg,const WorldCollisionInfo& first,const WorldCollisionInfo& second,WorldCollisionInfo& result);
    bool GetWorldHeightAtPoint(const UMath::Vector3& pt,float& height,UMath::Vector3* normal);
    bool GetWorldHeightAtPointRigorous(const UMath::Vector3& pt,float& height,UMath::Vector3* normal);
    void BuildGeomFromWorldObb(const WCollisionObject& object,float dt,Dynamics::Collision::Geometry& geom,UMath::Vector3& vel,WSurface& surface);
    int CheckHitWorld(const UMath::Vector4* inputSeg,WorldCollisionInfo& cInfo,unsigned int primMask);
    void GetInstanceList(WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,float radius,bool cylinderTest);
    void GetObjectList(WCollisionObjectList& objectList,const UMath::Vector3& pt,float radius);
    void GetObjectList(WCollisionObjectList& objectList,const UMath::Vector4* seg);
    bool FindFaceInCInst(const UMath::Vector3& pt,const WCollisionInstance& cInst,WCollisionTri& retFace,float& retDist);
    bool FindFaceInCInst(const UMath::Matrix4& vectorMat,const UMath::Vector3& endPt,const WCollisionInstance& cInst,WCollisionTri& retFace,float& retDist);
    class ICollisionHandler
    {
    public:

        virtual bool OnWCollide(const WorldCollisionInfo& cInfo, const UMath::Vector3& cPoint, void* userdata) = 0;
    };

    bool Collide(Dynamics::Collision::Geometry* geom,const WCollisionInstanceCacheList* instanceList,ICollisionHandler* results,void* userdata);
    bool Collide(Dynamics::Collision::Geometry* geom,const WCollisionBarrierList* barrierList,ICollisionHandler* results,void* userdata,bool force_single_sided);
private:
    friend struct WorldQueryBindings;

    friend class WCollider;
    bool GetWorldNormal(const WCollisionInstanceCacheList* instList,const WCollisionBarrierList* barrierList,const UMath::Vector4* seg,WorldCollisionInfo& cInfo);

    bool GetBarrierNormal(const WCollisionInstanceCacheList& instances,const UMath::Vector4* segment,WorldCollisionInfo& info);
    bool FindFaceInTriStrip(const UMath::Matrix4& vectorMat,const UMath::Vector3& pt,const WCollisionStripSphere* sp,const WCollisionStrip* strip,float& faceY,WCollisionTri& retFace);
    void GetBarrierList(WCollisionBarrierList& barrierList,const UMath::Vector3& pos,float radius);
    bool GetBarrierNormal(const WCollisionBarrierList& barrierList,const UMath::Vector4* testSegment,WorldCollisionInfo& cInfo);
    void GetObjectListGuts(const UTL::Vector<unsigned int,16>& nodeInds,WCollisionObjectList& objectList,const UMath::Vector3& pt,float radius);
    void GetInstanceListGuts(const UTL::Vector<unsigned int,16>& nodeInds,WCollisionInstanceCacheList& instList,const UMath::Vector3& inPt,float radius,bool cylinderTest);
    void GetInstanceListGuts(const UTL::Vector<unsigned int,16>& nodeInds,WCollisionInstanceCacheList& instList,const UMath::Vector4* seg);
    void GetInstanceList(WCollisionInstanceCacheList& instList,const UMath::Vector4* seg);
    void GetTriList(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,float radius,WCollisionTriList& triList);
    void GetBarrierList(WCollisionBarrierList& barrierList,const WCollisionInstanceCacheList& instList,const UMath::Vector3& pos,float radius);
    bool FindFaceInTriStrip(const UMath::Vector3& pt,const WCollisionStripSphere* sp,const WCollisionStrip* strip,WCollisionTri& retFace);
    bool GetClosestIntersectingBarrier(const WCollisionBarrierList& barrierList,const UMath::Vector4* testSegment,WorldCollisionInfo& cInfo);
    unsigned int fSurfaceExclusionMask,fPrimitiveMask;
};

inline WCollisionMgr::WorldCollisionInfo::WorldCollisionInfo()
    : fBle(), fObj(0), fDist(0.0f), fAnimated(0), fType(0), fPad(0), fCInst(0)
{
    fCollidePt.x=0.0f; fCollidePt.y=0.0f; fCollidePt.z=0.0f; fCollidePt.w=1.0f;
    fNormal.x=0.0f; fNormal.y=0.0f; fNormal.z=0.0f; fNormal.w=1.0f;
}
