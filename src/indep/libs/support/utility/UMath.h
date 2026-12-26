#pragma once

#include "UTypes.h"

namespace UMath
{
float Ceil(float x);
float Floor(float x);
float Mod(float x, float period);
bool IsNaN(float value);
bool IsNaN(const Vector3& value);
bool IsNaN(const Vector4& value);
bool IsNaN(const Matrix3& value);
bool IsNaN(const Matrix4& value);
}

void OrthoInverse(UMath::Matrix4& m);
void VU0_ExtractXAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result);
void VU0_ExtractYAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result);
void VU0_ExtractZAxis3FromQuat(const UMath::Vector4& quat, UMath::Vector3& result);
void VU0_MATRIX4_mult(const UMath::Matrix4& m1, const UMath::Matrix4& m2, UMath::Matrix4& result);
void VU0_MATRIX4setyrot(UMath::Matrix4& dest, float yangle);
void VU0_MATRIX4setzrot(UMath::Matrix4& dest, float zangle);
void VU0_Matrix4ToEuler(const UMath::Matrix4& m, UMath::Vector3& e);
void VU0_fastqslerp(const UMath::Vector4& b, const UMath::Vector4& a, UMath::Vector4& result, float t);
void VU0_m4toquat(const UMath::Matrix4& mat, UMath::Vector4& result);
void VU0_quattom4(const UMath::Vector4& quat, UMath::Matrix4& result);
void VU0_v3quatrotate(const UMath::Vector4& q, const UMath::Vector3& v, UMath::Vector3& result);
void VU0_v3quatrotate_xlate(const UMath::Vector4& q, const UMath::Vector3& v, const UMath::Vector3& t, UMath::Vector3& result);
extern "C" void MATRIX4_multxrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);
extern "C" void MATRIX4_multyrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);
extern "C" void MATRIX4_multzrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);

namespace UMath
{

inline void SetYRot(Matrix4& m, float angle)
{
    VU0_MATRIX4setyrot(m, angle);
}

inline void Mult(const Matrix4& a, const Matrix4& b, Matrix4& result)
{
    VU0_MATRIX4_mult(a, b, result);
}

inline void RotateTranslate(const Vector3& v, const Vector4& q, const Vector4& translation, Vector3& result)
{
    VU0_v3quatrotate_xlate(q, v, reinterpret_cast<const Vector3&>(translation), result);
}

inline void Rotate(const Vector3& v, const Vector4& q, Vector3& result)
{
    VU0_v3quatrotate(q, v, result);
}

inline void Matrix4ToQuaternion(const Matrix4& m, Quaternion& result)
{
    VU0_m4toquat(m, result);
}

inline void OrthoInverse(Matrix4& m)
{
    ::OrthoInverse(m);
}

inline void ExtractZAxis(const Quaternion& q, Vector4& result)
{
    const float xx = q.x * q.x;
    const float yy = q.y * q.y;
    const float wx = q.w * q.x;
    const float yz = q.z * q.y;
    const float xz = q.z * q.x;
    const float wy = q.w * q.y;
    result.x = (xz + xz) + (wy + wy);
    result.y = (yz + yz) - (wx + wx);
    result.z = 1.0f - ((yy + yy) + (xx + xx));
}

inline void QuaternionToMatrix4(const Quaternion& q, Matrix4& m)
{
    VU0_quattom4(q, m);
}

inline void Slerp(const Quaternion& a, const Quaternion& b, float t, Quaternion& result)
{
    VU0_fastqslerp(a, b, result, t);
}

inline void ExtractYAxis(const Quaternion& q, Vector3& result)
{
    VU0_ExtractYAxis3FromQuat(q, result);
}

inline void ExtractXAxis(const Quaternion& q, Vector3& result)
{
    VU0_ExtractXAxis3FromQuat(q, result);
}

inline void ExtractZAxis(const Quaternion& q, Vector3& result)
{
    VU0_ExtractZAxis3FromQuat(q, result);
}

inline void SetZRot(Matrix4& m, float angle)
{
    VU0_MATRIX4setzrot(m, angle);
}

inline void Matrix4ToEuler(const Matrix4& m, Vector3& result)
{
    VU0_Matrix4ToEuler(m, result);
}

inline void MultXRot(const Matrix4& matrix, float angle, Matrix4& result)
{
    MATRIX4_multxrot(&matrix, angle, &result);
}

inline void MultYRot(const Matrix4& matrix, float angle, Matrix4& result)
{
    MATRIX4_multyrot(&matrix, angle, &result);
}

inline void MultZRot(const Matrix4& matrix, float angle, Matrix4& result)
{
    MATRIX4_multzrot(&matrix, angle, &result);
}
}

namespace UMath { extern float Infinity; }

class USphere
{
public:
    USphere(unsigned int numVerts, const UMath::Vector4* verts, const int* vertIndices);
    UMath::Vector3 fPosition;
    float fRadius;
    static const USphere fgNullSphere;
};
float PointToLineDistanceSqr(const UMath::Vector4& pt, const UMath::Vector4& line1,
                           const UMath::Vector4& line2);
float SegmentToPointXZDistSqr(const UMath::Vector3& pt, const UMath::Vector3& p0,
                            const UMath::Vector3& p1);
float CalcPlaneY(UMath::Vector4* normal, UMath::Vector4* ptOnPlane, UMath::Vector4* inPoint);
float Determinant4x4(const float* p);

float Inverse(UMath::Matrix4& m);
bool CircleHullIntersectXZ(unsigned int numSides, const UMath::Vector4* hull,
                           const UMath::Vector3& center, float radius);

void PcRotateVector3ByMatrix4(const UMath::Vector3& source, const UMath::Matrix4& matrix, UMath::Vector3& destination);

void PcTransposeMatrix4(const UMath::Matrix4& source, UMath::Matrix4& destination);

void PcTransformPoint3ByMatrix4(const UMath::Vector3& source, const UMath::Matrix4& matrix, UMath::Vector3& destination);

void PcTransformVector4ByMatrix4(const UMath::Vector4& source, const UMath::Matrix4& matrix, UMath::Vector4& destination);

void PcNormalizeUMathVector3(const UMath::Vector3& source, UMath::Vector3& destination);

void PcCrossUMathVector4XYZ(const UMath::Vector4& first, const UMath::Vector4& second, UMath::Vector4& destination);

void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source, UMath::Vector3& destination);

float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
float PcNormalizeUMathVector2InPlace(UMath::Vector2& vector);

float PcDistanceUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second);

float PcMagnitudeUMathVector3(const UMath::Vector3& vector);

float PcMagnitudeUMathVector3XZ(const UMath::Vector3& vector);

float PcDotUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second);

void PcCrossUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination);

void PcAddUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination);

void PcSubtractUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, UMath::Vector3& destination);

void PcScaleUMathVector3(const UMath::Vector3& source, float scale, UMath::Vector3& destination);

void PcScaleUMathVector4(const UMath::Vector4& source, float scale, UMath::Vector4& destination);

void PcAddThenScaleUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, float scale, UMath::Vector3& destination);

void PcMultiplyAddUMathVector3(const UMath::Vector3& first, float scale, const UMath::Vector3& second, UMath::Vector3& destination);

void PcNegateUMathVector3(UMath::Vector3& vector);

float PcDistanceSquaredUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second);

float PcDistanceSquaredUMathVector3XZ(const UMath::Vector3& first, const UMath::Vector3& second);

float PcMagnitudeSquaredUMathVector3(const UMath::Vector3& vector);

float PcMagnitudeSquaredUMathVector4(const UMath::Vector4& vector);

float PcReciprocalSquareRootZeroSafe(float value);

void PcScaleUMathVector3InPlace(UMath::Vector3& vector, float scale);

void PcScaleUMathVector4InPlace(UMath::Vector4& vector, float scale);

float PcRadiansToDegrees(float value);

bool PcScalarWithinTolerance(float first, float second, float tolerance);

UMath::Vector4* PcSetIdentityUMathVector4(UMath::Vector4& vector);

UMath::Matrix4* PcSetIdentityUMathMatrix4(UMath::Matrix4& matrix);

void PcInterpolateUMathVector3(const UMath::Vector3& first, const UMath::Vector3& second, float fraction, UMath::Vector3& destination);

void PcAddUMathVector3InPlace(UMath::Vector3& destination, const UMath::Vector3& source);

float PcAtan2Radians(float opposite, float adjacent);

void PcCopyUMathMatrix4Forward(const UMath::Matrix4& source, UMath::Matrix4& destination);

float PcDotUMathVector2(const UMath::Vector2& first, const UMath::Vector2& second);

float PcInterpolateScalar(float first, float second, float fraction);

float PcTriangleCrossXZ(const UMath::Vector3& anchor,const UMath::Vector3& first,const UMath::Vector3& second);

float PcDistanceSquaredXY(float firstX,float firstY,float secondX,float secondY);

void PcAddUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination);

void PcMultiplyUMathVector4Components(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination);

void PcInterpolateUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,float fraction,UMath::Vector4& destination);

void PcSubtractUMathVector3InPlace(UMath::Vector3& destination,const UMath::Vector3& source);

void PcSetFixedPointBitScale(unsigned int bits);

void PcTransformVector3SubtractTranslation(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector4& destination);

void PcTransformVectorXZSubtractTranslation(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector4& destination);

float PcCrossXZDeterminant(const UMath::Vector3& first,const UMath::Vector3& second);

unsigned int PcFloatLogicalAndBits(float first,float second);

unsigned int PcFloatLogicalOrBits(float first,float second);

bool PcPointInsideTriangleXZ(const UMath::Vector3& point,const UMath::Vector3& first,const UMath::Vector3& second,const UMath::Vector3& third);

bool PcPointInsideQuadXZ(const UMath::Vector3& point,const UMath::Vector3& first,const UMath::Vector3& second,const UMath::Vector3& third,const UMath::Vector3& fourth);

void PcScaleSumUMathVector4(const UMath::Vector4& first,const UMath::Vector4& second,float scale,UMath::Vector4& destination);

void PcMultiplyAddUMathVector4(const UMath::Vector4& first,float scale,const UMath::Vector4& second,UMath::Vector4& destination);

void PcScaleMatrix3Rows(UMath::Matrix4& matrix,const UMath::Vector3& scales);

void PcPerpendicularVector3(const UMath::Vector3& source,UMath::Vector3& destination);

void PcQuaternionFromAxisAngleRadians(const UMath::Vector3& axis,float radians,UMath::Vector4& destination);

void PcMultiplyUMathQuaternionsReversedSequential(const UMath::Vector4& first,const UMath::Vector4& second,UMath::Vector4& destination);

float PcLimitScalarBySameSign(float first,float second);
void PcTransformVector3ByMatrixRows(const UMath::Vector3& source,const UMath::Matrix4& matrix,UMath::Vector3& destination);
float PcMoveScalarToward(float current,float target,float step);
float PcBlendScalarReverse(float first,float second,float fraction);
void PcPrepareSegmentProjection(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseLengthSquared,UMath::Vector3& delta);
void PcProjectPointOnPreparedSegment(const UMath::Vector3& point,const UMath::Vector3& start,float inverseLengthSquared,const UMath::Vector3& delta,UMath::Vector3& result);

void PcPrepareSegmentProjectionUnchecked(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseLengthSquared,UMath::Vector3& delta);

bool PtInPoly(const UMath::Vector4& pt, unsigned int numPt, const int* vertInd,
              const UMath::Vector4* vert);

void PcNormalizedCrossUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second,UMath::Vector3& destination);

UMath::Vector4* PcNormalizeUMathVector4(const UMath::Vector4& source, UMath::Vector4& destination);

bool ValidateMatrix(const UMath::Matrix4& matrix);
void BuildQuatTrans(UMath::Matrix4& quatTrans, const UMath::Vector4& orientation, const UMath::Vector3& t);
void BuildQuatTrans(UMath::Matrix4& quatTrans, const UMath::Vector4& orientation, const UMath::Vector4& t);
void TransformPoint(const UMath::Matrix4& matrix, const UMath::Vector3& source, UMath::Vector3& destination);
void TransformPoint(const UMath::Matrix4& matrix, const UMath::Vector4& source, UMath::Vector4& destination);
void TransformVector(const UMath::Matrix4& matrix, const UMath::Vector3& source, UMath::Vector3& destination);
void TransformVector(const UMath::Matrix4& matrix, const UMath::Vector4& source, UMath::Vector4& destination);
void VU0_v4quatrotate(const UMath::Vector4& q, const UMath::Vector4& v, UMath::Vector4& result);
void VU0_v4quatrotate_xlate(const UMath::Vector4& q, const UMath::Vector4& v, const UMath::Vector4& translation, UMath::Vector4& result);

class UTransform;
int PcIntersectSegmentsXZ(float x0, float z0, float dx0, float dz0, float x1, float z1, float dx1, float dz1);
bool BoxHullIntersectXZ(unsigned int numSides, const UMath::Vector4* hull, const UMath::Vector3& boxMin, const UMath::Vector3& boxMax);
USphere* PcCalculateVertexBoundsAndSphere(USphere* destination, unsigned int numVerts, const UMath::Vector4* verts, const UTransform& t, UMath::Vector3& boxMin, UMath::Vector3& boxMax);

unsigned int CalculateXZConvexHull(unsigned int numVerts, const UMath::Vector4* inputPt, UMath::Vector4* outputPt);

bool FindOBBIntersect(const UMath::Vector3& obb, const UMath::Vector3& start,
                      const UMath::Vector3& end, UMath::Vector3& impactPt);
void CalcPlaneEquation(unsigned int numVerts, const UMath::Vector4* verts,
                       UMath::Vector4* plane);
bool TriIntersect(const UMath::Vector4& pt, const UMath::Vector4& p0,
                  const UMath::Vector4& p1, const UMath::Vector4& p2,
                  UMath::Vector4& result, float& dist);
bool QuadIntersect(const UMath::Vector4& pt, const UMath::Vector4& p0,
                   const UMath::Vector4& p1, const UMath::Vector4& p2,
                   const UMath::Vector4& p3, UMath::Vector4& result, float& dist);
bool PolyIntersect(unsigned int numVert, const int* vertInd,
                   const UMath::Vector4* verts, UMath::Vector4& ioPt, float& dist);
void CalcPlaneNormal(UMath::Vector4* verts, UMath::Vector4* normal);

float NormalizeUMathVector4InPlace(UMath::Vector4& vector);

UMath::Vector4 PcVector4FromVector3AndW(const UMath::Vector3& vector,float w);
