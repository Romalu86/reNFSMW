#pragma once
#include "../../ecstasy/eMath.hpp"

namespace ICE
{
// Original ICE declarations FDR4 00923FB4..00923FE4. No UMath aliases.
struct Vector2
{
    float x,y;
    Vector2(); Vector2(float x,float y);
};
struct Vector3
{
    float x,y,z,pad;
    Vector3(); Vector3(float x,float y,float z);
};
struct Vector4
{
    float x,y,z,w;
    Vector4(); Vector4(float x,float y,float z,float w);
};
struct Matrix4
{
    Vector4 v0,v1,v2,v3;
    Matrix4();
};
void RotateX(Matrix4* destination,const Matrix4* source,unsigned short angle);
void RotateY(Matrix4* destination,const Matrix4* source,unsigned short angle);
void RotateZ(Matrix4* destination,const Matrix4* source,unsigned short angle);
}


inline void ICE::RotateX(ICE::Matrix4* destination,const ICE::Matrix4* source,unsigned short angle)
{
    eRotateX(reinterpret_cast<bMatrix4*>(destination),
             const_cast<bMatrix4*>(reinterpret_cast<const bMatrix4*>(source)),angle);
}


inline void ICE::RotateY(ICE::Matrix4* destination,const ICE::Matrix4* source,unsigned short angle)
{
    eRotateY(reinterpret_cast<bMatrix4*>(destination),
             const_cast<bMatrix4*>(reinterpret_cast<const bMatrix4*>(source)),angle);
}


inline void ICE::RotateZ(ICE::Matrix4* destination,const ICE::Matrix4* source,unsigned short angle)
{
    eRotateZ(reinterpret_cast<bMatrix4*>(destination),
             const_cast<bMatrix4*>(reinterpret_cast<const bMatrix4*>(source)),angle);
}


inline ICE::Vector3::Vector3()
{
    x=0.0f; y=0.0f; z=0.0f; pad=0.0f;
}


inline ICE::Vector4::Vector4()
{
    x=0.0f; y=0.0f; z=0.0f; w=0.0f;
}


inline ICE::Matrix4::Matrix4()
{

}

namespace ICE { void MulMatrix(Vector3*,const Matrix4*,const Vector3*); }
inline void ICE::MulMatrix(Vector3* d,const Matrix4* m,const Vector3* v)
{
    bMulMatrix(reinterpret_cast<bVector3*>(d),reinterpret_cast<const bMatrix4*>(m),reinterpret_cast<const bVector3*>(v));
}
