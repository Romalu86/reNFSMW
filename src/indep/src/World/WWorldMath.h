#pragma once
#include "../../libs/support/utility/UMath.h"
namespace WWorldMath
{
bool InTri(const UMath::Vector3& point,const UMath::Vector4* vertices);
void CalcBoundingBox(const UMath::Vector4* inPts,unsigned int numPts,UMath::Vector3& minimum,UMath::Vector3& maximum);
bool SegmentIntersect(const UMath::Vector4* line1,const UMath::Vector4* line2,UMath::Vector4* intersectPt);
bool IntersectCircle(float x1,float y1,float x2,float y2,float cx,float cy,float radius,float& firstFraction,float& lastFraction);
bool OnSegXZ(const UMath::Vector3& s0,const UMath::Vector3& s1,const UMath::Vector3& tp);
void NearestPointLine2D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearPt);
UMath::Vector3 CalcNormal(const UMath::Vector3* pts);
float GetPlaneY(const UMath::Vector3& normal,const UMath::Vector3& pointOnPlane,const UMath::Vector3& testPoint);
bool IntersectSegPlane(const UMath::Vector3& start,const UMath::Vector3& end,const UMath::Vector3& PtOnPlane,const UMath::Vector3& normal,UMath::Vector3& intersectionPt,float& t);
float CalcQuadNonCoPlanarIndex(const UMath::Vector4** pts);
void NearestPointLine3D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearPt);
float DistanceAlongLine(const UMath::Vector4& point,const UMath::Vector4* line);
bool MakeSegSpaceMatrix(const UMath::Vector3& startPt,const UMath::Vector3& endPt,UMath::Matrix4& mat);
bool MatrixFromNormal(const UMath::Vector3& normal,const UMath::Vector3& direction,UMath::Matrix4& matrix);
void Quatern_VecInterpolate(const UMath::Vector3* cp0,const UMath::Vector3* cp1,float weight,UMath::Vector3* result);
void Quatern_Interpolate(const UMath::Vector4* a,const UMath::Vector4* b,const UMath::Vector3* cp0,const UMath::Vector3* cp1,float weight,UMath::Vector4* rotation,UMath::Vector3* position);
void Quatern_QuatToMat(const UMath::Vector4* q,UMath::Matrix3* matrix);
bool PointInShaft(const UMath::Vector4* verts,UMath::Vector3& norm,const UMath::Vector4& pp,bool tri,float* pShaftElevation);
}

void PcPrepareSegmentProjectionXZ(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseSquare,UMath::Vector3& direction);

void PcProjectPointOnPreparedSegmentXZ(const UMath::Vector3& point,const UMath::Vector3& start,float inverseSquare,const UMath::Vector3& direction,UMath::Vector3& result);

struct PcCollisionBoundsXZ
{
    float minimumX,minimumZ,maximumX,maximumZ;
    PcCollisionBoundsXZ& SetFromSphere(const UMath::Vector3& center,float radius);
    bool Intersects(const PcCollisionBoundsXZ& other) const;
};

void PcProjectPointOnInfiniteLineXZ(const UMath::Vector3& point,const UMath::Vector3& start,const UMath::Vector3& end,UMath::Vector3& result);
