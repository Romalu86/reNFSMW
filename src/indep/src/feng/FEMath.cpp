#include "FEMath.h"

// PC 005B0040 | PS2 Identify__9FEMatrix4
void FEMatrix4::Identify()
{
    m11 = 1.0f; m12 = 0.0f; m13 = 0.0f; m14 = 0.0f;
    m21 = 0.0f; m22 = 1.0f; m23 = 0.0f; m24 = 0.0f;
    m31 = 0.0f; m32 = 0.0f; m33 = 1.0f; m34 = 0.0f;
    m41 = 0.0f; m42 = 0.0f; m43 = 0.0f; m44 = 1.0f;
}

// PC 005B0080 | PS2 FEMultMatrix__FP9FEVector3PC9FEMatrix4PC9FEVector3
void FEMultMatrix(FEVector3* output, const FEMatrix4* matrix, const FEVector3* input)
{
    float y = ((matrix->m32 * input->z + matrix->m12 * input->x) + matrix->m22 * input->y) + matrix->m42;
    float z = ((matrix->m33 * input->z + matrix->m13 * input->x) + matrix->m23 * input->y) + matrix->m43;
    float x = ((matrix->m31 * input->z + matrix->m21 * input->y) + matrix->m11 * input->x) + matrix->m41;
    output->x = x;
    output->y = y;
    output->z = z;
}

// PC 005AFF50 | PS2 GetMatrix__12FEQuaternionP9FEMatrix4
void FEQuaternion::GetMatrix(FEMatrix4* matrix)
{
    float x2 = x + x;
    float y2 = y + y;
    float z2 = z + z;
    float xx = x2 * x;
    float xy = y2 * x;
    float xz = z2 * x;
    float yy = y2 * y;
    float yz = z2 * y;
    float zz = z2 * z;
    float wx = x2 * w;
    float wy = y2 * w;
    float wz = z2 * w;
    matrix->m41 = 0.0f;
    matrix->m42 = 0.0f;
    matrix->m43 = 0.0f;
    matrix->m14 = 0.0f;
    matrix->m24 = 0.0f;
    matrix->m34 = 0.0f;
    matrix->m11 = 1.0f - (zz + yy);
    matrix->m44 = 1.0f;
    matrix->m21 = xy - wz;
    matrix->m31 = wy + xz;
    matrix->m12 = wz + xy;
    matrix->m22 = 1.0f - (zz + xx);
    matrix->m32 = yz - wx;
    matrix->m13 = xz - wy;
    matrix->m23 = wx + yz;
    matrix->m33 = 1.0f - (yy + xx);
}

// PC 005B6A30 | PS2 FEMultMatrix__FP9FEMatrix4PC9FEMatrix4T1
void FEMultMatrix(FEMatrix4* output, const FEMatrix4* a, const FEMatrix4* b)
{
    FEMatrix4 result;
    result.m11 = ((((a->m11 * b->m11) + (b->m14 * a->m41)) + (b->m13 * a->m31)) + (b->m12 * a->m21));
    result.m12 = ((((a->m42 * b->m14) + (a->m12 * b->m11)) + (b->m12 * a->m22)) + (a->m32 * b->m13));
    result.m13 = ((((a->m33 * b->m13) + (a->m23 * b->m12)) + (a->m13 * b->m11)) + (b->m14 * a->m43));
    result.m14 = ((((a->m24 * b->m12) + (a->m44 * b->m14)) + (b->m13 * a->m34)) + (b->m11 * a->m14));
    result.m21 = ((((b->m23 * a->m31) + (a->m21 * b->m22)) + (b->m24 * a->m41)) + (b->m21 * a->m11));
    result.m22 = ((((b->m23 * a->m32) + (b->m21 * a->m12)) + (b->m22 * a->m22)) + (b->m24 * a->m42));
    result.m23 = ((((b->m24 * a->m43) + (b->m23 * a->m33)) + (a->m23 * b->m22)) + (b->m21 * a->m13));
    result.m24 = ((((a->m44 * b->m24) + (b->m23 * a->m34)) + (b->m21 * a->m14)) + (a->m24 * b->m22));
    result.m31 = ((((b->m33 * a->m31) + (b->m32 * a->m21)) + (b->m34 * a->m41)) + (b->m31 * a->m11));
    result.m32 = ((((b->m33 * a->m32) + (b->m31 * a->m12)) + (b->m32 * a->m22)) + (b->m34 * a->m42));
    result.m33 = ((((b->m34 * a->m43) + (b->m33 * a->m33)) + (a->m23 * b->m32)) + (b->m31 * a->m13));
    result.m34 = ((((a->m44 * b->m34) + (b->m33 * a->m34)) + (b->m31 * a->m14)) + (a->m24 * b->m32));
    result.m41 = ((((b->m43 * a->m31) + (b->m42 * a->m21)) + (b->m44 * a->m41)) + (b->m41 * a->m11));
    result.m42 = ((((b->m43 * a->m32) + (b->m41 * a->m12)) + (b->m42 * a->m22)) + (b->m44 * a->m42));
    result.m43 = ((((b->m44 * a->m43) + (b->m43 * a->m33)) + (a->m23 * b->m42)) + (b->m41 * a->m13));
    result.m44 = ((((a->m44 * b->m44) + (b->m43 * a->m34)) + (b->m41 * a->m14)) + (a->m24 * b->m42));
    *output = result;
}
