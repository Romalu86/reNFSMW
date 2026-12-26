#pragma once
#include "WCollisionTri.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
namespace Attrib { class Collection; }
class WCollider; class WCollisionArticle; struct WCollisionInstanceCacheList; struct WCollisionTriList;

class WWorldPos {
public:

    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    WWorldPos(float yOffset) {
        fFaceValid=0;fMissCount=0;fYOffset=yOffset;fUsageCount=0;
        fFace.fPt0=UMath::Vector3::kZero;
        fFace.fPt1=UMath::Vector3::kZero;
        fFace.fPt2=UMath::Vector3::kZero;
        fSurface=0;
    }
    ~WWorldPos() {}
    bool Update(const UMath::Vector3& pos,UMath::Vector4& dest,bool usecache,const WCollider* collider,bool keep_valid);
    bool OffEdge() const; bool OnValidFace() const { return fFaceValid!=0; } void ForceFaceValidity() { fFaceValid=1; }
    const WSurface& Surface() const;
    bool FindClosestFace(const UMath::Vector3& ptRaw,bool quitIfOnSameFace);
    bool FindClosestFace(const WCollider* collider,const UMath::Vector3& ptRaw,bool quitIfOnSameFace);

    void SetTolerance(float yOffset) { fYOffset = yOffset; }

    void UNormal(UMath::Vector3* norm) const;
    void UNormal(UMath::Vector4* norm) const { UNormal(reinterpret_cast<UMath::Vector3*>(norm));norm->w=0.0f; }
    float HeightAtPoint(const UMath::Vector3& pt) const;
    const UMath::Vector4& FacePoint(int ptInd) const { return reinterpret_cast<const UMath::Vector4*>(&fFace)[ptInd]; }
    void MakeFaceAtPoint(const UMath::Vector3& inPoint);
    const Attrib::Collection* GetSurface() const { return fSurface; }
private:

    friend class WCollisionMgr;
    friend struct WorldQueryBindings;
    void FindSurface(const WCollisionArticle& cArt);
    bool FindClosestFaceInternal(const WCollisionInstanceCacheList* instList,const UMath::Vector3& ptRaw,bool quitIfOnSameFace);
    bool FindClosestFaceInternal(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt);
    bool FindClosestFace(const WCollisionTriList& triList,const UMath::Vector3& ipt,bool quitIfOnSameFace);
    bool FindClosestFace(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt,const UMath::Vector3& endPt);
    WCollisionTri fFace;
    unsigned int fFaceValid:1; unsigned int fMissCount:15; unsigned int fUsageCount:16;
    float fYOffset;
    const Attrib::Collection* fSurface;
};

inline void WWorldPos::UNormal(UMath::Vector3* norm) const
{
    if(fFaceValid) fFace.PcGetNormal(norm);
    else { norm->z=0.0f;norm->x=0.0f;norm->y=1.0f; }
}
