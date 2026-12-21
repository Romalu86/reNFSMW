#pragma once
#include "UMath.h"

void BytesToCoord(unsigned int packed, const UMath::Vector3* offset, const UMath::Vector3* scale, const UMath::Vector3* translate, UMath::Vector3& result);
void BytesToCoord(unsigned int packed, const UMath::Vector4* offset, const UMath::Vector4* scale, const UMath::Vector4* translate, UMath::Vector4& result);
void BuildSRT(UMath::Matrix4& m, float sx, float sy, float sz, float rx, float ry, float rz, float tx, float ty, float tz);
void BuildScale(UMath::Matrix4& m, float scale);
void BuildScale(UMath::Matrix4& m, float sx, float sy, float sz);
void BuildTranslate(UMath::Matrix4& m, float tx, float ty, float tz);
void BuildRotTrans(UMath::Matrix4& m, const UMath::Matrix3& r, const UMath::Vector3& t);
void BuildRotTrans(UMath::Matrix4& m, const UMath::Matrix3& r, const UMath::Vector4& t);
void ExtractRotTrans(const UMath::Matrix4& m, UMath::Matrix3& r, UMath::Vector3& t);
void ExtractRotTrans(const UMath::Matrix4& m, UMath::Matrix3& r, UMath::Vector4& t);
void ExtractQuatTrans(const UMath::Matrix4& m, UMath::Vector4& q, UMath::Vector3& t);
void ExtractQuatTrans(const UMath::Matrix4& m, UMath::Vector4& q, UMath::Vector4& t);
void OrthoInverse(UMath::Matrix4& m);

// A06 original UVectorMath definitions.
void VU0_ExtractXAxis3FromQuat(const UMath::Vector4& q, UMath::Vector3& result);
void VU0_ExtractXAxis4FromQuat(const UMath::Vector4& q, UMath::Vector4& result);
void VU0_ExtractYAxis3FromQuat(const UMath::Vector4& q, UMath::Vector3& result);
void VU0_ExtractYAxis4FromQuat(const UMath::Vector4& q, UMath::Vector4& result);
void VU0_ExtractZAxis3FromQuat(const UMath::Vector4& q, UMath::Vector3& result);
void VU0_ExtractZAxis4FromQuat(const UMath::Vector4& q, UMath::Vector4& result);
void VU0_quattom4(const UMath::Vector4& q, UMath::Matrix4& m);
void VU0_SQTquattom4(const UMath::Vector4& scale, const UMath::Vector4& q, const UMath::Vector4& translation, UMath::Matrix4& m);
void VU0_MATRIX4_mult(const UMath::Matrix4& a, const UMath::Matrix4& b, UMath::Matrix4& result);
void VU0_MATRIX3x4_mult(const UMath::Matrix4& a, const UMath::Matrix4& b, UMath::Matrix4& result);
void VU0_v3quatrotate(const UMath::Vector4& q, const UMath::Vector3& v, UMath::Vector3& result);
void VU0_v3quatrotate_xlate(const UMath::Vector4& q, const UMath::Vector3& v, const UMath::Vector3& translation, UMath::Vector3& result);
void VU0_MATRIX4_3x3transpose(const UMath::Matrix4& m, UMath::Matrix4& result);
void VU0_MATRIX4setxrot(UMath::Matrix4& m, float angle);
void VU0_MATRIX4setyrot(UMath::Matrix4& m, float angle);
void VU0_MATRIX4setzrot(UMath::Matrix4& m, float angle);
void VU0_EulerToMatrix4(const UMath::Vector3& angles, UMath::Matrix4& m);
void VU0_fastqslerp(const UMath::Vector4& a, const UMath::Vector4& b, UMath::Vector4& result, float t);
void VU0_m4toquat(const UMath::Matrix4& m, UMath::Vector4& q);
void VU0_QuatToEuler(const UMath::Vector4& q, UMath::Vector3& result);
void VU0_EulerToQuat(const UMath::Vector3& angles, UMath::Vector4& result);
void VU0_Matrix4ToEuler(const UMath::Matrix4& m, UMath::Vector3& result);

// Original BuildRotate FDR15 01076054; corresponding PC caller004FEF87.
void BuildRotate(UMath::Matrix4& m,float r,float x,float y,float z);
