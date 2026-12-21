#pragma section(".rdata", read)
#line 1
#include <cmath>
#include "USpline.h"

// Original variable identities: FDR15 010AB010..010AB04C. Initial values
// are the native image data used by the complete evaluation call family.
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fBezierBasisMat = {
    {-1.0f, 3.0f, -3.0f, 1.0f},
    {3.0f, -6.0f, 3.0f, 0.0f},
    {-3.0f, 3.0f, 0.0f, 0.0f},
    {1.0f, 0.0f, 0.0f, 0.0f}
};
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fCatRomBasisMat = {
    {-1.0f, 3.0f, -3.0f, 1.0f},
    {2.0f, -5.0f, 4.0f, -1.0f},
    {-1.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 2.0f, 0.0f, 0.0f}
};
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fBezierTanBasisMat = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    {-3.0f, 9.0f, -9.0f, 3.0f},
    {6.0f, -12.0f, 6.0f, 0.0f},
    {-3.0f, 3.0f, 0.0f, 0.0f}
};
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fCatRomTanBasisMat = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    {-3.0f, 6.0f, 3.0f, 0.0f},
    {6.0f, -10.0f, 0.0f, 4.0f},
    {-3.0f, 4.0f, 1.0f, 0.0f}
};
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fBezier2ndBasisMat = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {-6.0f, 18.0f, -18.0f, 6.0f},
    {6.0f, -12.0f, 6.0f, 0.0f}
};
__declspec(selectany) __declspec(allocate(".rdata")) UMath::Matrix4 fCatRom2ndBasisMat = {
    {0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    {-6.0f, 12.0f, 6.0f, 0.0f},
    {6.0f, -10.0f, 0.0f, 4.0f}
};

// PC 005D5ED0..005D5F1F | PS2 __7USpline
#pragma optimize("s", on)
#pragma inline_depth(1)
USpline::USpline()
{
    fSplineType = kSpline_Invalid;
    fSplineMat = UMath::Matrix4::kIdentity;
    fLookAt[0].z = 0.0f;
    fLookAt[0].y = 0.0f;
    fLookAt[0].x = 0.0f;
    fLookAt[0].w = 1.0f;
    fLookAt[1].z = 0.0f;
    fLookAt[1].y = 0.0f;
    fLookAt[1].x = 0.0f;
    fLookAt[1].w = 1.0f;
}
#pragma inline_depth()
#pragma optimize("", on)

// Native lifetime tail call destroys fSplinePtList. No second authored body
// is claimed for the compiler-generated member destruction.
USpline::~USpline() {}

// PC 005CB980..005CB992
UMath::Matrix4& USpline::GetBasisMatrix(SplineType splineType)
{
    switch (splineType)
    {
    case kSpline_CatMulRom:
        return fCatRomBasisMat;
    default:
        return fBezierBasisMat;
    }
}

// PC 005CB9A0..005CB9B2
UMath::Matrix4& USpline::Get2ndBasisMatrix(SplineType splineType)
{
    switch (splineType)
    {
    case kSpline_CatMulRom:
        return fCatRom2ndBasisMat;
    default:
        return fBezier2ndBasisMat;
    }
}

// PC 005CB9C0..005CB9D2
UMath::Matrix4& USpline::GetTangentBasisMatrix(SplineType splineType)
{
    switch (splineType)
    {
    case kSpline_CatMulRom:
        return fCatRomTanBasisMat;
    default:
        return fBezierTanBasisMat;
    }
}

// PC 005CB9E0..005CBA11
float USpline::Smooth(float u) const
{
    float result = (3.0f - (u + u)) * (u * u);
    switch (fSplineType) {
    case kSpline_CatMulRom:
        result = result * 0.666666686534881591796875f + u * 0.333333313465118408203125f;
        break;
    }
    return result;
}

// PC 005D0BE0..005D0BE4
int USpline::GetPointListSize() const
{
    return static_cast<int>(fSplinePtList.size());
}

// PC 005D0BF0..005D0C69
void USpline::BuildSplineEx(const UMath::Vector3& pos0, const UMath::Vector3& direction0,
                           const UMath::Vector3& pos1, const UMath::Vector3& direction1)
{
    if (fSplinePtList.size() > 1u) return;
    fSplineType = kSpline_Bezier;
    UMath::Vector3& row0 = reinterpret_cast<UMath::Vector3&>(fSplineMat.v0);
    row0 = pos0;
    UMath::Vector3& row1 = reinterpret_cast<UMath::Vector3&>(fSplineMat.v1);
    row1 = direction0;
    UMath::Vector3& row2 = reinterpret_cast<UMath::Vector3&>(fSplineMat.v2);
    row2 = direction1;
    UMath::Vector3& row3 = reinterpret_cast<UMath::Vector3&>(fSplineMat.v3);
    row3 = pos1;
    static_cast<volatile float&>(fSplineMat.v0.w) = 0.0f;
    static_cast<volatile float&>(fSplineMat.v1.w) = 0.0f;
    static_cast<volatile float&>(fSplineMat.v2.w) = 0.0f;
    static_cast<volatile float&>(fSplineMat.v3.w) = 0.0f;
}

// PC 005D76C0..005D76F3
void USpline::AddToSplinePtList(const UMath::Vector4& controlPt)
{
    fSplinePtList.push_back(controlPt);
}

// PC005D0C70..005D0D07; native binding/definition ownership provisional.
void USpline::EvaluateSpline(float t, UMath::Vector4& position)
{
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.y = static_cast<float>(squared);
    tvec.x = static_cast<float>(squared * t);
    tvec.z = t;
    tvec.w = 1.0f;
    UMath::Matrix4 matrix;
    VU0_MATRIX4_mult(GetBasisMatrix(), fSplineMat, matrix);
    PcTransformVector4ByMatrix4(tvec, matrix, position);
    position.w = 1.0f;
    if (fSplineType == kSpline_CatMulRom)
    {
        position.x *= 0.5f;
        position.y *= 0.5f;
        position.z *= 0.5f;
    }
}

// PC005D0D10..005D0D78; native binding/definition ownership provisional.
void USpline::EvaluateDerivative(float t, UMath::Vector4& tangent)
{
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.y = static_cast<float>(squared);
    tvec.x = static_cast<float>(squared * t);
    tvec.z = t;
    tvec.w = 1.0f;
    UMath::Matrix4 matrix;
    VU0_MATRIX4_mult(GetTangentBasisMatrix(), fSplineMat, matrix);
    PcTransformVector4ByMatrix4(tvec, matrix, tangent);
    tangent.w = 1.0f;
}

// PC005D0D80..005D0DE8; native binding/definition ownership provisional.
void USpline::Evaluate2ndDerivative(float t, UMath::Vector4& tangent)
{
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.y = static_cast<float>(squared);
    tvec.x = static_cast<float>(squared * t);
    tvec.z = t;
    tvec.w = 1.0f;
    UMath::Matrix4 matrix;
    VU0_MATRIX4_mult(Get2ndBasisMatrix(), fSplineMat, matrix);
    PcTransformVector4ByMatrix4(tvec, matrix, tangent);
    tangent.w = 1.0f;
}

// PC005D2D30..005D2D4E; native binding/definition ownership provisional.
void USpline::EvaluateTangent(float t, UMath::Vector4& tangent)
{
    EvaluateDerivative(t, tangent);
    PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(tangent), reinterpret_cast<UMath::Vector3&>(tangent));
}

// PC005D2E60..005D2F05; native binding/definition ownership provisional.
float USpline::EvaluateCurvatureXZ(float t)
{
    UMath::Vector4 tangent, secondDerivative;
    EvaluateDerivative(t, tangent);
    Evaluate2ndDerivative(t, secondDerivative);
    const float length = std::sqrt((tangent.x) * tangent.x + (tangent.z) * tangent.z);
    const float numerator = static_cast<float>((secondDerivative.z) * tangent.x - (secondDerivative.x) * tangent.z);
    const float denominator = (length * length) * length;
    const float upper = 0.0000999999974737875163555145263671875f;
    const float lower = -0.0000999999974737875163555145263671875f;
    const float bounded = !(denominator < upper) ? upper : (lower > denominator ? lower : denominator);
    if (denominator == bounded)
        return 1000.0f;
    return static_cast<float>((numerator) / denominator);
}

// PC005D2D50..005D2E38; native binding/definition ownership provisional.
float USpline::EvaluateCurvature(float t)
{
    UMath::Vector4 tangent, secondDerivative, cross;
    EvaluateDerivative(t, tangent);
    Evaluate2ndDerivative(t, secondDerivative);
    PcCrossUMathVector4XYZ(tangent, secondDerivative, cross);
    float numerator = std::sqrt(((cross.x) * cross.x + (cross.z) * cross.z) + (cross.y) * cross.y);
    if (cross.y < 0.0f)
        numerator = -numerator;
    const float length = std::sqrt(((tangent.z) * tangent.z + (tangent.y) * tangent.y) + (tangent.x) * tangent.x);
    const float denominator = (length * length) * length;
    const float upper = 0.0000999999974737875163555145263671875f;
    const float lower = -0.0000999999974737875163555145263671875f;
    const float bounded = !(denominator < upper) ? upper : (lower > denominator ? lower : denominator);
    if (!(denominator == bounded)) return static_cast<float>(numerator / denominator);
    return 1000.0f;
}

SplinePointList::iterator FindPointInList(SplinePointList* pointList,
                                         const UMath::Vector4& pt0)
{
    SplinePointList::iterator iter = pointList->begin();
    const unsigned int count = static_cast<unsigned int>(pointList->size());
    for (unsigned int i = 0; i < count; ++i, ++iter)
        if (pt0.x == iter->x && pt0.y == iter->y && pt0.z == iter->z)
            break;
    return iter;
}

void USpline::ClearSplinePtList()
{
    fSplinePtList.clear();
}

void USpline::BuildSpline(const UMath::Vector4& pos0, UMath::Vector4& direction0,
                         const UMath::Vector4& pos1, UMath::Vector4& direction1,
                         const UMath::Vector4* lookAt0, const UMath::Vector4* lookAt1,
                         float scale)
{
    if (direction0.x != 0.0f || direction0.y != 0.0f || direction0.z != 0.0f)
        PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(direction0),
                               reinterpret_cast<UMath::Vector3&>(direction0));
    if (direction1.x != 0.0f || direction1.y != 0.0f || direction1.z != 0.0f)
        PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(direction1),
                               reinterpret_cast<UMath::Vector3&>(direction1));

    const float deltaX = (pos0.x) - pos1.x;
    const float deltaY = (pos0.y) - pos1.y;
    const float deltaZ = (pos0.z) - pos1.z;
    const float length = static_cast<float>(
        std::sqrt((deltaZ * deltaZ + deltaX * deltaX) + deltaY * deltaY) * scale);
    if (fSplinePtList.size() > 1u)
    {
        fSplineType = kSpline_CatMulRom;
        SplinePointList::iterator iter = FindPointInList(&fSplinePtList, pos1);
        if (iter == fSplinePtList.end())
            return;
        if (iter == fSplinePtList.begin())
        {
            const float negativeLength = (length) * -1.0f;
            fSplineMat.v0.x = static_cast<float>(negativeLength * direction0.x + pos0.x);
            fSplineMat.v0.y = static_cast<float>(negativeLength * direction0.y + pos0.y);
            fSplineMat.v0.z = static_cast<float>(negativeLength * direction0.z + pos0.z);
            fSplineMat.v1 = pos0;
            fSplineMat.v2 = pos1;
            ++iter;
            fSplineMat.v3 = *iter;
        }
        else
        {
            fSplineMat.v0 = fSplineMat.v1;
            fSplineMat.v1 = pos0;
            fSplineMat.v2 = pos1;
            ++iter;
            if (iter != fSplinePtList.end())
                fSplineMat.v3 = *iter;
            else
                PcMultiplyAddUMathVector3(reinterpret_cast<const UMath::Vector3&>(direction1),
                                          length, reinterpret_cast<const UMath::Vector3&>(pos1),
                                          reinterpret_cast<UMath::Vector3&>(fSplineMat.v3));
        }
    }
    else
    {
        UMath::Vector4& control = fSplineMat.v1;
        fSplineType = kSpline_Bezier;
        fSplineMat.v0 = pos0;
        control.x = static_cast<float>((length) * direction0.x + pos0.x);
        control.y = static_cast<float>((length) * direction0.y + pos0.y);
        control.z = static_cast<float>((length) * direction0.z + pos0.z);
        const float negativeLength = (length) * -1.0f;
        fSplineMat.v2.x = static_cast<float>(negativeLength * direction1.x + pos1.x);
        fSplineMat.v2.y = static_cast<float>(negativeLength * direction1.y + pos1.y);
        fSplineMat.v2.z = static_cast<float>(negativeLength * direction1.z + pos1.z);
        fSplineMat.v3 = pos1;
        fSplinePtList.clear();
    }
    fSplineMat.v0.w = 0.0f;
    fSplineMat.v1.w = 0.0f;
    fSplineMat.v2.w = 0.0f;
    fSplineMat.v3.w = 0.0f;
    if (lookAt0 && lookAt1)
    {
        fLookAt[0] = *lookAt0;
        fLookAt[1] = *lookAt1;
    }
}

void USpline::EvaluateSpline(float t, UMath::Matrix4* tm, bool slerpOrientation)
{
    const SplineType splineType = fSplineType;
    UMath::Vector4 tvec;
    const float squared = (t) * t;
    tvec.y = static_cast<float>(squared);
    tvec.x = static_cast<float>(squared * t);
    tvec.z = t;
    tvec.w = 1.0f;
    UMath::Matrix4 mPosition;
    VU0_MATRIX4_mult(GetBasisMatrix(splineType), fSplineMat, mPosition);
    UMath::Vector4 pPosition;
    PcTransformVector4ByMatrix4(tvec, mPosition, pPosition);
    pPosition.w = 1.0f;
    if (splineType == kSpline_CatMulRom)
    {
        pPosition.x *= 0.5f;
        pPosition.y *= 0.5f;
        pPosition.z *= 0.5f;
    }
    if (slerpOrientation == true)
    {
        UMath::Quaternion& newQuat = tvec;
        VU0_fastqslerp(fLookAt[0], fLookAt[1], newQuat, t);
        VU0_quattom4(newQuat, *tm);
        tm->v3 = pPosition;
    }
}
