#include "../WWorldPos.h"
#include "../WCollider.h"
#include "../WCollisionSTL.h"
#include "../WWorldMath.h"
#include "../../world/WCollisionMgr.h"
#include "../../Sim/SimSurface.h"

extern bool PcCollisionTriangleContainsXZ(const UMath::Vector3&,const WCollisionTri&);

// PC00789190.
bool WWorldPos::FindClosestFace(const UMath::Vector3& ptRaw,bool quitIfOnSameFace)
{
    return FindClosestFaceInternal(static_cast<const WCollisionInstanceCacheList*>(0),ptRaw,quitIfOnSameFace);
}
// PC00789C90, original collider tri-list at native+5C.
bool WWorldPos::FindClosestFace(const WCollider* collider,const UMath::Vector3& ptRaw,bool quitIfOnSameFace)
{
    if (collider) return FindClosestFace(collider->GetTriList(),ptRaw,quitIfOnSameFace);
    return FindClosestFace(ptRaw,quitIfOnSameFace);
}
// PC00768200; named UNormal boundary retains its unresolved nested normal worker.
float WWorldPos::HeightAtPoint(const UMath::Vector3& pt) const
{
    if (!OnValidFace()) return 0.0f;
    UMath::Vector3 norm;
    UNormal(&norm);
    if (norm.y==0.0f) return fFace.fPt0.y;
    return static_cast<float>(static_cast<float>(fFace.fPt0.y)-
        ((static_cast<float>(pt.z)-fFace.fPt0.z)*norm.z+
         (static_cast<float>(pt.x)-fFace.fPt0.x)*norm.x)/norm.y);
}
// PC00789CC0: preserve previous-valid recovery, normal refresh and dot order z/y/x.
bool WWorldPos::Update(const UMath::Vector3& pos,UMath::Vector4& dest,bool usecache,const WCollider* collider,bool keep_valid)
{
    bool was_valid=OnValidFace();
    bool recalcNormal=FindClosestFace(collider,pos,usecache);
    if (!OnValidFace()) {
        fSurface=SimSurface::kNull.GetConstCollection();
        if (keep_valid && was_valid) ForceFaceValidity();
        else { dest.w=-1.0f; return false; }
    }
    if (recalcNormal) UNormal(&dest);
    dest.w=static_cast<float>(((static_cast<float>(FacePoint(0).z)-pos.z)*dest.z+
        (static_cast<float>(FacePoint(0).y)-pos.y)*dest.y)+
        (static_cast<float>(FacePoint(0).x)-pos.x)*dest.x);
    return true;
}
// PC0077902F/0077912F, complete inline body; dead leaf00768290 is supporting only.
void WWorldPos::FindSurface(const WCollisionArticle& cArt)
{
    fSurface=cArt.GetSurface(fFace.fSurface.Surface());
}
// PC00786750. Legacy vector reserve77FDF0 is SDK/container code, zero source credit.
bool WWorldPos::FindClosestFaceInternal(const WCollisionInstanceCacheList* instList,const UMath::Vector3& ptRaw,bool quitIfOnSameFace)
{
    ++fUsageCount;
    UMath::Vector3 pt=ptRaw;
    pt.y+=fYOffset;
    bool faceChanged=fFaceValid && PcCollisionTriangleContainsXZ(pt,fFace);
    if (faceChanged && quitIfOnSameFace) return false;
    if (instList) FindClosestFaceInternal(*instList,pt);
    else {
        WCollisionInstanceCacheList internalInstList;
        internalInstList.reserve(16);
        WCollisionMgr(0,3).GetInstanceList(internalInstList,pt,0.0f,true);
        FindClosestFaceInternal(internalInstList,pt);
    }
    return true;
}
// PC00778F80. Both declared original collision overloads remain calls.
bool WWorldPos::FindClosestFaceInternal(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt)
{
    fFaceValid=0;
    UMath::Matrix4 mat;
    UMath::Vector3 startPt,endPt;
    bool matValid=false,foundFace=false;
    float bestDist=1.0e38f;
    for (WCollisionInstanceCacheList::const_iterator iIter=instList.begin();iIter!=instList.end();++iIter) {
        WCollisionTri face;
        float dist;
        const WCollisionInstance& cInst=**iIter;
        if (!cInst.NeedsCrossProduct()) {
            if (WCollisionMgr(0,3).FindFaceInCInst(pt,cInst,face,dist)) {
                foundFace=true;
                if (dist<bestDist) {
                    fFaceValid=1;fFace=face;
                    FindSurface(*cInst.fCollisionArticle);
                    bestDist=dist;
                }
            }
        } else {
            if (!matValid) {
                startPt=pt;startPt.y+=fYOffset;
                endPt=pt;endPt.y=pt.y-750.0f;
                WWorldMath::MakeSegSpaceMatrix(startPt,endPt,mat);
                matValid=true;
            }
            if (WCollisionMgr(0,3).FindFaceInCInst(mat,endPt,**iIter,face,dist)) {
                foundFace=true;
                long double candidate_dist=static_cast<long double>(dist)-fYOffset;
                dist=static_cast<float>(candidate_dist);
                if (candidate_dist<bestDist) {
                    fFaceValid=1;fFace=face;
                    FindSurface((*iIter)->fCollisionArticle[0]);
                    bestDist=dist;
                }
            }
        }
    }
    return foundFace;
}

// Native00779170..00779306. The return reports whether the old face contained the input.
bool WWorldPos::FindClosestFace(const WCollisionTriList& triList,const UMath::Vector3& ipt,bool quitIfOnSameFace)
{
    ++fUsageCount;
    UMath::Vector3 pt=ipt;
    bool foundFace=false;
    const bool onSameFace=fFaceValid && PcCollisionTriangleContainsXZ(pt,fFace);
    float bestDist=1.0e38f;
    if(onSameFace && quitIfOnSameFace) return false;
    pt.y+=fYOffset;
    fFaceValid=0;
    for(WCollisionTriList::const_iterator bIter=triList.begin();bIter!=triList.end();++bIter)
    {
        if(foundFace && !(fFace.fSurface.Flags()&4)) break;
        const WCollisionTriBlock* triBlock=*bIter;
        for(WCollisionTriBlock::const_iterator iIter=triBlock->begin();iIter!=triBlock->end();++iIter)
        {
            const WCollisionTri& tri=*iIter;
            if(!PcCollisionTriangleContainsXZ(pt,tri)) continue;
            UMath::Vector3 norm;
            tri.PcGetNormal(&norm);
            const long double height=norm.y==0.0f ? static_cast<long double>(tri.fPt0.y) :
                static_cast<long double>(tri.fPt0.y)-
                ((static_cast<long double>(pt.z)-tri.fPt0.z)*norm.z+
                 (static_cast<long double>(pt.x)-tri.fPt0.x)*norm.x)/norm.y;
            const long double dist=static_cast<long double>(pt.y)-height;
            if(!(dist<bestDist && dist>-1.0f)) continue;
            bestDist=static_cast<float>(dist);
            fFaceValid=1;
            fFace=tri;
            fSurface=tri.fSurfaceRef;
            foundFace=true;
            if(!(fFace.fSurface.Flags()&4)) break;
        }
    }
    if (!(!onSameFace)) return false;
    return true;
}

// Native00779310..00779426. The original bool return is always false.
bool WWorldPos::FindClosestFace(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,const UMath::Vector3& endPt)
{
    ++fUsageCount;
    fFaceValid=0;
    UMath::Matrix4 mat;
    if(WWorldMath::MakeSegSpaceMatrix(pt,endPt,mat))
    {
        fFaceValid=0;
        float bestDist=1.0e38f;
        WCollisionMgr mgr(0,3);
        for(WCollisionInstanceCacheList::const_iterator iIter=instList.begin();iIter!=instList.end();++iIter)
        {
            WCollisionTri face;
            float dist;
            if(mgr.FindFaceInCInst(mat,endPt,**iIter,face,dist) && dist<bestDist)
            {
                fFaceValid=1;
                fFace=face;
                FindSurface(*(*iIter)->fCollisionArticle);
                bestDist=dist;
            }
        }
    }
    return false;
}
