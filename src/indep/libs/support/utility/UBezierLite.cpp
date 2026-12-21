#include "USpline.h"

// Original global identity is independently preserved in USpline.cpp.
extern UMath::Matrix4 fBezierTanBasisMat;
extern UMath::Matrix4 fBezierBasisMat;

// Existing accepted definition, moved to its independently proved owner.
void UBezierLite::Evaluate(const UMath::Matrix4& fSplineMat, float t,
                          UMath::Vector4& position)
{
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.w = 1.0f;
    tvec.y = squared;
    tvec.x = squared*t;
    tvec.z = t;
    UMath::Matrix4 matrix;
    VU0_MATRIX4_mult(fBezierBasisMat, fSplineMat, matrix);
    PcTransformVector4ByMatrix4(tvec, matrix, position);
    position.w = 1.0f;
}

// Existing accepted definition; the native call now has its original identity.
float UBezierLite::EvaluateForY(const UMath::Matrix4& fSplineMat, float t)
{
    UMath::Vector4 position;
    Evaluate(fSplineMat, t, position);
    return position.y;
}

void UBezierLite::EvaluateTangent(const UMath::Matrix4& fSplineMat, float t,
                                UMath::Vector4& tangent)
{
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.w = 1.0f;
    tvec.y = squared;
    tvec.x = squared*t;
    tvec.z = t;
    UMath::Matrix4 matrix;
    VU0_MATRIX4_mult(fBezierTanBasisMat, fSplineMat, matrix);
    PcTransformVector4ByMatrix4(tvec, matrix, tangent);
    PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(tangent),
                           reinterpret_cast<UMath::Vector3&>(tangent));
    tangent.w = 1.0f;
}
