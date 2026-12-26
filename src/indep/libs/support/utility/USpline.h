#pragma once
#include "UMath.h"
#include "UStandard.h"

class SplinePointList : public UTL::Std::NativeList<UMath::Vector4>
{
};

class USpline
{
public:
    enum SplineType { kSpline_Bezier = 0, kSpline_CatMulRom = 1,
                      kSpline_Count = 2, kSpline_Invalid = 2 };
    USpline();
    ~USpline();
    SplineType GetSplineType() const;
    void ClearSplinePtList();
    void AddToSplinePtList(const UMath::Vector4& controlPt);
    int GetPointListSize() const;
    static UMath::Matrix4& GetBasisMatrix(SplineType splineType);
    static UMath::Matrix4& Get2ndBasisMatrix(SplineType splineType);
    static UMath::Matrix4& GetTangentBasisMatrix(SplineType splineType);
    UMath::Matrix4& GetBasisMatrix() const;
    UMath::Matrix4& Get2ndBasisMatrix() const { return Get2ndBasisMatrix(fSplineType); }
    UMath::Matrix4& GetTangentBasisMatrix() const { return GetTangentBasisMatrix(fSplineType); }
    void BuildSpline(const UMath::Vector4& pos0, UMath::Vector4& direction0,
                     const UMath::Vector4& pos1, UMath::Vector4& direction1,
                     const UMath::Vector4* lookAt0, const UMath::Vector4* lookAt1,
                     float scale);
    void BuildSplineEx(const UMath::Vector3& pos0, const UMath::Vector3& direction0,
                       const UMath::Vector3& pos1, const UMath::Vector3& direction1);
    void EvaluateSpline(float t, UMath::Matrix4* tm, bool slerpOrientation);
    void EvaluateSpline(float t, UMath::Vector4& position);
    void EvaluateTangent(float t, UMath::Vector4& tangent);
    void EvaluateDerivative(float t, UMath::Vector4& tangent);
    void Evaluate2ndDerivative(float t, UMath::Vector4& tangent);
    float EvaluateCurvature(float t);
    float EvaluateCurvatureXZ(float t);
protected:
    float Smooth(float u) const;
private:
    UMath::Matrix4 fSplineMat;
    UMath::Vector4 fLookAt[2];
    SplineType fSplineType;
    SplinePointList fSplinePtList;
};

inline UMath::Matrix4& USpline::GetBasisMatrix() const
{
    return GetBasisMatrix(fSplineType);
}

SplinePointList::iterator FindPointInList(SplinePointList* pointList,
                                         const UMath::Vector4& pt0);

class UBezierLite
{
public:
    static void Evaluate(const UMath::Matrix4& fSplineMat, float t, UMath::Vector4& position);
    static float EvaluateForY(const UMath::Matrix4& fSplineMat, float t);
    static void EvaluateTangent(const UMath::Matrix4& fSplineMat, float t, UMath::Vector4& tangent);
};
