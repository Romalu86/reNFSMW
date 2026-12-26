#include "eMath.hpp"

struct D3DXMATRIX;
struct D3DXVECTOR3;
struct D3DXVECTOR4;
extern "C" {
    D3DXMATRIX* __stdcall D3DXMatrixMultiply(D3DXMATRIX* result,const D3DXMATRIX* firstMatrix,const D3DXMATRIX* secondMatrix);
    D3DXVECTOR4* __stdcall D3DXVec3Transform(D3DXVECTOR4* d3dxvector4,const D3DXVECTOR3* d3dxvector3,const D3DXMATRIX* d3dxmatrix);
    D3DXVECTOR4* __stdcall D3DXVec4Transform(D3DXVECTOR4* result,const D3DXVECTOR4* vector,const D3DXMATRIX* matrix);
}
#include <cstring>

void BuildGraphicsLookAtMatrix(bMatrix4* output,const bVector3* eye,const bVector3* target,const bVector3* up);
void eCreateLookAtMatrix(bMatrix4* mat,bVector3& eye,bVector3& center,bVector3& up)
{
    BuildGraphicsLookAtMatrix(mat,&eye,&center,&up);
}

void eMulMatrix(bMatrix4* dest, bMatrix4* a, bMatrix4* b)
{
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(a), reinterpret_cast<const D3DXMATRIX*>(b));
}

void eMulVector(bVector4* dest, const bMatrix4* m, const bVector4* v)
{
    D3DXVec4Transform(reinterpret_cast<D3DXVECTOR4*>(dest), reinterpret_cast<const D3DXVECTOR4*>(v), reinterpret_cast<const D3DXMATRIX*>(m));
}

void eMulVector(bVector3* dest, const bMatrix4* m, const bVector3* v)
{
    D3DXVec3Transform(reinterpret_cast<D3DXVECTOR4*>(dest), reinterpret_cast<const D3DXVECTOR3*>(v), reinterpret_cast<const D3DXMATRIX*>(m));
}

#pragma bss_seg(push, ".bss$839")
bMatrix4 eMathIdentityMatrix;
#pragma bss_seg(pop)
bMatrix4 eMathZeroMatrix;

void eMathInit()
{
    std::memset(&eMathZeroMatrix,0,sizeof(eMathZeroMatrix));
    eMathIdentityMatrix.v0.x=1.0f;eMathIdentityMatrix.v0.y=0.0f;eMathIdentityMatrix.v0.z=0.0f;eMathIdentityMatrix.v0.w=0.0f;
    eMathIdentityMatrix.v1.x=0.0f;eMathIdentityMatrix.v1.y=1.0f;eMathIdentityMatrix.v1.z=0.0f;eMathIdentityMatrix.v1.w=0.0f;
    eMathIdentityMatrix.v2.x=0.0f;eMathIdentityMatrix.v2.y=0.0f;eMathIdentityMatrix.v2.z=1.0f;eMathIdentityMatrix.v2.w=0.0f;
    eMathIdentityMatrix.v3.x=0.0f;eMathIdentityMatrix.v3.y=0.0f;eMathIdentityMatrix.v3.z=0.0f;eMathIdentityMatrix.v3.w=1.0f;
}

void eCreateAxisRotationMatrix(bMatrix4* dest, bVector3& axis, unsigned short angle)
{
    const float c=bCos(angle);
    const float s=bSin(angle);
    const float t=1.0f-c;
    const float x=axis.x,y=axis.y,z=axis.z;
    const float tx=x*t,ty=y*t;
    dest->v0.w=0.0f;dest->v1.w=0.0f;dest->v2.w=0.0f;
    dest->v3.x=0.0f;dest->v3.y=0.0f;dest->v3.z=0.0f;dest->v3.w=1.0f;
    dest->v0.x=tx*x+c;
    dest->v0.y=tx*y-z*s;
    dest->v0.z=y*s+tx*z;
    dest->v1.x=z*s+tx*y;
    dest->v1.y=ty*y+c;
    dest->v1.z=ty*z-x*s;
    dest->v2.x=tx*z-y*s;
    dest->v2.y=x*s+ty*z;
    dest->v2.z=(z*z)*t+c;
}

float eSin(float a)
{
    while (a > 6.283185482025146484375f) a -= 6.283185482025146484375f;
    while (a < 0.0f) a += 6.283185482025146484375f;
    float sign = 1.0f;
    if (a >= 3.1415927410125732421875f) { a -= 3.1415927410125732421875f; sign = -1.0f; }
    if (a >= 1.57079637050628662109375f) a = 3.1415927410125732421875f - a;
    const float a2 = a * a;
    const float a3 = a2 * a;
    const float a5 = a3 * a2;
    const float a7 = a5 * a2;
    return ((a - a3 * 0.166666567325592041015625f + a5 * 0.00833302550017833709716796875f
                               - a7 * 0.000198074136278592050075531005859375f + a7 * a2 * 0.0000026018869903055019676685333251953125f) * sign);
}

void eCreateRotationZ(bMatrix4* dest, unsigned short angle)
{
    const float cosine=bCos(angle);
    const float sine=bSin(angle);
    dest->v0.x=cosine;
    dest->v0.y=sine;
    dest->v0.z=0.0f;dest->v0.w=0.0f;
    dest->v1.x=-sine;
    dest->v1.y=cosine;
    dest->v1.z=0.0f;dest->v1.w=0.0f;
    dest->v2.x=0.0f;dest->v2.y=0.0f;dest->v2.z=1.0f;dest->v2.w=0.0f;
    dest->v3.x=0.0f;dest->v3.y=0.0f;dest->v3.z=0.0f;dest->v3.w=1.0f;
}

void eRotateX(bMatrix4* dest, bMatrix4* a, unsigned short angle)
{
    const float cosine = bCos(angle);
    const float sine = bSin(angle);
    __declspec(align(16)) const bMatrix4 rotation = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, cosine, sine, 0.0f },
        { 0.0f, -sine, cosine, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    };
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(a), reinterpret_cast<const D3DXMATRIX*>(&rotation));
}

void eRotateY(bMatrix4* dest, bMatrix4* a, unsigned short angle)
{
    const float cosine = bCos(angle);
    const float sine = bSin(angle);
    __declspec(align(16)) const bMatrix4 rotation = {
        { cosine, 0.0f, -sine, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { sine, 0.0f, cosine, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    };
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(a), reinterpret_cast<const D3DXMATRIX*>(&rotation));
}

void eRotateZ(bMatrix4* dest, bMatrix4* a, unsigned short angle)
{
    __declspec(align(16)) bMatrix4 rotation;
    eCreateRotationZ(&rotation, angle);
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(a), reinterpret_cast<const D3DXMATRIX*>(&rotation));
}

void eTranslate(bMatrix4* dest, bMatrix4* a, bVector3* tran)
{
    __declspec(align(16)) const bMatrix4 translation = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { tran->x, tran->y, tran->z, 1.0f }
    };
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(a), reinterpret_cast<const D3DXMATRIX*>(&translation));
}

void eCreateTranslationMatrix(bMatrix4* destination, bVector3& tran)
{
    destination->v0.x = 1.0f; destination->v1.y = 1.0f; destination->v2.z = 1.0f;
    destination->v0.y = 0.0f; destination->v0.z = 0.0f; destination->v0.w = 0.0f;
    destination->v1.x = 0.0f; destination->v1.z = 0.0f; destination->v1.w = 0.0f;
    destination->v2.x = 0.0f; destination->v2.y = 0.0f; destination->v2.w = 0.0f;
    destination->v3.x = tran.x; destination->v3.y = tran.y; destination->v3.z = tran.z;
    destination->v3.w = 1.0f;
}

bMatrix4* eInvertTransformationMatrix(bMatrix4* dest, const bMatrix4* tm)
{
    __declspec(align(16)) const bMatrix4 rotation = {
        { tm->v0.x, tm->v1.x, tm->v2.x, 0.0f },
        { tm->v0.y, tm->v1.y, tm->v2.y, 0.0f },
        { tm->v0.z, tm->v1.z, tm->v2.z, 0.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f }
    };
    __declspec(align(16)) const bMatrix4 translation = {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { -tm->v3.x, -tm->v3.y, -tm->v3.z, 1.0f }
    };
    D3DXMatrixMultiply(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(&translation), reinterpret_cast<const D3DXMATRIX*>(&rotation));
    return dest;
}

bMatrix4* eVectorStarMatrix(bMatrix4* dest, bVector3* v, bMatrix4* m)
{
    const double row1x = static_cast<double>(v->y) * m->v1.z - static_cast<double>(v->z) * m->v1.y;
    const double row2x = static_cast<double>(m->v2.z) * v->y - static_cast<double>(m->v2.y) * v->z;
    const float row0y = static_cast<float>(static_cast<double>(v->z) * m->v0.x - static_cast<double>(m->v0.z) * v->x);
    const float row1y = static_cast<float>(static_cast<double>(v->z) * m->v1.x - static_cast<double>(v->x) * m->v1.z);
    const float row2y = static_cast<float>(static_cast<double>(v->z) * m->v2.x - static_cast<double>(m->v2.z) * v->x);
    const float row0z = static_cast<float>(static_cast<double>(m->v0.y) * v->x - static_cast<double>(v->y) * m->v0.x);
    const float row1z = static_cast<float>(static_cast<double>(v->x) * m->v1.y - static_cast<double>(m->v1.x) * v->y);
    const float row2z = static_cast<float>(static_cast<double>(m->v2.y) * v->x - static_cast<double>(v->y) * m->v2.x);
    const double row0x_a = static_cast<double>(m->v0.z) * v->y;
    const double row0x_b = static_cast<double>(v->z) * m->v0.y;
    dest->v0.y = row0y; dest->v1.y = row1y; dest->v2.y = row2y;
    dest->v0.x = static_cast<float>(row0x_a - row0x_b); dest->v0.z = row0z;
    dest->v1.x = static_cast<float>(row1x); dest->v1.z = row1z;
    dest->v2.x = static_cast<float>(row2x); dest->v2.z = row2z;
    return dest;
}

bMatrix4* eInvertRotationMatrix(bMatrix4* dest, bMatrix4* src)
{
    bTransposeMatrix(dest, src);
    dest->v0.w = 0.0f; dest->v1.w = 0.0f; dest->v2.w = 0.0f;
    dest->v3.w = 0.0f;
    dest->v3.x = 0.0f; dest->v3.y = 0.0f; dest->v3.z = 0.0f;
    return dest;
}
