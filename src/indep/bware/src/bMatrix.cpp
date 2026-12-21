#include "bMath.hpp"
#include "eMath.hpp"

// Use the DirectX 9 import thunk for the Win32 call at 0x0045ED3B.
struct D3DXMATRIX;
extern "C" D3DXMATRIX* __stdcall D3DXMatrixTranspose(D3DXMATRIX*, const D3DXMATRIX*);

// PC 0x0045E300; bInvertMatrix__FP8bMatrix4PC8bMatrix4
void bInvertMatrix(bMatrix4* dest, const bMatrix4* src)
{
    const float m11 = src->v0.x, m12 = src->v0.y, m13 = src->v0.z;
    const float m21 = src->v1.x, m22 = src->v1.y, m23 = src->v1.z;
    const float m31 = src->v2.x, m32 = src->v2.y, m33 = src->v2.z;
    const float m41 = src->v3.x, m42 = src->v3.y, m43 = src->v3.z;
    const float cofactor00 = m22 * m33 - m32 * m23;
    dest->v0.w = 0.0f;
    const float cofactor10 = static_cast<float>(m33 * m21 - m31 * m23);
    const float cofactor20 = static_cast<float>(m32 * m21 - m31 * m22);
    const float det_inv = static_cast<float>(1.0f /
        (cofactor00 * m11 - cofactor10 * m12 + cofactor20 * m13));
    const float r00 = static_cast<float>(cofactor00 * det_inv);
    dest->v0.x = r00;
    const float r01 = static_cast<float>(-((m33 * m12 - m32 * m13) * det_inv));
    dest->v0.y = r01;
    const float r02 = static_cast<float>((m23 * m12 - m22 * m13) * det_inv);
    dest->v0.z = r02;
    const float r10 = static_cast<float>(-((cofactor10) * det_inv));
    dest->v1.x = r10;
    dest->v1.w = 0.0f; dest->v2.w = 0.0f; dest->v3.w = 1.0f;
    const float r11 = static_cast<float>((m33 * m11 - m31 * m13) * det_inv);
    dest->v1.y = r11;
    const float r12 = static_cast<float>(-((m23 * m11 - m21 * m13) * det_inv));
    dest->v1.z = r12;
    const float r20 = static_cast<float>((cofactor20) * det_inv);
    dest->v2.x = r20;
    const float r21 = static_cast<float>(-((m32 * m11 - m31 * m12) * det_inv));
    dest->v2.y = r21;
    const float r22 = (m11 * m22 - m21 * m12) * det_inv;
    dest->v2.z = static_cast<float>(r22);
    dest->v3.x = static_cast<float>(-((r20) * m43 + (r10) * m42 + (r00) * m41));
    dest->v3.y = static_cast<float>(-((r21) * m43 + (r11) * m42 + (r01) * m41));
    dest->v3.z = static_cast<float>(-(r22 * m43 + (r12) * m42 + (r02) * m41));
}

// PC 0x0045E4D0; fDeterminant__FP8bMatrix4
#if defined(_MSC_VER) && defined(_M_IX86)
#if _MSC_VER >= 1400
#pragma float_control(precise, off, push)
#endif
#endif
float fDeterminant(bMatrix4* m)
{
    const float pair_21_30 = m->v2.y * m->v3.x;
    const float pair_31_23 = m->v3.y * m->v2.w;
    const float pair_20_32 = m->v2.x * m->v3.z;
    const float pair_33_22 = m->v3.w * m->v2.z;
    return m->v1.z * m->v0.w * pair_21_30 - m->v1.w * m->v0.z * pair_21_30
        - (m->v0.w * m->v3.x * m->v2.z * m->v1.y)
        + ((m->v1.w * m->v2.z * m->v0.y + m->v0.z * m->v2.w * m->v1.y) * m->v3.x)
        - (m->v1.z * m->v2.w * m->v3.x * m->v0.y)
        - (m->v3.y * m->v1.z * m->v0.w * m->v2.x)
        + ((m->v1.x * m->v0.w * m->v2.z + m->v1.w * m->v0.z * m->v2.x) * m->v3.y)
        - (m->v3.y * m->v1.w * m->v0.x * m->v2.z)
        - (m->v1.x * m->v0.z * pair_31_23)
        + (pair_20_32 * m->v0.w * m->v1.y)
        + (pair_31_23 * m->v1.z * m->v0.x)
        - (pair_20_32 * m->v1.w * m->v0.y)
        - (m->v2.y * m->v1.x * m->v0.w * m->v3.z)
        + ((m->v2.y * m->v1.w * m->v0.x + m->v1.x * m->v2.w * m->v0.y) * m->v3.z)
        - (m->v2.w * m->v3.z * m->v0.x * m->v1.y)
        - (m->v0.z * m->v2.x * m->v3.w * m->v1.y)
        + ((m->v1.z * m->v2.x * m->v0.y + m->v2.y * m->v1.x * m->v0.z) * m->v3.w)
        - (m->v2.y * m->v1.z * m->v3.w * m->v0.x)
        - (pair_33_22 * m->v1.x * m->v0.y)
        + (pair_33_22 * m->v0.x * m->v1.y);
}
#if defined(_MSC_VER) && defined(_M_IX86)
#if _MSC_VER >= 1400
#pragma float_control(pop)
#endif
#endif

// PC 0x0045E610; fInvertMatrix__FP8bMatrix4T0
void fInvertMatrix(bMatrix4* d, bMatrix4* s)
{
    const float scale = 1.0f / (fDeterminant(s));
    const volatile bMatrix4& matrix = *s;
    d->v0.x = static_cast<float>((
        (matrix.v2.w * s->v3.y) * s->v1.z
        - (matrix.v3.y * s->v2.z) * s->v1.w
        + (matrix.v2.y * s->v3.z) * s->v1.w
        - (matrix.v1.y * s->v2.w) * s->v3.z
        - (matrix.v2.y * s->v3.w) * s->v1.z
        + (matrix.v1.y * s->v3.w) * s->v2.z
    ) * scale);
    d->v0.y = static_cast<float>((
        (matrix.v3.y * s->v2.z) * s->v0.w
        - (matrix.v2.w * s->v3.y) * s->v0.z
        - (matrix.v2.y * s->v3.z) * s->v0.w
        + (matrix.v2.y * s->v3.w) * matrix.v0.z
        + (matrix.v2.w * s->v3.z) * s->v0.y
        - (matrix.v0.y * s->v3.w) * s->v2.z
    ) * scale);
    d->v0.z = static_cast<float>((
        (matrix.v3.y * s->v1.w) * s->v0.z
        - (matrix.v3.y * s->v1.z) * s->v0.w
        + (matrix.v1.y * s->v3.z) * s->v0.w
        - (matrix.v3.z * s->v0.y) * s->v1.w
        - (matrix.v1.y * s->v3.w) * s->v0.z
        + (matrix.v0.y * s->v3.w) * s->v1.z
    ) * scale);
    d->v0.w = static_cast<float>((
        (matrix.v2.y * s->v1.z) * s->v0.w
        - (matrix.v2.y * s->v1.w) * s->v0.z
        - (matrix.v1.y * s->v2.z) * s->v0.w
        + (matrix.v1.y * s->v2.w) * matrix.v0.z
        + (matrix.v0.y * s->v2.z) * s->v1.w
        - (matrix.v2.w * s->v0.y) * s->v1.z
    ) * scale);
    d->v1.x = static_cast<float>((
        (matrix.v3.x * s->v2.z) * s->v1.w
        - (matrix.v3.x * s->v2.w) * s->v1.z
        - (matrix.v2.x * s->v3.z) * s->v1.w
        + (matrix.v1.x * s->v2.w) * matrix.v3.z
        + (matrix.v2.x * s->v3.w) * s->v1.z
        - (matrix.v1.x * s->v3.w) * s->v2.z
    ) * scale);
    d->v1.y = static_cast<float>((
        (matrix.v3.x * s->v2.w) * s->v0.z
        - (matrix.v3.x * s->v2.z) * s->v0.w
        + (matrix.v2.x * s->v3.z) * s->v0.w
        - (matrix.v2.w * s->v3.z) * s->v0.x
        - (matrix.v2.x * s->v3.w) * s->v0.z
        + (matrix.v0.x * s->v3.w) * s->v2.z
    ) * scale);
    d->v1.z = static_cast<float>((
        (matrix.v3.x * s->v1.z) * s->v0.w
        - (matrix.v3.x * s->v1.w) * s->v0.z
        - (matrix.v1.x * s->v3.z) * s->v0.w
        + (matrix.v1.x * s->v3.w) * matrix.v0.z
        + (matrix.v3.z * s->v0.x) * s->v1.w
        - (matrix.v0.x * s->v3.w) * s->v1.z
    ) * scale);
    d->v1.w = static_cast<float>((
        (matrix.v2.x * s->v1.w) * s->v0.z
        - (matrix.v2.x * s->v1.z) * s->v0.w
        + (matrix.v1.x * s->v2.z) * s->v0.w
        - (matrix.v0.x * s->v2.z) * s->v1.w
        - (matrix.v1.x * s->v2.w) * s->v0.z
        + (matrix.v2.w * s->v0.x) * s->v1.z
    ) * scale);
    d->v2.x = static_cast<float>((
        (matrix.v1.y * s->v3.x) * s->v2.w
        - (matrix.v3.x * s->v2.y) * s->v1.w
        + (matrix.v2.x * s->v3.y) * s->v1.w
        - (matrix.v1.x * s->v2.w) * s->v3.y
        - (matrix.v1.y * s->v2.x) * s->v3.w
        + (matrix.v1.x * s->v2.y) * s->v3.w
    ) * scale);
    d->v2.y = static_cast<float>((
        (matrix.v3.x * s->v2.y) * s->v0.w
        - (matrix.v3.x * s->v2.w) * s->v0.y
        - (matrix.v2.x * s->v3.y) * s->v0.w
        + (matrix.v2.w * s->v3.y) * matrix.v0.x
        + (matrix.v2.x * s->v0.y) * s->v3.w
        - (matrix.v2.y * s->v0.x) * s->v3.w
    ) * scale);
    d->v2.z = static_cast<float>((
        (matrix.v3.x * s->v0.y) * s->v1.w
        - (matrix.v1.y * s->v3.x) * s->v0.w
        + (matrix.v1.x * s->v3.y) * s->v0.w
        - (matrix.v3.y * s->v0.x) * s->v1.w
        - (matrix.v1.x * s->v0.y) * s->v3.w
        + (matrix.v1.y * s->v0.x) * s->v3.w
    ) * scale);
    d->v2.w = static_cast<float>((
        (matrix.v1.y * s->v2.x) * s->v0.w
        - (matrix.v2.x * s->v0.y) * s->v1.w
        - (matrix.v1.x * s->v2.y) * s->v0.w
        + (matrix.v2.y * s->v0.x) * matrix.v1.w
        + (matrix.v1.x * s->v2.w) * s->v0.y
        - (matrix.v1.y * s->v2.w) * s->v0.x
    ) * scale);
    d->v3.x = static_cast<float>((
        (matrix.v3.x * s->v2.y) * s->v1.z
        - (matrix.v1.y * s->v3.x) * s->v2.z
        - (matrix.v2.x * s->v3.y) * s->v1.z
        + (matrix.v1.y * s->v2.x) * matrix.v3.z
        + (matrix.v1.x * s->v3.y) * s->v2.z
        - (matrix.v1.x * s->v2.y) * s->v3.z
    ) * scale);
    d->v3.y = static_cast<float>((
        (matrix.v3.x * s->v0.y) * s->v2.z
        - (matrix.v3.x * s->v2.y) * s->v0.z
        + (matrix.v2.x * s->v3.y) * s->v0.z
        - (matrix.v3.y * s->v0.x) * s->v2.z
        - (matrix.v2.x * s->v3.z) * s->v0.y
        + (matrix.v2.y * s->v3.z) * s->v0.x
    ) * scale);
    d->v3.z = static_cast<float>((
        (matrix.v1.y * s->v3.x) * s->v0.z
        - (matrix.v3.x * s->v0.y) * s->v1.z
        - (matrix.v1.x * s->v3.y) * s->v0.z
        + (matrix.v3.y * s->v0.x) * matrix.v1.z
        + (matrix.v1.x * s->v3.z) * s->v0.y
        - (matrix.v1.y * s->v3.z) * s->v0.x
    ) * scale);
    d->v3.w = static_cast<float>((
        (matrix.v2.x * s->v0.y) * s->v1.z
        - (matrix.v1.y * s->v2.x) * s->v0.z
        + (matrix.v1.x * s->v2.y) * s->v0.z
        - (matrix.v2.y * s->v0.x) * s->v1.z
        - (matrix.v1.x * s->v0.y) * s->v2.z
        + (matrix.v1.y * s->v0.x) * s->v2.z
    ) * scale);
}

// PC 0x0045EA70; hermite_basis__FP8bMatrix4T0ffff
#pragma optimize("y", off)
void hermite_basis(bMatrix4* b, bMatrix4* p, float u1, float u2, float u3, float u4)
{
    const float t0_squared = u1 * u1;
    const float t1_squared = u2 * u2;
    const float t2_squared = u3 * u3;
    const float t3_squared = u4 * u4;
    __declspec(align(16)) bMatrix4 parameters = {
        { static_cast<float>(u1 * t0_squared), static_cast<float>(t0_squared), u1, 1.0f },
        { static_cast<float>(u2 * t1_squared), static_cast<float>(t1_squared), u2, 1.0f },
        { static_cast<float>(u3 * t2_squared), static_cast<float>(t2_squared), u3, 1.0f },
        { static_cast<float>(u4 * t3_squared), static_cast<float>(t3_squared), u4, 1.0f }
    };
    __declspec(align(16)) bMatrix4 hermite = {
        { 2.0f, -2.0f, 1.0f, 1.0f },
        { -3.0f, 3.0f, -2.0f, -1.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f, 0.0f }
    };
    __declspec(align(16)) bMatrix4 endpoints = {
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 1.0f, 1.0f, 1.0f, 1.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 3.0f, 2.0f, 1.0f, 0.0f }
    };
    __declspec(align(16)) bMatrix4 inverse, combined;
    fInvertMatrix(&inverse, &parameters);
    eMulMatrix(&parameters, &endpoints, &inverse);
    eMulMatrix(&combined, &hermite, &parameters);
    eMulMatrix(b, &combined, p);
}
#pragma optimize("", on)

// PC 0x0045ECA0; hermite_parameter__FP8bVector4PC8bMatrix4f
void hermite_parameter(bVector4* dest, const bMatrix4* b, float t)
{
    const float squared = t * t;
    __declspec(align(16)) const bVector4 parameter = { static_cast<float>(t * squared), static_cast<float>(squared), t, 1.0f };
    eMulVector(dest, b, &parameter);
}

// PC 0x0045ECF0; bMulMatrix__FP8bMatrix4PC8bMatrix4T1
void bMulMatrix(bMatrix4* dest, const bMatrix4* a, const bMatrix4* b)
{
    eMulMatrix(dest, const_cast<bMatrix4*>(b), const_cast<bMatrix4*>(a));
}

// PC 0x0045ED10; bMulMatrix__FP8bVector4PC8bMatrix4PC8bVector4
void bMulMatrix(bVector4* dest, const bMatrix4* m, const bVector4* v)
{
    eMulVector(dest, m, v);
}

// PC 0x0045ED20; bMulMatrix__FP8bVector3PC8bMatrix4PC8bVector3
void bMulMatrix(bVector3* dest, const bMatrix4* m, const bVector3* v)
{
    eMulVector(dest, m, v);
}

// PC 0x0045ED30; bTransposeMatrix__FP8bMatrix4PC8bMatrix4
bMatrix4* bTransposeMatrix(bMatrix4* dest, const bMatrix4* m)
{
    D3DXMatrixTranspose(reinterpret_cast<D3DXMATRIX*>(dest), reinterpret_cast<const D3DXMATRIX*>(m));
    return dest;
}
