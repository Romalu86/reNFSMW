#pragma once

namespace UMath
{
struct Vector3
{
    float x, y, z;
    static const Vector3 kZero;
    float& operator[](int index)
    { return reinterpret_cast<float*>(this)[index]; }
    const float& operator[](int index) const
    { return reinterpret_cast<const float*>(this)[index]; }
};

struct Vector4
{
    float x, y, z, w;
    static const Vector4 kZero;
    static const Vector4 kIdentity;
    float& operator[](int index)
    { return reinterpret_cast<float*>(this)[index]; }
    const float& operator[](int index) const
    { return reinterpret_cast<const float*>(this)[index]; }
};

struct Vector2
{
    float x, y;
    static const Vector2 kZero;
};

typedef Vector4 Quaternion;

struct Matrix3
{
    Vector3 v0, v1, v2;
    static const Matrix3 kZero;
    static const Matrix3 kIdentity;
    const float* GetElements() const
    { return reinterpret_cast<const float*>(this); }
    float* GetElements()
    { return reinterpret_cast<float*>(this); }
    Vector3& operator[](int index)
    { return reinterpret_cast<Vector3*>(this)[index]; }
    const Vector3& operator[](int index) const
    { return reinterpret_cast<const Vector3*>(this)[index]; }
};

struct Matrix4
{
    Vector4 v0, v1, v2, v3;
    static const Matrix4 kZero;
    static const Matrix4 kIdentity;
    const float* GetElements() const
    { return reinterpret_cast<const float*>(this); }
    float* GetElements()
    { return reinterpret_cast<float*>(this); }
    Vector4& operator[](int index)
    { return reinterpret_cast<Vector4*>(this)[index]; }
    const Vector4& operator[](int index) const
    { return reinterpret_cast<const Vector4*>(this)[index]; }
};
}
