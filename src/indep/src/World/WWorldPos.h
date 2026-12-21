#pragma once
#include "WCollisionTri.h"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
namespace Attrib { class Collection; }
class WCollider; class WCollisionArticle; struct WCollisionInstanceCacheList; struct WCollisionTriList;
// Native constructor449320 proves 0x3C named layout. PS2-only fSurfaceHash at
// WWorldPos level is absent; WCollisionTri+0C is a resolved PC surface pointer.
class WWorldPos {
public:
    // Original allocation members013680A4; native PhysicsObject allocates0x3C.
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
    bool Update(const UMath::Vector3&,UMath::Vector4&,bool,const WCollider*,bool);
    bool OffEdge() const; bool OnValidFace() const { return fFaceValid!=0; } void ForceFaceValidity() { fFaceValid=1; }
    const WSurface& Surface() const;
    bool FindClosestFace(const UMath::Vector3&,bool);
    bool FindClosestFace(const WCollider*,const UMath::Vector3&,bool);
    // Complete native inline006859EB..00685A02, fYOffset at+34.
    void SetTolerance(float yOffset) { fYOffset = yOffset; }
    // Original public Vector3 UNormal boundary004027D0; inner triangle worker is recovered under a provisional name.
    void UNormal(UMath::Vector3*) const;
    void UNormal(UMath::Vector4* norm) const { UNormal(reinterpret_cast<UMath::Vector3*>(norm));norm->w=0.0f; }
    float HeightAtPoint(const UMath::Vector3&) const;
    const UMath::Vector4& FacePoint(int ptInd) const { return reinterpret_cast<const UMath::Vector4*>(&fFace)[ptInd]; }
    void MakeFaceAtPoint(const UMath::Vector3&);
    const Attrib::Collection* GetSurface() const { return fSurface; }
private:
    // The supplied GetWorldNormal body directly uses the private segment
    // search and triangle. The original friend spelling is not retained in
    // debug information; this restores that observed access relationship.
    friend class WCollisionMgr;
    friend struct WorldQueryBindings;
    void FindSurface(const WCollisionArticle& cArt);
    bool FindClosestFaceInternal(const WCollisionInstanceCacheList* instList,const UMath::Vector3& ptRaw,bool quitIfOnSameFace);
    bool FindClosestFaceInternal(const WCollisionInstanceCacheList& instList,const UMath::Vector3& pt);
    bool FindClosestFace(const WCollisionTriList&,const UMath::Vector3&,bool);
    bool FindClosestFace(const WCollisionInstanceCacheList&,const UMath::Vector3&,const UMath::Vector3&);
    WCollisionTri fFace;
    unsigned int fFaceValid:1; unsigned int fMissCount:15; unsigned int fUsageCount:16;
    float fYOffset;
    const Attrib::Collection* fSurface;
};

// Native004027D0..004027F6. Whole original Vector3 overload.
inline void WWorldPos::UNormal(UMath::Vector3* norm) const
{
    if(fFaceValid) fFace.PcGetNormal(norm);
    else { norm->z=0.0f;norm->x=0.0f;norm->y=1.0f; }
}
