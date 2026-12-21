#include "../../world/WCollisionMgr.h"
#include "../WWorldPos.h"
#include "../WWorldMath.h"
#include "../../../libs/support/utility/UTLFastVector.h"
#include "../../../bware/inc/bMath.hpp"

// PC007897C0.
#pragma inline_depth(0)
bool WCollisionMgr::GetWorldHeightAtPoint(const UMath::Vector3& pt,float& height,UMath::Vector3* normal)
{
    WWorldPos temp(0.025f);
    temp.FindClosestFace(pt,true);
    if (!temp.OnValidFace()) return false;
    UMath::Vector3 norm;
    temp.UNormal(&norm);
    height=WWorldMath::GetPlaneY(norm,temp.fFace.fPt0,pt);
    if (normal) *normal=norm;
    return true;
}
#pragma inline_depth()
// PC00789870. First vertical search is reused; fallback endpoints are down2/up1000.
#pragma inline_depth(0)
bool WCollisionMgr::GetWorldHeightAtPointRigorous(const UMath::Vector3& pt,float& height,UMath::Vector3* normal)
{
    if (GetWorldHeightAtPoint(pt,height,normal)) return true;
    UMath::Vector4 seg[2];
    seg[0].x=pt.x;seg[0].y=pt.y-2.0f;seg[0].z=pt.z;seg[0].w=1.0f;
    seg[1].x=pt.x;seg[1].y=pt.y+1000.0f;seg[1].z=pt.z;seg[1].w=1.0f;
    WorldCollisionInfo cInfo;
    WCollisionMgr(0,3).CheckHitWorld(seg,cInfo,1);
    if (cInfo.HitSomething() && cInfo.fType==1) {
        height=cInfo.fCollidePt.y;
        if (normal) {
            normal->x=cInfo.fNormal.x;normal->y=cInfo.fNormal.y;normal->z=cInfo.fNormal.z;
        }
        return true;
    }
    return false;
}
#pragma inline_depth()

#include "../WCollisionSTL.h"
#include "../../physics/dynamics/collision.h"

extern "C" void v3crossprod(const UMath::Vector3*,const UMath::Vector3*,UMath::Vector3*);
extern "C" void v3unit(const UMath::Vector3*,UMath::Vector3*);

// PC 00763D40. Native internal calling convention uses ESI/EAX for the two
// original pointer parameters; no machine-register convention is fabricated.
static void CalcCollisionFaceNormal(UMath::Vector3* norm,UMath::Vector4* facePts)
{
    UMath::Vector3 vecX,vecZ,normal;
    vecX.x=facePts[1].x-facePts[0].x;
    vecX.y=facePts[1].y-facePts[0].y;
    vecX.z=facePts[1].z-facePts[0].z;
    vecZ.x=facePts[0].x-facePts[2].x;
    vecZ.y=facePts[0].y-facePts[2].y;
    vecZ.z=facePts[0].z-facePts[2].z;
    v3crossprod(&vecX,&vecZ,&normal);
    if(normal.x==0.0f && normal.y==0.0f && normal.z==0.0f) {
        norm->x=0.0f;norm->y=1.0f;norm->z=0.0f;
    } else v3unit(&normal,norm);
    if(norm->y<0.0f) {
        norm->x=-norm->x;norm->y=-norm->y;norm->z=-norm->z;
    }
    if(norm->y>=0.99989998340606689453125f) norm->y=0.99989998340606689453125f;
}

// PC 007640A0. The native delta multiplies zero velocity by dt, including
// nonfinite dt; replacing it with a constant zero would change that operation.
void WCollisionMgr::BuildGeomFromWorldObb(const WCollisionObject& object,float dt,Dynamics::Collision::Geometry& geom,UMath::Vector3& vel,WSurface& surface)
{
    surface=object.GetWSurface();
    UMath::Vector3 objPos;
    objPos.x=object.fPosRadius.x;objPos.y=object.fPosRadius.y;objPos.z=object.fPosRadius.z;
    UMath::Vector3 pos=objPos;
    UMath::Matrix4 objMat;
    object.MakeMatrix(objMat,false);
    vel.z=0.0f;vel.y=0.0f;vel.x=0.0f;
    UMath::Vector3 dim;
    dim.x=object.fDimensions.x;dim.y=object.fDimensions.y;dim.z=object.fDimensions.z;
    pos.x=static_cast<float>(static_cast<float>(objMat.v1.x)*dim.y+pos.x);
    pos.y=static_cast<float>(static_cast<float>(objMat.v1.y)*dim.y+pos.y);
    pos.z=static_cast<float>(static_cast<float>(objMat.v1.z)*dim.y+pos.z);
    UMath::Vector3 dP;
    dP.x=dP.y=dP.z=static_cast<float>(static_cast<float>(dt)*0.0f);
    geom.Set(objMat,pos,dim,Dynamics::Collision::Geometry::BOX,dP);
}

// PC 0077A8B0..0077AA27. The static original wPos retains its face cache
// between calls; the segment search's return value is not the validity flag.
#pragma inline_depth(0)
bool WCollisionMgr::GetWorldNormal(const WCollisionInstanceCacheList* instList,
    const WCollisionBarrierList* barrierList,const UMath::Vector4* seg,
    WorldCollisionInfo& cInfo)
{
    WorldCollisionInfo cInfoFaces;
    WorldCollisionInfo cInfoBarrier;
    if(barrierList)
        GetBarrierNormal(*barrierList,seg,cInfoBarrier);
    if(instList)
    {
        static WWorldPos wPos(0.025f);
        wPos.FindClosestFace(*instList,
            reinterpret_cast<const UMath::Vector3&>(seg[0]),
            reinterpret_cast<const UMath::Vector3&>(seg[1]));
        if(wPos.OnValidFace())
        {
            wPos.fFace.PcGetNormal(reinterpret_cast<UMath::Vector3*>(&cInfoFaces.fNormal));
            cInfoFaces.fNormal.w=1.0f;
            float t;
            if(WWorldMath::IntersectSegPlane(
                reinterpret_cast<const UMath::Vector3&>(seg[0]),
                reinterpret_cast<const UMath::Vector3&>(seg[1]),wPos.fFace.fPt0,
                reinterpret_cast<const UMath::Vector3&>(cInfoFaces.fNormal),
                reinterpret_cast<UMath::Vector3&>(cInfoFaces.fCollidePt),t))
            {
                cInfoFaces.fType=1;
                cInfoFaces.fCInst=0;
                cInfoFaces.fAnimated=0;
                const float x=seg[0].x-cInfoFaces.fCollidePt.x;
                const float y=seg[0].y-cInfoFaces.fCollidePt.y;
                const float z=seg[0].z-cInfoFaces.fCollidePt.z;
                const float facing=(z*cInfoFaces.fNormal.z+x*cInfoFaces.fNormal.x)+
                                          y*cInfoFaces.fNormal.y;
                if(facing<0.0f)
                {
                    cInfoFaces.fNormal.x=-cInfoFaces.fNormal.x;
                    cInfoFaces.fNormal.y=-cInfoFaces.fNormal.y;
                    cInfoFaces.fNormal.z=-cInfoFaces.fNormal.z;
                }
            }
        }
    }
    cInfo.fType=0;
    ClosestCollisionInfo(seg,cInfoFaces,cInfoBarrier,cInfo);
    return cInfo.fType!=0;
}
#pragma inline_depth()

// PC 0077AA30..0077AE1E. The four original opposite-corner segments are
// offset by accepted responses. Geometry itself is not moved by this query.
bool WCollisionMgr::Collide(Dynamics::Collision::Geometry* geom,
    const WCollisionInstanceCacheList* instanceList,ICollisionHandler* results,
    void* userdata)
{
    bool hit=false;
    if(!instanceList || instanceList->empty())
        return false;
    static const UMath::Vector4 offsets[4][2]={
        {{-1.0f,-1.0f, 1.0f,1.0f},{ 1.0f, 1.0f,-1.0f,1.0f}},
        {{-1.0f, 1.0f, 1.0f,1.0f},{ 1.0f,-1.0f,-1.0f,1.0f}},
        {{ 1.0f, 1.0f, 1.0f,1.0f},{-1.0f,-1.0f,-1.0f,1.0f}},
        {{ 1.0f,-1.0f, 1.0f,1.0f},{-1.0f, 1.0f,-1.0f,1.0f}}
    };
    const UMath::Vector3& dimensions=geom->GetDimension();
    const UMath::Vector4 dim={dimensions.x,dimensions.y,dimensions.z,1.0f};
    const UMath::Vector3& position=geom->GetPosition();
    const UMath::Vector4 cp={position.x,position.y,position.z,1.0f};
    UMath::Vector4 arms[4][2];
    for(unsigned int i=0;i<4;++i)
    {
        for(unsigned int j=0;j<2;++j)
        {
            UMath::Vector4 tmp;
            tmp.x=dim.x*offsets[i][j].x;
            tmp.y=dim.y*offsets[i][j].y;
            tmp.z=dim.z*offsets[i][j].z;
            tmp.w=1.0f;
            UMath::Vector4 tmp2;
            PcRotateVector4XYZ(reinterpret_cast<const bVector4*>(&tmp),
                reinterpret_cast<const bMatrix4*>(&geom->GetOrientation()),
                reinterpret_cast<bVector4*>(&tmp2));
            arms[i][j].x=static_cast<float>(static_cast<float>(cp.x)+tmp2.x);
            arms[i][j].y=static_cast<float>(static_cast<float>(cp.y)+tmp2.y);
            arms[i][j].z=static_cast<float>(static_cast<float>(cp.z)+tmp2.z);
            arms[i][j].w=1.0f;
        }
    }
    UMath::Vector4 delta=UMath::Vector4::kIdentity;
    UMath::Vector4 seg[2];
    for(unsigned int i=0;i<4;++i)
    {
        seg[0].x=static_cast<float>(static_cast<float>(delta.x)+arms[i][0].x);
        seg[0].y=static_cast<float>(static_cast<float>(delta.y)+arms[i][0].y);
        seg[0].z=static_cast<float>(static_cast<float>(delta.z)+arms[i][0].z);
        seg[1].x=static_cast<float>(static_cast<float>(delta.x)+arms[i][1].x);
        seg[1].y=static_cast<float>(static_cast<float>(delta.y)+arms[i][1].y);
        seg[1].z=static_cast<float>(static_cast<float>(delta.z)+arms[i][1].z);
        WorldCollisionInfo cInfo;
        if(!GetWorldNormal(instanceList,0,seg,cInfo))
            continue;
        if(!results)
            return true;

        const long double firstX=static_cast<float>(seg[0].x)-cInfo.fCollidePt.x;
        const long double firstY=static_cast<float>(seg[0].y)-cInfo.fCollidePt.y;
        const long double firstZ=static_cast<float>(seg[0].z)-cInfo.fCollidePt.z;
        const float secondX=static_cast<float>(static_cast<float>(seg[1].x)-cInfo.fCollidePt.x);
        const long double secondY=static_cast<float>(seg[1].y)-cInfo.fCollidePt.y;
        const long double secondZ=static_cast<float>(seg[1].z)-cInfo.fCollidePt.z;
        const long double firstDistance=(firstX*firstX+firstY*firstY)+firstZ*firstZ;
        const long double secondDistance=(static_cast<float>(secondX)*secondX+
                                           secondY*secondY)+secondZ*secondZ;
        UMath::Vector4 cPoint=secondDistance>firstDistance?seg[0]:seg[1];
        const long double pointX=static_cast<float>(cPoint.x)-cInfo.fCollidePt.x;
        const long double pointY=static_cast<float>(cPoint.y)-cInfo.fCollidePt.y;
        const long double pointZ=static_cast<float>(cPoint.z)-cInfo.fCollidePt.z;
        long double penetration=-((pointZ*cInfo.fNormal.z+pointY*cInfo.fNormal.y)+
                                   pointX*cInfo.fNormal.x);
        if(penetration<0.0f)
        {
            cInfo.fNormal.x=-cInfo.fNormal.x;
            cInfo.fNormal.y=-cInfo.fNormal.y;
            cInfo.fNormal.z=-cInfo.fNormal.z;
            penetration=-penetration;
        }
        cPoint.w=static_cast<float>(penetration);
        cInfo.fNormal.w=static_cast<float>(penetration);
        if(results->OnWCollide(cInfo,reinterpret_cast<const UMath::Vector3&>(cPoint),userdata))
        {
            delta.x=static_cast<float>(static_cast<float>(cInfo.fNormal.x)*cInfo.fNormal.w+delta.x);
            delta.y=static_cast<float>(static_cast<float>(cInfo.fNormal.y)*cInfo.fNormal.w+delta.y);
            delta.z=static_cast<float>(static_cast<float>(cInfo.fNormal.z)*cInfo.fNormal.w+delta.z);
        }
        hit=true;
    }
    return hit;
}

bool WCollisionMgr::Collide(Dynamics::Collision::Geometry* geom,
    const WCollisionBarrierList* barrierList,ICollisionHandler* results,
    void* userdata,bool force_single_sided)
{
    bool hit=false;
    if(!barrierList || barrierList->empty())
        return false;
    UMath::Matrix4 mat=UMath::Matrix4::kIdentity;
    for(WCollisionBarrierList::const_iterator iter=barrierList->begin();iter!=barrierList->end();++iter)
    {
        if(iter->fB.GetWSurface().Flags()&fSurfaceExclusionMask)
            continue;
        const UMath::Vector4* pts=iter->fB.GetPts();
        UMath::Vector4 bcp;
        bcp.x=static_cast<float>((pts[0].x+pts[1].x)*0.5f);
        bcp.y=static_cast<float>((pts[1].y+pts[0].y)*0.5f);
        bcp.z=static_cast<float>((pts[0].z+pts[1].z)*0.5f);
        mat.v2.x=static_cast<float>((pts[1].z-pts[0].z)*
                                    iter->fB.GetInvXZLength());
        mat.v2.y=0.0f;
        mat.v2.z=static_cast<float>(-((pts[1].x-pts[0].x)*
                                     iter->fB.GetInvXZLength()));
        const float rx=pts[0].x-pts[1].x;
        const float rz=pts[0].z-pts[1].z;
        const float width=rsqrt(static_cast<float>(rz*rz+rx*rx));
        float height=pts[0].y-pts[1].y;
        if(height<0.0f)
            height=-height;
        UMath::Vector3 bdim;
        bdim.x=static_cast<float>(width*0.5f);
        bdim.y=static_cast<float>(height*0.5f);
        bdim.z=0.0f;
        mat.v1.x=0.0f;mat.v1.y=1.0f;mat.v1.z=0.0f;
        PcCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(mat.v1),
                            reinterpret_cast<const UMath::Vector3&>(mat.v2),
                            reinterpret_cast<UMath::Vector3&>(mat.v0));
        const UMath::Vector3 c={bcp.x,bcp.y,bcp.z};
        Dynamics::Collision::Geometry bgeom(mat,c,bdim,
            Dynamics::Collision::Geometry::BOX,UMath::Vector3::kZero);
        if(!Dynamics::Collision::Geometry::FindIntersection(geom,&bgeom,geom))
            continue;
        if(force_single_sided || !(iter->fB.GetWSurface().Flags()&0x10u))
        {
            const UMath::Vector3& normal=geom->GetCollisionNormal();
            const float facing=(mat.v2.z*normal.z+
                                       mat.v2.y*normal.y)+
                                       mat.v2.x*normal.x;
            if(facing<=0.0f)
                continue;
        }
        hit=true;
        if(!results)
            return true;
        const float overlap=-geom->GetOverlap();
        WorldCollisionInfo cInfo;
        cInfo.fNormal=PcVector4FromVector3AndW(geom->GetCollisionNormal(),overlap);
        cInfo.fBle=*iter;
        cInfo.fType=2;
        cInfo.fCInst=0;
        cInfo.fCollidePt=PcVector4FromVector3AndW(geom->GetCollisionPoint(),overlap);
        UMath::Vector3 dP;
        dP.x=static_cast<float>(-geom->GetOverlap()*geom->GetCollisionNormal().x);
        dP.y=static_cast<float>(-geom->GetOverlap()*geom->GetCollisionNormal().y);
        dP.z=static_cast<float>(-geom->GetOverlap()*geom->GetCollisionNormal().z);
        UMath::Vector3 cPoint=geom->GetCollisionPoint();
        if(geom->PenetratesOther())
        {
            cPoint.x=static_cast<float>(cPoint.x+dP.x);
            cPoint.y=static_cast<float>(cPoint.y+dP.y);
            cPoint.z=static_cast<float>(cPoint.z+dP.z);
        }
        if(results->OnWCollide(cInfo,cPoint,userdata))
            geom->Move(dP);
    }
    return hit;
}

// PC 00773170. Strict vertical bounds and the extended distance comparison
// are retained; only a newly selected best distance is rounded to float.
bool WCollisionMgr::GetClosestIntersectingBarrier(const WCollisionBarrierList& barrierList,const UMath::Vector4* testSegment,WorldCollisionInfo& cInfo)
{
    cInfo.fType=0;
    const WCollisionBarrierListEntry* ret=0;
    float closestDistSq=1.0e38f;
    for(WCollisionBarrierList::const_iterator bIter=barrierList.begin();bIter!=barrierList.end();++bIter) {
        if(!SurfacePassesExclusion(bIter->fB.GetWSurface())) continue;
        UMath::Vector4 intersectionPt;
        if(!WWorldMath::SegmentIntersect(testSegment,bIter->fB.GetPts(),&intersectionPt)) continue;
        if(!(intersectionPt.y>bIter->fB.YBot())) continue;
        if(!(intersectionPt.y<bIter->fB.YTop())) continue;
        float result=
            (static_cast<float>(intersectionPt.x)-testSegment[0].x)*(static_cast<float>(intersectionPt.x)-testSegment[0].x)+
            (static_cast<float>(intersectionPt.y)-testSegment[0].y)*(static_cast<float>(intersectionPt.y)-testSegment[0].y)+
            (static_cast<float>(intersectionPt.z)-testSegment[0].z)*(static_cast<float>(intersectionPt.z)-testSegment[0].z);
        if(result<closestDistSq) {
            closestDistSq=static_cast<float>(result);
            ret=&*bIter;
            cInfo.fCollidePt=intersectionPt;
        }
    }
    if(ret) {
        cInfo.fBle=*ret;
        cInfo.fType=2;
    }
    return cInfo.HitSomething();
}


bool PcCollisionTriangleContainsXZ(const UMath::Vector3& point,const WCollisionTri& triangle)
{
    const float edge1=(point.z-triangle.fPt1.z)*(triangle.fPt0.x-triangle.fPt1.x)-(point.x-triangle.fPt1.x)*(triangle.fPt0.z-triangle.fPt1.z);
    if(edge1<=0.0f)
    {
    const float edge2=(triangle.fPt1.x-triangle.fPt2.x)*(point.z-triangle.fPt2.z)-(triangle.fPt1.z-triangle.fPt2.z)*(point.x-triangle.fPt2.x);
        if(!(edge2<=0.0f))return false;
    const float edge3=(point.z-triangle.fPt0.z)*(triangle.fPt2.x-triangle.fPt0.x)-(triangle.fPt2.z-triangle.fPt0.z)*(point.x-triangle.fPt0.x);
        return edge3<=0.0f;
    }
    const float edge2=(point.z-triangle.fPt2.z)*(triangle.fPt1.x-triangle.fPt2.x)-(triangle.fPt1.z-triangle.fPt2.z)*(point.x-triangle.fPt2.x);
    if(!(edge2>=0.0f))return false;
    const float edge3=(triangle.fPt2.x-triangle.fPt0.x)*(point.z-triangle.fPt0.z)-(triangle.fPt2.z-triangle.fPt0.z)*(point.x-triangle.fPt0.x);
    return edge3>=0.0f;
}


bool PcCollisionTriangleContainsXZNonpositive(const UMath::Vector3& point,const WCollisionTri& triangle)
{
    const float edge1=(point.z-triangle.fPt1.z)*(triangle.fPt0.x-triangle.fPt1.x)-(static_cast<const volatile float&>(point.x)-triangle.fPt1.x)*(triangle.fPt0.z-triangle.fPt1.z);
    if(!(edge1<=0.0f))return false;
    const float edge2=(static_cast<const volatile float&>(triangle.fPt1.x)-triangle.fPt2.x)*(point.z-triangle.fPt2.z)-(triangle.fPt1.z-triangle.fPt2.z)*(point.x-triangle.fPt2.x);
    if(!(edge2<=0.0f))return false;
    const float edge3=(static_cast<const volatile float&>(point.z)-triangle.fPt0.z)*(triangle.fPt2.x-triangle.fPt0.x)-(static_cast<const volatile float&>(triangle.fPt2.z)-triangle.fPt0.z)*(point.x-triangle.fPt0.x);
    if (edge3<=0.0f) return true;
    return false;
}


bool PcCollisionTriangleContainsXZNonnegative(const UMath::Vector3& point,const WCollisionTri& triangle)
{
    const float edge1=(point.z-triangle.fPt1.z)*(triangle.fPt0.x-triangle.fPt1.x)-(static_cast<const volatile float&>(point.x)-triangle.fPt1.x)*(triangle.fPt0.z-triangle.fPt1.z);
    if(!(edge1>=0.0f))return false;
    const float edge2=(static_cast<const volatile float&>(triangle.fPt1.x)-triangle.fPt2.x)*(point.z-triangle.fPt2.z)-(triangle.fPt1.z-triangle.fPt2.z)*(point.x-triangle.fPt2.x);
    if(!(edge2>=0.0f))return false;
    const float edge3=(static_cast<const volatile float&>(point.z)-triangle.fPt0.z)*(triangle.fPt2.x-triangle.fPt0.x)-(static_cast<const volatile float&>(triangle.fPt2.z)-triangle.fPt0.z)*(point.x-triangle.fPt0.x);
    if (edge3>=0.0f) return true;
    return false;
}


bool WCollisionMgr::FindFaceInTriStrip(const UMath::Vector3& pt,const WCollisionStripSphere* sp,const WCollisionStrip* strip,WCollisionTri& retFace)
{
    if(fSurfaceExclusionMask&strip->Flags())return false;
    const int triangles=static_cast<int>(strip->NumVerts())-2;
    strip->MakeFace(0,sp->fPos,retFace);
    if(strip->Flags()&2)
    {
        for(int index=0;index<triangles;++index)
        {
            const unsigned char surfaceFlags=retFace.fSurface.Flags();
            if(!(surfaceFlags&8)&&PcCollisionTriangleContainsXZ(pt,retFace)&&
               !(fSurfaceExclusionMask&surfaceFlags)&&
               static_cast<float>(retFace.MinY())<static_cast<float>(pt.y)+1.0f)
                return true;
            if(index+1<triangles)strip->MakeNextFace(static_cast<unsigned int>(index+1),sp->fPos,retFace);
        }
        return false;
    }
    bool reverse=(strip->Flags()&1)!=0;
    strip->MakeFace(0,sp->fPos,retFace);
    for(int index=0;index<triangles;++index)
    {
        if(!(retFace.fSurface.Flags()&8))
        {
            const bool inside=reverse?PcCollisionTriangleContainsXZNonpositive(pt,retFace):PcCollisionTriangleContainsXZNonnegative(pt,retFace);
            if(inside&&!(fSurfaceExclusionMask&retFace.fSurface.Flags()))return true;
        }
        reverse=!reverse;
        if(index+1<triangles)strip->MakeNextFace(static_cast<unsigned int>(index+1),sp->fPos,retFace);
    }
    return false;
}


void WCollisionMgr::ClosestCollisionInfo(const UMath::Vector4* point,const WorldCollisionInfo& first,const WorldCollisionInfo& second,WorldCollisionInfo& result)
{
    if(!first.fType&&!second.fType)return;
    float firstDistance=9.899999922296324e31f;
    float secondDistance=9.899999922296324e31f;
    if(first.fType)
    {
        const float z=point->z-first.fCollidePt.z,y=point->y-first.fCollidePt.y,x=point->x-first.fCollidePt.x;
        firstDistance=(x*x+y*y)+z*z;
    }
    if(second.fType)
    {
        const float z=point->z-second.fCollidePt.z,y=point->y-second.fCollidePt.y,x=point->x-second.fCollidePt.x;
        secondDistance=static_cast<float>((x*x+y*y)+z*z);
    }
    const WorldCollisionInfo* chosen=firstDistance<secondDistance?&first:&second;
    result=*chosen;
}

#include "WGrid.h"
#include "../../world/WCollisionAssets.h"
#include "../../world/Scenery.hpp"

// PC009B38A4. This independent query stamp is not WTriggerManager::fIterCount.
unsigned short pcCollisionQueryStamp=0;

// PC00783B80..00783D6F. The one remaining PC bool argument is not read.
void WCollisionMgr::GetInstanceListGuts(const UTL::Vector<unsigned int,16>& nodeInds,
    WCollisionInstanceCacheList& instList,const UMath::Vector3& inPt,float radius,bool cylinderTest )
{
    const UMath::Vector3 pt=inPt;
    ++pcCollisionQueryStamp;
    WGrid& grid=WGrid::Get();
    for(const unsigned int* iter=nodeInds.begin();iter!=nodeInds.end();++iter)
    {
        const WGridNode* node=grid.fNodes[*iter];
        if(!node) continue;
        WGridNode::iterator eIter(node,WGrid_kInstance);
        while(const unsigned int* instIndPtr=eIter.GetIndPtr())
        {
            const WCollisionInstance* cInst=WCollisionAssets::Get().Instance(*instIndPtr);
            if(!cInst) continue;
            if(cInst->fGroupNumber && !SceneryGroupEnabledTable[cInst->fGroupNumber]) continue;
            if(!cInst->fCollisionArticle || (fSurfaceExclusionMask&cInst->fFlags)) continue;
            if(cInst->fIterStamp==pcCollisionQueryStamp) continue;
            const_cast<WCollisionInstance*>(cInst)->fIterStamp=pcCollisionQueryStamp;
            UMath::Vector3 instPos;
            cInst->CalcPosition(instPos);
            const float instRadius=cInst->NeedsCrossProduct() ? cInst->CalcSphericalRadius() : cInst->fInvPosRadius.w;
            const float radSum=instRadius+radius;
            const float z=instPos.z-pt.z;
            const float x=instPos.x-pt.x;
            if(radSum*radSum>x*x+z*z) instList.push_back(cInst);
        }
    }
}

// PC00783D70..00783E44. PC has one bool parameter; the PS2 declaration has two.
void WCollisionMgr::GetInstanceList(WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,float radius,bool cylinderTest)
{
    UTL::FastVector<unsigned int,16> nodeInds;
    nodeInds.reserve(64);
    WGrid::Get().FindNodes(pt,radius,nodeInds);
    GetInstanceListGuts(nodeInds,instList,pt,radius,cylinderTest);
}

// PC00783E50..007840D5. Query stamps are written before spatial rejection.
#pragma inline_depth(0)
void WCollisionMgr::GetInstanceListGuts(const UTL::Vector<unsigned int,16>& nodeInds,
    WCollisionInstanceCacheList& instList,const UMath::Vector4* seg)
{
    WGrid& grid=WGrid::Get();
    ++pcCollisionQueryStamp;
    float inverseSquare;
    UMath::Vector3 direction;
    const UMath::Vector3 start={seg[0].x,seg[0].y,seg[0].z};
    const UMath::Vector3 end={seg[1].x,seg[1].y,seg[1].z};
    PcPrepareSegmentProjectionXZ(start,end,inverseSquare,direction);
    const float minimumY=seg[0].y<seg[1].y ? seg[0].y : seg[1].y;
    const float maximumY=seg[0].y>seg[1].y ? seg[0].y : seg[1].y;
    for(const unsigned int* iter=nodeInds.begin();iter!=nodeInds.end();++iter)
    {
        const WGridNode* node=grid.fNodes[*iter];
        if(!node) continue;
        WGridNode::iterator eIter(node,WGrid_kInstance);
        while(const unsigned int* instIndPtr=eIter.GetIndPtr())
        {
            const WCollisionInstance* cInst=WCollisionAssets::Get().Instance(*instIndPtr);
            if(!cInst) continue;
            if(cInst->fGroupNumber && !SceneryGroupEnabledTable[cInst->fGroupNumber]) continue;
            if(!cInst->fCollisionArticle || (fSurfaceExclusionMask&cInst->fFlags)) continue;
            if(cInst->fIterStamp==pcCollisionQueryStamp) continue;
            const_cast<WCollisionInstance*>(cInst)->fIterStamp=pcCollisionQueryStamp;
            const float instRadius=cInst->fInvPosRadius.w;
            UMath::Matrix4 matrix;
            cInst->MakeMatrix(matrix,true);
            ::OrthoInverse(matrix);
            UMath::Vector3 projected;
            const UMath::Vector3 position={matrix.v3.x,matrix.v3.y,matrix.v3.z};
            const UMath::Vector3 segmentStart={seg[0].x,seg[0].y,seg[0].z};
            PcProjectPointOnPreparedSegmentXZ(position,segmentStart,inverseSquare,direction,projected);
            const long double x=static_cast<long double>(matrix.v3.x)-projected.x;
            const long double z=static_cast<long double>(matrix.v3.z)-projected.z;
            if(!(static_cast<long double>(instRadius)*instRadius>z*z+x*x)) continue;
            if(cInst->NeedsCrossProduct() ||
               (static_cast<long double>(matrix.v3.y)+cInst->fHeight>minimumY &&
                static_cast<long double>(matrix.v3.y)-cInst->fHeight<maximumY))
                instList.push_back(cInst);
        }
    }
}
#pragma inline_depth()

// PC007840E0..0078416C.
void WCollisionMgr::GetInstanceList(WCollisionInstanceCacheList& instList,const UMath::Vector4* seg)
{
    UTL::FastVector<unsigned int,16> nodeInds;
    nodeInds.reserve(64);
    WGrid::Get().FindNodes(seg,nodeInds);
    GetInstanceListGuts(nodeInds,instList,seg);
}

// PC00784170..007842F0. Objects are not deduplicated and fType must be zero.
void WCollisionMgr::GetObjectListGuts(const UTL::Vector<unsigned int,16>& nodeInds,
    WCollisionObjectList& objectList,const UMath::Vector3& pt,float radius)
{
    WGrid& grid=WGrid::Get();
    for(const unsigned int* iter=nodeInds.begin();iter!=nodeInds.end();++iter)
    {
        const WGridNode* node=grid.fNodes[*iter];
        if(!node) continue;
        WGridNode::iterator eIter(node,WGrid_kObject);
        while(const unsigned int* objectIndPtr=eIter.GetIndPtr())
        {
            const WCollisionObject* object=WCollisionAssets::Get().Object(*objectIndPtr);
            if(!object) continue;
            UMath::Vector3 objectPosition; objectPosition.x=object->fPosRadius.x; objectPosition.y=object->fPosRadius.y; objectPosition.z=object->fPosRadius.z;
            const long double z=static_cast<float>(objectPosition.z)-pt.z;
            const long double x=static_cast<float>(objectPosition.x)-pt.x;
            const long double radSum=static_cast<float>(radius)+object->fPosRadius.w;
            if(radSum*radSum>x*x+z*z && !object->fType) objectList.push_back(object);
        }
    }
}

// PC00784410..007844EA. FindNodes contains the original public bounding-box construction.
void WCollisionMgr::GetObjectList(WCollisionObjectList& objectList,const UMath::Vector3& pt,float radius)
{
    UTL::FastVector<unsigned int,16> nodeInds;
    nodeInds.reserve(64);
    WGrid::Get().FindNodes(pt,radius,nodeInds);
    objectList.reserve(16);
    GetObjectListGuts(nodeInds,objectList,pt,radius);
}

// PC007842F0..00784401. The z midpoint sum has an explicit native float store.
void WCollisionMgr::GetObjectList(WCollisionObjectList& objectList,const UMath::Vector4* seg)
{
    UTL::FastVector<unsigned int,16> nodeInds;
    nodeInds.reserve(64);
    WGrid::Get().FindNodes(seg,nodeInds);
    UMath::Vector3 pt;
    pt.z=seg[0].z+seg[1].z;
    pt.x=static_cast<float>((static_cast<long double>(seg[0].x)+seg[1].x)*0.5f);
    pt.y=static_cast<float>((static_cast<long double>(seg[1].y)+seg[0].y)*0.5f);
    pt.z*=0.5f;
    const long double x=static_cast<long double>(pt.x)-seg[0].x;
    const long double y=static_cast<long double>(pt.y)-seg[0].y;
    const long double z=static_cast<long double>(pt.z)-seg[0].z;
    const float radius=rsqrt(static_cast<float>((z*z+y*y)+x*x));
    objectList.reserve(16);
    GetObjectListGuts(nodeInds,objectList,pt,radius);
}

#include <algorithm>

// PC007844F0..00784797. Original private method; no outside access is introduced.
void WCollisionMgr::GetBarrierList(WCollisionBarrierList& barrierList,const WCollisionInstanceCacheList& instList,const UMath::Vector3& pos,float radius)
{
    barrierList.reserve(21);
    const float radiusSquared=radius*radius;
    for(WCollisionInstanceCacheList::const_iterator iter=instList.begin();iter!=instList.end();++iter)
    {
        const WCollisionInstance* cInst=*iter;
        if(fSurfaceExclusionMask&cInst->fFlags) continue;
        const WCollisionArticle* article=cInst->fCollisionArticle;
        if(!article || !article->fNumEdges) continue;
        UMath::Matrix4 invMat;
        cInst->MakeMatrix(invMat,true);
        UMath::Vector3 localPos;
        PcTransformPoint3ByMatrix4(pos,invMat,localPos);
        const WCollisionBarrier* barrier=article->GetBarrier(0);
        bool matrixReady=false;
        UMath::Matrix4 matrix;
        for(int index=0;index<static_cast<int>(article->fNumEdges);++index,++barrier)
        {
            if(static_cast<unsigned char>(fSurfaceExclusionMask)&barrier->GetWSurface().Flags()) continue;
            const float distsqr=barrier->DistSq(localPos);
            if(!(distsqr<radiusSquared)) continue;
            if(!(localPos.y+radius>barrier->YBot())) continue;
            if(!(localPos.y-radius<=barrier->YTop())) continue;
            if(!matrixReady)
            {
                matrix=invMat;
                matrix.v0.w=0.0f;matrix.v1.w=0.0f;matrix.v2.w=0.0f;matrix.v3.w=1.0f;
                ::OrthoInverse(matrix);
                matrixReady=true;
            }
            WCollisionBarrier wBarrier=*barrier;
            UMath::Vector3& first=*reinterpret_cast<UMath::Vector3*>(&wBarrier.fPts[0]);
            UMath::Vector3& second=*reinterpret_cast<UMath::Vector3*>(&wBarrier.fPts[1]);
            PcTransformPoint3ByMatrix4(first,matrix,first);
            PcTransformPoint3ByMatrix4(second,matrix,second);
            const Attrib::Collection* surface=cInst->fCollisionArticle->GetSurface(wBarrier.GetWSurface().Surface());
            WCollisionBarrierListEntry ble(wBarrier,surface,distsqr);
            WCollisionBarrierList::iterator position=std::upper_bound(barrierList.begin(),barrierList.end(),ble);
            barrierList.insert(position,ble);
        }
    }
}

// PC00785850..00785981. Local instance-list storage is released before nodeInds.
void WCollisionMgr::GetBarrierList(WCollisionBarrierList& barrierList,const UMath::Vector3& pos,float radius)
{
    UTL::FastVector<unsigned int,16> nodeInds;
    nodeInds.reserve(64);
    WGrid::Get().FindNodes(pos,radius,nodeInds);
    barrierList.reserve(32);
    WCollisionInstanceCacheList instList;
    instList.reserve(64);
    GetInstanceListGuts(nodeInds,instList,pos,radius,false);
    GetBarrierList(barrierList,instList,pos,radius);
}

// PC00773650..007736E0. The sign of the XZ dot product faces the normal toward the query start.
bool WCollisionMgr::GetBarrierNormal(const WCollisionBarrierList& barrierList,const UMath::Vector4* testSegment,WorldCollisionInfo& cInfo)
{
    cInfo.fType=0;
    if(GetClosestIntersectingBarrier(barrierList,testSegment,cInfo))
    {
        cInfo.fBle.fB.GetNormal(*reinterpret_cast<UMath::Vector3*>(&cInfo.fNormal));
        cInfo.fNormal.w=0.0f;
        cInfo.fCInst=0;
        cInfo.fAnimated=0;
        const float dot=(testSegment[0].x-cInfo.fCollidePt.x)*cInfo.fNormal.x+
            (testSegment[0].z-cInfo.fCollidePt.z)*cInfo.fNormal.z;
        if(dot<0.0f)
        {
            cInfo.fNormal.x=-cInfo.fNormal.x;
            cInfo.fNormal.z=-cInfo.fNormal.z;
        }
        cInfo.fType=2;
    }
    return cInfo.fType!=0;
}

// Native0076C810..0076C9AC. A selected face is reconstructed in local coordinates.
bool WCollisionMgr::FindFaceInTriStrip(const UMath::Matrix4& vectorMat,const UMath::Vector3& pt,
    const WCollisionStripSphere* sp,const WCollisionStrip* strip,float& faceY,WCollisionTri& retFace)
{
    if(fSurfaceExclusionMask&strip->Flags()) return false;
    bool foundFace=false;
    int retFaceInd=0;
    const int numTris=static_cast<int>(strip->NumVerts())-2;
    WCollisionTri face;
    strip->MakeFace(0,sp->fPos,face);
    float bestFaceY=1.0e38f;
    PcTransformPoint3ByMatrix4(face.fPt0,vectorMat,face.fPt0);
    PcTransformPoint3ByMatrix4(face.fPt1,vectorMat,face.fPt1);
    for(int i=0;i<numTris;++i)
    {
        PcTransformPoint3ByMatrix4(face.fPt2,vectorMat,face.fPt2);
        if(PcCollisionTriangleContainsXZ(pt,face))
        {
            UMath::Vector3 norm;
            CalcCollisionFaceNormal(&norm,reinterpret_cast<UMath::Vector4*>(&face));
            const float height=norm.y==0.0f ? face.fPt2.y :
                face.fPt2.y-
                ((pt.z-face.fPt2.z)*norm.z+
                 (pt.x-face.fPt2.x)*norm.x)/norm.y;
            const float distance=static_cast<float>(pt.y-height);
            faceY=distance;
            if(distance<bestFaceY && distance>-1.0f &&
               !(static_cast<unsigned char>(fSurfaceExclusionMask)&face.fSurface.Flags()))
            {
                retFaceInd=i;bestFaceY=distance;foundFace=true;
            }
        }
        if(i+1<numTris) strip->MakeNextFace(static_cast<unsigned int>(i+1),sp->fPos,face);
    }
    if(foundFace) strip->MakeFace(static_cast<unsigned int>(retFaceInd),sp->fPos,retFace);
    faceY=bestFaceY;
    return foundFace;
}

// Native00763B40..00763BAD. Actual cdecl function; only the observed triangle fields are copied.
void PcTransformCollisionTriangleFromInverse(WCollisionTri& destination,const WCollisionTri& source,const UMath::Matrix4& inverse)
{
    UMath::Matrix4 matrix=inverse;
    ::OrthoInverse(matrix);
    destination.fSurface=source.fSurface;
    destination.fFlags=source.fFlags;
    PcTransformPoint3ByMatrix4(source.fPt0,matrix,destination.fPt0);
    PcTransformPoint3ByMatrix4(source.fPt1,matrix,destination.fPt1);
    PcTransformPoint3ByMatrix4(source.fPt2,matrix,destination.fPt2);
}

// Native0076C9B0..0076CC0C. The inverse local bounds are tested before strip traversal.
#pragma inline_depth(0)
bool WCollisionMgr::FindFaceInCInst(const UMath::Vector3& pt,const WCollisionInstance& cInst,WCollisionTri& retFace,float& retDist)
{
    UMath::Matrix4 invMat;
    cInst.MakeMatrix(invMat,true);
    UMath::Vector3 tpt;
    PcTransformPoint3ByMatrix4(pt,invMat,tpt);
    const WCollisionArticle* cArt=cInst.fCollisionArticle;
    if(!cArt || !cArt->fNumStrips ||
       tpt.x>cInst.fInvPosRadius.w || -cInst.fInvPosRadius.w>tpt.x ||
       tpt.z>cInst.fInvMatRow2Length.w || -cInst.fInvMatRow2Length.w>tpt.z) return false;
    WCollisionTri retVal;
    float leastYDist=1.0e38f;
    bool foundFace=false;
    const WCollisionStripSphere* sp=cArt->GetStripSphere(0);
    for(int i=0;i<static_cast<int>(cArt->fNumStrips);++i,++sp)
    {
        const float x=sp->fPos.x-tpt.x;
        const float z=sp->fPos.z-tpt.z;
        const float radius=sp->fRadius*0.0625f;
        if(!(radius*radius>z*z+x*x)) continue;
        const WCollisionStrip* strip=reinterpret_cast<const WCollisionStrip*>(reinterpret_cast<const char*>(cArt)+16+sp->Offset());
        WCollisionTri face;
        if(!FindFaceInTriStrip(tpt,sp,strip,face)) continue;
        UMath::Vector3 norm;
        face.PcGetNormal(&norm);
        const float dist=static_cast<float>(tpt.y-WWorldMath::GetPlaneY(norm,face.fPt0,tpt));
        const bool minYBelowTestPoint=face.MinY()-0.5f<tpt.y;
        if(cInst.fFlags&1)
        {
            if(!(face.MinY()-0.5f>tpt.y)) continue;
        }
        else if(!minYBelowTestPoint) continue;
        if(!(dist>0.0f && dist<leastYDist)) continue;
        leastYDist=dist;
        retVal=face;
        foundFace=true;
        retDist=dist;
    }
    if(!foundFace) return false;
    PcTransformCollisionTriangleFromInverse(retFace,retVal,invMat);
    return true;
}
#pragma inline_depth()

// Native0076CC10..0076CEAA. Full matrix/segment overload, including the strip-sphere prefilter.
bool WCollisionMgr::FindFaceInCInst(const UMath::Matrix4& vectorMat,const UMath::Vector3& endPt,
    const WCollisionInstance& cInst,WCollisionTri& retFace,float& retDist)
{
    UMath::Matrix4 invMat;
    cInst.MakeMatrix(invMat,true);
    UMath::Matrix4 mat=invMat;
    ::OrthoInverse(mat);
    UMath::Matrix4 vecMatInv=vectorMat;
    ::OrthoInverse(vecMatInv);
    UMath::Matrix4 combinedMat;
    VU0_MATRIX4_mult(mat,vecMatInv,combinedMat);
    const WCollisionArticle* cArt=cInst.fCollisionArticle;
    if(!cArt) return false;
    WCollisionTri retVal;
    float leastYDist=1.0e38f;
    UMath::Vector3 tp0,tp1;
    PcTransformPoint3ByMatrix4(*reinterpret_cast<const UMath::Vector3*>(&vectorMat.v3),invMat,tp0);
    PcTransformPoint3ByMatrix4(endPt,invMat,tp1);
    UMath::Vector3 npVec;
    npVec.x=tp1.x-tp0.x;npVec.y=tp1.y-tp0.y;npVec.z=tp1.z-tp0.z;
    const float ud=static_cast<float>(1.0f/((npVec.z*npVec.z+
        npVec.x*npVec.x)+npVec.y*npVec.y));
    const WCollisionStripSphere* sp=cArt->GetStripSphere(0);
    bool foundFace=false;
    for(int i=0;i<static_cast<int>(cArt->fNumStrips);++i,++sp)
    {
        const float radius=sp->fRadius*0.0625f;
        UMath::Vector3 nearPt;
        PcProjectPointOnPreparedSegment(sp->fPos,tp0,ud,npVec,nearPt);
        const float x=sp->fPos.x-nearPt.x;
        const float y=sp->fPos.y-nearPt.y;
        const float z=sp->fPos.z-nearPt.z;
        if(!(radius*radius>(z*z+y*y)+x*x)) continue;
        const WCollisionStrip* strip=reinterpret_cast<const WCollisionStrip*>(reinterpret_cast<const char*>(cArt)+16+sp->Offset());
        WCollisionTri face;
        float dist;
        if(FindFaceInTriStrip(combinedMat,UMath::Vector3::kZero,sp,strip,dist,face) &&
           dist>0.0f && dist<leastYDist)
        {
            retVal=face;
            leastYDist=dist;
            retDist=dist;
            foundFace=true;
        }
    }
    if(!foundFace) return false;
    PcTransformCollisionTriangleFromInverse(retFace,retVal,invMat);
    return true;
}

// Actual native16-byte result and three input vector references; exact original type name remains unproved.
struct PcTriangleBoundsXZ
{
    float minimumX,minimumZ,maximumX,maximumZ;
    PcTriangleBoundsXZ(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&);
};
// Native007641F0..007642C6. Ordered choices start with the third point.
PcTriangleBoundsXZ::PcTriangleBoundsXZ(const UMath::Vector3& first,const UMath::Vector3& second,const UMath::Vector3& third)
{
    const float lowerX=bMath::Minimum(second.x, third.x);
    minimumX=bMath::Minimum(first.x, lowerX);
    const float lowerZ=bMath::Minimum(second.z, third.z);
    minimumZ=bMath::Minimum(first.z, lowerZ);
    const float upperX=bMath::Maximum(second.x, third.x);
    maximumX=bMath::Maximum(first.x, upperX);
    const float upperZ=bMath::Maximum(second.z, third.z);
    maximumZ=bMath::Maximum(first.z, upperZ);
}

// Native00787710..00787C83. All triangle, line and coarse-region tests are retained.
#pragma inline_depth(0)
void WCollisionMgr::GetTriList(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,float radius,WCollisionTriList& triList)
{
    const float radiusSq=radius*radius;
    for(WCollisionInstanceCacheList::const_iterator iIter=instList.begin();iIter!=instList.end();++iIter)
    {
        const WCollisionInstance* cInst=*iIter;
        const WCollisionArticle* cArt=cInst->fCollisionArticle;
        if(!cArt) continue;
        const UMath::Vector3 ipt=pt;
        UMath::Matrix4 invMat;
        cInst->MakeMatrix(invMat,true);
        UMath::Vector3 tpt;
        PcTransformPoint3ByMatrix4(ipt,invMat,tpt);
        const float minimumX=pt.x-radius,minimumZ=pt.z-radius;
        const float maximumX=radius+pt.x,maximumZ=radius+pt.z;
        const WCollisionStripSphere* sp=cArt->GetStripSphere(0);
        for(int i=0;i<static_cast<int>(cArt->fNumStrips);++i,++sp)
        {
            UMath::Vector3 diffVec;
            diffVec.x=sp->fPos.x-tpt.x;diffVec.y=sp->fPos.y-tpt.y;diffVec.z=sp->fPos.z-tpt.z;
            const long double tempRadSum=static_cast<long double>(sp->fRadius)*0.0625f+radius;
            const long double dSq=static_cast<long double>(diffVec.z)*diffVec.z+static_cast<long double>(diffVec.x)*diffVec.x;
            if(!(tempRadSum*tempRadSum>dSq)) continue;
            const WCollisionStrip* strip=reinterpret_cast<const WCollisionStrip*>(reinterpret_cast<const char*>(cArt)+16+sp->Offset());
            const int numTris=static_cast<int>(strip->NumVerts())-2;
            UMath::Vector3 off;
            off.x=sp->fPos.x-invMat.v3.x;off.y=sp->fPos.y-invMat.v3.y;off.z=sp->fPos.z-invMat.v3.z;
            WCollisionTri face;
            strip->MakeFace(0,off,face);
            for(int triangle=0;triangle<numTris;++triangle)
            {
                const PcTriangleBoundsXZ bounds(face.fPt0,face.fPt1,face.fPt2);
                bool accepted=!(minimumX>bounds.maximumX || minimumZ>bounds.maximumZ || maximumX<bounds.minimumX || maximumZ<bounds.minimumZ);
                if(accepted)
                {
                    const long double firstZ=static_cast<long double>(face.fPt1.z)-face.fPt0.z;
                    const float firstX=face.fPt1.x-face.fPt0.x;
                    const float dir=static_cast<float>((static_cast<long double>(face.fPt2.x)-face.fPt0.x)*firstZ-
                        (static_cast<long double>(face.fPt2.z)-face.fPt0.z)*firstX);
                    const long double side01=(static_cast<long double>(face.fPt0.x)-face.fPt1.x)*(static_cast<long double>(pt.z)-face.fPt1.z)-
                        (static_cast<long double>(face.fPt0.z)-face.fPt1.z)*(static_cast<long double>(pt.x)-face.fPt1.x);
                    if(side01*dir<=0.0f)
                    {
                        const long double denominator=firstZ*firstZ+static_cast<long double>(firstX)*firstX;
                        const long double parameter=denominator>0.000001f ?
                            ((static_cast<long double>(pt.z)-face.fPt0.z)*firstZ+
                             (static_cast<long double>(pt.x)-face.fPt0.x)*firstX)/denominator : 0.0L;
                        const float nearX=static_cast<float>(firstX*parameter+face.fPt0.x);
                        const float nearZ=static_cast<float>(firstZ*parameter+face.fPt0.z);
                        const long double z=static_cast<long double>(pt.z)-nearZ,x=static_cast<long double>(pt.x)-nearX;
                        if(!(x*x+z*z<radiusSq)) accepted=false;
                    }
                    if(accepted)
                    {
                        const long double side12=(static_cast<long double>(face.fPt1.x)-face.fPt2.x)*(static_cast<long double>(pt.z)-face.fPt2.z)-
                            (static_cast<long double>(face.fPt1.z)-face.fPt2.z)*(static_cast<long double>(pt.x)-face.fPt2.x);
                        if(side12*dir<=0.0f)
                        {
                            UMath::Vector3 nearPt;
                            PcProjectPointOnInfiniteLineXZ(pt,face.fPt1,face.fPt2,nearPt);
                            const long double z=static_cast<long double>(pt.z)-nearPt.z,x=static_cast<long double>(pt.x)-nearPt.x;
                            if(!(z*z+x*x<radiusSq)) accepted=false;
                        }
                    }
                    if(accepted)
                    {
                        const long double side20=(static_cast<long double>(face.fPt2.x)-face.fPt0.x)*(static_cast<long double>(pt.z)-face.fPt0.z)-
                            (static_cast<long double>(face.fPt2.z)-face.fPt0.z)*(static_cast<long double>(pt.x)-face.fPt0.x);
                        if(side20*dir<=0.0f)
                        {
                            UMath::Vector3 nearPt;
                            PcProjectPointOnInfiniteLineXZ(pt,face.fPt2,face.fPt0,nearPt);
                            const long double z=static_cast<long double>(pt.z)-nearPt.z,x=static_cast<long double>(pt.x)-nearPt.x;
                            if(!(z*z+x*x<radiusSq)) accepted=false;
                        }
                    }
                }
                if(accepted)
                {
                    face.fSurfaceRef=cArt->GetSurface(face.fSurface.Surface());
                    triList.AddTri(face);
                }
                if(triangle+1<numTris) strip->MakeNextFace(static_cast<unsigned int>(triangle+1),off,face);
            }
        }
    }
}
#pragma inline_depth()

// Whole world segment/barrier query family, with its real vector and cached
// position lifetimes. Native API/owners are distinct from the private bindings.
#include <cstdlib>
extern "C" float rsqrt(float);
extern "C" void __CxxFrameHandler3();
float PcDistanceSquaredUMathVector3(const UMath::Vector3&,const UMath::Vector3&);
void PcCrossUMathVector4XYZ(const UMath::Vector4&,const UMath::Vector4&,UMath::Vector4&);
void PcTransformPoint3ByMatrix4(const UMath::Vector3&,const UMath::Matrix4&,UMath::Vector3&);

float PcDistanceUMathVector3(const UMath::Vector3&,const UMath::Vector3&);

bool WCollisionMgr::GetBarrierNormal(const WCollisionInstanceCacheList& instances,
    const UMath::Vector4* segment,WorldCollisionInfo& info)
{
    float closest = 1.0e38f;
    const WCollisionInstance* owner = 0;
    const WCollisionBarrier* edge = 0;
    UMath::Vector4 hit;
    const WCollisionInstanceCacheList::const_iterator finish = instances.end();
    for (WCollisionInstanceCacheList::const_iterator current = instances.begin(); current != finish; ++current)
    {
        const WCollisionInstance* instance = *current;
        const WCollisionArticle* article = instance->fCollisionArticle;
        if (!article || !article->fNumEdges) continue;
        UMath::Matrix4 inverse;
        instance->MakeMatrix(inverse,true);
        UMath::Vector4 local[2] = {segment[0],segment[1]};
        for (unsigned int side = 0; side < sizeof(local) / sizeof(local[0]); ++side)
        {
            UMath::Vector4& pt = local[side];
            UMath::Vector3& pos = reinterpret_cast<UMath::Vector3&>(pt);
            PcTransformPoint3ByMatrix4(pos,inverse,pos);
        }
        for (unsigned int i = 0; i < article->fNumEdges; ++i)
        {
            const WCollisionBarrier* barrier = article->GetBarrier(i);
            if (!SurfacePassesExclusion(barrier->GetWSurface())) continue;
            UMath::Vector4 pt;
            if (!WWorldMath::SegmentIntersect(local,barrier->GetPts(),&pt)) continue;
            if (!(pt.y > barrier->YBot() && pt.y < barrier->YTop())) continue;
            const float distance = PcDistanceSquaredUMathVector3(
                reinterpret_cast<const UMath::Vector3&>(local[0]),
                reinterpret_cast<const UMath::Vector3&>(pt));
            if (distance < closest)
            {
                closest = distance;
                hit = pt;
                edge = barrier;
                owner = instance;
            }
        }
    }
    info.fType = 0;
    if (!owner) return false;
    info.fType = 2;
    info.fCInst = owner;
    info.fAnimated = owner->IsDynamic();
    UMath::Matrix4 matrix;
    owner->MakeMatrix(matrix,true);
    ::OrthoInverse(matrix);
    WCollisionBarrier world = *edge;
    for (unsigned int corner = 0; corner < sizeof(world.fPts) / sizeof(world.fPts[0]); ++corner)
    {
        UMath::Vector4& pt = world.fPts[corner];
        UMath::Vector3& pos = reinterpret_cast<UMath::Vector3&>(pt);
        PcTransformPoint3ByMatrix4(pos,matrix,pos);
    }
    info.fBle = WCollisionBarrierListEntry(world,
        owner->fCollisionArticle->GetSurface(edge->GetWSurface().Surface()),closest);
    PcTransformPoint3ByMatrix4(reinterpret_cast<const UMath::Vector3&>(hit),matrix,
        reinterpret_cast<UMath::Vector3&>(info.fCollidePt));
    info.fCollidePt.w = 1.0f;
    world.GetNormal(reinterpret_cast<UMath::Vector3&>(info.fNormal));
    info.fNormal.w = 0.0f;
    if ((segment[0].x-info.fCollidePt.x)*info.fNormal.x +
        (segment[0].z-info.fCollidePt.z)*info.fNormal.z < 0.0f)
    {
        info.fNormal.x = -info.fNormal.x;
        info.fNormal.z = -info.fNormal.z;
    }
    return true;
}

int WCollisionMgr::CheckHitWorld(const UMath::Vector4* segment,WorldCollisionInfo& info,
    unsigned int mask)
{
    info.fType = 0;
    UMath::Vector4 test[2] = {segment[0],segment[1]};
    UMath::Vector3& from = reinterpret_cast<UMath::Vector3&>(test[0]);
    UMath::Vector3& to = reinterpret_cast<UMath::Vector3&>(test[1]);
    const float length = PcDistanceUMathVector3(from,to);
    if (length == 0.0f) return 0;
    if (length < 0.01f)
    {
        const float scale = 0.01f / length;
        to.x = (to.x-from.x)*scale + from.x;
        to.y = (to.y-from.y)*scale + from.y;
        to.z = (to.z-from.z)*scale + from.z;
    }
    WCollisionInstanceCacheList instances;
    instances.reserve(64);
    fPrimitiveMask = mask;
    GetInstanceList(instances,test);
    fPrimitiveMask = 3;
    if ((mask & 2) && GetBarrierNormal(instances,test,info))
        test[1] = info.fCollidePt;
    if (mask & 1)
    {
        static WWorldPos world(0.025f);
        world.FindClosestFace(instances,from,to);
        if (world.OnValidFace())
        {
            WorldCollisionInfo face;
            UMath::Vector3& normal = reinterpret_cast<UMath::Vector3&>(face.fNormal);
            UMath::Vector3& point = reinterpret_cast<UMath::Vector3&>(face.fCollidePt);
            world.UNormal(&normal);
            float fraction;
            if (WWorldMath::IntersectSegPlane(from,to,world.fFace.fPt0,normal,point,fraction))
            {
                face.fType = 1;
                if (((from.y-point.y)*normal.y + (from.z-point.z)*normal.z) +
                    (from.x-point.x)*normal.x < 0.0f)
                {
                    normal.x = -normal.x;
                    normal.y = -normal.y;
                    normal.z = -normal.z;
                }
                if (!info.HitSomething() || PcDistanceSquaredUMathVector3(from,point) <
                    PcDistanceSquaredUMathVector3(from,reinterpret_cast<const UMath::Vector3&>(info.fCollidePt)))
                    info = face;
            }
        }
    }
    return info.HitSomething();
}
