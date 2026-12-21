#pragma once
#include "../../libs/support/utility/UMath.h"
namespace WWorldMath
{
bool InTri(const UMath::Vector3&,const UMath::Vector4*);
void CalcBoundingBox(const UMath::Vector4*,unsigned int,UMath::Vector3&,UMath::Vector3&);
bool SegmentIntersect(const UMath::Vector4*,const UMath::Vector4*,UMath::Vector4*);
bool IntersectCircle(float,float,float,float,float,float,float,float&,float&);
bool OnSegXZ(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&);
void NearestPointLine2D(const UMath::Vector4&,const UMath::Vector4*,UMath::Vector4&);
UMath::Vector3 CalcNormal(const UMath::Vector3*);
float GetPlaneY(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&);
bool IntersectSegPlane(const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,const UMath::Vector3&,UMath::Vector3&,float&);
float CalcQuadNonCoPlanarIndex(const UMath::Vector4**);
void NearestPointLine3D(const UMath::Vector4&,const UMath::Vector4*,UMath::Vector4&);
float DistanceAlongLine(const UMath::Vector4&,const UMath::Vector4*);
bool MakeSegSpaceMatrix(const UMath::Vector3&,const UMath::Vector3&,UMath::Matrix4&);
bool MatrixFromNormal(const UMath::Vector3&,const UMath::Vector3&,UMath::Matrix4&);
void Quatern_VecInterpolate(const UMath::Vector3*,const UMath::Vector3*,float,UMath::Vector3*);
void Quatern_Interpolate(const UMath::Vector4*,const UMath::Vector4*,const UMath::Vector3*,const UMath::Vector3*,float,UMath::Vector4*,UMath::Vector3*);
void Quatern_QuatToMat(const UMath::Vector4*,UMath::Matrix3*);
bool PointInShaft(const UMath::Vector4*,UMath::Vector3&,const UMath::Vector4&,bool,float*);
}

void PcPrepareSegmentProjectionXZ(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseSquare,UMath::Vector3& direction);

void PcProjectPointOnPreparedSegmentXZ(const UMath::Vector3& point,const UMath::Vector3& start,float inverseSquare,const UMath::Vector3& direction,UMath::Vector3& result);

// Provisional receiver name; four consecutive float operands are proved by
// PC007642D0/00764300. No allocating use, unobserved suffix or original name is claimed.
struct PcCollisionBoundsXZ
{
    float minimumX,minimumZ,maximumX,maximumZ;
    PcCollisionBoundsXZ& SetFromSphere(const UMath::Vector3& center,float radius);
    bool Intersects(const PcCollisionBoundsXZ& other) const;
};

void PcProjectPointOnInfiniteLineXZ(const UMath::Vector3& point,const UMath::Vector3& start,const UMath::Vector3& end,UMath::Vector3& result);
