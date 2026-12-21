#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UCrc.h"

namespace CollisionGeometry {
struct _V3c
{
    _V3c();
    _V3c(const _V3c&);
    void Compress(const UMath::Vector3&);
    void Decompress(UMath::Vector3& to) const
    {
        to.x=static_cast<float>(x)*0.001f;
        to.y=static_cast<float>(y)*0.001f;
        to.z=static_cast<float>(z)*0.001f;
    }
    void EndianSwap();
    void operator=(const UMath::Vector3&);
private:
    short x,y,z;
};
struct _Q4c
{
    _Q4c();
    _Q4c(const _Q4c&);
    void Compress(const UMath::Vector4&);
    void Decompress(UMath::Vector4&) const;
    void EndianSwap();
    void operator=(const UMath::Vector4&);
private:
    short x,y,z,w;
};
class Collection;
struct PCloud;
struct Bounds
{
    _Q4c fOrientation;
    _V3c fPosition;
    unsigned short fFlags;
    _V3c fHalfDimensions;
    unsigned char fNumChildren;
    signed char fPCloudIndex;
    _V3c fPivot;
    short fChildIndex;
    float fRadius;
    UCrc32 fSurface,fNameHash;
    Collection* fCollection;
    Bounds();
    Bounds(const Bounds&);
    void GetOrientation(UMath::Vector4&) const;
    void GetPosition(UMath::Vector3&) const;
    void GetPivot(UMath::Vector3&) const;
    void GetHalfDimensions(UMath::Vector3&) const;
    const Bounds* GetRoot() const;
    const Bounds* GetChild(unsigned int) const;
    const Bounds* GetChild(UCrc32) const;
    PCloud* GetPointCloud() const;
    void GetTransform(UMath::Matrix4&) const;
};
}

#include "../../libs/support/utility/UCOM.h"
class SimSurface;
namespace CollisionGeometry {
enum BoundFlags {
    kBounds_Disabled=1,kBounds_PrimVsWorld=2,kBounds_PrimVsObjects=4,kBounds_PrimVsGround=8,
    kBounds_MeshVsGround=16,kBounds_Internal=32,kBounds_Box=64,kBounds_Sphere=128,
    kBounds_Constraint_Conical=256,kBounds_Constraint_Prismatic=512,kBounds_Joint_Female=1024,
    kBounds_Joint_Male=2048,kBounds_Male_Post=4096,kBounds_Joint_Invert=8192
};
class IBoundable : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual const Bounds* GetGeometryNode() const=0;
    virtual bool AddCollisionPrimitive(UCrc32,const UMath::Vector3&,float,const UMath::Vector3&,const SimSurface&,const UMath::Vector4&,BoundFlags)=0;
    virtual bool AddCollisionMesh(UCrc32,const UMath::Vector4*,unsigned int,const SimSurface&,BoundFlags,bool)=0;
protected:
    IBoundable(UTL::COM::Object*);
    virtual ~IBoundable();
private:
    IBoundable(const IBoundable&);
    IBoundable& operator=(const IBoundable&);
};
}


inline void* CollisionGeometry::IBoundable::_IHandle() { return reinterpret_cast<void*>(&CollisionGeometry::IBoundable::_IHandle); }


inline CollisionGeometry::IBoundable::IBoundable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline CollisionGeometry::IBoundable::~IBoundable() {}

// Original Bounds.h types, FDR23 0136CB68/74/80/98. PC independently uses
// the same16-byte headers and48-byte bound records in this serialized image.
namespace CollisionGeometry {
struct BoundsHeader { UCrc32 fNameHash; int fNumBounds,fIsResolved,fPad; };
struct PCloudHeader { int fNumPClouds; int fPad[3]; };
struct PCloud { int fNumVerts; int fPad[2]; UMath::Vector4* fPList; };
class Collection : public BoundsHeader {
public:
    const UCrc32& GetObjectName() const;
    const Bounds* GetRoot() const;
    const Bounds* GetChild(const Bounds*,unsigned int) const;
    const Bounds* GetChild(const Bounds*,UCrc32) const;
    const Bounds* GetBounds(UCrc32) const;
    const PCloud* GetPointCloud(const Bounds*) const;
    bool AddTo(IBoundable*,const Bounds*,const SimSurface&,bool) const;
    void Init();
private:
    void SetParenting(Bounds*,Bounds*);
    const Bounds* GetBounds() const; Bounds* GetBounds();
    PCloudHeader* GetPCHeader(); const PCloudHeader* GetPCHeader() const;
    PCloud* GetPCloud(); const PCloud* GetPCloud() const;
    bool AddNode(IBoundable*,const Bounds*,const SimSurface&,bool) const;
};
const Collection* Lookup(UCrc32);
bool CreateJoint(IBoundable*,UCrc32,IBoundable*,UCrc32,UMath::Vector3*,UMath::Vector3*,unsigned int);
static_assert(sizeof(Bounds)==48,"PC serialized bound stride");
static_assert(sizeof(BoundsHeader)==16&&sizeof(Collection)==16,"PC collection header");
static_assert(sizeof(PCloudHeader)==16&&sizeof(PCloud)==16,"PC point-cloud headers");
}


inline const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetBounds() const
{
    return reinterpret_cast<const Bounds*>(this+1);
}


inline CollisionGeometry::Bounds* CollisionGeometry::Collection::GetBounds()
{
    return reinterpret_cast<Bounds*>(this+1);
}


inline const CollisionGeometry::PCloudHeader* CollisionGeometry::Collection::GetPCHeader() const
{
    return reinterpret_cast<const PCloudHeader*>(GetBounds()+fNumBounds);
}


inline CollisionGeometry::PCloudHeader* CollisionGeometry::Collection::GetPCHeader()
{
    return reinterpret_cast<PCloudHeader*>(GetBounds()+fNumBounds);
}


inline const CollisionGeometry::PCloud* CollisionGeometry::Collection::GetPCloud() const
{
    return reinterpret_cast<const PCloud*>(GetPCHeader()+1);
}


inline CollisionGeometry::PCloud* CollisionGeometry::Collection::GetPCloud()
{
    return reinterpret_cast<PCloud*>(GetPCHeader()+1);
}


inline void CollisionGeometry::_Q4c::Decompress(UMath::Vector4& to) const
{
    to.x=static_cast<float>(static_cast<long double>(x)*3.0518509447574615e-05f);
    to.y=static_cast<float>(static_cast<long double>(y)*3.0518509447574615e-05f);
    to.z=static_cast<float>(static_cast<long double>(z)*3.0518509447574615e-05f);
    to.w=static_cast<float>(static_cast<long double>(w)*3.0518509447574615e-05f);
}


inline void CollisionGeometry::Bounds::GetPivot(UMath::Vector3& to) const
{
    fPivot.Decompress(to);
}


inline void CollisionGeometry::Bounds::GetHalfDimensions(UMath::Vector3& to) const
{
    fHalfDimensions.Decompress(to);
}

// Native006719EF..00671A31; original Bounds.h131 and _V3c48..51.
inline void CollisionGeometry::Bounds::GetPosition(UMath::Vector3& to) const
{
    fPosition.Decompress(to);
}

// The complete original quaternion decode is also used by CreateJoint.
inline void CollisionGeometry::Bounds::GetOrientation(UMath::Vector4& to) const
{
    fOrientation.Decompress(to);
}

// Native00671957..00671981, inlined through the original Bounds.h249..250.
inline const CollisionGeometry::Bounds* CollisionGeometry::Bounds::GetChild(unsigned int index) const
{
    return fCollection->GetChild(this,index);
}

// Native00684E87..00684E9F, complete original inline collection delegation.
inline const CollisionGeometry::Bounds* CollisionGeometry::Bounds::GetChild(UCrc32 name) const
{
    return fCollection->GetChild(this,name);
}

// Native0068717E and006871BF load the named serialized collection key.
inline const UCrc32& CollisionGeometry::Collection::GetObjectName() const
{
    return fNameHash;
}


inline const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetRoot() const
{
    if (fNumBounds>=1) return GetBounds();
    return 0;
}
