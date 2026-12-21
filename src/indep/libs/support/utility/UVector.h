#pragma once
#include "UMath.h"
#include <cstring>
extern "C" float rsqrt(float);

// Original UVector3 named PC12-byte payload; PS2 uses16-byte alignment.
struct UVector3 : public UMath::Vector3
{
    UVector3() { x=0.0f;y=0.0f;z=0.0f; }
    UVector3(const UMath::Vector3& from) { x=from.x;y=from.y;z=from.z; }
    UVector3(float fx,float fy,float fz) { x=fx;y=fy;z=fz; }
    UVector3(const UMath::Vector4&);
    void Negate() { x=-x;y=-y;z=-z; }
    const UVector3& operator=(const UMath::Vector3& from)
    { x=from.x;y=from.y;z=from.z;return *this; }
    const UVector3& operator=(const UMath::Vector4&);
    float Normalize()
    {
        const float vz = z;
        const float vy = y;
        const float vx = x;
        union { float value; unsigned int bits; } volatile squaredLength;
        squaredLength.value = static_cast<float>((vx * vx + vy * vy) + vz * vz);
        const unsigned int bits = squaredLength.bits;
        float rounded;
        std::memcpy(&rounded, &bits, sizeof(rounded));
        const float m=rsqrt(rounded);
        if(m!=0.0f)
        {
            const float scale=1.0f/m;
            x=static_cast<float>(scale*x);
            y=static_cast<float>(scale*y);
            z=static_cast<float>(scale*z);
        }
        return static_cast<float>(m);
    }
    UVector3 Normal() const;
    void Abs();
    float Magnitude() const
    {
        const float vz = z;
        const float vy = y;
        const float vx = x;
        union { float value; unsigned int bits; } volatile squaredLength;
        squaredLength.value = static_cast<float>((vx * vx + vy * vy) + vz * vz);
        const unsigned int bits = squaredLength.bits;
        float rounded;
        std::memcpy(&rounded, &bits, sizeof(rounded));
        return rsqrt(rounded);
    }
    float Dot(const UMath::Vector3& v) const { return (v.z*z+v.y*y)+v.x*x; }
    UVector3 Cross(const UMath::Vector3& v) const
    { return UVector3(y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x); }
    void operator*=(const UMath::Matrix4& matrix)
    {
        UMath::Vector3 rotated;
        PcRotateVector3ByMatrix4(*this,matrix,rotated);
        *this=rotated;
    }
    void operator/=(float);
    void operator*=(float scale) { x=scale*x;y=scale*y;z=scale*z; }
    void operator+=(const UMath::Vector3&);
    void operator-=(const UMath::Vector3& v) { x-=v.x;y-=v.y;z-=v.z; }
    void Project(const UVector3&,const UVector3&);
    float GetProjection(const UVector3&,const UVector3&) const;
    float GetAngle(const UVector3&) const;
};


inline UVector3::UVector3(const UMath::Vector4& from)
{
    x=from.x;y=from.y;z=from.z;
}

// Original UVector.h149..201, FDR31 type018D5EC0. The complete quaternion
// payload is the original four-component Vector4 base.
struct UQuat : public UMath::Vector4
{
    UQuat();
    const UQuat& operator=(const UMath::Vector4& from)
    {
        x=from.x;y=from.y;z=from.z;w=from.w;
        return *this;
    }
    void BuildDeltaAxis(const UMath::Vector3& from,const UMath::Vector3& to);
};

// Native00762380..007623A6; the original default is an identity rotation.
inline UQuat::UQuat() : UMath::Vector4(UMath::Vector4::kIdentity)
{
}

// Native0076C3E0..0076C4D0. The first test uses the retained dot product;
// subsequent operations use its native single-precision spill.
inline void UQuat::BuildDeltaAxis(const UMath::Vector3& from,const UMath::Vector3& to)
{
    const float wideDot=((from.z)*to.z+
        (from.y)*to.y)+(from.x)*to.x;
    const float dot=static_cast<float>(wideDot);
    if(wideDot>0.9999899864196777f)
    {
        *this=UMath::Vector4::kIdentity;
        return;
    }
    UMath::Vector3 axis;
    PcCrossUMathVector3(from,to,axis);
    if(dot<-0.9999899864196777f)
    {
        x=axis.x;y=axis.y;z=axis.z;w=0.0f;
        NormalizeUMathVector4InPlace(*this);
        return;
    }
    const float length=rsqrt(static_cast<float>(((dot)+1.0f)*2.0f));
    const float scale=1.0f/length;
    x=static_cast<float>((axis.x)*scale);
    y=static_cast<float>((axis.y)*scale);
    z=static_cast<float>(scale*axis.z);
    w=static_cast<float>(length*0.5f);
}

static_assert(sizeof(UQuat)==16,"Native quaternion payload");
