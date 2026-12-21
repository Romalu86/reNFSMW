#pragma once
#include "../../libs/support/miscellaneous/CARP.h"
#include "WSurfaceTypes.h"
#include "WCollisionTri.h"

// Native mutable scale905CF4; original spelling remains provisional.
extern float pcCollisionVertexScale;
class WSurface;struct WCollisionTri;class WCollisionArticle;
namespace Attrib { class Collection; }
class WCollisionObject : public CARP::CollisionObject
{
public:
    WCollisionObject();
    const WCollisionObject* Next() const;
    void MakeMatrix(UMath::Matrix4&,bool) const;
    WSurface GetWSurface() const { return WSurface(fSurface.fSurface, fSurface.fFlags); }
    bool IsDynamic() const;bool IsRenderable() const;
};
class WCollisionInstance : public CARP::CollisionInstance
{
public:
    WCollisionInstance(const WCollisionArticle*);
    void MakeMatrix(UMath::Matrix4&,bool) const;
    void CalcPosition(UMath::Vector3&) const;
    const char* GetName() const;
    bool NeedsCrossProduct() const { return (fFlags & 3) != 0; }
    bool HasArticle(const WCollisionArticle*) const;
    float CalcSphericalRadius() const;
    void SetOrientation(const UMath::Matrix4&);
    bool IsYVecNotUp() const { return (fFlags & 1) != 0; }
    bool IsDynamic() const { return (fFlags & 2) != 0; }
    bool IsDisabled() const;
};

struct WCollisionPackedVert
{
    short x, y, z;
    CARP::CollisionSurface surface;
};
struct WCollisionStrip
{
    const WCollisionPackedVert* Verts() const
    { return reinterpret_cast<const WCollisionPackedVert*>(this); }
    WCollisionPackedVert* Verts();
    void MakeFace(unsigned int,const UMath::Vector3&,WCollisionTri&) const;
    void MakeNextFace(unsigned int,const UMath::Vector3&,WCollisionTri&) const;
    unsigned int NumVerts() const
    { return *reinterpret_cast<const unsigned short*>(&Verts()[0].surface); }
    unsigned int Flags() const
    { return *reinterpret_cast<const unsigned short*>(&Verts()[1].surface); }
    unsigned int NumTris() const { return NumVerts() - 2; }
    unsigned int TotalSize() const;
    const WCollisionStrip* NextStrip() const;
};
class WCollisionStripSphere
{
public:
    UMath::Vector3 fPos;
    unsigned short fRadius;
    unsigned int Offset() const { return fOffset; }
    void SetOffset(int);
private:
    unsigned short fOffset;
    WCollisionStripSphere();
};
extern "C" float rsqrt(float);
struct WCollisionBarrier
{
    UMath::Vector4 fPts[2];
    const UMath::Vector4* GetPt(int) const;
    const UMath::Vector4* GetPts() const { return fPts; }
    const WCollisionBarrier* Next() const { return this + 1; }
    float YTop() const { return fPts[0].y > fPts[1].y ? fPts[0].y : fPts[1].y; }
    float YBot() const { return fPts[0].y < fPts[1].y ? fPts[0].y : fPts[1].y; }
    float GetInvXZLength() const { return fPts[1].w; }
    void InitBarrier(const UMath::Vector4*,const WSurface&);
    void SetSurface(const WSurface&);
    const WSurface& GetWSurface() const
    { return *reinterpret_cast<const WSurface*>(&fPts[0].w); }
    float DistSq(const UMath::Vector3& pt) const
    {
        const float x0 = fPts[0].x, z0 = fPts[0].z;
        const float x1 = fPts[1].x, z1 = fPts[1].z;
        const float px = pt.x, pz = pt.z;
        const float dx = x1 - x0, dz = z1 - z0;
        const float inverseLength = fPts[1].w;
        float u = (((px - x0) * dx + (pz - z0) * dz) * inverseLength) * inverseLength;
        if (u < 0.0f)
        {
            const float x = x0 - px, z = z0 - pz;
            return x*x + z*z;
        }
        if (u > 1.0f)
        {
            const float x = x1 - px, z = z1 - pz;
            return x*x + z*z;
        }
        const float x = dx*u + x0 - px, z = dz*u + z0 - pz;
        return x*x + z*z;
    }
    float SimpleDistSq(const UMath::Vector3&) const;
    void GetNormal(UMath::Vector3& normal) const
    {
        const float inverseLength = fPts[1].w;
        const float deltaZ=fPts[1].z - fPts[0].z;
        normal.y = 0.0f;
        normal.x = deltaZ * inverseLength;
        normal.z = -((fPts[1].x - fPts[0].x) * inverseLength);
    }
    void GetCenter(UMath::Vector4& center) const
    {
        center.x = (fPts[1].x + fPts[0].x) * 0.5f;
        center.y = (fPts[1].y + fPts[0].y) * 0.5f;
        center.z = (fPts[1].z + fPts[0].z) * 0.5f;
    }
    float GetWidth() const
    {
        const float x = fPts[0].x - fPts[1].x;
        const float z = fPts[0].z - fPts[1].z;
        return rsqrt(x*x + z*z);
    }
    float GetHeight() const
    {
        float height = fPts[0].y - fPts[1].y;
        if (height < 0.0f) height = -height;
        return height;
    }
};
// Full 16-byte native resource declaration. Resolved-state byte is provisional;
// the remaining scalar members retain original names. Surface values are PC pointers.
class WCollisionArticle
{
public:
    unsigned short fNumStrips, fStripsSize, fNumEdges, fEdgesSize;
    unsigned char fResolvedFlag; // PC-only field spelling, R20 temporary-name record.
    unsigned char fNumSurfaces;
    unsigned short fSurfacesSize,fCompartmentId;
    short fFlags;
    void PcResolveSurfaceReferences();
    unsigned int TotalSize() const;
    const WCollisionStrip* GetStrip(unsigned int) const;
    const Attrib::Collection* GetSurface(unsigned int ind) const {
        const char* dataStart=reinterpret_cast<const char*>(this)+16+fStripsSize+fEdgesSize;
        return reinterpret_cast<const Attrib::Collection* const*>(dataStart)[ind];
    }
    const WCollisionBarrier* GetBarrier(unsigned int index) const
    {
        const char* data=reinterpret_cast<const char*>(this+1)+fStripsSize;
        return reinterpret_cast<const WCollisionBarrier*>(data)+index;
    }
    const WCollisionStripSphere* GetStripSphere(unsigned int index) const
    { return reinterpret_cast<const WCollisionStripSphere*>(this+1)+index; }
};

// Original type FDR31 018D78F4. PC+20 is a resolved pointer, not a PS2 hash.
struct WCollisionBarrierListEntry {
    WCollisionBarrier fB;
    const Attrib::Collection* fSurfaceRef; // Explicitly provisional R20 spelling.
    float fDistanceToSq;
    WCollisionBarrierListEntry();
    WCollisionBarrierListEntry(const WCollisionBarrier&,const Attrib::Collection*,float);
    bool operator<(const WCollisionBarrierListEntry&) const;
};

// R25: native inline initialization0040490E..00404949; original definition binding remains provisional.
inline WCollisionBarrierListEntry::WCollisionBarrierListEntry()
    : fSurfaceRef(0), fDistanceToSq(0.0f)
{
    fB.fPts[0].x=0.0f; fB.fPts[0].y=0.0f; fB.fPts[0].z=0.0f; fB.fPts[0].w=0.0f;
    fB.fPts[1].x=0.0f; fB.fPts[1].y=0.0f; fB.fPts[1].z=0.0f; fB.fPts[1].w=0.0f;
}


inline void WCollisionStrip::MakeFace(unsigned int index,const UMath::Vector3& offset,WCollisionTri& destination) const
{
    const WCollisionPackedVert* vertices=Verts()+index;
    destination.fPt0.x=static_cast<float>(vertices[0].x*pcCollisionVertexScale+offset.x);
    destination.fPt0.y=static_cast<float>(vertices[0].y*pcCollisionVertexScale+offset.y);
    const float z0=vertices[0].z*pcCollisionVertexScale+offset.z;
    destination.fSurfaceRef=0;destination.fPt0.z=static_cast<float>(z0);
    destination.fPt1.x=static_cast<float>(vertices[1].x*pcCollisionVertexScale+offset.x);
    destination.fPt1.y=static_cast<float>(vertices[1].y*pcCollisionVertexScale+offset.y);
    const float z1=vertices[1].z*pcCollisionVertexScale+offset.z;
    destination.fFlags=0;destination.fPt1.z=static_cast<float>(z1);
    destination.fPt2.x=static_cast<float>(vertices[2].x*pcCollisionVertexScale+offset.x);
    destination.fPt2.y=static_cast<float>(vertices[2].y*pcCollisionVertexScale+offset.y);
    destination.fPt2.z=static_cast<float>(vertices[2].z*pcCollisionVertexScale+offset.z);
    destination.fSurface=WSurface(vertices[2].surface);
}


inline void WCollisionStrip::MakeNextFace(unsigned int index,const UMath::Vector3& offset,WCollisionTri& destination) const
{
    destination.fPt0.x=destination.fPt1.x;
    const float firstY=destination.fPt1.y,firstZ=destination.fPt1.z;
    destination.fPt0.y=firstY;destination.fPt0.z=firstZ;
    destination.fPt1.x=destination.fPt2.x;
    const float secondY=destination.fPt2.y,secondZ=destination.fPt2.z;
    destination.fPt1.y=secondY;destination.fPt1.z=secondZ;
    const WCollisionPackedVert& vertex=Verts()[index+2];
    destination.fPt2.x=static_cast<float>(vertex.x*pcCollisionVertexScale+offset.x);
    destination.fPt2.y=static_cast<float>(vertex.y*pcCollisionVertexScale+offset.y);
    destination.fPt2.z=static_cast<float>(vertex.z*pcCollisionVertexScale+offset.z);
    destination.fSurface=WSurface(vertex.surface);
}

// R26 native inline constructor007846F2..00784724; PC surface field stores a pointer.
inline WCollisionBarrierListEntry::WCollisionBarrierListEntry(const WCollisionBarrier& barrier,const Attrib::Collection* surface,float distance)
    : fB(barrier),fSurfaceRef(surface),fDistanceToSq(distance) {}

// R26 native comparison in upper_bound0077CB70, original declared operator<.
inline bool WCollisionBarrierListEntry::operator<(const WCollisionBarrierListEntry& other) const
{
    return fDistanceToSq<other.fDistanceToSq;
}

// PC00763070: full 64-byte matrix copy precedes the translation branch.
inline void WCollisionObject::MakeMatrix(UMath::Matrix4& matrix, bool addTranslation) const
{
    matrix = fMat;
    if (addTranslation)
    {
        matrix.v3.x = fPosRadius.x;
        matrix.v3.y = fPosRadius.y;
        matrix.v3.z = fPosRadius.z;
        matrix.v3.w = 1.0f;
        return;
    }
    matrix.v3.x = 0.0f;
    matrix.v3.y = 0.0f;
    matrix.v3.z = 0.0f;
    matrix.v3.w = 1.0f;
}
