#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UCrc.h"

namespace CollisionGeometry {
struct _V3c
{
    _V3c();
    _V3c(const _V3c& other);
    void Compress(const UMath::Vector3& to);
    void Decompress(UMath::Vector3& to) const
    {
        to.x=static_cast<float>(x)*0.001f;
        to.y=static_cast<float>(y)*0.001f;
        to.z=static_cast<float>(z)*0.001f;
    }
    void EndianSwap();
    void operator=(const UMath::Vector3& other);
private:
    short x,y,z;
};
struct _Q4c
{
    _Q4c();
    _Q4c(const _Q4c& other);
    void Compress(const UMath::Vector4& to);
    void Decompress(UMath::Vector4& to) const;
    void EndianSwap();
    void operator=(const UMath::Vector4& other);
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
    Bounds(const Bounds& bounds);
    void GetOrientation(UMath::Vector4& to) const;
    void GetPosition(UMath::Vector3& to) const;
    void GetPivot(UMath::Vector3& to) const;
    void GetHalfDimensions(UMath::Vector3& to) const;
    const Bounds* GetRoot() const;
    const Bounds* GetChild(unsigned int index) const;
    const Bounds* GetChild(UCrc32 name) const;
    PCloud* GetPointCloud() const;
    void GetTransform(UMath::Matrix4& to) const;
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
    virtual bool AddCollisionPrimitive(UCrc32 primitiveKey,const UMath::Vector3& position,float radius,const UMath::Vector3& dimensions,const SimSurface& simSurface,const UMath::Vector4& orientation,BoundFlags boundFlags)=0;
    virtual bool AddCollisionMesh(UCrc32 meshKey,const UMath::Vector4* vector,unsigned int meshIndex,const SimSurface& simSurface,BoundFlags boundFlags,bool enabled)=0;
protected:
    IBoundable(UTL::COM::Object* object);
    virtual ~IBoundable();
private:
    IBoundable(const IBoundable& boundable);
    IBoundable& operator=(const IBoundable& other);
};
}

inline void* CollisionGeometry::IBoundable::_IHandle() { return reinterpret_cast<void*>(&CollisionGeometry::IBoundable::_IHandle); }

inline CollisionGeometry::IBoundable::IBoundable(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline CollisionGeometry::IBoundable::~IBoundable() {}

namespace CollisionGeometry {
struct BoundsHeader { UCrc32 fNameHash; int fNumBounds,fIsResolved,fPad; };
struct PCloudHeader { int fNumPClouds; int fPad[3]; };
struct PCloud { int fNumVerts; int fPad[2]; UMath::Vector4* fPList; };
class Collection : public BoundsHeader {
public:
    const UCrc32& GetObjectName() const;
    const Bounds* GetRoot() const;
    const Bounds* GetChild(const Bounds* parent,unsigned int idx) const;
    const Bounds* GetChild(const Bounds* parent,UCrc32 name) const;
    const Bounds* GetBounds(UCrc32 hash_name) const;
    const PCloud* GetPointCloud(const Bounds* parent) const;
    bool AddTo(IBoundable* irbc,const Bounds* root,const SimSurface& defsurface,bool parsechildren) const;
    void Init();
private:
    void SetParenting(Bounds* parentBounds,Bounds* childBounds);
    const Bounds* GetBounds() const; Bounds* GetBounds();
    PCloudHeader* GetPCHeader(); const PCloudHeader* GetPCHeader() const;
    PCloud* GetPCloud(); const PCloud* GetPCloud() const;
    bool AddNode(IBoundable* iboundable,const Bounds* geom,const SimSurface& defsurface,bool ischild) const;
};
const Collection* Lookup(UCrc32 object_name_hash);
bool CreateJoint(IBoundable* ifemale,UCrc32 femalenode_name,IBoundable* imale,UCrc32 malenode_name,UMath::Vector3* out_female,UMath::Vector3* out_male,unsigned int joint_flags);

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

inline void CollisionGeometry::Bounds::GetPosition(UMath::Vector3& to) const
{
    fPosition.Decompress(to);
}

inline void CollisionGeometry::Bounds::GetOrientation(UMath::Vector4& to) const
{
    fOrientation.Decompress(to);
}

inline const CollisionGeometry::Bounds* CollisionGeometry::Bounds::GetChild(unsigned int index) const
{
    return fCollection->GetChild(this,index);
}

inline const CollisionGeometry::Bounds* CollisionGeometry::Bounds::GetChild(UCrc32 name) const
{
    return fCollection->GetChild(this,name);
}

inline const UCrc32& CollisionGeometry::Collection::GetObjectName() const
{
    return fNameHash;
}

inline const CollisionGeometry::Bounds* CollisionGeometry::Collection::GetRoot() const
{
    if (fNumBounds>=1) return GetBounds();
    return 0;
}
