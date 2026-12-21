#include "UMath.h"
#include "../../../bware/inc/bMath.hpp"

// PC 005CB5D0..005CB65E; PS2 VU0_Atan2__Fff, record 01086BCC.
// This PC version uses bATan's signed 16-bit turn value after the observed
// epsilon filter; no PS2 vector-unit algorithm is carried over.
float VU0_Atan2(float opposite, float adjacent)
{
    float x = (adjacent < 0.0f ? -adjacent : adjacent) > 9.999999974752427e-7f ? adjacent : 0.0f;
    float y = (opposite < 0.0f ? -opposite : opposite) > 9.999999974752427e-7f ? opposite : 0.0f;
    return static_cast<short>(bATan(x, y)) * 1.52587890625e-5f;
}

// A06 original UVectorMath definitions.
#include "UVectorMath.h"
#include <math.h>

// PC 005CA6F0..005CA747
void VU0_ExtractXAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result)
{
    const float xy = (quat.x * quat.y) + (quat.x * quat.y);
    const float xz = (quat.x * quat.z) + (quat.x * quat.z);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    result.x = 1.0f - (zz + yy);
    result.y = wz + xy;
    result.z = xz - wy;
}

// PC 005CA750..005CA7A7
void VU0_ExtractXAxis4FromQuat(const UMath::Vector4& quat, UMath::Vector4& result)
{
    const float xy = (quat.x * quat.y) + (quat.x * quat.y);
    const float xz = (quat.x * quat.z) + (quat.x * quat.z);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    result.x = 1.0f - (zz + yy);
    result.y = wz + xy;
    result.z = xz - wy;
}

// PC 005CA7B0..005CA80C
void VU0_ExtractYAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float xy = (quat.y * quat.x) + (quat.y * quat.x);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    result.x = xy - wz;
    result.y = 1.0f - (zz + xx);
    result.z = yz + wx;
}

// PC 005CA810..005CA86C
void VU0_ExtractYAxis4FromQuat(const UMath::Vector4& quat, UMath::Vector4& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float xy = (quat.y * quat.x) + (quat.y * quat.x);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    result.x = xy - wz;
    result.y = 1.0f - (zz + xx);
    result.z = yz + wx;
}

// PC 005CA870..005CA8C0
void VU0_ExtractZAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float xz = (quat.z * quat.x) + (quat.z * quat.x);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    result.x = xz + wy;
    result.y = yz - wx;
    result.z = 1.0f - (yy + xx);
}

// PC 005CA8C0..005CA910
void VU0_ExtractZAxis4FromQuat(const UMath::Vector4& quat, UMath::Vector4& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float xz = (quat.z * quat.x) + (quat.z * quat.x);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    result.x = xz + wy;
    result.y = yz - wx;
    result.z = 1.0f - (yy + xx);
}

// PC 005CA910..005CA9EE
void VU0_quattom4(const UMath::Vector4& quat, UMath::Matrix4& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float xy = (quat.y * quat.x) + (quat.y * quat.x);
    const float xz = (quat.z * quat.x) + (quat.z * quat.x);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    result.v0.x = 1.0f - (zz + yy);
    result.v0.y = wz + xy;
    static_cast<volatile float&>(result.v0.z) = xz - wy;
    static_cast<volatile float&>(result.v0.w) = 0.0f;
    result.v1.x = xy - wz;
    result.v1.y = 1.0f - (zz + xx);
    static_cast<volatile float&>(result.v1.z) = yz + wx;
    static_cast<volatile float&>(result.v1.w) = 0.0f;
    result.v2.x = wy + xz;
    result.v2.y = yz - wx;
    static_cast<volatile float&>(result.v2.z) = 1.0f - (yy + xx);
    static_cast<volatile float&>(result.v2.w) = 0.0f;
    result.v3.x = 0.0f;
    result.v3.y = 0.0f;
    result.v3.z = 0.0f;
    result.v3.w = 1.0f;
}

// PC 005CA9F0..005CAAF6
void VU0_SQTquattom4(const UMath::Vector4& s, const UMath::Vector4& quat, const UMath::Vector4& t, UMath::Matrix4& result)
{
    const float xx = (quat.x * quat.x) + (quat.x * quat.x);
    const float yy = (quat.y * quat.y) + (quat.y * quat.y);
    const float zz = (quat.z * quat.z) + (quat.z * quat.z);
    const float xy = (quat.y * quat.x) + (quat.y * quat.x);
    const float xz = (quat.z * quat.x) + (quat.z * quat.x);
    const float wx = (quat.w * quat.x) + (quat.w * quat.x);
    const float yz = (quat.z * quat.y) + (quat.z * quat.y);
    const float wy = (quat.w * quat.y) + (quat.w * quat.y);
    const float wz = (quat.w * quat.z) + (quat.w * quat.z);
    result.v0.x = (1.0f - (zz + yy)) * s.x;
    result.v0.y = (wz + xy) * s.y;
    static_cast<volatile float&>(result.v0.z) = (xz - wy) * s.z;
    static_cast<volatile float&>(result.v0.w) = 0.0f;
    result.v1.x = (xy - wz) * s.x;
    result.v1.y = (1.0f - (zz + xx)) * s.y;
    result.v1.z = (yz + wx) * s.z;
    result.v1.w = 0.0f;
    result.v2.x = (wy + xz) * s.x;
    result.v2.y = (yz - wx) * s.y;
    static_cast<volatile float&>(result.v2.z) = (1.0f - (yy + xx)) * s.z;
    static_cast<volatile float&>(result.v2.w) = 0.0f;
    result.v3.x = t.x;
    result.v3.y = t.y;
    result.v3.z = t.z;
    result.v3.w = 1.0f;
}

// PC 005CAB00..005CABC5
#pragma optimize("y", off)
void VU0_MATRIX4_mult(const UMath::Matrix4& m1, const UMath::Matrix4& m2, UMath::Matrix4& result)
{
    UMath::Vector4 product[4];
    const UMath::Vector4* p = &m1.v0;
    UMath::Vector4* output = product;
    int rows = 4;
    do
    {
        output->x = ((m2.v3.x * p->w + m2.v1.x * p->y) + m2.v2.x * p->z) + p->x * m2.v0.x;
        output->y = ((p->x * m2.v0.y + p->w * m2.v3.y) + m2.v2.y * p->z) + p->y * m2.v1.y;
        output->z = ((m2.v0.z * p->x + p->w * m2.v3.z) + m2.v2.z * p->z) + p->y * m2.v1.z;
        output->w = ((m2.v3.w * p->w + m2.v1.w * p->y) + m2.v2.w * p->z) + p->x * m2.v0.w;
        ++p;
        ++output;
    } while (--rows);
    std::memcpy(&result, product, sizeof(product));
}
#pragma optimize("", on)

// PC 005CACB0..005CAE92
void VU0_MATRIX3x4_mult(const UMath::Matrix4& m1, const UMath::Matrix4& m2, UMath::Matrix4& result)
{
    UMath::Vector4 left[3] = {m1.v0, m1.v1, m1.v2};
    UMath::Vector4 right[3] = {m2.v0, m2.v1, m2.v2};
    result.v0.x = (right[2].x * left[0].z + right[1].x * left[0].y) + left[0].x * right[0].x;
    result.v0.y = (right[2].y * left[0].z + right[1].y * left[0].y) + left[0].x * right[0].y;
    result.v0.z = (right[2].z * left[0].z + right[1].z * left[0].y) + left[0].x * right[0].z;
    result.v1.x = (right[2].x * left[1].z + right[1].x * left[1].y) + left[1].x * right[0].x;
    result.v1.y = (right[2].y * left[1].z + right[1].y * left[1].y) + left[1].x * right[0].y;
    result.v1.z = (right[2].z * left[1].z + right[1].z * left[1].y) + left[1].x * right[0].z;
    result.v2.x = (right[2].x * left[2].z + right[1].x * left[2].y) + left[2].x * right[0].x;
    result.v2.y = (right[2].y * left[2].z + right[1].y * left[2].y) + left[2].x * right[0].y;
    result.v2.z = (right[2].z * left[2].z + right[1].z * left[2].y) + left[2].x * right[0].z;
    result.v2.w = 0.0f;
    result.v1.w = 0.0f;
    result.v0.w = 0.0f;
}

// PC 005CAEA0..005CAFDF
void VU0_v3quatrotate(const UMath::Vector4& q, const UMath::Vector3& v, UMath::Vector3& result)
{
    const UMath::Vector3 firstCross = {
        v.z * q.y - v.y * q.z,
        v.x * q.z - q.x * v.z,
        q.x * v.y - v.x * q.y
    };
    UMath::Vector3 product;
    std::memcpy(&product, &firstCross, sizeof(product));
    product.x = q.w * v.x + product.x;
    product.y = q.w * v.y + product.y;
    product.z = q.w * v.z + product.z;
    const UMath::Vector3 secondCross = {
        product.y * q.z - product.z * q.y,
        product.z * q.x - product.x * q.z,
        product.x * q.y - product.y * q.x
    };
    UMath::Vector3 crossProduct;
    std::memcpy(&crossProduct, &secondCross, sizeof(crossProduct));
    const float dot = (q.x * v.x + v.z * q.z) + v.y * q.y;
    const UMath::Vector3 projection = {dot * q.x, dot * q.y, dot * q.z};
    const float w = q.w;
    result.x = (product.x * w + projection.x) - crossProduct.x;
    result.y = (product.y * w + projection.y) - crossProduct.y;
    result.z = (product.z * w + projection.z) - crossProduct.z;
}

// PC 005CB0B0..005CB20D
void VU0_v3quatrotate_xlate(const UMath::Vector4& q, const UMath::Vector3& v, const UMath::Vector3& t, UMath::Vector3& result)
{
    const UMath::Vector3 firstCross = {
        v.z * q.y - v.y * q.z,
        v.x * q.z - q.x * v.z,
        q.x * v.y - v.x * q.y
    };
    UMath::Vector3 product;
    std::memcpy(&product, &firstCross, sizeof(product));
    product.x = q.w * v.x + product.x;
    product.y = q.w * v.y + product.y;
    product.z = q.w * v.z + product.z;
    const UMath::Vector3 secondCross = {
        product.y * q.z - product.z * q.y,
        product.z * q.x - product.x * q.z,
        product.x * q.y - product.y * q.x
    };
    UMath::Vector3 crossProduct;
    std::memcpy(&crossProduct, &secondCross, sizeof(crossProduct));
    const float dot = (v.z * q.z + v.y * q.y) + q.x * v.x;
    const UMath::Vector3 projection = {dot * q.x, dot * q.y, dot * q.z};
    const float w = q.w;
    result.x = (product.x * w + projection.x) - crossProduct.x;
    result.y = (product.y * w + projection.y) - crossProduct.y;
    result.z = (product.z * w + projection.z) - crossProduct.z;
    result.x = result.x + t.x;
    result.y = result.y + t.y;
    result.z = result.z + t.z;
}

// PC 005CB300..005CB3A1
#pragma optimize("s", on)
void VU0_MATRIX4_3x3transpose(const UMath::Matrix4& m, UMath::Matrix4& result)
{
    unsigned int y2, y0, x2, x1, z0, z1;
    std::memcpy(&y2, &m.v2.y, sizeof(y2));
    std::memcpy(&y0, &m.v0.y, sizeof(y0));
    std::memcpy(&x2, &m.v2.x, sizeof(x2));
    std::memcpy(&x1, &m.v1.x, sizeof(x1));
    std::memcpy(&z0, &m.v0.z, sizeof(z0));
    std::memcpy(&z1, &m.v1.z, sizeof(z1));
    std::memcpy(&result.v0.y, &x1, sizeof(x1));
    std::memcpy(&result.v0.z, &x2, sizeof(x2));
    std::memcpy(&result.v1.x, &y0, sizeof(y0));
    std::memcpy(&result.v1.z, &y2, sizeof(y2));
    std::memcpy(&result.v2.x, &z0, sizeof(z0));
    std::memcpy(&result.v2.y, &z1, sizeof(z1));
    if (&m != &result)
    {
        unsigned int w2, w0, y1, w1, z2, x3, y3, z3, w3, x0;
        std::memcpy(&w2, &m.v2.w, sizeof(w2));
        std::memcpy(&w0, &m.v0.w, sizeof(w0));
        std::memcpy(&y1, &m.v1.y, sizeof(y1));
        std::memcpy(&w1, &m.v1.w, sizeof(w1));
        std::memcpy(&z2, &m.v2.z, sizeof(z2));
        std::memcpy(&x3, &m.v3.x, sizeof(x3));
        std::memcpy(&y3, &m.v3.y, sizeof(y3));
        std::memcpy(&z3, &m.v3.z, sizeof(z3));
        std::memcpy(&w3, &m.v3.w, sizeof(w3));
        std::memcpy(&x0, &m.v0.x, sizeof(x0));
        std::memcpy(&result.v0.x, &x0, sizeof(x0));
        std::memcpy(&result.v0.w, &w0, sizeof(w0));
        std::memcpy(&result.v1.y, &y1, sizeof(y1));
        std::memcpy(&result.v1.w, &w1, sizeof(w1));
        std::memcpy(&result.v2.z, &z2, sizeof(z2));
        std::memcpy(&result.v2.w, &w2, sizeof(w2));
        std::memcpy(&result.v3.x, &x3, sizeof(x3));
        std::memcpy(&result.v3.y, &y3, sizeof(y3));
        std::memcpy(&result.v3.z, &z3, sizeof(z3));
        std::memcpy(&result.v3.w, &w3, sizeof(w3));
    }
}
#pragma optimize("", on)

// PC 005CB3B0..005CB41D
void VU0_MATRIX4setxrot(UMath::Matrix4& dest, float xangle)
{
    xangle *= 6.2831854820251465f;
    const float cosine = static_cast<float>(cos(xangle));
    const float sine = static_cast<float>(sin(xangle));
    float* elements = dest.GetElements();
    for (int i = 0; i < 16; ++i) elements[i] = 0.0f;
    dest.v0.x = 1.0f;
    dest.v3.w = 1.0f;
    dest.v2.z = cosine;
    dest.v1.y = cosine;
    dest.v1.z = sine;
    dest.v2.y = -sine;
}

// PC 005CB420..005CB48C
void VU0_MATRIX4setyrot(UMath::Matrix4& dest, float yangle)
{
    yangle *= 6.2831854820251465f;
    const float cosine = static_cast<float>(cos(yangle));
    const float sine = static_cast<float>(sin(yangle));
    float* elements = reinterpret_cast<float*>(&dest);
    for (int i = 0; i < 16; ++i) elements[i] = 0.0f;
    dest.v1.y = 1.0f;
    dest.v3.w = 1.0f;
    dest.v0.x = cosine;
    dest.v2.z = cosine;
    dest.v0.z = -sine;
    dest.v2.x = sine;
}

// PC 005CB490..005CB4FA
void VU0_MATRIX4setzrot(UMath::Matrix4& dest, float zangle)
{
    zangle *= 6.2831854820251465f;
    const float cosine = static_cast<float>(cos(zangle));
    const float sine = static_cast<float>(sin(zangle));
    float* elements = reinterpret_cast<float*>(&dest);
    for (int i = 0; i < 16; ++i) elements[i] = 0.0f;
    dest.v2.z = 1.0f;
    dest.v3.w = 1.0f;
    dest.v1.y = cosine;
    dest.v0.x = cosine;
    dest.v0.y = sine;
    dest.v1.x = -sine;
}

// PC 005CB510..005CB5C6
void VU0_EulerToMatrix4(const UMath::Vector3& e, UMath::Matrix4& m)
{
    const float cosx = static_cast<float>(cos(e.x * 6.2831854820251465f));
    const float sinx = static_cast<float>(sin(e.x * 6.2831854820251465f));
    const float cosy = static_cast<float>(cos(e.y * 6.2831854820251465f));
    const float siny = static_cast<float>(sin(e.y * 6.2831854820251465f));
    const float cosz = static_cast<float>(cos(e.z * 6.2831854820251465f));
    const float sinz = static_cast<float>(sin(e.z * 6.2831854820251465f));
    m.v0.x = cosy * cosz;
    const float cosz_siny = cosz * siny;
    m.v1.x = cosz_siny * sinx - sinz * cosx;
    const float cosz_siny_cosx = cosz_siny * cosx;
    m.v2.x = cosz_siny_cosx + sinz * sinx;
    m.v0.y = sinz * cosy;
    const float sinz_siny = sinz * siny;
    m.v1.y = sinz_siny * sinx + cosz * cosx;
    m.v2.y = sinz_siny * cosx - cosz * sinx;
    m.v0.z = -siny;
    m.v1.z = cosy * sinx;
    m.v2.z = cosy * cosx;
}

// PC 005D2B90..005D2D25
void VU0_fastqslerp(const UMath::Vector4& b, const UMath::Vector4& a, UMath::Vector4& result, float t)
{
    const float u = 1.0f - t;
    const float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z, dw = a.w - b.w;
    const float sx = b.x + a.x, sy = b.y + a.y, sz = b.z + a.z, sw = b.w + a.w;
    const float bx = t * a.x, by = t * a.y, bz = t * a.z, bw = t * a.w;
    const float ax = u * b.x, ay = u * b.y, az = u * b.z, aw = u * b.w;
    const float difference = ((dw * dw + dz * dz) + dx * dx) + dy * dy;
    const float sum = ((sw * sw + sz * sz) + sy * sy) + sx * sx;
    if (sum >= difference)
    {
        result.x = ax + bx;
        result.y = ay + by;
        result.z = az + bz;
        result.w = aw + bw;
    }
    else
    {
        result.x = bx - ax;
        result.y = by - ay;
        result.z = bz - az;
        result.w = bw - aw;
    }
    const float length = static_cast<float>(sqrt(((result.x * result.x + result.y * result.y) + result.z * result.z) + result.w * result.w));
    const float scale = 1.0f / length;
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
}

// PC 005D06A0..005D0828
void VU0_m4toquat(const UMath::Matrix4& mat, UMath::Vector4& result)
{
    const float diagonal = mat.v1.y + mat.v2.z;
    const float trace = diagonal + mat.v0.x;
    if (trace > 0.0f)
    {
        float scale = static_cast<float>(sqrt(trace + 1.0f));
        result.w = 0.5f * scale;
        scale = 0.5f / scale;
        result.x = (mat.v1.z - mat.v2.y) * scale;
        result.y = (mat.v2.x - mat.v0.z) * scale;
        result.z = (mat.v0.y - mat.v1.x) * scale;
    }
    else
    {
        const int largest = mat.v1.y > mat.v0.x ? 5 : 0;
        if (mat.v2.z > mat.GetElements()[largest])
        {
            float scale = static_cast<float>(sqrt((mat.v2.z - (mat.v1.y + mat.v0.x)) + 1.0f));
            result.z = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result.w = (mat.v0.y - mat.v1.x) * scale;
            result.x = (mat.v2.x + mat.v0.z) * scale;
            result.y = (mat.v2.y + mat.v1.z) * scale;
        }
        else if (largest)
        {
            float scale = static_cast<float>(sqrt((mat.v1.y - (mat.v0.x + mat.v2.z)) + 1.0f));
            result.y = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result.w = (mat.v2.x - mat.v0.z) * scale;
            result.z = (mat.v2.y + mat.v1.z) * scale;
            result.x = (mat.v1.x + mat.v0.y) * scale;
        }
        else
        {
            float scale = static_cast<float>(sqrt((mat.v0.x - diagonal) + 1.0f));
            result.x = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result.w = (mat.v1.z - mat.v2.y) * scale;
            result.y = (mat.v1.x + mat.v0.y) * scale;
            result.z = (mat.v2.x + mat.v0.z) * scale;
        }
    }
}

// PC 005D0830..005D0989
void VU0_QuatToEuler(const UMath::Vector4& q, UMath::Vector3& e)
{
    UMath::Matrix4 m;
    VU0_quattom4(q, m);
    float sine = m.v0.z;
    if (sine < -1.0f) sine = -1.0f;
    else if (sine > 1.0f) sine = 1.0f;
    float cosine = static_cast<float>(sqrt(1.0f - sine * sine));
    if (m.v0.x < 0.0f && m.v2.z < 0.0f) cosine = -cosine;
    if ((cosine < 0.0f ? -cosine : cosine) > 0.0010000000474974513f)
    {
        const float reciprocal = 1.0f / cosine;
        e.x = VU0_Atan2(static_cast<const volatile float&>(reciprocal) * m.v1.z, reciprocal * m.v2.z);
        e.y = -VU0_Atan2(sine, cosine);
        e.z = VU0_Atan2(static_cast<const volatile float&>(reciprocal) * m.v0.y, reciprocal * m.v0.x);
    }
    else
    {
        e.x = VU0_Atan2(-m.v2.y, m.v1.y);
        e.y = static_cast<float>(asin(sine) * -0.15915493667125702f);
        e.z = 0.0f;
    }
}

// PC 005D0990..005D0A63
void VU0_EulerToQuat(const UMath::Vector3& e, UMath::Vector4& q)
{
    UMath::Matrix4 m;
    const float cosx = static_cast<float>(cosl(e.x * 6.2831854820251465f));
    const float sinx = static_cast<float>(sinl(e.x * 6.2831854820251465f));
    const float cosy = static_cast<float>(cosl(e.y * 6.2831854820251465f));
    const float siny = static_cast<float>(sinl(e.y * 6.2831854820251465f));
    const float cosz = static_cast<float>(cosl(e.z * 6.2831854820251465f));
    const float sinz = static_cast<float>(sinl(e.z * 6.2831854820251465f));
    m.v0.x = cosy * cosz;
    const float cosz_siny = cosz * siny;
    m.v1.x = cosz_siny * sinx - sinz * cosx;
    m.v2.x = cosz_siny * cosx + sinz * sinx;
    m.v0.y = sinz * cosy;
    const float sinz_siny = sinz * siny;
    m.v1.y = sinz_siny * sinx + cosz * cosx;
    m.v2.y = sinz_siny * cosx - cosz * sinx;
    m.v0.z = -siny;
    m.v1.z = cosy * sinx;
    m.v2.z = cosy * cosx;
    VU0_m4toquat(m, q);
}

// PC 005D0A70..005D0BD2
void VU0_Matrix4ToEuler(const UMath::Matrix4& m, UMath::Vector3& e)
{
    float sine = m.v0.z;
    if (sine < -1.0f) sine = -1.0f;
    else if (sine > 1.0f) sine = 1.0f;
    float cosine = static_cast<float>(sqrt(1.0f - sine * sine));
    if (m.v0.x < 0.0f && m.v2.z < 0.0f) cosine = -cosine;
    if ((cosine < 0.0f ? -cosine : cosine) > 0.0010000000474974513f)
    {
        const float reciprocal = 1.0f / cosine;
        e.x = VU0_Atan2(reciprocal * m.v1.z, reciprocal * m.v2.z);
        e.y = -VU0_Atan2(sine, cosine);
        e.z = VU0_Atan2(reciprocal * m.v0.y, reciprocal * m.v0.x);
    }
    else
    {
        e.x = VU0_Atan2(-m.v2.y, m.v1.y);
        const float pitch = static_cast<float>(asin(sine) * -0.15915493667125702f);
        e.z = 0.0f;
        e.y = pitch;
    }
}


// R26 native 005CAFE0..005CB0AD.
void VU0_v4quatrotate(const UMath::Vector4& q, const UMath::Vector4& v, UMath::Vector4& result)
{
    UMath::Vector4 firstCross, secondCross;
    PcCrossUMathVector4XYZ(q, v, firstCross);
    const float weight = q.w;
    firstCross.x = static_cast<float>(weight * v.x + firstCross.x);
    firstCross.y = static_cast<float>(weight * v.y + firstCross.y);
    firstCross.z = static_cast<float>(weight * v.z + firstCross.z);
    PcCrossUMathVector4XYZ(firstCross, q, secondCross);
    const float scalar = q.w;
    const float dot = (((q.x) * v.x + (v.z) * q.z) + (q.y) * v.y);
    UMath::Vector4 projection;
    projection.x = dot * q.x;
    projection.y = dot * q.y;
    projection.z = dot * q.z;
    const float combinedX = (firstCross.x) * scalar + projection.x;
    const float combinedY = (firstCross.y) * scalar + projection.y;
    const float combinedZ = static_cast<float>((firstCross.z) * scalar + projection.z);
    const float finalX = combinedX - secondCross.x;
    const float finalY = combinedY - secondCross.y;
    const float finalZ = (combinedZ) - secondCross.z;
    result.x = static_cast<float>(finalX);
    result.y = static_cast<float>(finalY);
    result.z = static_cast<float>(finalZ);
}

// R26 native 005CB210..005CB2FC.
void VU0_v4quatrotate_xlate(const UMath::Vector4& q, const UMath::Vector4& v, const UMath::Vector4& t, UMath::Vector4& result)
{
    UMath::Vector4 firstCross, secondCross;
    PcCrossUMathVector4XYZ(q, v, firstCross);
    const float weight = q.w;
    firstCross.x = static_cast<float>(weight * v.x + firstCross.x);
    firstCross.y = static_cast<float>(weight * v.y + firstCross.y);
    firstCross.z = static_cast<float>(weight * v.z + firstCross.z);
    PcCrossUMathVector4XYZ(firstCross, q, secondCross);
    const float scalar = q.w;
    const float dot = (((v.z) * q.z + (q.y) * v.y) + (q.x) * v.x);
    UMath::Vector4 projection;
    projection.x = dot * q.x;
    projection.y = dot * q.y;
    projection.z = dot * q.z;
    const float combinedX = (firstCross.x) * scalar + projection.x;
    const float combinedY = (firstCross.y) * scalar + projection.y;
    const float combinedZ = static_cast<float>((firstCross.z) * scalar + projection.z);
    const float finalX = combinedX - secondCross.x;
    const float finalY = combinedY - secondCross.y;
    const float finalZ = (combinedZ) - secondCross.z;
    const float roundedX = static_cast<float>(finalX);
    result.x = roundedX;
    result.y = static_cast<float>(finalY);
    result.z = static_cast<float>(finalZ);
    result.x = static_cast<float>((roundedX) + t.x);
    result.y = static_cast<float>(finalY + t.y);
    result.z = static_cast<float>(finalZ + t.z);
}
