#include "UMath.h"
#include <math.h>
#include <string.h>

// Original C-linkage names are emitted without C++ mangling in PS2 debug.
extern "C" {

// PC 005C5E40..005C5E65.
float v4dotprod(const UMath::Vector4* v1, const UMath::Vector4* v2)
{
    return ((v1->z * v2->z + v1->y * v2->y) + v1->x * v2->x) / (v1->w * v2->w);
}

// PC 005C5E70..005C5E80; inverse-turn constant from PC 008A2F98.
float rasin(float a) { return asinf(a) * 0.15915493667125702f; }

// PC 005C5E80..005C5E87.
#if defined(_MSC_VER) && defined(_M_IX86)
// Keep the square-root result in the x87 return register until its caller
// consumes it. Modern sqrtf otherwise inserts a single-precision spill.
#pragma intrinsic(sqrt)
#if _MSC_VER >= 1400
#pragma float_control(precise, off, push)
#endif
float rsqrt(float x) { return static_cast<float>(sqrt(static_cast<double>(x))); }
#if _MSC_VER >= 1400
#pragma float_control(pop)
#endif
#else
float rsqrt(float x) { return sqrtf(x); }
#endif

// PC 005C5E90..005C5EB5.
float v3length(const UMath::Vector3* v)
{
    const float z = v->z;
    const float y = v->y;
    const float x = v->x;
    return sqrtf((x * x + y * y) + z * z);
}

// PC 005C5EC0..005C5EDF; radians-per-turn from PC 008A2F94.
void rsincos(const float* ang, float* s, float* c)
{
    const float radians = (*ang) * 6.2831854820251465f;
    *s = static_cast<float>(sinl(radians));
    *c = static_cast<float>(cosl(radians));
}

// PC 005C6340..005C639C. The original loop repeatedly uses the same p/output.
void m3xform(int num, const UMath::Vector3* p, const UMath::Matrix3* mat, UMath::Vector3* xformed)
{
    do
    {
        --num;
        xformed->x = (p->x * mat->v0.x + mat->v1.x * p->y) + mat->v2.x * p->z;
        xformed->y = (static_cast<const volatile float&>(mat->v1.y) * p->y + p->x * static_cast<double>(mat->v0.y)) + static_cast<const volatile float&>(p->z) * mat->v2.y;
        xformed->z = (static_cast<double>(mat->v1.z) * p->y + mat->v0.z * p->x) + mat->v2.z * p->z;
    } while (num);
}

// PC 005C63A0..005C6420. The input vector stays fixed; output advances by vertexsize.
void m3xformxlatev(int num, const UMath::Vector3* p, const UMath::Matrix3* mat,
                   const UMath::Vector3* t, UMath::Vector3* result, int vertexsize)
{
    const volatile UMath::Matrix3& matrix = *mat;
    do
    {
        result->x = ((matrix.v2.x * p->z + p->x * mat->v0.x) + matrix.v1.x * p->y) + t->x;
        result->y = ((matrix.v2.y * p->z + p->x * mat->v0.y) + matrix.v1.y * p->y) + t->y;
        result->z = ((matrix.v2.z * p->z + p->x * mat->v0.z) + matrix.v1.z * p->y) + t->z;
        if (vertexsize == sizeof(*result))
            ++result;
        else
            result = reinterpret_cast<UMath::Vector3*>(reinterpret_cast<char*>(result) + vertexsize);
    } while (--num);
}

// PC 005C6420..005C645D. All products precede output writes, including aliases.
void v3crossprod(const UMath::Vector3* p1, const UMath::Vector3* p2, UMath::Vector3* result)
{
    float y = p2->x * p1->z - p2->z * p1->x;
    float z = p1->x * p2->y - p1->y * p2->x;
    float x = p2->z * p1->y - p2->y * p1->z;
    result->x = x;
    result->y = y;
    result->z = z;
}

// PC 005C6460..005C647D.
float v3dotprod(const UMath::Vector3* v1, const UMath::Vector3* v2)
{
    return (v1->z * v2->z + v1->y * v2->y) + v1->x * v2->x;
}

// PC 005C6480..005C64C3.
void m3setyrot(UMath::Matrix3* mat, float ybangle)
{
    const float angle = (ybangle) * 6.2831854820251465f;
    mat->v0.y = 0.0f; mat->v1.x = 0.0f;
    const volatile float storedAngle = angle;
    mat->v1.y = 1.0f;
    const float s = sinl(angle);
    mat->v1.z = 0.0f; mat->v2.y = 0.0f;
    const float c = cosl((storedAngle));
    mat->v0.x = c;
    mat->v0.z = static_cast<float>(-s);
    mat->v2.x = static_cast<float>(s);
    mat->v2.z = static_cast<float>(c);
}

// PC 005C64D0..005C6515.
void m3setzrot(UMath::Matrix3* mat, float zbangle)
{
    const float angle = (zbangle) * 6.2831854820251465f;
    mat->v2.z = 1.0f;
    const float s = static_cast<float>(sinl(angle));
    const float c = cosl(angle);
    mat->v0.y = s; mat->v0.z = 0.0f; mat->v1.z = 0.0f;
    mat->v2.x = 0.0f; mat->v2.y = 0.0f;
    mat->v0.x = static_cast<float>(c); mat->v1.x = -s;
    mat->v1.y = static_cast<float>(c);
}

// PC 005C6520..005C6563.
void m3setxrot(UMath::Matrix3* mat, float xbangle)
{
    const float angle = (xbangle) * 6.2831854820251465f;
    static_cast<volatile float&>(mat->v0.x) = 1.0f; static_cast<volatile float&>(mat->v0.y) = 0.0f; mat->v0.z = 0.0f;
    const float s = static_cast<float>(sinl(angle));
    mat->v1.x = 0.0f;
    memcpy(&mat->v1.z, &s, sizeof(s));
    mat->v2.x = 0.0f;
    const float c = cosl(angle);
    mat->v1.y = static_cast<float>(c);
    mat->v2.y = -s;
    mat->v2.z = static_cast<float>(c);
}

// PC 005C67F0..005C6853.
void v3unit(const UMath::Vector3* v, UMath::Vector3* result)
{
    const float z = v->z;
    const float y = v->y;
    const float x = v->x;
    const float length = sqrtl((x * x + y * y) + z * z);
    if (length > 0.0f)
    {
        const float scale = 1.0f / length;
        result->x = static_cast<float>(scale * v->x);
        result->y = static_cast<float>(scale * v->y);
        result->z = static_cast<float>(scale * v->z);
    }
    else
    {
        result->x = v->x; result->y = v->y; result->z = v->z;
    }
}

// PC 005C6860..005C6899.
void v3sub(int num, const UMath::Vector3* src, const UMath::Vector3* vtosub, UMath::Vector3* results)
{
    if (num > 0)
    {
        do
        {
            results[0].x = src[0].x - vtosub->x;
            results[0].y = src[0].y - vtosub->y;
            results[0].z = src[0].z - vtosub->z;
            ++src;
            ++results;
        } while (--num);
    }
}

// PC 005C68A0..005C68D8.
void v3dot(int num, const UMath::Vector3* src, const UMath::Vector3* vtodot, float* results)
{
    if (num > 0)
    {
        do
        {
            results[0] = (src[0].y * vtodot->y + src[0].z * vtodot->z) + src[0].x * vtodot->x;
            ++results;
            ++src;
        } while (--num);
    }
}

// PC 005C69A0..005C69D1.
float v3distance(const UMath::Vector3* p1, const UMath::Vector3* p2)
{
    float x = p2->x - p1->x, y = p2->y - p1->y, z = p2->z - p1->z;
    return sqrtf((z * z + y * y) + x * x);
}

// PC 005C6AA0..005C6AD9.
void v3add(int num, const UMath::Vector3* src, const UMath::Vector3* vtoadd, UMath::Vector3* results)
{
    if (num > 0)
    {
        do
        {
            results[0].x = src[0].x + vtoadd->x;
            results[0].y = src[0].y + vtoadd->y;
            results[0].z = src[0].z + vtoadd->z;
            ++src;
            ++results;
        } while (--num);
    }
}

// PC 005C6D50..005C6D8D. Diagonal writes precede the three cached off-diagonal swaps.
void m3transpose(const UMath::Matrix3* mat, UMath::Matrix3* result)
{
    result->v0.x = mat->v0.x;
    result->v1.y = mat->v1.y;
    result->v2.z = mat->v2.z;
    { float y = mat->v0.y; result->v0.y = mat->v1.x; result->v1.x = y; }
    { float y = mat->v0.z; result->v0.z = mat->v2.x; result->v2.x = y; }
    { float y = mat->v1.z; result->v1.z = mat->v2.y; result->v2.y = y; }
}

// PC 005C7210..005C7248.
void v3scale(int num, const UMath::Vector3* src, float scaleby, UMath::Vector3* results)
{
    if (num > 0)
    {
        do
        {
            results[0].x = scaleby * src[0].x;
            results[0].y = scaleby * src[0].y;
            results[0].z = scaleby * src[0].z;
            ++src;
            ++results;
        } while (--num);
    }
}

// PC 005C7250..005C727B, original ftol2 result low dword.
int v2angledirection(const UMath::Vector2* vertex, const UMath::Vector2* p1, const UMath::Vector2* p2)
{
    return static_cast<int>(static_cast<long long>(
        (p2->y - vertex->y) * (p1->x - vertex->x) -
        (p1->y - vertex->y) * (p2->x - vertex->x)));
}

// PC 005C7280..005C72C6.
void v4unit(const UMath::Vector4* v, UMath::Vector4* result)
{
    const float z = v->z;
    const float y = v->y;
    const float x = v->x;
    float length = sqrtf((x * x + y * y) + z * z);
    float scale = v->w / length;
    result->x = scale * v->x; result->y = scale * v->y; result->z = scale * v->z;
    result->w = v->w;
}

// PC 005C72D0..005C736A; original local names wratio and lastw.
void v4add(int num, const UMath::Vector4* src, const UMath::Vector4* vtoadd, UMath::Vector4* results)
{
    float wratio = 0.0f;
    float lastw = src->w - 1.0f;
    if (num > 0)
    {
        do
        {
            if (vtoadd->w != src->w)
            {
                if (src->w != lastw) { wratio = src->w / vtoadd->w; lastw = src->w; }
                results->x = wratio * vtoadd->x + src->x;
                results->y = wratio * vtoadd->y + src->y;
                results->z = wratio * vtoadd->z + src->z;
            }
            else
            {
                results->x = src->x + vtoadd->x;
                results->y = src->y + vtoadd->y;
                results->z = src->z + vtoadd->z;
            }
            results->w = src->w;
            ++src;
            ++results;
        } while (--num);
    }
}

// PC 005C7370..005C73B0.
void v4scale(int num, const UMath::Vector4* src, float scaleby, UMath::Vector4* results)
{
    if (num > 0)
    {
        do
        {
            results->x = scaleby * src->x;
            results->y = scaleby * src->y;
            results->z = scaleby * src->z;
            results->w = src->w;
            ++src;
            ++results;
        } while (--num);
    }
}

// Names: PS2 01067198 / 010671A4; initial words from PC 008F5934..008F594C.
static unsigned int seedarray[6] = {0xF22D0E56u, 0x883126E9u, 0xC624DD2Fu, 0x0702C49Cu, 0x9E353F7Du, 0x6FDF3B64u};
static unsigned int seed;

// PC 005C73B0..005C7455.
unsigned int random()
{
    unsigned int ax = seedarray[4] + seedarray[5];
    unsigned int c = ax < seedarray[5] || ax < seedarray[4];
    c += seedarray[3];
    seedarray[4] = ax;
    ax += c;
    c = ax < seedarray[3];
    c += seedarray[2];
    seedarray[3] = ax;
    ax += c;
    c = ax < seedarray[2];
    c += seedarray[1];
    seedarray[2] = ax;
    ax += c;
    c = ax < seedarray[1];
    seedarray[1] = ax;
    ax += c + seedarray[0];
    ++seedarray[5];
    seedarray[0] = ax;
    if (!seedarray[5] && !++seedarray[4] && !++seedarray[3] && !++seedarray[2] && !++seedarray[1])
        seedarray[0] = ++ax;
    return ax;
}

// PC 005C7460..005C74A8.
void seedrandom(unsigned int SEED)
{
    unsigned int ax = SEED - 0x0DD2F1AAu;
    seedarray[0] = ax;
    ax -= 0x69FBE76Du; seedarray[1] = ax;
    ax += 0x3DF3B646u; seedarray[2] = ax;
    ax += 0x40DDE76Du; seedarray[3] = ax;
    ax -= 0x68CD851Fu; seedarray[4] = ax;
    ax += 0xD1A9FBE7u; seedarray[5] = ax;
    seed = SEED;
}

} // extern "C"

// A05 additional PC matrix bodies.
extern "C" {

// PC 005C5EE0..005C5FFD.
void MATRIX4_vect4mult(const UMath::Vector4* v, const UMath::Matrix4* m4, UMath::Vector4* result)
{
    const float first = ((m4->v1.x * v->y + m4->v2.x * v->z) + m4->v3.x * v->w) + v->x * m4->v0.x;
    if (static_cast<const void*>(v) == static_cast<const void*>(result))
    {
        UMath::Vector4 product;
        product.x = first;
        product.y = ((m4->v0.y * v->x + m4->v2.y * v->z) + m4->v1.y * v->y) + m4->v3.y * v->w;
        product.z = ((m4->v0.z * v->x + m4->v2.z * v->z) + m4->v1.z * v->y) + m4->v3.z * v->w;
        product.w = ((m4->v0.w * v->x + m4->v2.w * v->z) + m4->v1.w * v->y) + m4->v3.w * v->w;
        *result = product;
    }
    else
    {
        result->x = first;
        result->y = ((m4->v0.y * v->x + m4->v2.y * v->z) + m4->v1.y * v->y) + m4->v3.y * v->w;
        result->z = ((m4->v0.z * v->x + m4->v2.z * v->z) + m4->v1.z * v->y) + m4->v3.z * v->w;
        result->w = ((m4->v0.w * v->x + m4->v2.w * v->z) + m4->v1.w * v->y) + m4->v3.w * v->w;
    }
}

// PC 005C6000..005C60D1.
void MATRIX4_vect4mult3(const UMath::Vector4* v, const UMath::Matrix4* m4, UMath::Vector3* result)
{
    const float first = ((m4->v1.x * v->y + m4->v2.x * v->z) + m4->v3.x * v->w) + v->x * m4->v0.x;
    if (static_cast<const void*>(v) == static_cast<const void*>(result))
    {
        UMath::Vector3 product;
        product.x = first;
        product.y = ((m4->v0.y * v->x + m4->v2.y * v->z) + m4->v1.y * v->y) + m4->v3.y * v->w;
        product.z = ((m4->v0.z * v->x + m4->v2.z * v->z) + m4->v1.z * v->y) + m4->v3.z * v->w;
        *result = product;
    }
    else
    {
        result->x = first;
        result->y = ((m4->v0.y * v->x + m4->v2.y * v->z) + m4->v1.y * v->y) + m4->v3.y * v->w;
        result->z = ((m4->v0.z * v->x + m4->v2.z * v->z) + m4->v1.z * v->y) + m4->v3.z * v->w;
    }
}

// PC 005C69E0..005C6A98.
void MATRIX4_vect3mult3(const UMath::Vector3* v, const UMath::Matrix4* m4, UMath::Vector3* result)
{
    if (static_cast<const void*>(v) == static_cast<const void*>(result))
    {
        UMath::Vector3 product;
        product.x = ((m4->v2.x * v->z + static_cast<double>(m4->v1.x) * v->y) + v->x * m4->v0.x) + m4->v3.x;
        product.y = ((m4->v0.y * v->x + m4->v1.y * v->y) + m4->v2.y * v->z) + m4->v3.y;
        product.z = ((static_cast<double>(m4->v0.z) * v->x + m4->v1.z * v->y) + m4->v2.z * v->z) + m4->v3.z;
        *result = product;
    }
    else
    {
        result->x = ((m4->v2.x * v->z + static_cast<double>(m4->v1.x) * v->y) + v->x * m4->v0.x) + m4->v3.x;
        result->y = ((m4->v0.y * v->x + m4->v1.y * v->y) + m4->v2.y * v->z) + m4->v3.y;
        result->z = ((static_cast<double>(m4->v0.z) * v->x + m4->v1.z * v->y) + m4->v2.z * v->z) + m4->v3.z;
    }
}

// PC 005C6570..005C6612.
void m3multxrot(const UMath::Matrix3* mat, float angle, UMath::Matrix3* result)
{
    UMath::Matrix3 copy;
    const UMath::Matrix3* source = mat;
    if (source == result) { copy = *source; source = &copy; }
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    result->v0.x = source->v0.x;
    result->v0.y = source->v0.y;
    result->v0.z = source->v0.z;
    const float termX = s * source->v2.x;
    result->v1.x = static_cast<float>(termX + c * source->v1.x);
    const float termY = s * source->v2.y;
    result->v1.y = static_cast<float>(termY + c * source->v1.y);
    const float termZ = s * source->v2.z;
    result->v1.z = static_cast<float>(termZ + c * source->v1.z);
    result->v2.x = static_cast<float>(c * source->v2.x - s * source->v1.x);
    result->v2.y = static_cast<float>(c * source->v2.y - s * source->v1.y);
    result->v2.z = static_cast<float>(c * source->v2.z - s * source->v1.z);
}

// PC 005C6620..005C66C3.
void m3multyrot(const UMath::Matrix3* mat, float angle, UMath::Matrix3* result)
{
    UMath::Matrix3 copy;
    const UMath::Matrix3* source = mat;
    if (source == result) { copy = *source; source = &copy; }
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    result->v0.x = static_cast<float>(c * source->v0.x - s * source->v2.x);
    result->v0.y = static_cast<float>(c * source->v0.y - s * source->v2.y);
    result->v0.z = static_cast<float>(c * source->v0.z - s * source->v2.z);
    result->v1.x = source->v1.x;
    result->v1.y = source->v1.y;
    result->v1.z = source->v1.z;
    result->v2.x = static_cast<float>(s * source->v0.x + c * source->v2.x);
    const float termy = s * source->v0.y;
    result->v2.y = static_cast<float>(termy + c * source->v2.y);
    const float termz = s * source->v0.z;
    result->v2.z = static_cast<float>(termz + c * source->v2.z);
}

// PC 005C66D0..005C6771.
void m3multzrot(const UMath::Matrix3* mat, float angle, UMath::Matrix3* result)
{
    UMath::Matrix3 copy;
    const UMath::Matrix3* source = mat;
    if (source == result) { copy = *source; source = &copy; }
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    const float termX = c * source->v0.x;
    result->v0.x = static_cast<float>(termX + s * source->v1.x);
    const float termY = s * source->v1.y;
    result->v0.y = static_cast<float>(termY + c * source->v0.y);
    const float termZ = s * source->v1.z;
    result->v0.z = static_cast<float>(termZ + c * source->v0.z);
    result->v1.x = static_cast<float>(c * source->v1.x - s * source->v0.x);
    result->v1.y = static_cast<float>(c * source->v1.y - s * source->v0.y);
    result->v1.z = static_cast<float>(c * source->v1.z - s * source->v0.z);
    result->v2.x = source->v2.x;
    result->v2.y = source->v2.y;
    result->v2.z = source->v2.z;
}

// PC 005C6780..005C67EE. The first x-rotation is inlined in the PC body.
void xyzrottom3(float rx, float ry, float rz, UMath::Matrix3* result)
{
    const float angle = (rx) * 6.2831854820251465f;
    result->v0.y = 0.0f; result->v0.z = 0.0f;
    result->v1.x = 0.0f; result->v2.x = 0.0f; result->v0.x = 1.0f;
    const float s = static_cast<float>(sinl(angle));
    const float c = cosl(angle);
    result->v1.z = s; result->v1.y = static_cast<float>(c);
    result->v2.y = -s; result->v2.z = static_cast<float>(c);
    UMath::Matrix3 temporary;
    m3multyrot(result, ry, &temporary);
    m3multzrot(&temporary, rz, result);
}

// PC 005C68E0..005C699B.
void MATRIX4_multxlate(const UMath::Matrix4* m4, const UMath::Vector4* xlate, UMath::Matrix4* resultm)
{
    const volatile UMath::Vector4& translation = *xlate;
    const volatile UMath::Matrix4& matrix = *m4;
    resultm->v0.x = matrix.v0.w * xlate->x + m4->v0.x;
    resultm->v0.y = matrix.v0.w * xlate->y + m4->v0.y;
    resultm->v0.z = matrix.v0.w * xlate->z + m4->v0.z;
    resultm->v0.w = matrix.v0.w * xlate->w;
    resultm->v1.x = translation.x * m4->v1.w + m4->v1.x;
    resultm->v1.y = translation.y * m4->v1.w + m4->v1.y;
    resultm->v1.z = matrix.v1.w * xlate->z + m4->v1.z;
    resultm->v1.w = translation.w * m4->v1.w;
    resultm->v2.x = matrix.v2.w * xlate->x + m4->v2.x;
    resultm->v2.y = matrix.v2.w * xlate->y + m4->v2.y;
    resultm->v2.z = matrix.v2.w * xlate->z + m4->v2.z;
    resultm->v2.w = matrix.v2.w * xlate->w;
    resultm->v3.x = translation.x * m4->v3.w + m4->v3.x;
    resultm->v3.y = translation.y * m4->v3.w + m4->v3.y;
    resultm->v3.z = matrix.v3.w * xlate->z + m4->v3.z;
    resultm->v3.w = translation.w * m4->v3.w;
}

// PC 005C6AE0..005C6BA5; one source component is cached per row for aliasing.
void MATRIX4_multxrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm)
{
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    { float y = m4->v0.y;
      resultm->v0.x = m4->v0.x;
      resultm->v0.y = static_cast<float>(y * c - s * m4->v0.z);
      resultm->v0.z = static_cast<float>(c * m4->v0.z + y * s);
      resultm->v0.w = m4->v0.w; }
    { float y = m4->v1.y;
      resultm->v1.x = m4->v1.x;
      resultm->v1.y = static_cast<float>(y * c - s * m4->v1.z);
      resultm->v1.z = static_cast<float>(c * m4->v1.z + y * s);
      resultm->v1.w = m4->v1.w; }
    { float y = m4->v2.y;
      resultm->v2.x = m4->v2.x;
      resultm->v2.y = static_cast<float>(y * c - s * m4->v2.z);
      const float rotatedY = y * s;
      resultm->v2.z = static_cast<float>(rotatedY + c * m4->v2.z);
      resultm->v2.w = m4->v2.w; }
    { float y = m4->v3.y;
      resultm->v3.x = m4->v3.x;
      resultm->v3.y = static_cast<float>(y * c - s * m4->v3.z);
      resultm->v3.z = static_cast<float>(c * m4->v3.z + y * s);
      resultm->v3.w = m4->v3.w; }
}

// PC 005C6BB0..005C6C77; one source component is cached per row for aliasing.
void MATRIX4_multyrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm)
{
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    { float x = m4->v0.x;
      resultm->v0.x = static_cast<float>(s * m4->v0.z + x * c);
      resultm->v0.y = m4->v0.y;
      resultm->v0.z = static_cast<float>(c * m4->v0.z - x * s);
      resultm->v0.w = m4->v0.w; }
    { float x = m4->v1.x;
      resultm->v1.x = static_cast<float>(s * m4->v1.z + x * c);
      resultm->v1.y = m4->v1.y;
      resultm->v1.z = static_cast<float>(c * m4->v1.z - x * s);
      resultm->v1.w = m4->v1.w; }
    { float x = m4->v2.x;
      resultm->v2.x = static_cast<float>(s * m4->v2.z + x * c);
      resultm->v2.y = m4->v2.y;
      resultm->v2.z = static_cast<float>(c * m4->v2.z - x * s);
      resultm->v2.w = m4->v2.w; }
    { float x = m4->v3.x;
      const float rotatedX = x * c;
      resultm->v3.x = static_cast<float>(rotatedX + s * m4->v3.z);
      resultm->v3.y = m4->v3.y;
      resultm->v3.z = static_cast<float>(c * m4->v3.z - x * s);
      resultm->v3.w = m4->v3.w; }
}

// PC 005C6C80..005C6D45; one source component is cached per row for aliasing.
void MATRIX4_multzrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm)
{
    const float radians = (angle) * 6.2831854820251465f;
    const float s = sinl(radians), c = cosl(radians);
    { float x = m4->v0.x;
      resultm->v0.x = static_cast<float>(x * c - s * m4->v0.y);
      resultm->v0.y = static_cast<float>(c * m4->v0.y + x * s);
      resultm->v0.z = m4->v0.z;
      resultm->v0.w = m4->v0.w; }
    { float x = m4->v1.x;
      resultm->v1.x = static_cast<float>(x * c - s * m4->v1.y);
      const float rotatedX = c * m4->v1.y;
      resultm->v1.y = static_cast<float>(rotatedX + x * s);
      resultm->v1.z = m4->v1.z;
      resultm->v1.w = m4->v1.w; }
    { float x = m4->v2.x;
      resultm->v2.x = static_cast<float>(x * c - s * m4->v2.y);
      resultm->v2.y = static_cast<float>(c * m4->v2.y + x * s);
      resultm->v2.z = m4->v2.z;
      resultm->v2.w = m4->v2.w; }
    { float x = m4->v3.x;
      resultm->v3.x = static_cast<float>(x * c - s * m4->v3.y);
      const float rotatedX = x * s;
      resultm->v3.y = static_cast<float>(rotatedX + c * m4->v3.y);
      resultm->v3.z = m4->v3.z;
      resultm->v3.w = m4->v3.w; }
}

// PC 005C6D90..005C6EB5. One temporary backs either/both aliased inputs.
void m3mult(const UMath::Matrix3* m1, const UMath::Matrix3* m2, UMath::Matrix3* m1m2)
{
    UMath::Matrix3 copy;
    const UMath::Matrix3* first = m1;
    if (m1 == m1m2)
    {
        copy = *m1;
        m1 = &copy;
    }
    if (m2 == m1m2)
    {
        if (first != m2) copy = *m2;
        m2 = &copy;
    }
    m1m2->v0.x = (((m2->v0.x * m1->v0.x) + (m1->v0.y * m2->v1.x)) + (m1->v0.z * m2->v2.x));
    m1m2->v0.y = (((m2->v2.y * m1->v0.z) + (m1->v0.x * m2->v0.y)) + (m2->v1.y * m1->v0.y));
    m1m2->v0.z = (((m2->v2.z * m1->v0.z) + (m1->v0.x * m2->v0.z)) + (m2->v1.z * m1->v0.y));
    m1m2->v1.x = (((m1->v1.y * m2->v1.x) + (m2->v0.x * m1->v1.x)) + (m1->v1.z * m2->v2.x));
    m1m2->v1.y = (((m2->v2.y * m1->v1.z) + (m2->v1.y * m1->v1.y)) + (m2->v0.y * m1->v1.x));
    m1m2->v1.z = (((m2->v2.z * m1->v1.z) + (m2->v1.z * m1->v1.y)) + (m2->v0.z * m1->v1.x));
    m1m2->v2.x = (((m2->v2.x * m1->v2.z) + (m2->v0.x * m1->v2.x)) + (m1->v2.y * m2->v1.x));
    m1m2->v2.y = (((m1->v2.x * m2->v0.y) + (m2->v2.y * m1->v2.z)) + (m2->v1.y * m1->v2.y));
    m1m2->v2.z = (((m1->v2.x * m2->v0.z) + (m2->v2.z * m1->v2.z)) + (m2->v1.z * m1->v2.y));
}

// PC 005C6EC0..005C70FD. A temporary output is used when either input aliases it.
void MATRIX4_mult(const UMath::Matrix4* m1m, const UMath::Matrix4* m2m, UMath::Matrix4* resultm)
{
    UMath::Matrix4 temporary;
    UMath::Matrix4* result = (resultm == m1m || resultm == m2m) ? &temporary : resultm;
    const volatile UMath::Matrix4& firstMatrix = *m1m;
    const volatile UMath::Matrix4& secondMatrix = *m2m;
    result->v0.x = ((static_cast<double>(firstMatrix.v0.x) * m2m->v0.x + firstMatrix.v0.w * m2m->v3.x) + firstMatrix.v0.z * m2m->v2.x) + secondMatrix.v1.x * m1m->v0.y;
    result->v0.y = ((static_cast<double>(firstMatrix.v0.x) * m2m->v0.y + firstMatrix.v0.w * m2m->v3.y) + firstMatrix.v0.y * m2m->v1.y) + secondMatrix.v2.y * m1m->v0.z;
    result->v0.z = ((static_cast<double>(firstMatrix.v0.z) * m2m->v2.z + firstMatrix.v0.x * m2m->v0.z) + secondMatrix.v3.z * m1m->v0.w) + secondMatrix.v1.z * m1m->v0.y;
    result->v0.w = ((static_cast<double>(firstMatrix.v0.w) * m2m->v3.w + secondMatrix.v0.w * m1m->v0.x) + firstMatrix.v0.z * m2m->v2.w) + secondMatrix.v1.w * m1m->v0.y;
    result->v1.x = ((static_cast<double>(secondMatrix.v3.x) * m1m->v1.w + secondMatrix.v2.x * m1m->v1.z) + secondMatrix.v1.x * m1m->v1.y) + firstMatrix.v1.x * m2m->v0.x;
    result->v1.y = ((static_cast<double>(secondMatrix.v2.y) * m1m->v1.z + firstMatrix.v1.w * m2m->v3.y) + firstMatrix.v1.y * m2m->v1.y) + firstMatrix.v1.x * m2m->v0.y;
    result->v1.z = ((static_cast<double>(secondMatrix.v2.z) * m1m->v1.z + firstMatrix.v1.x * m2m->v0.z) + secondMatrix.v3.z * m1m->v1.w) + secondMatrix.v1.z * m1m->v1.y;
    result->v1.w = ((static_cast<double>(secondMatrix.v0.w) * m1m->v1.x + secondMatrix.v2.w * m1m->v1.z) + secondMatrix.v3.w * m1m->v1.w) + secondMatrix.v1.w * m1m->v1.y;
    result->v2.x = ((static_cast<double>(secondMatrix.v3.x) * m1m->v2.w + secondMatrix.v1.x * m1m->v2.y) + secondMatrix.v2.x * m1m->v2.z) + firstMatrix.v2.x * m2m->v0.x;
    result->v2.y = ((static_cast<double>(secondMatrix.v2.y) * m1m->v2.z + firstMatrix.v2.w * m2m->v3.y) + firstMatrix.v2.y * m2m->v1.y) + firstMatrix.v2.x * m2m->v0.y;
    result->v2.z = ((static_cast<double>(secondMatrix.v2.z) * m1m->v2.z + firstMatrix.v2.x * m2m->v0.z) + secondMatrix.v3.z * m1m->v2.w) + secondMatrix.v1.z * m1m->v2.y;
    result->v2.w = ((static_cast<double>(secondMatrix.v0.w) * m1m->v2.x + secondMatrix.v2.w * m1m->v2.z) + secondMatrix.v3.w * m1m->v2.w) + secondMatrix.v1.w * m1m->v2.y;
    result->v3.x = ((static_cast<double>(secondMatrix.v3.x) * m1m->v3.w + secondMatrix.v0.x * m1m->v3.x) + firstMatrix.v3.z * m2m->v2.x) + firstMatrix.v3.y * m2m->v1.x;
    result->v3.y = ((static_cast<double>(firstMatrix.v3.y) * m2m->v1.y + firstMatrix.v3.w * m2m->v3.y) + secondMatrix.v0.y * m1m->v3.x) + firstMatrix.v3.z * m2m->v2.y;
    result->v3.z = ((static_cast<double>(firstMatrix.v3.z) * m2m->v2.z + secondMatrix.v3.z * m1m->v3.w) + firstMatrix.v3.y * m2m->v1.z) + firstMatrix.v3.x * m2m->v0.z;
    result->v3.w = ((static_cast<double>(firstMatrix.v3.y) * m2m->v1.w + secondMatrix.v0.w * m1m->v3.x) + firstMatrix.v3.z * m2m->v2.w) + secondMatrix.v3.w * m1m->v3.w;
    if (result == &temporary) *resultm = temporary;
}
} // extern "C"

float VU0_Atan2(float opposite, float adjacent);
extern "C" {

// PC 005C60E0..005C626A. Output order and the three nonpositive-trace branches
// follow the original PC x87 comparisons.
void m3toquat(const UMath::Matrix3* mat, UMath::Quaternion* result)
{
    const volatile float& zz = mat->v2.z;
    float sum = zz + mat->v1.y;
    float trace = sum + mat->v0.x;
    if (trace > 0.0f)
    {
        float s = sqrtf(trace + 1.0f);
        result->w = 0.5f * s;
        s = 0.5f / s;
        result->x = (mat->v2.y - mat->v1.z) * s;
        result->y = (mat->v0.z - mat->v2.x) * s;
        result->z = (mat->v1.x - mat->v0.y) * s;
    }
    else
    {
        unsigned int i = mat->v1.y > mat->v0.x ? 4 : 0;
        if (mat->v2.z > mat->GetElements()[i])
        {
            float s = sqrtf((mat->v2.z - (mat->v1.y + mat->v0.x)) + 1.0f);
            result->z = 0.5f * s;
            if (s != 0.0f) s = 0.5f / s;
            result->w = (mat->v1.x - mat->v0.y) * s;
            result->x = (mat->v2.x + mat->v0.z) * s;
            result->y = (mat->v2.y + mat->v1.z) * s;
        }
        else if (i)
        {
            float s = sqrtf((mat->v1.y - (zz + mat->v0.x)) + 1.0f);
            result->y = 0.5f * s;
            if (s != 0.0f) s = 0.5f / s;
            result->w = (mat->v0.z - mat->v2.x) * s;
            result->z = (mat->v2.y + mat->v1.z) * s;
            result->x = (mat->v1.x + mat->v0.y) * s;
        }
        else
        {
            float s = sqrtf((mat->v0.x - sum) + 1.0f);
            result->x = 0.5f * s;
            if (s != 0.0f) s = 0.5f / s;
            result->w = (mat->v2.y - mat->v1.z) * s;
            result->y = (mat->v1.x + mat->v0.y) * s;
            result->z = (mat->v2.x + mat->v0.z) * s;
        }
    }
}

// PC 005C6270..005C6339. Original local names from PS2 declaration records.
void quattom3(const UMath::Quaternion* quat, UMath::Matrix3* result)
{
    float twoxsq = quat->x * quat->x; twoxsq += twoxsq;
    float twoysq = quat->y * quat->y; twoysq += twoysq;
    float twozsq = quat->z * quat->z; twozsq += twozsq;
    float txy = quat->y * quat->x; txy += txy;
    float txz = quat->z * quat->x; txz += txz;
    float txw = quat->w * quat->x; txw += txw;
    float tyz = quat->z * quat->y; tyz += tyz;
    float tyw = quat->w * quat->y; tyw += tyw;
    float tzw = quat->w * quat->z; tzw += tzw;
    result->v0.x = (1.0f - twoysq) - twozsq;
    result->v0.y = txy - tzw;
    result->v0.z = tyw + txz;
    result->v1.x = tzw + txy;
    result->v1.y = (1.0f - twoxsq) - twozsq;
    result->v1.z = tyz - txw;
    result->v2.x = txz - tyw;
    result->v2.y = tyz + txw;
    result->v2.z = (1.0f - twoxsq) - twoysq;
}

// PC 005CE6D0..005CE7F2.
void m3toxyzrot(const UMath::Matrix3* mat, float* rx, float* ry, float* rz)
{
    float sy = -mat->v2.x;
    float cy = sqrtf(1.0f - sy * sy);
    float sx, cx, sz, cz;
    if (cy == 0.0f)
    {
        cx = mat->v1.y; sx = -mat->v1.z; sz = 0.0f; cz = 1.0f;
    }
    else
    {
        float oocy = 1.0f / cy;
        sx = oocy * mat->v2.y; cx = oocy * mat->v2.z;
        sz = oocy * mat->v1.x; cz = oocy * mat->v0.x;
    }
    float angle = -VU0_Atan2(sx, cx);
    *rx = angle; if (angle < 0.0f) *rx = angle + 1.0f;
    angle = -VU0_Atan2(sy, cy);
    *ry = angle; if (angle < 0.0f) *ry = angle + 1.0f;
    angle = -VU0_Atan2(sz, cz);
    *rz = angle; if (angle < 0.0f) *rz = angle + 1.0f;
}

// PC 005CE800..005CE84E.
void v3unitcrossprod(const UMath::Vector3* p1, const UMath::Vector3* p2, UMath::Vector3* result)
{
    const double leftComponent = p2->z;
    const double rightComponent = p2->y;
    UMath::Vector3 cross;
    cross.x = p2->z * p1->y - p1->z * p2->y;
    cross.y = p1->z * p2->x - static_cast<double>(leftComponent) * p1->x;
    cross.z = static_cast<double>(rightComponent) * p1->x - p2->x * p1->y;
    v3unit(&cross, result);
}

// PC 005C7100..005C7205.
void MATRIX4_axisrotate(const UMath::Vector4* axis, float bangle, UMath::Matrix4* resultm)
{
    UMath::Vector3 u;
    v3unit(reinterpret_cast<const UMath::Vector3*>(axis), &u);
    const float angle = (bangle) * 6.2831854820251465f;
    resultm->v0.w = 0.0f;
    const float s = sinl(angle);
    resultm->v1.w = 0.0f; resultm->v2.w = 0.0f;
    resultm->v3.x = 0.0f; resultm->v3.y = 0.0f; resultm->v3.z = 0.0f; resultm->v3.w = 1.0f;
    const float c = static_cast<float>(cosl(angle));
    const float t = static_cast<float>(1.0f - c);
    const float tx = static_cast<float>((u.x) * t);
    const float ty = static_cast<float>((u.y) * t);
    const float sx = static_cast<float>((u.x) * s);
    const float sy = static_cast<float>((u.y) * s);
    const float sz = s * u.z;
    resultm->v0.x = static_cast<float>((u.x) * tx + c);
    const float xy = (u.y) * tx;
    resultm->v0.y = static_cast<float>(xy + sz);
    const float xz = (u.z) * tx;
    const float storedXZ = static_cast<float>(xz);
    resultm->v0.z = static_cast<float>(xz - sy);
    resultm->v1.x = static_cast<float>(xy - sz);
    resultm->v1.y = static_cast<float>((u.y) * ty + c);
    const float yz = (u.z) * ty;
    resultm->v1.z = static_cast<float>((sx) + yz);
    resultm->v2.x = static_cast<float>((storedXZ) + sy);
    resultm->v2.y = static_cast<float>(yz - sx);
    resultm->v2.z = static_cast<float>(((u.z) * t) * u.z + c);
}

// PC 005CE850..005CE912. Normalized temporary components are float fields.
float v4angle(const UMath::Vector4* v1, const UMath::Vector4* v2)
{
    UMath::Vector4 u1, u2;
    v4unit(v1, &u1);
    v4unit(v2, &u2);
    return acosf(((u1.y * u2.y + u1.z * u2.z) + u1.x * u2.x) / (u1.w * u2.w)) * 0.15915493667125702f;
}

} // extern "C"
