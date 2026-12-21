#include "../../bware/inc/bMath.hpp"

// Original enum006FAF10 and class00708404. Named fields retain the native
// 32-bit offsets observed in both constructors; no allocating factory is claimed.
enum SplineType { kSpline_Bezier=0,kSpline_CatMulRom=1,kSpline_Count=2,kSpline_Invalid=2 };
class Spline
{
public:
    Spline(SplineType type,int expected_number_of_control_points,int table_size);
    Spline(SplineType type,int number_of_control_points,bVector3* control_point_table,int table_size);
    void SetControlPoint(int i,bVector3* p);
    void RemoveFirstControlPoint();
    int MinControlPoints();
    int GetNumControlPoints();
    float MaxParameter();
    float LinearEstimateLength();
    void ZeroAllZValues();
private:
    int ControlPointBufferSize,NumControlPoints;
    SplineType Type;
    bVector3 *pControlPoints,*pControlPointArray;
    int Dirty,TableSize,CalLevel;
    float Length,CalTableStep;
    int CalTableSize;
    float* pCalTable;
};


Spline::Spline(SplineType type,int expected_number_of_control_points,int table_size)
{
    Type=type;ControlPointBufferSize=expected_number_of_control_points;Dirty=1;
    pControlPoints=0;pControlPointArray=0;NumControlPoints=0;
    TableSize=table_size;pCalTable=0;Length=0.0f;CalTableStep=0.0f;CalTableSize=0;
}


Spline::Spline(SplineType type,int number_of_control_points,bVector3* control_point_table,int table_size)
{
    Type=type;ControlPointBufferSize=number_of_control_points;NumControlPoints=number_of_control_points;
    TableSize=table_size;Length=0.0f;Dirty=1;pCalTable=0;
    pControlPoints=control_point_table;pControlPointArray=0;
}


void Spline::SetControlPoint(int i,bVector3* p)
{
    bVector3& target = pControlPoints[i];
    const float x = p->x, y = p->y, z = p->z;
    target.x = x;
    target.y = y;
    target.z = z;
}


void Spline::RemoveFirstControlPoint()
{
    Dirty = 1;
    NumControlPoints = static_cast<int>(static_cast<unsigned int>(NumControlPoints) - 1u);
    for (int i = 0; i < NumControlPoints; ++i)
    {
        bVector3& point = pControlPoints[i];
        const float y = pControlPoints[i + 1].y, x = pControlPoints[i + 1].x, z = pControlPoints[i + 1].z;
        point.x = x;
        point.y = y;
        point.z = z;
    }
}


int Spline::MinControlPoints()
{
    switch (Type)
    {
    case kSpline_Bezier:
    case kSpline_Count:
        return 2;
    case kSpline_CatMulRom:
        return 3;
    default:
        return 0;
    }
}


float Spline::LinearEstimateLength()
{
    if(Dirty)
    {
        Length=0.0f;
        for(int i=1;i<NumControlPoints;++i)
            Length=static_cast<float>((PcDistanceVector3(&pControlPoints[i],&pControlPoints[i-1]))+Length);
        Dirty=0;
    }
    return Length;
}


void Spline::ZeroAllZValues()
{ for(int i=0;i<NumControlPoints;++i)pControlPoints[i].z=0.0f; }


int Spline::GetNumControlPoints()
{ return NumControlPoints; }


float Spline::MaxParameter()
{
    switch (Type)
    {
    case kSpline_Bezier:
    case kSpline_Count:
        return static_cast<float>(static_cast<int>(static_cast<unsigned int>(NumControlPoints)-1u));
    case kSpline_CatMulRom:
        return static_cast<float>(NumControlPoints);
    default:
        return 0.0f;
    }
}
