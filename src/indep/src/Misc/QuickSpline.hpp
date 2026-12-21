#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

// Original declarations012C5174..012C5198. PC memory-image fields used below
// retain their native offsets; R26 restores both allocating and borrowed constructors.
enum QuickSplineBasisType { QUICKSPLINE_OVERHAUSER=0 };
enum QuickSplineEndPointType
{
    QUICKSPLINE_LOOP=0,QUICKSPLINE_LINE=1,QUICKSPLINE_EXTRAPOLATED=2
};
class ReplaySnapshot;
class QuickSpline
{
public:
    QuickSpline(QuickSplineEndPointType,QuickSplineBasisType,int);
    QuickSpline(QuickSplineEndPointType,QuickSplineBasisType,bVector4*,int);
    ~QuickSpline();
    float FindClosestParam(const bVector3& point,float initial_param,float error_tolerance,int use_euans_hack);
    float FindClosestLateralOffset(const bVector3& point,float initial_param,float* closest_param,float error_tolerance,int use_euans_hack);
    float GetParam(float f_distance);
    void CalibrateLength(int num_steps);
    void MakeControlPointsEquiDistant();
    float PcGetDistanceAtParameter(float param);
    void DoSnapshot(ReplaySnapshot* snapshot,int num_fields);
    void MemoryImageLoad(bVector4* control_point_buffer);
    // Original own header line118 in UnloadSpline; native hash at+0.
    unsigned int GetHash() { return nHash; }
    bool HasKink();
    void SetNumControlPoints(int num_control_points);
    bVector4* GetPoint(bVector4* point,float param,int deriv);
    int FindClosestControlPoint(const bVector3& point,int start_point_number);
    int FindClosestControlPoint(const bVector3& point);
    void ZeroAllZValues();
    QuickSplineEndPointType GetEndPointType();
    int GetNumControlPoints();
    float GetMaxParam();
    float GetMinParam();
    void SetControlPoint(int index,const bVector4& value);
    void GetControlPoint(bVector4* destination,int index);
private:
    void Init(QuickSplineEndPointType endpoint_type,QuickSplineBasisType basis_type);
    void FixupEndpoints();
    void EvaluateSpline(bVector4* point,float t,int deriv,const bVector4* control_points);
    float ClampParam(float param);
    void GenerateExtrapolatedControlPoints(bVector4* extrapolated_control_points,int control_point_num);
    unsigned int nHash;
    QuickSplineEndPointType EndPointType;
    QuickSplineBasisType BasisType;
    float MaxParam,MinParam,Length;
    signed char ControlPointsDirty,BufferWasAllocated,MinControlPoints;
    unsigned short MaxControlPoints,NumControlPoints;
    bVector4 *pControlPointBuffer,*pControlPoints;
    bMatrix4* pBasisMatricies;
};
void InitBasisMatricies();
int LoaderQuickSpline(bChunk* pChunk);
void UnloadSpline(QuickSpline* pSplineToRemove);
int UnloaderQuickSpline(bChunk* pChunk);


inline QuickSplineEndPointType QuickSpline::GetEndPointType()
{ return EndPointType; }


inline int QuickSpline::GetNumControlPoints()
{ return NumControlPoints; }


inline float QuickSpline::GetMaxParam()
{ return MaxParam; }


inline float QuickSpline::GetMinParam()
{ return MinParam; }


inline void QuickSpline::SetControlPoint(int index,const bVector4& value)
{
    const float x=value.x,y=value.y,z=value.z,w=value.w;
    pControlPoints[index].y=y;pControlPoints[index].x=x;pControlPoints[index].z=z;pControlPoints[index].w=w;
    ControlPointsDirty=1;
}


inline void QuickSpline::GetControlPoint(bVector4* destination,int index)
{
    const float x=pControlPoints[index].x,y=pControlPoints[index].y,z=pControlPoints[index].z,w=pControlPoints[index].w;
    destination->y=y;destination->x=x;destination->z=z;destination->w=w;
}

QuickSpline* GetSpline(unsigned int hash);
