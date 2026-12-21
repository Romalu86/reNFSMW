#pragma data_seg(push, ".data$W38")
unsigned int pcFixedPointMask = 0xFFFFFFFFu;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$UF1")
float pcFixedPointScale;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$UF2")
float pcFixedPointReciprocal;
#pragma bss_seg(pop)
#include <cstring>
#include "UMath.h"
#include "UVectorMath.h"
#include "UCrc.h"
#include "../../../bware/inc/bMath.hpp"
#include <math.h>
#include <cmath>

#if !defined(__MINGW32__)
extern "C" int _isnan(double);
#endif

// The native variable named Infinity contains this quiet-NaN payload.
// Use the Win32 compiler's union representation for the payload.
static const union {
    unsigned int bits;
    float value;
} infinityRepresentation = { 0x7FF00000u };
static_assert(sizeof(float) == sizeof(unsigned int), "Win32 float storage");
float UMath::Infinity = infinityRepresentation.value;

// Original static data read directly from the native image and its callers.
// Vector2 copy in0074648B/96 reads the two zero DWORDs008A2FAC/008A2FB0.
__declspec(selectany) const UMath::Vector2 UMath::Vector2::kZero = {0.0f, 0.0f};
__declspec(selectany) const UMath::Vector3 UMath::Vector3::kZero = {0.0f, 0.0f, 0.0f};
__declspec(selectany) const UMath::Vector4 UMath::Vector4::kZero = {0.0f, 0.0f, 0.0f, 0.0f};
__declspec(selectany) const UMath::Vector4 UMath::Vector4::kIdentity = {0.0f, 0.0f, 0.0f, 1.0f};
const UCrc32 UCrc32::kNull(0u);
__declspec(selectany) const UMath::Matrix4 UMath::Matrix4::kIdentity = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f}
};

// PC 005C8150..005C8173
float UMath::Ceil(float x)
{
    float result = static_cast<float>(static_cast<int>(x));
    if (result < x) result += 1.0f;
    return result;
}

// PC 005C8180..005C81A3
float UMath::Floor(float x)
{
    float result = static_cast<float>(static_cast<int>(x));
    if (result > x) result -= 1.0f;
    return result;
}

// PC 005C81B0..005C81B5
float UMath::Mod(float x, float e)
{
    return bFMod(x, e);
}

// PC 005C81C0..005C81D8
bool UMath::IsNaN(float f)
{
    if (_isnan(static_cast<double>(f))) return true; return false;
}

// PC 005C81E0..005C8215
bool UMath::IsNaN(const Vector3& value)
{
    for (int i = 0; i < 3; ++i)
        if (_isnan(static_cast<double>(value[i]))) return true;
    return false;
}

// PC 005C8220..005C8255
bool UMath::IsNaN(const Vector4& value)
{
    for (int i = 0; i < 4; ++i)
        if (_isnan(static_cast<double>(value[i]))) return true;
    return false;
}

// PC 005C8260..005C8295
bool UMath::IsNaN(const Matrix3& value)
{
    const float* elements = value.GetElements();
    for (int i = 0; i < 9; ++i)
        if (_isnan(static_cast<double>(elements[i]))) return true;
    return false;
}

// PC 005C82A0..005C82D5
bool UMath::IsNaN(const Matrix4& value)
{
    const float* elements = value.GetElements();
    for (int i = 0; i < 16; ++i)
        if (_isnan(static_cast<double>(elements[i]))) return true;
    return false;
}

// PC 005C82E0..005C83C2
void BytesToCoord(unsigned int input, const UMath::Vector3* offset, const UMath::Vector3* scale, const UMath::Vector3* adder, UMath::Vector3& output)
{
    output.x = static_cast<float>((input >> 16) & 255u) * 0.003921568859368563f;
    output.y = static_cast<float>((input >> 8) & 255u) * 0.003921568859368563f;
    output.z = static_cast<float>((input >> 0) & 255u) * 0.003921568859368563f;
    if (offset)
    {
        output.x = offset->x + output.x;
        output.y = offset->y + output.y;
        output.z = offset->z + output.z;
    }
    if (scale)
    {
        output.x = scale->x * output.x;
        output.y = scale->y * output.y;
        output.z = scale->z * output.z;
    }
    if (adder)
    {
        output.x = adder->x + output.x;
        output.y = adder->y + output.y;
        output.z = adder->z + output.z;
    }
}

// PC 005C83D0..005C84F1
void BytesToCoord(unsigned int input, const UMath::Vector4* offset, const UMath::Vector4* scale, const UMath::Vector4* adder, UMath::Vector4& output)
{
    output.x = static_cast<float>((input >> 24) & 255u) * 0.003921568859368563f;
    output.y = static_cast<float>((input >> 16) & 255u) * 0.003921568859368563f;
    output.z = static_cast<float>((input >> 8) & 255u) * 0.003921568859368563f;
    output.w = static_cast<float>((input >> 0) & 255u) * 0.003921568859368563f;
    if (offset)
    {
        output.x = offset->x + output.x;
        output.y = offset->y + output.y;
        output.z = offset->z + output.z;
        output.w = offset->w + output.w;
    }
    if (scale)
    {
        output.x = scale->x * output.x;
        output.y = scale->y * output.y;
        output.z = scale->z * output.z;
        output.w = scale->w * output.w;
    }
    if (adder)
    {
        output.x = adder->x + output.x;
        output.y = adder->y + output.y;
        output.z = adder->z + output.z;
        output.w = adder->w + output.w;
    }
}

// PC 005C85D0..005C873F
void BuildSRT(UMath::Matrix4& m, float sx, float sy, float sz, float rx, float ry, float rz, float tx, float ty, float tz)
{
    rx *= 0.0027777778450399637f;
    rx = static_cast<float>(rx - floor(static_cast<double>(rx)));
    ry *= 0.0027777778450399637f;
    ry = static_cast<float>(ry - floor(static_cast<double>(ry)));
    rz *= 0.0027777778450399637f;
    rz = static_cast<float>(rz - floor(static_cast<double>(rz)));
    const float sinx = static_cast<float>(sin(rx * 6.2831854820251465f));
    const float cosx = static_cast<float>(cos(rx * 6.2831854820251465f));
    const float siny = static_cast<float>(sin(ry * 6.2831854820251465f));
    const float cosy = static_cast<float>(cos(ry * 6.2831854820251465f));
    const float sinz = static_cast<float>(sin(rz * 6.2831854820251465f));
    const float cosz = static_cast<float>(cos(rz * 6.2831854820251465f));
    m.v0.w = 0.0f;
    m.v0.x = (cosz * cosy) * sx;
    m.v0.y = (sinz * cosy) * sx;
    m.v0.z = -(sx * siny);
    const float cosz_siny = cosz * siny;
    m.v1.x = (cosz_siny * sinx - sinz * cosx) * sy;
    const float sinz_siny = sinz * siny;
    m.v1.w = 0.0f;
    m.v1.y = (sinx * sinz_siny + cosz * cosx) * sy;
    m.v2.w = 0.0f;
    m.v3.x = tx;
    m.v3.y = ty;
    m.v3.z = tz;
    m.v3.w = 1.0f;
    m.v1.z = (cosy * sinx) * sy;
    m.v2.x = (cosz_siny * cosx + sinz * sinx) * sz;
    m.v2.y = (sinz_siny * cosx - cosz * sinx) * sz;
    m.v2.z = (cosy * cosx) * sz;
}

// PC 005C8740..005C8784
void BuildScale(UMath::Matrix4& m, float s)
{
    m.v0.x = s;
    m[1][1] = s;
    m[2][2] = s;
    static_cast<volatile float&>(m.v3.w) = 1.0f;
    m.v3.x = m.v3.y = m.v3.z = 0.0f;
    m.v2.w = 0.0f;
    m.v2.y = 0.0f;
    m.v2.x = 0.0f;
    m.v1.w = 0.0f;
    m.v1.z = 0.0f;
    m.v1.x = 0.0f;
    m.v0.w = 0.0f;
    m.v0.z = 0.0f;
    m.v0.y = 0.0f;
}

// PC 005C8790..005C87D6
void BuildScale(UMath::Matrix4& m, float sx, float sy, float sz)
{
    m.v0.x = sx;
    m[1][1] = sy;
    m[2][2] = sz;
    static_cast<volatile float&>(m.v3.w) = 1.0f;
    m.v3.x = m.v3.y = m.v3.z = 0.0f;
    m.v2.w = 0.0f;
    m.v2.y = 0.0f;
    m.v2.x = 0.0f;
    m.v1.w = 0.0f;
    m.v1.z = 0.0f;
    m.v1.x = 0.0f;
    m.v0.w = 0.0f;
    m.v0.z = 0.0f;
    m.v0.y = 0.0f;
}

// PC 005C87E0..005C8830
void BuildTranslate(UMath::Matrix4& m, float tx, float ty, float tz)
{
    m.v3.w = 1.0f;
    m.v2.z = 1.0f;
    m.v1.y = 1.0f;
    m.v0.x = 1.0f;
    volatile UMath::Vector4& translation = m.v3;
    translation.z = 0.0f;
    translation.y = 0.0f;
    translation.x = 0.0f;
    m.v2.w = 0.0f;
    m.v2.y = 0.0f;
    m.v2.x = 0.0f;
    m.v1.w = 0.0f;
    m.v1.z = 0.0f;
    m.v1.x = 0.0f;
    m.v0.w = 0.0f;
    m.v0.z = 0.0f;
    m.v0.y = 0.0f;
    m.v3.x = tx;
    m.v3.y = ty;
    m.v3.z = tz;
}

// PC 005C8830..005C8888
void BuildRotTrans(UMath::Matrix4& quatTrans, const UMath::Matrix3& orientation, const UMath::Vector3& t)
{
    for (int mx = 0; mx < 3; ++mx)
        for (int my = 0; my < 3; ++my)
            quatTrans[mx][my] = orientation[mx][my];
    quatTrans.v2.w = 0.0f;
    quatTrans.v1.w = 0.0f;
    quatTrans.v0.w = 0.0f;
    quatTrans.v3.x = t.x;
    quatTrans.v3.y = t.y;
    quatTrans.v3.z = t.z;
    quatTrans.v3.w = 1.0f;
}

// PC 005C8890..005C8895
void BuildRotTrans(UMath::Matrix4& quatTrans, const UMath::Matrix3& orientation, const UMath::Vector4& t)
{
    BuildRotTrans(quatTrans, orientation, reinterpret_cast<const UMath::Vector3&>(t));
}

// PC 005C89D0..005C8A16
void ExtractRotTrans(const UMath::Matrix4& quatTrans, UMath::Matrix3& orientation, UMath::Vector3& t)
{
    for (int mx = 0; mx < 3; ++mx)
        for (int my = 0; my < 3; ++my)
            orientation[mx][my] = quatTrans[mx][my];
    t.x = quatTrans.v3.x;
    t.y = quatTrans.v3.y;
    t.z = quatTrans.v3.z;
}

// PC 005C8A20..005C8A25
void ExtractRotTrans(const UMath::Matrix4& quatTrans, UMath::Matrix3& orientation, UMath::Vector4& t)
{
    ExtractRotTrans(quatTrans, orientation, reinterpret_cast<UMath::Vector3&>(t));
}

// PC 005C8A30..005C8BB2
static void Matrix3ToQuat(const UMath::Matrix3* mat, UMath::Vector4* result)
{
    float diagonal = static_cast<const volatile float&>(mat->v2.z) + mat->v1.y;
    float trace = diagonal + mat->v0.x;
    if (trace > 0.0f)
    {
        float scale = static_cast<float>(sqrt(trace + 1.0f));
        result->w = 0.5f * scale;
        scale = 0.5f / scale;
        result->x = (mat->v1.z - mat->v2.y) * scale;
        result->y = (mat->v2.x - mat->v0.z) * scale;
        result->z = (mat->v0.y - mat->v1.x) * scale;
    }
    else
    {
        const int largest = mat->v1.y > mat->v0.x ? 4 : 0;
        if (mat->v2.z > mat->GetElements()[largest])
        {
            float scale = static_cast<float>(sqrt((mat->v2.z - (mat->v1.y + mat->v0.x)) + 1.0f));
            result->z = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result->w = (mat->v0.y - mat->v1.x) * scale;
            result->x = (mat->v2.x + mat->v0.z) * scale;
            result->y = (mat->v2.y + mat->v1.z) * scale;
        }
        else if (largest)
        {
            float scale = static_cast<float>(sqrt((mat->v1.y - (static_cast<const volatile float&>(mat->v2.z) + mat->v0.x)) + 1.0f));
            result->y = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result->w = (mat->v2.x - mat->v0.z) * scale;
            result->z = (mat->v2.y + mat->v1.z) * scale;
            result->x = (mat->v1.x + mat->v0.y) * scale;
        }
        else
        {
            float scale = static_cast<float>(sqrt((mat->v0.x - diagonal) + 1.0f));
            result->x = 0.5f * scale;
            if (scale != 0.0f) scale = 0.5f / scale;
            result->w = (mat->v1.z - mat->v2.y) * scale;
            result->y = (mat->v1.x + mat->v0.y) * scale;
            result->z = (mat->v2.x + mat->v0.z) * scale;
        }
    }
}

// PC 005C8BC0..005C8BE8
void ExtractQuatTrans(const UMath::Matrix4& quatTrans, UMath::Vector4& orientation, UMath::Vector3& t)
{
    UMath::Matrix3 r;
    ExtractRotTrans(quatTrans, r, t);
    Matrix3ToQuat(&r, &orientation);
}

// PC 005C8BF0..005C8C24
void ExtractQuatTrans(const UMath::Matrix4& quatTrans, UMath::Vector4& orientation, UMath::Vector4& t)
{
    UMath::Matrix3 r;
    ExtractRotTrans(quatTrans, r, reinterpret_cast<UMath::Vector3&>(t));
    Matrix3ToQuat(&r, &orientation);
    t.w = 1.0f;
}

// PC 005C8CC0..005C8D3A
void OrthoInverse(UMath::Matrix4& m)
{
    float temporary = m.v0.y;
    m.v0.y = m.v1.x;
    m.v1.x = temporary;
    temporary = m.v0.z;
    m.v0.z = m.v2.x;
    m.v2.x = temporary;
    temporary = m.v1.z;
    m.v1.z = m.v2.y;
    m.v2.y = temporary;
    const float tx = m.v3.x, ty = m.v3.y, tz = m.v3.z;
    m.v3.x = (-(tx * m.v0.x) - ty * m.v1.x) - tz * m.v2.x;
    m.v3.y = (-(tx * m.v0.y) - ty * m.v1.y) - tz * m.v2.y;
    m.v3.z = (-(tx * m.v0.z) - ty * m.v1.z) - tz * m.v2.z;
}
// R07 original geometry definitions.

// PC 005C9CE0..005C9D85
float PointToLineDistanceSqr(const UMath::Vector4& pt, const UMath::Vector4& line1,
                           const UMath::Vector4& line2)
{
    float nx = line2.x - line1.x;
    float ny = line2.y - line1.y;
    float nz = line2.z - line1.z;
    float dx = pt.x - line1.x;
    float dy = pt.y - line1.y;
    float dz = pt.z - line1.z;
    float intersectionTime = ((dz * nz + dy * ny) + dx * nx) /
                             ((nz * nz + ny * ny) + nx * nx);
    dx = dx - intersectionTime * nx;
    dy = dy - intersectionTime * ny;
    dz = dz - intersectionTime * nz;
    return (dz * dz + dy * dy) + dx * dx;
}

// PC 005C9D90..005C9E46
float SegmentToPointXZDistSqr(const UMath::Vector3& pt, const UMath::Vector3& p0,
                            const UMath::Vector3& p1)
{
    float nx;
    nx = p1.x - p0.x;
    float nz = p1.z - p0.z;
    float lensqr = nz * nz + nx * nx;
    float dx = pt.x - p0.x;
    float dz = pt.z - p0.z;
    float iTime = (dz * nz + dx * nx) / lensqr;
    dx = dx - iTime * nx;
    dz = dz - iTime * nz;
    float correctionFactor;
    if (iTime <= 0.0f)
        correctionFactor = (iTime * iTime) * lensqr;
    else if (iTime >= 1.0f)
        correctionFactor = ((iTime - 1.0f) * (iTime - 1.0f)) * lensqr;
    else
        correctionFactor = 0.0f;
    const float result = (dz * dz + dx * dx) + correctionFactor;
    return result;
}

// PC 005CA400..005CA436
float CalcPlaneY(UMath::Vector4* normal, UMath::Vector4* ptOnPlane, UMath::Vector4* inPoint)
{
    double distance = (ptOnPlane->y * normal->y + ptOnPlane->z * normal->z) + normal->x * ptOnPlane->x;
    distance = -distance;
    distance += inPoint->z * normal->z;
    distance += normal->x * inPoint->x;
    distance = -distance;
    return static_cast<float>(distance / normal->y);
}

// PC 005C92C0..005C9655
USphere::USphere(unsigned int numVerts, const UMath::Vector4* verts, const int* vertIndices)
{
    fPosition = UMath::Vector3::kZero;
    fRadius = 0.0f;
    for (unsigned int i = 0; i < numVerts; ++i)
    {
        const UMath::Vector4& vertex = verts[vertIndices ? vertIndices[i] : i];
        fPosition.x = fPosition.x + vertex.x;
        fPosition.y = vertex.y + fPosition.y;
        fPosition.z = vertex.z + fPosition.z;
    }
    float inverseCount = 1.0f / static_cast<float>(numVerts);
    fPosition.x = inverseCount * fPosition.x;
    fPosition.y = inverseCount * fPosition.y;
    fPosition.z = inverseCount * fPosition.z;
    float r = 0.0f;
    for (unsigned int i = 0; i < numVerts; ++i)
    {
        const UMath::Vector4& vertex = verts[vertIndices ? vertIndices[i] : i];
        float dx = vertex.x - fPosition.x;
        float dy = vertex.y - fPosition.y;
        float dz = vertex.z - fPosition.z;
        float distance = (dz * dz + dy * dy) + dx * dx;
        if (distance > r) r = distance;
    }
    fRadius = static_cast<float>(sqrt(static_cast<double>(r)));
}

// PC 005C8D40..005C8E1D
float Determinant4x4(const float* p)
{
    const volatile float* matrix = p;
    const float minor23 = matrix[10] * p[15] - matrix[14] * p[11];
    const float p13_11 = matrix[13] * p[11];
    const float p15_9 = matrix[15] * p[9];
    const float minor12 = matrix[14] * p[9] - matrix[10] * p[13];
    const float p15_8 = matrix[15] * p[8];
    const float p14_8 = matrix[14] * p[8];
    const float p10_12 = matrix[10] * p[12];
    const float minor01 = matrix[13] * p[8] - matrix[12] * p[9];
    return
        (((p13_11 - p15_9) * p[6] +
          (minor12) * p[7]) +
          (minor23) * p[5]) * p[0]
      - (((matrix[12] * p[11] - p15_8) * p[6] +
          (p14_8 - p10_12) * p[7]) +
          (minor23) * p[4]) * p[1]
      + (((p13_11 - p15_8) * p[5] +
          (p15_9 - p13_11) * p[4]) +
          (minor01) * p[7]) * p[2]
      - (((p10_12 - p14_8) * p[5] +
          (minor12) * p[4]) +
          (minor01) * p[6]) * p[3];
}
// R07 inverse and hull definitions.

// PC 005C8E70..005C92B8 | PS2 Inverse__FRQ25UMath7Matrix4
float Inverse(UMath::Matrix4& m)
{
    const float det = Determinant4x4(reinterpret_cast<const float*>(&m));
    if (det < 0.00000999999974737875163555145263671875f &&
        det > -0.00000999999974737875163555145263671875f)
        return det;
    const float invdet = 1.0f / det;
    const UMath::Matrix4 original = m;
    const float* p = reinterpret_cast<const float*>(&original);
    float* elements = reinterpret_cast<float*>(&m);
    elements[0] = ((((((p[11] * p[6]) - (p[7] * p[10])) * p[13]) +
        (((p[7] * p[14]) - (p[15] * p[6])) * p[9])) +
        (((p[15] * p[10]) - (p[11] * p[14])) * p[5])) * invdet);
    elements[1] = ((-(((((p[11] * p[2]) - (p[3] * p[10])) * p[13]) +
        (((p[3] * p[14]) - (p[15] * p[2])) * p[9])) +
        (((p[15] * p[10]) - (p[11] * p[14])) * p[1]))) * invdet);
    elements[2] = ((((((p[7] * p[2]) - (p[3] * p[6])) * p[13]) +
        (((p[15] * p[6]) - (p[7] * p[14])) * p[1])) +
        (((p[3] * p[14]) - (p[15] * p[2])) * p[5])) * invdet);
    elements[3] = ((-(((((p[3] * p[10]) - (p[11] * p[2])) * p[5]) +
        (((p[7] * p[2]) - (p[3] * p[6])) * p[9])) +
        (((p[11] * p[6]) - (p[7] * p[10])) * p[1]))) * invdet);
    elements[4] = ((-(((((p[11] * p[6]) - (p[7] * p[10])) * p[12]) +
        (((p[7] * p[14]) - (p[15] * p[6])) * p[8])) +
        (((p[15] * p[10]) - (p[11] * p[14])) * p[4]))) * invdet);
    elements[5] = ((((((p[11] * p[2]) - (p[3] * p[10])) * p[12]) +
        (((p[3] * p[14]) - (p[15] * p[2])) * p[8])) +
        (((p[15] * p[10]) - (p[11] * p[14])) * p[0])) * invdet);
    elements[6] = ((-(((((p[7] * p[2]) - (p[3] * p[6])) * p[12]) +
        (((p[15] * p[6]) - (p[7] * p[14])) * p[0])) +
        (((p[3] * p[14]) - (p[15] * p[2])) * p[4]))) * invdet);
    elements[7] = ((((((p[3] * p[10]) - (p[11] * p[2])) * p[4]) +
        (((p[7] * p[2]) - (p[3] * p[6])) * p[8])) +
        (((p[11] * p[6]) - (p[7] * p[10])) * p[0])) * invdet);
    elements[8] = ((((((p[7] * p[13]) - (p[15] * p[5])) * p[8]) +
        (((p[11] * p[5]) - (p[7] * p[9])) * p[12])) +
        (((p[15] * p[9]) - (p[11] * p[13])) * p[4])) * invdet);
    elements[9] = ((-(((((p[11] * p[1]) - (p[3] * p[9])) * p[12]) +
        (((p[3] * p[13]) - (p[15] * p[1])) * p[8])) +
        (((p[15] * p[9]) - (p[11] * p[13])) * p[0]))) * invdet);
    elements[10] = ((((((p[15] * p[5]) - (p[7] * p[13])) * p[0]) +
        (((p[7] * p[1]) - (p[3] * p[5])) * p[12])) +
        (((p[3] * p[13]) - (p[15] * p[1])) * p[4])) * invdet);
    elements[11] = ((-(((((p[3] * p[9]) - (p[11] * p[1])) * p[4]) +
        (((p[7] * p[1]) - (p[3] * p[5])) * p[8])) +
        (((p[11] * p[5]) - (p[7] * p[9])) * p[0]))) * invdet);
    elements[12] = ((-(((((p[6] * p[13]) - (p[14] * p[5])) * p[8]) +
        (((p[10] * p[5]) - (p[6] * p[9])) * p[12])) +
        (((p[14] * p[9]) - (p[10] * p[13])) * p[4]))) * invdet);
    elements[13] = ((((((p[10] * p[1]) - (p[2] * p[9])) * p[12]) +
        (((p[2] * p[13]) - (p[14] * p[1])) * p[8])) +
        (((p[14] * p[9]) - (p[10] * p[13])) * p[0])) * invdet);
    elements[14] = ((-(((((p[14] * p[5]) - (p[6] * p[13])) * p[0]) +
        (((p[6] * p[1]) - (p[2] * p[5])) * p[12])) +
        (((p[2] * p[13]) - (p[14] * p[1])) * p[4]))) * invdet);
    elements[15] = ((((((p[2] * p[9]) - (p[10] * p[1])) * p[4]) +
        (((p[6] * p[1]) - (p[2] * p[5])) * p[8])) +
        (((p[10] * p[5]) - (p[6] * p[9])) * p[0])) * invdet);
    return det;
}

// Original UMath data identities: FDR15 010AAFEC,010AAFF8.
// Typed declarations retain the unresolved original storage/linkage boundary.
extern const unsigned int* endpointSelector[7];
extern float divisors[6];

// PC 005CA150..005CA3F4 | PS2 CircleHullIntersectXZ__FUiPCQ25UMath7Vector4RCQ25UMath7Vector3f
bool CircleHullIntersectXZ(unsigned int numSides, const UMath::Vector4* hull,
                           const UMath::Vector3& center, float radius)
{
    float rsqr = radius * radius;
    unsigned int nearest = 0;
    float minDistSqr = 1000000000.0f;
    float avgdx = 0.0f;
    float avgdz = 0.0f;
    for (unsigned int i = 0; i < numSides; ++i)
    {
        float dx = hull[i].x - center.x;
        float dz = hull[i].z - center.z;
        avgdx += dx;
        avgdz += dz;
        float distSqr = dz * dz + dx * dx;
        if (distSqr < minDistSqr)
        {
            if (distSqr < rsqr) return true;
            minDistSqr = distSqr;
            nearest = i;
        }
    }
    avgdx *= divisors[numSides - 3];
    avgdz *= divisors[numSides - 3];
    if (avgdz * avgdz + avgdx * avgdx > rsqr) return false;
    const unsigned int* endpoints = endpointSelector[numSides - 2];
    if (SegmentToPointXZDistSqr(center,
            reinterpret_cast<const UMath::Vector3&>(hull[nearest]),
            reinterpret_cast<const UMath::Vector3&>(hull[endpoints[nearest]])) < rsqr)
        return true;
    if (SegmentToPointXZDistSqr(center,
            reinterpret_cast<const UMath::Vector3&>(hull[nearest == 0 ? numSides - 1 : nearest - 1]),
            reinterpret_cast<const UMath::Vector3&>(hull[nearest])) < rsqr)
        return true;
    bool contained = true;
    for (unsigned int i = 0; i < numSides && contained; ++i)
    {
        contained =
            (hull[i].z - center.z) * (hull[endpoints[i]].x - center.x) -
            (hull[i].x - center.x) * (hull[endpoints[i]].z - center.z) > 0.0f;
    }
    return contained;
}

#include <cmath>


extern "C" const float _mwpc_real_40c90fdb_at_008a2f94;
void BuildRotate(UMath::Matrix4& m,float r,float x,float y,float z)
{
    float angle=(r)*0.0027777778450399637f;
    if (angle==0.0f) {
        m.v3.w=1.0f; m.v2.z=1.0f; m.v1.y=1.0f; m.v0.x=1.0f;
        m.v3.z=0.0f; m.v3.y=0.0f; m.v3.x=0.0f; m.v2.w=0.0f;
        m.v2.y=0.0f; m.v2.x=0.0f; m.v1.w=0.0f; m.v1.z=0.0f;
        m.v1.x=0.0f; m.v0.w=0.0f; m.v0.z=0.0f; m.v0.y=0.0f;
        return;
    }
    angle*=_mwpc_real_40c90fdb_at_008a2f94;
    volatile float fSin=static_cast<float>(std::sin(angle));
    float fCos=std::cos(angle);
    float magnitude=std::sqrt(((x)*x+(y)*y)+(z)*z);
    float reciprocal=magnitude!=0.0f?1.0f/magnitude:0.0f;
    float normalized_x=(x)*reciprocal;
    y=static_cast<float>(reciprocal*y);
    z=static_cast<float>(reciprocal*z);
    m.v0.w=0.0f; m.v1.w=0.0f; m.v2.w=0.0f;
    m.v3.x=0.0f; m.v3.y=0.0f; m.v3.z=0.0f; m.v3.w=1.0f;
    float fT=1.0f-fCos;
    float fTX=fT*normalized_x;
    float fTY=static_cast<float>(fT*y),fTZ=static_cast<float>(fT*z);
    float fSX=static_cast<float>((fSin)*normalized_x);
    float fSY=static_cast<float>((fSin)*y);
    float fSZ=static_cast<float>((fSin)*z);
    m.v0.x=static_cast<float>(fTX*normalized_x+fCos);
    m.v0.y=static_cast<float>((y)*fTX+fSZ);
    m.v0.z=static_cast<float>(fTX*z-fSY);
    m.v1.x=static_cast<float>((fTY)*normalized_x-fSZ);
    m.v1.y=static_cast<float>((fTY)*y+fCos);
    m.v1.z=static_cast<float>((fTY)*z+fSX);
    m.v2.x=static_cast<float>((fTZ)*normalized_x+fSY);
    m.v2.y=static_cast<float>((fTZ)*y-fSX);
    m.v2.z=static_cast<float>((fTZ)*z+fCos);
}

// PC 00401670..004016E5; provisional identity R25_RENDER_T0021.
void PcRotateVector3ByMatrix4(const UMath::Vector3& source, const UMath::Matrix4& matrix, UMath::Vector3& destination)
{
    const UMath::Vector3 snapshot = source;
    destination.x = static_cast<float>(snapshot.x * matrix.v0.x + snapshot.y * matrix.v1.x + snapshot.z * matrix.v2.x);
    destination.y = static_cast<float>(snapshot.x * matrix.v0.y + snapshot.y * matrix.v1.y + snapshot.z * matrix.v2.y);
    destination.z = static_cast<float>(snapshot.x * matrix.v0.z + snapshot.y * matrix.v1.z + snapshot.z * matrix.v2.z);
}

// PC004665B0..00466694; provisional original identity.
#pragma optimize("y", off)
void PcTransposeMatrix4(const UMath::Matrix4& source, UMath::Matrix4& destination)
{
    if (&source == &destination)
    {
        const UMath::Matrix4 snapshot = source;
        destination.v0.x = snapshot.v0.x;
        destination.v0.y = snapshot.v1.x;
        destination.v0.z = snapshot.v2.x;
        destination.v0.w = snapshot.v3.x;
        destination.v1.x = snapshot.v0.y;
        destination.v1.y = snapshot.v1.y;
        destination.v1.z = snapshot.v2.y;
        destination.v1.w = snapshot.v3.y;
        destination.v2.x = snapshot.v0.z;
        destination.v2.y = snapshot.v1.z;
        destination.v2.z = snapshot.v2.z;
        destination.v2.w = snapshot.v3.z;
        destination.v3.x = snapshot.v0.w;
        destination.v3.y = snapshot.v1.w;
        destination.v3.z = snapshot.v2.w;
        destination.v3.w = snapshot.v3.w;
    }
    else
    {
        destination.v0.x = source.v0.x;
        destination.v0.y = source.v1.x;
        destination.v0.z = source.v2.x;
        destination.v0.w = source.v3.x;
        destination.v1.x = source.v0.y;
        destination.v1.y = source.v1.y;
        destination.v1.z = source.v2.y;
        destination.v1.w = source.v3.y;
        destination.v2.x = source.v0.z;
        destination.v2.y = source.v1.z;
        destination.v2.z = source.v2.z;
        destination.v2.w = source.v3.z;
        destination.v3.x = source.v0.w;
        destination.v3.y = source.v1.w;
        destination.v3.z = source.v2.w;
        destination.v3.w = source.v3.w;
    }
}
#pragma optimize("", on)

extern "C" float rsqrt(float);

// PC00486610..0048668E; provisional original identity.
void PcTransformPoint3ByMatrix4(const UMath::Vector3& source, const UMath::Matrix4& matrix, UMath::Vector3& destination)
{
    const UMath::Vector3 snapshot = source;
    destination.x = static_cast<float>(snapshot.x * matrix.v0.x + snapshot.y * matrix.v1.x + snapshot.z * matrix.v2.x + matrix.v3.x);
    destination.y = static_cast<float>(snapshot.x * matrix.v0.y + snapshot.y * matrix.v1.y + snapshot.z * matrix.v2.y + matrix.v3.y);
    destination.z = static_cast<float>(snapshot.x * matrix.v0.z + snapshot.y * matrix.v1.z + snapshot.z * matrix.v2.z + matrix.v3.z);
}

// PC004FA510..004FA5CB; provisional original identity.
void PcTransformVector4ByMatrix4(const UMath::Vector4& source, const UMath::Matrix4& matrix, UMath::Vector4& destination)
{
    const UMath::Vector4 snapshot = source;
    destination.x = static_cast<float>(snapshot.x * matrix.v0.x + snapshot.y * matrix.v1.x + snapshot.z * matrix.v2.x + snapshot.w * matrix.v3.x);
    destination.y = static_cast<float>(snapshot.x * matrix.v0.y + snapshot.y * matrix.v1.y + snapshot.z * matrix.v2.y + snapshot.w * matrix.v3.y);
    destination.z = static_cast<float>(snapshot.x * matrix.v0.z + snapshot.y * matrix.v1.z + snapshot.z * matrix.v2.z + snapshot.w * matrix.v3.z);
    destination.w = static_cast<float>(snapshot.x * matrix.v0.w + snapshot.y * matrix.v1.w + snapshot.z * matrix.v2.w + snapshot.w * matrix.v3.w);
}

// PC0040FEB0..0040FF1F; provisional original identity.
void PcNormalizeUMathVector3(const UMath::Vector3& source, UMath::Vector3& destination)
{
    const float z = source.z;
    const float y = source.y;
    const float x = source.x;
    union { float value; unsigned int bits; } volatile squaredLength;
    squaredLength.value = static_cast<float>((x * x + y * y) + z * z);
    const unsigned int bits = squaredLength.bits;
    float rounded;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    const float length = rsqrt(rounded);
    const float reciprocal = length != 0.0f ? 1.0f / length : 0.0f;
    destination.x = static_cast<float>(reciprocal * source.x);
    destination.y = static_cast<float>(reciprocal * source.y);
    destination.z = static_cast<float>(reciprocal * source.z);
}

// PC00444DC0..00444E25; provisional original identity.
void PcCrossUMathVector4XYZ(const UMath::Vector4& first, const UMath::Vector4& second, UMath::Vector4& destination)
{
    const double xForZ = first.x;
    const double xForY = first.x;
    const float yz = second.z * first.y;
    const float xy = xForZ * second.y;
    const float yx = second.x * first.y;
    UMath::Vector4 result;
    const float x = static_cast<float>(yz - second.y * first.z);
    const float y = static_cast<float>(second.x * first.z - xForY * second.z);
    const float z = static_cast<float>(xy - yx);
    result.x = x;
    result.y = y;
    result.z = z;
    // VC7.1 copies w through integer loads/stores, preserving its bit pattern.
    result.w = destination.w;
    destination = result;
}

// PC0040FE20..0040FEA8; provisional identity.
void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source, UMath::Vector3& destination)
{
    const float z = source.z;
    const float y = source.y;
    const float x = source.x;
    const float squaredLength = static_cast<float>((x * x + y * y) + z * z);
    float reciprocal = 0.0f;
    if (squaredLength > 0.0000009999999974752427078783512115478515625f)
    {
        const float length = rsqrt(squaredLength);
        reciprocal = length != 0.0f ? 1.0f / length : 0.0f;
    }
    destination.x = static_cast<float>(reciprocal * source.x);
    destination.y = static_cast<float>(reciprocal * source.y);
    destination.z = static_cast<float>(reciprocal * source.z);
}

// PC00762300..00762354; provisional identity.
extern "C" const float _mwpc_real_358637bd_at_008b5a0c;
float PcNormalizeUMathVector2InPlace(UMath::Vector2& vector)
{
    const float y=vector.y,x=vector.x;
    union { float value; unsigned int bits; } volatile squaredLength;
    squaredLength.value = static_cast<float>(x*x+y*y);
    const unsigned int bits = squaredLength.bits;
    float rounded;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    float length=rsqrt(rounded);
    if(length<_mwpc_real_358637bd_at_008b5a0c) length=_mwpc_real_358637bd_at_008b5a0c;
    const float reciprocal=1.0f/length;
    vector.x=static_cast<float>(reciprocal*vector.x);
    vector.y=static_cast<float>(reciprocal*vector.y);
    return static_cast<float>(length);
}

// PC00410220..00410283; provisional identity.
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector)
{
    const float z = vector.z;
    const float y = vector.y;
    const float x = vector.x;
    union { float value; unsigned int bits; } volatile squaredLength;
    squaredLength.value = static_cast<float>((x * x + y * y) + z * z);
    const unsigned int bits = squaredLength.bits;
    float rounded;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    const float length = rsqrt(rounded);
    if (length != 0.0f)
    {
        const float reciprocal = 1.0f / length;
        vector.x = static_cast<float>(reciprocal * vector.x);
        vector.y = static_cast<float>(reciprocal * vector.y);
        vector.z = static_cast<float>(reciprocal * vector.z);
    }
    return static_cast<float>(length);
}

// PC004100A0..004100D9; provisional identity.
float PcDistanceUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second)
{
    const float x = first.x - second.x;
    const float y = first.y - second.y;
    const float z = first.z - second.z;
    float sum = x * x;
    sum += z * z;
    sum += y * y;
    return rsqrt(static_cast<float>(sum));
}

// R25 native 0x410180.
float PcMagnitudeUMathVector3(const UMath::Vector3& vector)
{
    const float z=vector.z;
    const float y=vector.y;
    const float& x=vector.x;
    return rsqrt(static_cast<const float&>((x*x+y*y)+z*z));
}

// R25 native 0x4101c0.
float PcMagnitudeUMathVector3XZ(const UMath::Vector3& vector)
{
    const float& z=vector.z;
    const float& x=vector.x;
    return rsqrt(static_cast<const float&>(x*x+z*z));
}


float PcDotUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second)
{
    return static_cast<float>((static_cast<long double>(first.z)*second.z+
                               static_cast<long double>(first.y)*second.y)+
                               static_cast<long double>(first.x)*second.x);
}


void PcCrossUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination)
{
    const double xForZ = first.x;
    const double xForY = first.x;
    const float yz = second.z * first.y;
    const float xy = xForZ * second.y;
    const float yx = second.x * first.y;
    UMath::Vector3 result;
    const float x = static_cast<float>(yz - second.y * first.z);
    const float y = static_cast<float>(second.x * first.z - xForY * second.z);
    const float z = static_cast<float>(xy - yx);
    result.x = x;
    result.y = y;
    result.z = z;
    destination = result;
}

// Matrix rows carry a width or length in w. The normal uses only xyz.
void PcCrossUMathVector3(const UMath::Vector4& first, const UMath::Vector4& second, UMath::Vector3& destination)
{
    const double xForZ = first.x;
    const double xForY = first.x;
    const float yz = second.z * first.y;
    const float xy = xForZ * second.y;
    const float yx = second.x * first.y;
    UMath::Vector3 result;
    const float x = static_cast<float>(yz - second.y * first.z);
    const float y = static_cast<float>(second.x * first.z - xForY * second.z);
    const float z = static_cast<float>(xy - yx);
    result.x = x;
    result.y = y;
    result.z = z;
    destination = result;
}


void PcAddUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination)
{
    destination.x=first.x+second.x;
    destination.y=first.y+second.y;
    destination.z=first.z+second.z;
}


void PcSubtractUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination)
{
    destination.x=first.x-second.x;
    destination.y=first.y-second.y;
    destination.z=first.z-second.z;
}


void PcScaleUMathVector3(const UMath::Vector3& source, float scale, UMath::Vector3& destination)
{
    destination.x=scale*source.x;
    destination.y=scale*source.y;
    destination.z=scale*source.z;
}


void PcScaleUMathVector4(const UMath::Vector4& source, float scale, UMath::Vector4& destination)
{
    destination.x=scale*source.x;
    destination.y=scale*source.y;
    destination.z=scale*source.z;
    destination.w=scale*source.w;
}


void PcAddThenScaleUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, float scale, UMath::Vector3& destination)
{
    destination.x=static_cast<float>((static_cast<long double>(first.x)+second.x)*scale);
    destination.y=static_cast<float>((static_cast<long double>(first.y)+second.y)*scale);
    destination.z=static_cast<float>((static_cast<long double>(first.z)+second.z)*scale);
}


void PcMultiplyAddUMathVector3(const UMath::Vector3& first, float scale, const UMath::Vector3& second, UMath::Vector3& destination)
{
    destination.x=static_cast<float>(static_cast<long double>(scale)*first.x+second.x);
    destination.y=static_cast<float>(static_cast<long double>(scale)*first.y+second.y);
    destination.z=static_cast<float>(static_cast<long double>(scale)*first.z+second.z);
}


void PcNegateUMathVector3(UMath::Vector3& vector)
{
    vector.x=-vector.x;
    vector.y=-vector.y;
    vector.z=-vector.z;
}


float PcDistanceSquaredUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second)
{
    const long double z=static_cast<long double>(first.z)-second.z;
    const long double y=static_cast<long double>(first.y)-second.y;
    const long double x=static_cast<long double>(first.x)-second.x;
    return static_cast<float>((x*x+y*y)+z*z);
}


float PcDistanceSquaredUMathVector3XZ(const UMath::Vector3& first, const UMath::Vector3& second)
{
    const long double z=static_cast<long double>(first.z)-second.z;
    const long double x=static_cast<long double>(first.x)-second.x;
    return static_cast<float>(x*x+z*z);
}


float PcMagnitudeSquaredUMathVector3(const UMath::Vector3& vector)
{
    const long double z=vector.z, y=vector.y, x=vector.x;
    return static_cast<float>((x*x+y*y)+z*z);
}


float PcMagnitudeSquaredUMathVector4(const UMath::Vector4& vector)
{
    const long double w=vector.w, z=vector.z, y=vector.y, x=vector.x;
    return static_cast<float>(((x*x+y*y)+z*z)+w*w);
}


float PcReciprocalSquareRootZeroSafe(float value)
{
    const float root=rsqrt(value);
    if (root!=0.0f) return 1.0f/root;
    return 0.0f;
}


void PcScaleUMathVector3InPlace(UMath::Vector3& vector, float scale)
{
    vector.x=scale*vector.x;
    vector.y=scale*vector.y;
    vector.z=scale*vector.z;
}


void PcScaleUMathVector4InPlace(UMath::Vector4& vector, float scale)
{
    vector.x=scale*vector.x;
    vector.y=scale*vector.y;
    vector.z=scale*vector.z;
    vector.w=scale*vector.w;
}


float PcRadiansToDegrees(float value)
{ return static_cast<float>(static_cast<float>(value)*57.2957763671875f); }


bool PcScalarWithinTolerance(float first, float second, float tolerance)
{ return std::fabs((first)-second)<=(tolerance); }


float VU0_Atan2(float opposite,float adjacent);


UMath::Vector4* PcSetIdentityUMathVector4(UMath::Vector4& vector)
{
    vector.z=0.0f; vector.y=0.0f; vector.x=0.0f; vector.w=1.0f;
    return &vector;
}


UMath::Matrix4* PcSetIdentityUMathMatrix4(UMath::Matrix4& matrix)
{
    matrix.v3.w=1.0f; matrix.v2.z=1.0f; matrix.v1.y=1.0f; matrix.v0.x=1.0f;
    matrix.v3.z=0.0f; matrix.v3.y=0.0f; matrix.v3.x=0.0f; matrix.v2.w=0.0f;
    matrix.v2.y=0.0f; matrix.v2.x=0.0f; matrix.v1.w=0.0f; matrix.v1.z=0.0f;
    matrix.v1.x=0.0f; matrix.v0.w=0.0f; matrix.v0.z=0.0f; matrix.v0.y=0.0f;
    return &matrix;
}


void PcInterpolateUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, float fraction, UMath::Vector3& destination)
{
    destination.x=static_cast<float>((static_cast<long double>(second.x)-first.x)*fraction+first.x);
    destination.y=static_cast<float>((static_cast<long double>(second.y)-first.y)*fraction+first.y);
    destination.z=static_cast<float>((static_cast<long double>(second.z)-first.z)*fraction+first.z);
}


void PcAddUMathVector3InPlace(UMath::Vector3& destination, const UMath::Vector3& source)
{
    destination.x=destination.x+source.x;
    destination.y=source.y+destination.y;
    destination.z=source.z+destination.z;
}


float PcAtan2Radians(float opposite, float adjacent)
{ return static_cast<float>(static_cast<float>(VU0_Atan2(opposite,adjacent))*6.2831854820251465f); }


void PcCopyUMathMatrix4Forward(const UMath::Matrix4& source, UMath::Matrix4& destination)
{
    std::memcpy(&destination, &source, sizeof(destination));
}


float PcDotUMathVector2(const UMath::Vector2& first, const UMath::Vector2& second)
{ return static_cast<float>(static_cast<long double>(first.y)*second.y+static_cast<long double>(first.x)*second.x); }


float PcInterpolateScalar(float first, float second, float fraction)
{ return static_cast<float>(((second)-first)*fraction+first); }


float PcTriangleCrossXZ(const UMath::Vector3& anchor,const UMath::Vector3& first,const UMath::Vector3& second)
{
    return static_cast<float>((static_cast<long double>(first.z)-anchor.z)*(static_cast<long double>(second.x)-anchor.x)-(static_cast<long double>(second.z)-anchor.z)*(static_cast<long double>(first.x)-anchor.x));
}


float PcDistanceSquaredXY(float firstX,float firstY,float secondX,float secondY)
{
    const float x=(secondX)-firstX,y=(secondY)-firstY;
    return static_cast<float>(y*y+x*x);
}


void PcAddUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination)
{
    destination.x=first.x+second.x;destination.y=first.y+second.y;
    destination.z=first.z+second.z;destination.w=first.w+second.w;
}


void PcMultiplyUMathVector4Components(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination)
{
    destination.x=first.x*second.x;destination.y=first.y*second.y;
    destination.z=first.z*second.z;destination.w=first.w*second.w;
}


void PcInterpolateUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,float fraction,UMath::Vector4& destination)
{
    destination.x=static_cast<float>((static_cast<long double>(second.x)-first.x)*fraction+first.x);
    destination.y=static_cast<float>((static_cast<long double>(second.y)-first.y)*fraction+first.y);
    destination.z=static_cast<float>((static_cast<long double>(second.z)-first.z)*fraction+first.z);
    destination.w=static_cast<float>((static_cast<long double>(second.w)-first.w)*fraction+first.w);
}


void PcSubtractUMathVector3InPlace(UMath::Vector3& destination,const UMath::Vector3& source)
{
    destination.x-=source.x;destination.y-=source.y;destination.z-=source.z;
}


void PcSetFixedPointBitScale(unsigned int bits)
{
    const unsigned int shift=bits;
    const unsigned int scale=1u<<shift;
    pcFixedPointMask=~(0xFFFFFFFFu<<shift);
    pcFixedPointScale=static_cast<float>(static_cast<int>(scale));
    pcFixedPointReciprocal=1.0f/pcFixedPointScale;
}


void PcTransformVector3SubtractTranslation(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector4& destination)
{
    destination.x = static_cast<float>(((matrix.v1.x) * source.y
        + (matrix.v2.x) * source.z)
        + (source.x) * matrix.v0.x - matrix.v3.x);
    destination.y=static_cast<float>((((matrix.v0.y)*source.x+(matrix.v2.y)*source.z)+(matrix.v1.y)*source.y)-matrix.v3.y);
    destination.z=static_cast<float>((((matrix.v0.z)*source.x+(matrix.v2.z)*source.z)+(matrix.v1.z)*source.y)-matrix.v3.z);
    destination.w=static_cast<float>((((matrix.v0.w)*source.x+(matrix.v2.w)*source.z)+(matrix.v1.w)*source.y)-matrix.v3.w);
}


void PcTransformVectorXZSubtractTranslation(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector4& destination)
{
    destination.x=static_cast<float>(((matrix.v2.x)*source.z+(source.x)*matrix.v0.x)-matrix.v3.x);
    destination.y=static_cast<float>(((matrix.v0.y)*source.x+(matrix.v2.y)*source.z)-matrix.v3.y);
    destination.z=static_cast<float>(((matrix.v0.z)*source.x+(matrix.v2.z)*source.z)-matrix.v3.z);
    destination.w=static_cast<float>(((matrix.v0.w)*source.x+(matrix.v2.w)*source.z)-matrix.v3.w);
}


float PcCrossXZDeterminant(const UMath::Vector3& first,const UMath::Vector3& second)
{
    return static_cast<float>((second.z)*first.x-(first.z)*second.x);
}


unsigned int PcFloatLogicalAndBits(float first,float second)
{
    bool firstNonzero = first != 0.0f;
    bool secondNonzero = second != 0.0f;
    first = (firstNonzero && secondNonzero) ? 1.0f : 0.0f;
    unsigned int bits;
    std::memcpy(&bits, &first, sizeof(bits));
    return bits;
}


unsigned int PcFloatLogicalOrBits(float first,float second)
{
    bool firstNonzero = first != 0.0f;
    bool secondNonzero = second != 0.0f;
    first = (firstNonzero || secondNonzero) ? 1.0f : 0.0f;
    unsigned int bits;
    std::memcpy(&bits, &first, sizeof(bits));
    return bits;
}


bool PcPointInsideTriangleXZ(const UMath::Vector3& point,const UMath::Vector3& first,const UMath::Vector3& second,const UMath::Vector3& third)
{
    const float edge1 = (first.z - point.z) * (second.x - point.x) - (second.z - point.z) * (first.x - point.x);
    if (edge1 <= 0.0f)
    {
        const float edge2 = (second.z - point.z) * (third.x - point.x) - (third.z - point.z) * (second.x - point.x);
        if (edge2 <= 0.0f)
        {
            const float edge3 = (third.z - point.z) * (first.x - point.x) - (first.z - point.z) * (third.x - point.x);
            if (edge3 <= 0.0f)
                return true;
        }
    }
    return false;
}


bool PcPointInsideQuadXZ(const UMath::Vector3& point,const UMath::Vector3& first,const UMath::Vector3& second,const UMath::Vector3& third,const UMath::Vector3& fourth)
{
    const float edge1 = (first.z - point.z) * (second.x - point.x) - (second.z - point.z) * (first.x - point.x);
    if (edge1 <= 0.0f)
    {
        const float edge2 = (second.z - point.z) * (third.x - point.x) - (third.z - point.z) * (second.x - point.x);
        if (edge2 <= 0.0f)
        {
            const float edge3 = (third.z - point.z) * (fourth.x - point.x) - (fourth.z - point.z) * (third.x - point.x);
            if (edge3 <= 0.0f)
            {
                const float edge4 = (fourth.z - point.z) * (first.x - point.x) - (first.z - point.z) * (fourth.x - point.x);
                if (edge4 <= 0.0f)
                    return true;
            }
        }
    }
    return false;
}


void PcScaleSumUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,float scale,UMath::Vector4& destination)
{
    destination.x=static_cast<float>((static_cast<long double>(first.x)+second.x)*scale);
    destination.y=static_cast<float>((static_cast<long double>(first.y)+second.y)*scale);
    destination.z=static_cast<float>((static_cast<long double>(first.z)+second.z)*scale);
    destination.w=static_cast<float>((static_cast<long double>(first.w)+second.w)*scale);
}


void PcMultiplyAddUMathVector4(const UMath::Vector4& first,float scale,const UMath::Vector4& second,UMath::Vector4& destination)
{
    destination.x=static_cast<float>((scale)*first.x+second.x);
    destination.y=static_cast<float>((scale)*first.y+second.y);
    destination.z=static_cast<float>((scale)*first.z+second.z);
    destination.w=static_cast<float>((scale)*first.w+second.w);
}


void PcScaleMatrix3Rows(UMath::Matrix4& matrix,const UMath::Vector3& scales)
{
    const float x=scales.x;
    matrix.v0.x*=x;matrix.v0.y*=x;matrix.v0.z*=x;
    const float y=scales.y;
    matrix.v1.x*=y;matrix.v1.y*=y;matrix.v1.z*=y;
    const float z=scales.z;
    matrix.v2.x*=z;matrix.v2.y*=z;matrix.v2.z*=z;
}


void PcPerpendicularVector3(const UMath::Vector3& source,UMath::Vector3& destination)
{
    const float ax=std::fabs((source.x));
    const float ay=std::fabs(source.y),az=std::fabs(source.z);
    if(ax>ay&&ax>az)
    {
        destination.x=source.z+source.y;destination.y=-source.x;destination.z=-source.x;
    }
    else if(ay>ax&&ay>az)
    {
        destination.y=source.z+source.x;destination.z=-source.y;destination.x=-source.y;
    }
    else
    {
        const double sourceY = source.y;
        destination.z=sourceY + source.x;destination.x=-source.z;destination.y=-source.z;
    }
}


void PcQuaternionFromAxisAngleRadians(const UMath::Vector3& axis,float radians,UMath::Vector4& destination)
{
    const float z=axis.z,y=axis.y,x=axis.x;
    const float half=static_cast<float>(radians)*0.5f;
    const float storedHalf=static_cast<float>(half);
    const float scale=std::sin(half)/std::sqrt((x*x+y*y)+z*z);
    destination.x=static_cast<float>(scale*axis.x);destination.y=static_cast<float>(scale*axis.y);destination.z=static_cast<float>(scale*axis.z);
    destination.w=static_cast<float>(std::cos(static_cast<float>(storedHalf)));
}


void PcMultiplyUMathQuaternionsReversedSequential(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination)
{
    const UMath::Vector4* const left = &first;
    const float& secondX = second.x;
    const float& secondY = second.y;
    const float& secondZ = second.z;
    const float& secondW = second.w;
    destination.x=static_cast<float>((((left->x)*secondW-(secondZ)*left->y)+(secondY)*left->z)+(left->w)*secondX);
    destination.y=static_cast<float>((((left->y)*secondW+(secondZ)*left->x)-(left->z)*secondX)+(secondY)*left->w);
    const double zw = secondZ * left->w;
    destination.z=static_cast<float>(((zw+(left->z)*secondW)-(secondY)*left->x)+(left->y)*secondX);
    const double yy = secondY;
    const double x = left->x;
    const double xx = x * secondX;
    destination.w=static_cast<float>((left->w)*secondW-((xx+yy * left->y)+(secondZ)*left->z));
}

float PcLimitScalarBySameSign(float first,float second)
{
    const double value = first;
    if (first * second > 0.0f)
    {
        if (static_cast<float>(value) > 0.0f)
            return first < second ? first : second;
        return first > second ? first : second;
    }
    return first;
}

void PcTransformVector3ByMatrixRows(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector3& destination)
{
    destination.x=static_cast<float>((static_cast<long double>(matrix.v0.z)*source.z+static_cast<long double>(matrix.v0.y)*source.y)+static_cast<long double>(source.x)*matrix.v0.x);
    destination.y=static_cast<float>((static_cast<long double>(matrix.v1.z)*source.z+static_cast<long double>(matrix.v1.y)*source.y)+static_cast<long double>(matrix.v1.x)*source.x);
    destination.z=static_cast<float>((static_cast<long double>(matrix.v2.z)*source.z+static_cast<long double>(matrix.v2.y)*source.y)+static_cast<long double>(matrix.v2.x)*source.x);
}

float PcMoveScalarToward(float current,float target,float step)
{
    if(target<current)
    {
        const float next=(current)-step;
        return static_cast<float>(next<target?target:next);
    }
    const float next=(current)+step;
    return static_cast<float>(next>target?target:next);
}

float PcBlendScalarReverse(float first,float second,float fraction)
{
    return static_cast<float>((1.0f-fraction)*second+static_cast<float>(first)*fraction);
}

void PcPrepareSegmentProjection(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseLengthSquared,UMath::Vector3& delta)
{
    delta.x=static_cast<float>((second.x)-first.x);
    delta.y=static_cast<float>((second.y)-first.y);
    const float z=(second.z)-first.z;
    delta.z=static_cast<float>(z);
    const float y=delta.y,x=delta.x;
    const float squared=(x*x+y*y)+z*z;
    if (squared == 0.0f)
        inverseLengthSquared = 0.0f;
    else
        inverseLengthSquared = 1.0f / squared;
}

void PcProjectPointOnPreparedSegment(const UMath::Vector3& point,const UMath::Vector3& start,float inverseLengthSquared,const UMath::Vector3& delta,UMath::Vector3& result)
{
    const long double dot=((static_cast<long double>(point.z)-start.z)*delta.z+(static_cast<long double>(point.y)-start.y)*delta.y)+(static_cast<long double>(point.x)-start.x)*delta.x;
    const long double wide=dot*inverseLengthSquared;
    float fraction=static_cast<float>(wide);
    if(!(wide<1.0L)) fraction=1.0f;
    else if(!(fraction>0.0f)) fraction=0.0f;
    result.x=static_cast<float>(static_cast<long double>(fraction)*delta.x+start.x);
    result.y=static_cast<float>(static_cast<long double>(fraction)*delta.y+start.y);
    result.z=static_cast<float>(static_cast<long double>(fraction)*delta.z+start.z);
}

void PcPrepareSegmentProjectionUnchecked(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseLengthSquared,UMath::Vector3& delta)
{
    delta.x=static_cast<float>((second.x)-first.x);
    delta.y=static_cast<float>((second.y)-first.y);
    const float z=(second.z)-first.z;
    delta.z=static_cast<float>(z);
    const float y=delta.y,x=delta.x;
    inverseLengthSquared=static_cast<float>(1.0f/((x*x+y*y)+z*z));
}

// Existing accepted native hull predicate, with its original own-scope names.
bool PtInPoly(const UMath::Vector4& pt, unsigned int numPt, const int* vertInd,
              const UMath::Vector4* vert)
{
    const UMath::Vector4& first = vert[vertInd[0]];
    const UMath::Vector4& last = vert[vertInd[numPt - 1]];
    if ((last.z - pt.z) * (first.x - pt.x) - (first.z - pt.z) * (last.x - pt.x) > 0.0f)
        return false;
    unsigned int remaining = numPt - 1;
    while (remaining)
    {
        const UMath::Vector4& next = vert[vertInd[1]];
        const UMath::Vector4& current = vert[vertInd[0]];
        if ((current.z - pt.z) * (next.x - pt.x) - (next.z - pt.z) * (current.x - pt.x) > 0.0f)
            return false;
        ++vertInd;
        --remaining;
    }
    return true;
}

void PcNormalizedCrossUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second,UMath::Vector3& destination)
{
    const double leftComponent = second.y;
    const double rightComponent = second.x;
    const double firstX = first.x;
    const UMath::Vector3 result = {
        second.z * first.y - static_cast<double>(leftComponent) * first.z,
        static_cast<double>(rightComponent) * first.z - firstX * second.z,
        first.x * second.y - second.x * first.y
    };
    destination = result;
    PcNormalizeUMathVector3Threshold(destination, destination);
}

// R25 complete PC reconstruction; see lane/evidence audit.
UMath::Vector4* PcNormalizeUMathVector4(const UMath::Vector4& source, UMath::Vector4& destination)
{
    const float w = source.w;
    const float z = source.z;
    const float y = source.y;
    const float x = source.x;
    union { float value; unsigned int bits; } volatile squaredLength;
    squaredLength.value = static_cast<float>(((x*x + y*y) + z*z) + w*w);
    const unsigned int bits = squaredLength.bits;
    float rounded;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    const float length = rsqrt(rounded);
    const float scale = length != 0.0f ? 1.0f / length : 0.0f;
    destination.x = static_cast<float>(scale * source.x);
    destination.y = static_cast<float>(scale * source.y);
    destination.z = static_cast<float>(scale * source.z);
    destination.w = static_cast<float>(scale * source.w);
    return &destination;
}

// R26 native 005C8500..005C85C6.
extern "C" {
    __declspec(selectany) extern const UMath::Vector4 test1 = {1.0f, 1.0f, 1.0f, 0.0f};
}

bool ValidateMatrix(const UMath::Matrix4& matrix)
{
    UMath::Vector4 test2;
    PcTransformVector4ByMatrix4(test1, matrix, test2);
    const float ratio = 3.0f / (test2.x * test2.x + test2.y * test2.y + test2.z * test2.z + test2.w * test2.w);
    if (ratio < 0.89999997615814208984375f || ratio > 1.10000002384185791015625f)
        return false;
    if (std::fabs((matrix.v0.w)) > 0.001 ||
        std::fabs((matrix.v1.w)) > 0.001 ||
        std::fabs((matrix.v2.w)) > 0.001)
        return false;
    const float homogeneous = std::fabs((matrix.v3.w));
    if (!(homogeneous > 1.10000002384185791015625f || homogeneous < 0.89999997615814208984375f)) return true;
    return false;
}

// PC 005C88A0..005C8968. Both BuildQuatTrans overloads call this vector implementation.
void PcQuaternionToMatrix3(const UMath::Vector4* quaternion, UMath::Matrix3* destination)
{
    const float twiceX=static_cast<float>(quaternion->x)+quaternion->x,twiceY=static_cast<float>(quaternion->y)+quaternion->y;
    const float twiceZ=quaternion->z+quaternion->z;
    const float xw=static_cast<float>(twiceX*quaternion->w),yw=static_cast<float>(twiceY*quaternion->w),zw=static_cast<float>(static_cast<float>(twiceZ)*quaternion->w);
    const float xx=static_cast<float>(twiceX*quaternion->x),xy=static_cast<float>(twiceY*quaternion->x),xz=static_cast<float>(static_cast<float>(twiceZ)*quaternion->x);
    const float yy=twiceY*quaternion->y,yz=static_cast<float>(twiceZ)*quaternion->y,zz=static_cast<float>(twiceZ)*quaternion->z;
    destination->v0.x=static_cast<float>(1.0f-(zz+yy));
    destination->v1.x=static_cast<float>(static_cast<float>(xy)-zw);
    destination->v2.x=static_cast<float>(static_cast<float>(xz)+yw);
    destination->v0.y=static_cast<float>(static_cast<float>(xy)+zw);
    destination->v1.y=static_cast<float>(1.0f-(zz+xx));
    destination->v2.y=static_cast<float>(yz-xw);
    destination->v0.z=static_cast<float>(static_cast<float>(xz)-yw);
    destination->v1.z=static_cast<float>(yz+xw);
    destination->v2.z=static_cast<float>(1.0f-(yy+xx));
}

// R26 native 005C8970..005C8999.
void BuildQuatTrans(UMath::Matrix4& quatTrans, const UMath::Vector4& orientation, const UMath::Vector3& t)
{
    UMath::Matrix3 temp;
    PcQuaternionToMatrix3(&orientation, &temp);
    BuildRotTrans(quatTrans, temp, t);
}

// R26 native 005C89A0..005C89C9.
void BuildQuatTrans(UMath::Matrix4& quatTrans, const UMath::Vector4& orientation, const UMath::Vector4& t)
{
    UMath::Matrix3 temp;
    PcQuaternionToMatrix3(&orientation, &temp);
    BuildRotTrans(quatTrans, temp, reinterpret_cast<const UMath::Vector3&>(t));
}

// R26 native 005C8C30..005C8C48.
void TransformPoint(const UMath::Matrix4& m, const UMath::Vector3& pin, UMath::Vector3& pout)
{
    PcTransformPoint3ByMatrix4(pin, m, pout);
}

// R26 native 005C8C50..005C8C68.
void TransformPoint(const UMath::Matrix4& m, const UMath::Vector4& pin, UMath::Vector4& pout)
{
    PcTransformVector4ByMatrix4(pin, m, pout);
}

// R26 native 005C8C70..005C8C88.
void TransformVector(const UMath::Matrix4& m, const UMath::Vector3& pin, UMath::Vector3& pout)
{
    PcRotateVector3ByMatrix4(pin, m, pout);
}

// R26 native 005C8C90..005C8CB1.
void TransformVector(const UMath::Matrix4& m, const UMath::Vector4& pin, UMath::Vector4& pout)
{
    PcRotateVector3ByMatrix4(reinterpret_cast<const UMath::Vector3&>(pin), m, reinterpret_cast<UMath::Vector3&>(pout));
    pout.w = 0.0f;
}

// R26 native 005C58B0..005C5A63.
int PcIntersectSegmentsXZ(float x0, float z0, float dx0, float dz0, float x1, float z1, float dx1, float dz1)
{
    const float z = z0 - z1;
    const float x = x0 - x1;
    const float numera = static_cast<float>(z * dx1 - x * dz1);
    const float numerb = static_cast<float>(z * dx0 - x * dz0);
    const float extendedDenom = (dx0) * dz1 - (dz0) * dx1;
    const float denom = static_cast<float>(extendedDenom);
    if (extendedDenom > 0.0f)
        return numera >= 0.0f && numera <= denom && numerb >= 0.0f && numerb <= denom;
    if (denom < 0.0f)
        return numera <= 0.0f && numera >= denom && numerb <= 0.0f && numerb >= denom;
    if (dz0 == 0.0f)
    {
        if (x1 >= x0 && (x0) + dx0 >= x1)
            return 1;
        const float end = (x1) + dx1;
        return end >= x0 && end <= (x0) + dx0;
    }
    if (z1 >= z0 && (z0) + dz0 >= z1)
        return 1;
    const float end = (z1) + dz1;
    return end >= z0 && end <= (z0) + dz0;
}

// R26 native 005C9E50..005CA14C.
bool BoxHullIntersectXZ(unsigned int numSides, const UMath::Vector4* hull, const UMath::Vector3& boxMin, const UMath::Vector3& boxMax)
{
const unsigned int* endpoints = endpointSelector[numSides - 2];
    for (unsigned int i = 0; i < numSides; ++i)
        if (hull[i].x >= boxMin.x && hull[i].x <= boxMax.x &&
            hull[i].z >= boxMin.z && hull[i].z <= boxMax.z)
            return true;
    bool contained = true;
    for (unsigned int i = 0; i < numSides && contained; ++i)
    {
        const float z0 = (hull[i].z) - boxMin.z;
        const float x0 = (hull[i].x) - boxMin.x;
        const float x1 = (hull[endpoints[i]].x) - boxMin.x;
        const float z1 = (hull[endpoints[i]].z) - boxMin.z;
        contained = z0 * x1 - z1 * x0 >= 0.0;
    }
    if (contained)
        return true;
    float bdx[4], bdz[4], bx[4], bz[4];
    bdx[0] = static_cast<float>((boxMax.x) - boxMin.x);
    bdx[1] = 0.0f;
    bdx[2] = static_cast<float>((boxMin.x) - boxMax.x);
    bdx[3] = 0.0f;
    bdz[0] = 0.0f;
    bdz[1] = static_cast<float>((boxMax.z) - boxMin.z);
    bdz[2] = 0.0f;
    bdz[3] = static_cast<float>((boxMin.z) - boxMax.z);
    bz[0] = bz[1] = boxMin.z;
    bz[2] = bz[3] = boxMax.z;
    bx[0] = bx[3] = boxMin.x;
    bx[1] = bx[2] = boxMax.x;
    for (unsigned int i = 0; i < numSides; ++i)
    {
        const float hx = hull[i].x;
        const float hz = hull[i].z;
        const float hdx = static_cast<float>((hull[endpoints[i]].x) - hx);
        const float hdz = static_cast<float>((hull[endpoints[i]].z) - hz);
        for (unsigned int j = 0; j < 4; ++j)
            if (PcIntersectSegmentsXZ(bx[j], bz[j], bdx[j], bdz[j], hx, hz, hdx, hdz))
                return true;
    }
    return false;
}

// R26 native 005C9660..005C9CDA.
USphere* PcCalculateVertexBoundsAndSphere(USphere* destination, unsigned int numVerts, const UMath::Vector4* verts, const UTransform& t , UMath::Vector3& boxMin, UMath::Vector3& boxMax)
{
boxMin.z = boxMin.y = boxMin.x = 1000000000.0f;
    boxMax.z = boxMax.y = boxMax.x = -1000000000.0f;
    unsigned int limits[6] = {0, 0, 0, 0, 0, 0};
    for (unsigned int i = 0; i < numVerts; ++i)
    {
        if (verts[i].x < boxMin.x) { boxMin.x = verts[i].x; limits[0] = i; }
        if (verts[i].y < boxMin.y) { boxMin.y = verts[i].y; limits[1] = i; }
        if (verts[i].z < boxMin.z) { boxMin.z = verts[i].z; limits[2] = i; }
        if (verts[i].x > boxMax.x) { boxMax.x = verts[i].x; limits[3] = i; }
        if (verts[i].y > boxMax.y) { boxMax.y = verts[i].y; limits[4] = i; }
        if (verts[i].z > boxMax.z) { boxMax.z = verts[i].z; limits[5] = i; }
    }
    // These are the observed per-component spill points, before the final 1/6 scale.
    volatile float x = static_cast<float>((0.0f + verts[limits[0]].x) + verts[limits[1]].x);
    x = static_cast<float>((x) + verts[limits[2]].x);
    x = static_cast<float>((((x) + verts[limits[3]].x) + verts[limits[4]].x) + verts[limits[5]].x);
    x = static_cast<float>((x) * 0.16666667163372039794921875f);
    volatile float y = static_cast<float>(((0.0f + verts[limits[0]].y) + verts[limits[1]].y) + verts[limits[2]].y);
    y = static_cast<float>((y) + verts[limits[3]].y);
    y = static_cast<float>((((y) + verts[limits[4]].y) + verts[limits[5]].y) * 0.16666667163372039794921875f);
    volatile float z = static_cast<float>(0.0f + verts[limits[0]].z);
    z = static_cast<float>((((z) + verts[limits[1]].z) + verts[limits[2]].z) + verts[limits[3]].z);
    z = static_cast<float>((z) + verts[limits[4]].z);
    z = static_cast<float>(((z) + verts[limits[5]].z) * 0.16666667163372039794921875f);
    float radiusSquared = 0.0f;
    for (unsigned int i = 0; i < numVerts; ++i)
    {
        const float dx = (verts[i].x) - x;
        const float dy = (verts[i].y) - y;
        const float dz = (verts[i].z) - z;
        const float distanceSquared = (dz * dz + dy * dy) + dx * dx;
        const float roundedDistance = static_cast<float>(distanceSquared);
        if (distanceSquared > radiusSquared)
            radiusSquared = roundedDistance;
    }
    const float radius = std::sqrt((radiusSquared) + 0.00000999999974737875163555145263671875f);
    destination->fPosition.x = x;
    destination->fPosition.y = y;
    destination->fPosition.z = z;
    destination->fRadius = static_cast<float>(radius);
    return destination;
}

// R26 data recovered from native8A30AC..8A316C; source-definition credit0.
static const unsigned int pcHullEndpointCycle2[2] = {1, 0};
static const unsigned int pcHullEndpointCycle3[3] = {1, 2, 0};
static const unsigned int pcHullEndpointCycle4[4] = {1, 2, 3, 0};
static const unsigned int pcHullEndpointCycle5[5] = {1, 2, 3, 4, 0};
static const unsigned int pcHullEndpointCycle6[6] = {1, 2, 3, 4, 5, 0};
static const unsigned int pcHullEndpointCycle7[7] = {1, 2, 3, 4, 5, 6, 0};
static const unsigned int pcHullEndpointCycle8[8] = {1, 2, 3, 4, 5, 6, 7, 0};
#pragma data_seg(push, ".data$Y99")
const unsigned int* endpointSelector[7] = {pcHullEndpointCycle2, pcHullEndpointCycle3, pcHullEndpointCycle4, pcHullEndpointCycle5, pcHullEndpointCycle6, pcHullEndpointCycle7, pcHullEndpointCycle8};
#pragma data_seg(pop)
float divisors[6] = {0.3333333432674407958984375f, 0.25f, 0.20000000298023223876953125f, 0.16666667163372039794921875f, 0.14285714924335479736328125f, 0.125f};

#include <cstdint>
#if defined(_MSC_VER)
#include <malloc.h>
#define UMATH_PC_STACK_ALLOC_ _alloca
#else
#define UMATH_PC_STACK_ALLOC_ __builtin_alloca
#endif

// R26 native005CFCA0..005D020A; original UMath.cpp own procedure.
unsigned int CalculateXZConvexHull(unsigned int numVerts, const UMath::Vector4* inputPt, UMath::Vector4* outputPt)
{
    void* pointStorage = UMATH_PC_STACK_ALLOC_((numVerts * 16u + 0x22u) & ~3u);
    UMath::Vector4* tempPt = reinterpret_cast<UMath::Vector4*>((reinterpret_cast<std::uintptr_t>(pointStorage) + 31u) & ~std::uintptr_t(31u));
    void* flagStorage = UMATH_PC_STACK_ALLOC_((numVerts + 0x22u) & ~3u);
    bool* inside = reinterpret_cast<bool*>((reinterpret_cast<std::uintptr_t>(flagStorage) + 31u) & ~std::uintptr_t(31u));
    outputPt[0] = *inputPt++;
    unsigned int inVerts = numVerts - 1;
    unsigned int numOut = 1;
    while (inVerts != 0 && numOut == 1)
    {
        const float dx = (inputPt->x) - outputPt[0].x;
        const float dz = (inputPt->z) - outputPt[0].z;
        if (dz * dz + dx * dx > 0.00000000999999993922529029077850282192230224609375f)
        {
            outputPt[1] = *inputPt;
            numOut = 2;
        }
        ++inputPt;
        --inVerts;
    }
    for (; inVerts != 0; --inVerts, ++inputPt)
    {
        unsigned int outsideCount = 0;
        for (unsigned int i = 0; i < numOut; ++i)
        {
            const unsigned int p1 = i + 1 < numOut ? i + 1 : i + 1 - numOut;
            inside[i] =
                ((outputPt[p1].z) - outputPt[i].z) *
                ((inputPt->x) - outputPt[i].x) -
                ((outputPt[p1].x) - outputPt[i].x) *
                ((inputPt->z) - outputPt[i].z) >= 0.0f;
            if (!inside[i])
                ++outsideCount;
        }
        if (outsideCount == 0)
            continue;
        unsigned int firstOutside;
        if (inside[0])
        {
            firstOutside = 1;
            while (inside[firstOutside])
                ++firstOutside;
        }
        else if (inside[numOut - 1])
            firstOutside = 0;
        else
        {
            firstOutside = numOut - 1;
            while (!inside[firstOutside - 1])
                --firstOutside;
        }
        unsigned int next = firstOutside + outsideCount;
        const unsigned int numToCopy = numOut - outsideCount + 1;
        tempPt[0] = *inputPt;
        for (unsigned int dst = 1; dst <= numToCopy; ++dst)
        {
            if (next >= numOut)
                next -= numOut;
            tempPt[dst] = outputPt[next++];
        }
        numOut = numToCopy + 1;
        outputPt[0] = tempPt[0];
        unsigned int writeIndex = 1;
        unsigned int readIndex = 1;
        while (writeIndex < numOut)
        {
            const float dx = (tempPt[readIndex - 1].x) - tempPt[readIndex].x;
            const float dz = (tempPt[readIndex - 1].z) - tempPt[readIndex].z;
            if (dz * dz + dx * dx > 0.00000000999999993922529029077850282192230224609375f)
                outputPt[writeIndex++] = tempPt[readIndex];
            else
                --numOut;
            ++readIndex;
        }
    }
    return numOut;
}
#undef UMATH_PC_STACK_ALLOC_

// Native004011C0..00401206. The first native argument is the compiler return-object pointer.
UMath::Vector4 PcVector4FromVector3AndW(const UMath::Vector3& vector,float w)
{
    UMath::Vector4 result;
    result.x=vector.x;result.y=vector.y;result.z=vector.z;result.w=w;
    return result;
}
// Original UMath.cpp names and own variables are retained. The native body
// tests at most three box planes and leaves the last attempted point on failure.
bool FindOBBIntersect(const UMath::Vector3& obb, const UMath::Vector3& start,
                      const UMath::Vector3& end, UMath::Vector3& impactPt)
{
    UMath::Vector3 delta;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;
    UMath::Vector3 unitvec;
    PcNormalizeUMathVector3Threshold(delta, unitvec);

    UMath::Vector3 signedobb;
    signedobb.x = start.x < 0.0f ? -obb.x : obb.x;
    signedobb.y = start.y < 0.0f ? -obb.y : obb.y;
    signedobb.z = start.z < 0.0f ? -obb.z : obb.z;
    delta.x = signedobb.x - start.x;
    delta.y = signedobb.y - start.y;
    delta.z = signedobb.z - start.z;

    UMath::Vector3 signedratio;
    signedratio.x = 0.0f;
    signedratio.z = 0.0f;
    signedratio.y = 0.0f;
    if (unitvec.x * unitvec.x > 0.0001f)
        signedratio.x = delta.x / unitvec.x;
    if (unitvec.y * unitvec.y > 0.0001f)
        signedratio.y = delta.y / unitvec.y;
    if (unitvec.z * unitvec.z > 0.0001f)
        signedratio.z = delta.z / unitvec.z;

    UMath::Vector3 ratio;
    ratio.x = signedratio.x < 0.0f ? -signedratio.x : signedratio.x;
    ratio.y = signedratio.y < 0.0f ? -signedratio.y : signedratio.y;
    ratio.z = signedratio.z < 0.0f ? -signedratio.z : signedratio.z;
    for (int planes = 3; planes > 0; --planes)
    {
        UMath::Vector3 ratioModifier;
        ratioModifier.x = 0.0f;
        ratioModifier.y = 0.0f;
        ratioModifier.z = 0.0f;
        UMath::Vector3 scaledvec;
        if (ratio.x < ratio.y && ratio.x < ratio.z)
        {
            ratioModifier.x = 1000000000.0f;
            scaledvec.x = signedratio.x * unitvec.x;
            scaledvec.y = unitvec.y * signedratio.x;
            scaledvec.z = unitvec.z * signedratio.x;
        }
        else if (ratio.y < ratio.z)
        {
            ratioModifier.y = 1000000000.0f;
            scaledvec.x = signedratio.y * unitvec.x;
            scaledvec.y = signedratio.y * unitvec.y;
            scaledvec.z = unitvec.z * signedratio.y;
        }
        else
        {
            ratioModifier.z = 1000000000.0f;
            scaledvec.x = signedratio.z * unitvec.x;
            scaledvec.y = signedratio.z * unitvec.y;
            scaledvec.z = signedratio.z * unitvec.z;
        }
        impactPt.x = scaledvec.x + start.x;
        impactPt.y = scaledvec.y + start.y;
        const float impactZ = scaledvec.z + start.z;
        impactPt.z = impactZ;
        const float absoluteX = impactPt.x < 0.0f ? -impactPt.x : impactPt.x;
        if (!(absoluteX > obb.x + 0.1f))
        {
            const float absoluteY = impactPt.y < 0.0f ? -impactPt.y : impactPt.y;
            if (!(absoluteY > obb.y + 0.1f))
            {
                const float absoluteZ = impactZ < 0.0f ? -impactZ : impactZ;
                if (!(absoluteZ > obb.z + 0.1f))
                    return true;
            }
        }

        ratio.x += ratioModifier.x;
        ratio.y += ratioModifier.y;
        ratio.z += ratioModifier.z;
    }
    return false;
}

inline void CalculatePlaneNormal(const UMath::Vector4& first, const UMath::Vector4& second, UMath::Vector4& destination)
{
    const UMath::Vector3 result = {
        second.z * first.y - second.y * first.z,
        second.x * first.z - first.x * second.z,
        first.x * second.y - second.x * first.y
    };
    destination.x = result.x;
    destination.y = result.y;
    destination.z = result.z;
    destination.w = 0.0f;
}

// Keep the native search over consecutive vertex triples, its default upward
// plane for a fully degenerate input, and the final signed plane distance.
void CalcPlaneEquation(unsigned int numVerts, const UMath::Vector4* verts,
                       UMath::Vector4* plane)
{
    UMath::Vector4 dv[2];
    dv[0].w = 0.0f;
    dv[1].w = 0.0f;
    for (;;)
    {
        dv[0].x = verts[0].x - verts[1].x;
        dv[0].y = verts[0].y - verts[1].y;
        dv[0].z = verts[0].z - verts[1].z;
        dv[1].x = verts[2].x - verts[0].x;
        dv[1].y = verts[2].y - verts[0].y;
        dv[1].z = verts[2].z - verts[0].z;
        CalculatePlaneNormal(dv[0], dv[1], *plane);
        const float magnitudeSquared =
            ((plane->x) * plane->x +
             (plane->y) * plane->y) +
            (plane->z) * plane->z;
        if (magnitudeSquared > 0.0f)
        {
            PcNormalizeUMathVector4(*plane, *plane);
            break;
        }
        if (numVerts <= 3u)
        {
            plane->x = 0.0f;
            plane->y = 1.0f;
            plane->z = 0.0f;
            break;
        }
        ++verts;
        --numVerts;
    }
    plane->w = static_cast<float>(
        ((verts->z) * plane->z +
         (verts->y) * plane->y) +
        (verts->x) * plane->x);
}

bool TriIntersect(const UMath::Vector4& pt, const UMath::Vector4& p0,
                  const UMath::Vector4& p1, const UMath::Vector4& p2,
                  UMath::Vector4& result, float& dist)
{
    if (!PcPointInsideTriangleXZ(reinterpret_cast<const UMath::Vector3&>(pt),
                                 reinterpret_cast<const UMath::Vector3&>(p0),
                                 reinterpret_cast<const UMath::Vector3&>(p1),
                                 reinterpret_cast<const UMath::Vector3&>(p2)))
        return false;
    UMath::Vector3 dv0, dv1, n;
    dv0.x = p0.x - p1.x;
    dv0.y = p0.y - p1.y;
    dv0.z = p0.z - p1.z;
    dv1.x = p2.x - p1.x;
    dv1.y = p2.y - p1.y;
    dv1.z = p2.z - p1.z;
    PcNormalizedCrossUMathVector3(dv0, dv1, n);
    const float planeDistance = -(
        ((n.z) * p0.z +
         (n.y) * p0.y) +
        (n.x) * p0.x);
    result.x = pt.x;
    result.y = static_cast<float>(-(
        ((n.z) * pt.z +
         (n.x) * pt.x) + planeDistance) / n.y);
    result.z = pt.z;
    const float difference = (result.y) - pt.y;
    dist = static_cast<float>(difference);
    return difference > 0.0f;
}

bool QuadIntersect(const UMath::Vector4& pt, const UMath::Vector4& p0,
                   const UMath::Vector4& p1, const UMath::Vector4& p2,
                   const UMath::Vector4& p3, UMath::Vector4& result, float& dist)
{
    if (!PcPointInsideQuadXZ(reinterpret_cast<const UMath::Vector3&>(pt),
                             reinterpret_cast<const UMath::Vector3&>(p0),
                             reinterpret_cast<const UMath::Vector3&>(p1),
                             reinterpret_cast<const UMath::Vector3&>(p2),
                             reinterpret_cast<const UMath::Vector3&>(p3)))
        return false;
    UMath::Vector3 v1, v2, n;
    // The native subtractions and their single-precision stores are retained;
    // algebraically cancelling p1 would change the observed computation.
    v1.x = static_cast<float>(((p1.x) - p0.x) - p2.x);
    const float firstY = ((p1.y) - p0.y) - p2.y;
    v1.z = p1.z - p0.z;
    const float firstZ = ((v1.z) - p2.z) - p3.z;
    v1.x = static_cast<float>((v1.x) - p3.x);
    v1.y = static_cast<float>(firstY - p3.y);
    v2.x = static_cast<float>(((p3.x) - p0.x) + p2.x);
    v2.y = static_cast<float>(((p3.y) - p0.y) + p2.y);
    v2.z = p3.z - p0.z;
    v2.z = static_cast<float>((v2.z) + p2.z);
    v1.x = static_cast<float>((v1.x) - p1.x);
    v1.y = static_cast<float>((v1.y) - p1.y);
    v1.z = static_cast<float>(firstZ - p1.z);
    PcNormalizedCrossUMathVector3(v1, v2, n);
    const float planeDistance = -(
        ((n.x) * p0.x +
         (n.z) * p0.z) +
        (n.y) * p0.y);
    result.x = pt.x;
    result.y = static_cast<float>(-(
        ((n.x) * pt.x +
         (n.z) * pt.z) + planeDistance) / n.y);
    result.z = pt.z;
    const float difference = (pt.y) - result.y;
    dist = static_cast<float>(difference);
    return difference >= 0.0f;
}

bool PolyIntersect(unsigned int numVert, const int* vertInd,
                   const UMath::Vector4* verts, UMath::Vector4& ioPt, float& dist)
{
    if (!PtInPoly(ioPt, numVert, vertInd, verts))
        return false;
    UMath::Vector3 dv0, dv1, n;
    const UMath::Vector4& first = verts[vertInd[0]];
    const UMath::Vector4& second = verts[vertInd[1]];
    const UMath::Vector4& third = verts[vertInd[2]];
    dv0.x = first.x - second.x;
    dv0.y = first.y - second.y;
    dv0.z = first.z - second.z;
    dv1.x = second.x - third.x;
    dv1.y = second.y - third.y;
    dv1.z = second.z - third.z;
    PcNormalizedCrossUMathVector3(dv0, dv1, n);
    const float planeDistance = -(
        ((n.z) * first.z +
         (n.y) * first.y) +
        (n.x) * first.x);
    const float yIntersect =
        ((planeDistance + (n.z) * ioPt.z) +
         (n.x) * ioPt.x) * (-1.0f / n.y);
    dist = static_cast<float>((ioPt.y) - yIntersect);
    ioPt.y = static_cast<float>(yIntersect);
    return dist >= 0.0f;
}

void CalcPlaneNormal(UMath::Vector4* verts, UMath::Vector4* normal)
{
    UMath::Vector4 dv[2];
    dv[0].x = verts[0].x - verts[1].x;
    dv[0].y = verts[0].y - verts[1].y;
    dv[0].z = verts[0].z - verts[1].z;
    dv[0].w = 0.0f;
    dv[1].x = verts[2].x - verts[0].x;
    dv[1].y = verts[2].y - verts[0].y;
    dv[1].z = verts[2].z - verts[0].z;
    dv[1].w = 0.0f;
    PcNormalizedCrossUMathVector3(reinterpret_cast<const UMath::Vector3&>(dv[0]),
                                 reinterpret_cast<const UMath::Vector3&>(dv[1]),
                                 reinterpret_cast<UMath::Vector3&>(*normal));
    normal->w = 0.0f;
}

float NormalizeUMathVector4InPlace(UMath::Vector4& vector)
{
    const float w = vector.w;
    const float z = vector.z;
    const float y = vector.y;
    const float x = vector.x;
    union { float value; unsigned int bits; } volatile squaredLength;
    squaredLength.value = static_cast<float>(((x * x + y * y) + z * z) + w * w);
    const unsigned int bits = squaredLength.bits;
    float rounded;
    std::memcpy(&rounded, &bits, sizeof(rounded));
    const float length = rsqrt(rounded);
    if (length != 0.0f)
    {
        const float scale = 1.0f / length;
        vector.x = static_cast<float>(scale * vector.x);
        vector.y = static_cast<float>(scale * vector.y);
        vector.z = static_cast<float>(scale * vector.z);
        vector.w = static_cast<float>(scale * vector.w);
    }
    return static_cast<float>(length);
}
