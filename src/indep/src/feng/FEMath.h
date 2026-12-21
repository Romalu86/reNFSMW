#pragma once
#include "FEngStandard.h"
#include <cmath>
class FEMatrix4;
class FEQuaternion
{
public:
    float x,y,z,w;
    FEQuaternion() : x(0), y(0), z(0), w(1) {}
    FEQuaternion(float,float,float,float);
    void Conjugate() { x=-x; y=-y; z=-z; }
    FEQuaternion& operator=(const FEQuaternion& q) { x=q.x; y=q.y; z=q.z; w=q.w; return *this; }
    FEQuaternion& operator+=(const FEQuaternion&);
    FEQuaternion& operator-=(const FEQuaternion&);
    FEQuaternion& operator*=(const FEQuaternion& q) { *this = *this * q; return *this; }
    FEQuaternion operator*(const FEQuaternion& q)
    {
        FEQuaternion result;
        result.x = (w*q.x + q.w*x) + (y*q.z - q.y*z);
        result.y = (q.w*y + q.y*w) + (z*q.x - x*q.z);
        float crossZ = x*q.y - y*q.x;
        result.z = (w*q.z + q.w*z) + crossZ;
        result.w = q.w*w - ((q.x*x + q.y*y) + q.z*z);
        return result;
    }
    void GetMatrix(FEMatrix4* matrix);
};
class FEVector2
{
public:
    float x,y;
    FEVector2() : x(0), y(0) {}
    FEVector2(float);
    FEVector2(float xx,float yy) : x(xx), y(yy) {}
    FEVector2(float*);
    FEVector2(const FEVector2&);
    FEVector2 operator+(const FEVector2&) const;
    FEVector2 operator-(const FEVector2& v) const { return FEVector2(x-v.x,y-v.y); }
    FEVector2 operator*(float) const;
    FEVector2 operator/(float) const;
    FEVector2& operator=(const FEVector2& v) { x=v.x; y=v.y; return *this; }
    FEVector2& operator+=(FEVector2 v) { x+=v.x; y+=v.y; return *this; }
    FEVector2& operator-=(FEVector2);
    FEVector2& operator*=(float f) { x*=f; y*=f; return *this; }
    FEVector2& operator*=(FEVector2&);
    FEVector2& operator/=(float);
    FEVector2& operator/=(FEVector2&);
    int operator==(const FEVector2&) const;
    float operator*(const FEVector2&) const;
    float operator[](int) const;
    const float& operator[](int);
    float Dot(const FEVector2& v) const { return x*v.x + y*v.y; }
    float Length() const { return std::sqrt(Dot(*this)); }
    float Normalize();
};
class FEVector3
{
public:
    float x,y,z;
    FEVector3() : x(0), y(0), z(0) {}
    FEVector3(float);
    FEVector3(float xx,float yy,float zz) : x(xx), y(yy), z(zz) {}
    FEVector3(float*);
    FEVector3(const FEVector3&);
    FEVector3 operator+(const FEVector3& v) const { return FEVector3(x+v.x,y+v.y,z+v.z); }
    FEVector3 operator-(const FEVector3& v) const { return FEVector3(x-v.x,y-v.y,z-v.z); }
    FEVector3 operator*(float) const;
    FEVector3 operator*(const FEVector3&) const;
    FEVector3 operator/(float) const;
    FEVector3& operator=(const FEVector3& v) { x=v.x; y=v.y; z=v.z; return *this; }
    FEVector3& operator+=(const FEVector3& v) { x+=v.x; y+=v.y; z+=v.z; return *this; }
    FEVector3& operator-=(const FEVector3&);
    FEVector3& operator*=(float f) { x*=f; y*=f; z*=f; return *this; }
    FEVector3& operator*=(const FEVector3&);
    FEVector3& operator/=(float);
    int operator==(const FEVector3&) const;
    float operator[](int) const;
    const float& operator[](int);
    float Dot(const FEVector3&) const;
    float Length() const;
    float Normalize();
    FEVector3 CrossProduct(const FEVector3&) const;
    operator float*();
};
class FEVector4
{
public:
    float x,y,z,w;
    FEVector4();
    FEVector4(float);
    FEVector4(float,float,float,float);
    FEVector4(const FEVector4&);
    FEVector4& operator=(const FEVector4&);
};
class FEMatrix4
{
public:
    FEMatrix4() {}
    FEMatrix4(const FEMatrix4&);
    FEMatrix4& operator=(const FEMatrix4& matrix) { FEngMemCpy(this, &matrix, sizeof(FEMatrix4)); return *this; }
    void Identify();
    float m11,m12,m13,m14;
    float m21,m22,m23,m24;
    float m31,m32,m33,m34;
    float m41,m42,m43,m44;
};
void FEMultMatrix(FEMatrix4*,const FEMatrix4*,const FEMatrix4*);
void FEMultMatrix(FEVector3*,const FEMatrix4*,const FEVector3*);

inline FEVector2::FEVector2(const FEVector2& v) : x(v.x), y(v.y) {}
inline FEVector3::FEVector3(const FEVector3& v) : x(v.x), y(v.y), z(v.z) {}
