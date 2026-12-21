#pragma once
#include "../../../libs/support/utility/UVector.h"
namespace Dynamics { namespace Inertia {
class Tensor : public UVector3 {
public:
    Tensor() {}
    Tensor(const UMath::Vector3&);
    const Tensor& operator=(const UMath::Vector3&);
    void GetInverseWorldTensor(const UMath::Matrix4&,UMath::Matrix4&) const;
};
// Original inertia.h96..102, FDR23 type01368140. No additional payload.
class Box : public Tensor {
public:
    Box(float mass,float width,float height,float length);
};
class ParallelAxis : public Tensor {
public:
    ParallelAxis(float mass,float width,float height,float length);
};
} }

// Native inline006889E8..00688A52 in Smackable construction. The native x2
// temporary and the first two unit-mass moments are rounded before scaling.
inline Dynamics::Inertia::Box::Box(float mass,float width,float height,float length)
{
    const float x2=static_cast<float>(static_cast<long double>(width)*width);
    const long double y2=static_cast<long double>(height)*height;
    const long double z2=static_cast<long double>(length)*length;
    x=static_cast<float>(static_cast<long double>(static_cast<float>((z2+y2)*0.0833333358168602f))*mass);
    y=static_cast<float>(static_cast<long double>(static_cast<float>((z2+x2)*0.0833333358168602f))*mass);
    z=static_cast<float>(((y2+x2)*0.0833333358168602f)*mass);
}

// Native00486B90..00486BA9 and00486BB0..00486BC9; restore the
// already-accounted source definitions lost from this header.
inline Dynamics::Inertia::Tensor::Tensor(const UMath::Vector3& from)
    : UVector3(from) {}

inline const Dynamics::Inertia::Tensor& Dynamics::Inertia::Tensor::operator=(const UMath::Vector3& from)
{
    UVector3::operator=(from);
    return *this;
}


inline void Dynamics::Inertia::Tensor::GetInverseWorldTensor(const UMath::Matrix4& orientation, UMath::Matrix4& result) const
{
    const float iz=z>0.000001f?1.0f/z:static_cast<float>(z);
    const float iy=y>0.000001f?1.0f/y:static_cast<float>(y);
    const float ix=x>0.000001f?1.0f/x:static_cast<float>(x);
    result.v0.x=static_cast<float>(ix);
    result.v1.y=static_cast<float>(iy);
    result.v2.z=static_cast<float>(iz);
    result.v3.w=1.0f;
    result.v3.z=0.0f;result.v3.y=0.0f;result.v3.x=0.0f;
    result.v2.w=0.0f;result.v2.y=0.0f;result.v2.x=0.0f;
    result.v1.w=0.0f;result.v1.z=0.0f;result.v1.x=0.0f;
    result.v0.w=0.0f;result.v0.z=0.0f;result.v0.y=0.0f;
    UMath::Matrix4 transposed,product;
    PcTransposeMatrix4(orientation,transposed);
    VU0_MATRIX4_mult(result,orientation,product);
    VU0_MATRIX4_mult(transposed,product,result);
}


inline Dynamics::Inertia::ParallelAxis::ParallelAxis(float mass,float width,float height,float length)
{
 volatile UMath::Vector3* zero=this; zero->x=0.0f;zero->y=0.0f;zero->z=0.0f;
    const float x2=static_cast<float>(width)*width;
    const float y2=static_cast<float>(height)*height;
    const float z2=static_cast<float>(length)*length;
    x=static_cast<float>((y2+z2)*mass);
    y=static_cast<float>((x2+z2)*mass);
    z=static_cast<float>((x2+y2)*mass);
}
