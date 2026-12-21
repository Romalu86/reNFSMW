#include "QuickSpline.hpp"
#include <cstdlib>
#include "../../bware/inc/bList.hpp"

// Original globals012C5258/012C5264/012CE684. Native addresses9259D0,
// 9257E0 and925B08; original symbol references are retained in the audit.
bMatrix4 OverhauserBasisMatricies[3];
int BasisMatrixInitDone=0;
#pragma bss_seg(push, ".bss$786")
bPList<QuickSpline> LoadedSplineList;
#pragma bss_seg(pop)

// PC006490E0. These are the constants actually written by the PC body,
// before its three in-place transpose calls.
void InitBasisMatricies()
{
    if (BasisMatrixInitDone) return;
    OverhauserBasisMatricies[0].v0.x = 0.0f;
    OverhauserBasisMatricies[0].v0.y = -0.5f;
    OverhauserBasisMatricies[0].v0.z = 1.0f;
    OverhauserBasisMatricies[0].v0.w = -0.5f;
    OverhauserBasisMatricies[0].v1.x = 1.0f;
    OverhauserBasisMatricies[0].v1.y = 0.0f;
    OverhauserBasisMatricies[0].v1.z = -2.5f;
    OverhauserBasisMatricies[0].v1.w = 1.5f;
    OverhauserBasisMatricies[0].v2.x = 0.0f;
    OverhauserBasisMatricies[0].v2.y = 0.5f;
    OverhauserBasisMatricies[0].v2.z = 2.0f;
    OverhauserBasisMatricies[0].v2.w = -1.5f;
    OverhauserBasisMatricies[0].v3.x = 0.0f;
    OverhauserBasisMatricies[0].v3.y = 0.0f;
    OverhauserBasisMatricies[0].v3.z = -0.5f;
    OverhauserBasisMatricies[0].v3.w = 0.5f;
    OverhauserBasisMatricies[1].v0.x = -0.5f;
    OverhauserBasisMatricies[1].v0.y = 2.0f;
    OverhauserBasisMatricies[1].v0.z = -1.5f;
    OverhauserBasisMatricies[1].v0.w = 0.0f;
    OverhauserBasisMatricies[1].v1.x = 0.0f;
    OverhauserBasisMatricies[1].v1.y = -5.0f;
    OverhauserBasisMatricies[1].v1.z = 4.5f;
    OverhauserBasisMatricies[1].v1.w = 0.0f;
    OverhauserBasisMatricies[1].v2.x = 0.5f;
    OverhauserBasisMatricies[1].v2.y = 4.0f;
    OverhauserBasisMatricies[1].v2.z = -4.5f;
    OverhauserBasisMatricies[1].v2.w = 0.0f;
    OverhauserBasisMatricies[1].v3.x = 0.0f;
    OverhauserBasisMatricies[1].v3.y = -1.0f;
    OverhauserBasisMatricies[1].v3.z = 1.5f;
    OverhauserBasisMatricies[1].v3.w = 0.0f;
    OverhauserBasisMatricies[2].v0.x = 2.0f;
    OverhauserBasisMatricies[2].v0.y = -3.0f;
    OverhauserBasisMatricies[2].v0.z = 0.0f;
    OverhauserBasisMatricies[2].v0.w = 0.0f;
    OverhauserBasisMatricies[2].v1.x = -5.0f;
    OverhauserBasisMatricies[2].v1.y = 9.0f;
    OverhauserBasisMatricies[2].v1.z = 0.0f;
    OverhauserBasisMatricies[2].v1.w = 0.0f;
    OverhauserBasisMatricies[2].v2.x = 4.0f;
    OverhauserBasisMatricies[2].v2.y = -9.0f;
    OverhauserBasisMatricies[2].v2.z = 0.0f;
    OverhauserBasisMatricies[2].v2.w = 0.0f;
    OverhauserBasisMatricies[2].v3.x = -1.0f;
    OverhauserBasisMatricies[2].v3.y = 3.0f;
    OverhauserBasisMatricies[2].v3.z = 0.0f;
    OverhauserBasisMatricies[2].v3.w = 0.0f;
    bTransposeMatrix(&OverhauserBasisMatricies[0],&OverhauserBasisMatricies[0]);
    bTransposeMatrix(&OverhauserBasisMatricies[1],&OverhauserBasisMatricies[1]);
    bTransposeMatrix(&OverhauserBasisMatricies[2],&OverhauserBasisMatricies[2]);
    BasisMatrixInitDone=1;
}

// Full original own procedure; PC inlined in LoaderQuickSpline0065D4D4.
void QuickSpline::MemoryImageLoad(bVector4* control_point_buffer)
{
    pControlPointBuffer=control_point_buffer;
    pControlPoints=control_point_buffer+1;
    ControlPointsDirty=0;
    pBasisMatricies=0;
    if (BasisType==QUICKSPLINE_OVERHAUSER)
        pBasisMatricies=OverhauserBasisMatricies;
    InitBasisMatricies();
}

// Every adjacent pair of control-point segments contributes to the result.
bool QuickSpline::HasKink()
{
    bool b_ret=false;
    if (ControlPointsDirty) {
        FixupEndpoints();
        ControlPointsDirty=0;
    }
    const int nPoints=static_cast<int>(NumControlPoints)+3;
    bVector4* pPoints=pControlPointBuffer;
    const int groupEnd=2+((nPoints-2)/4)*4;
    for (int i=2;i<nPoints;++i) {
        struct { double x,y,z; } v0,v1;
        v0.x=static_cast<double>(pPoints[i-1].x)-pPoints[i-2].x;
        v0.y=static_cast<double>(pPoints[i-1].y)-pPoints[i-2].y;
        v0.z=static_cast<double>(pPoints[i-1].z)-pPoints[i-2].z;
        v1.x=static_cast<double>(pPoints[i].x)-pPoints[i-1].x;
        v1.y=static_cast<double>(pPoints[i].y)-pPoints[i-1].y;
        v1.z=static_cast<double>(pPoints[i].z)-pPoints[i-1].z;
        // A full group reuses float components. The final dot and tail keep more precision.
        if (i<groupEnd) {
            const volatile float x0=static_cast<float>(v0.x);
            const volatile float z0=static_cast<float>(v0.z);
            v0.x=x0;
            v0.z=z0;
            if ((i-2)%4!=3) {
                const volatile float y0=static_cast<float>(v0.y);
                const volatile float x1=static_cast<float>(v1.x);
                v0.y=y0;
                v1.x=x1;
            }
        }
        if ((v0.z*v1.z+v0.x*v1.x)+v0.y*v1.y<0.0f)
            b_ret=true;
    }
    return b_ret;
}

// PC0065D4A0. The native loader does not perform PS2 endian swaps.
int LoaderQuickSpline(bChunk* pChunk)
{
    if (pChunk->ID!=0x8003B000u) return 0;
    for (bChunk* c=pChunk+1;
         c<reinterpret_cast<bChunk*>(reinterpret_cast<char*>(pChunk+1)+pChunk->Size);
         c=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(c+1)+c->Size)) {
        QuickSpline* pSpline=reinterpret_cast<QuickSpline*>(
            (reinterpret_cast<unsigned int>(c+2)+15u)&~15u);
        pSpline->MemoryImageLoad(reinterpret_cast<bVector4*>(
            (reinterpret_cast<unsigned int>(c+2)+(c+1)->Size+23u)&~15u));
        LoadedSplineList.AddTail(pSpline);
        pSpline->HasKink();
    }
    return 1;
}

// PC complete inline removal inside0065E550; original own UnloadSpline scope.
void UnloadSpline(QuickSpline* pSplineToRemove)
{
    unsigned int hash_to_remove=pSplineToRemove->GetHash();
    for (bPNode* pNode=LoadedSplineList.GetHead();pNode!=LoadedSplineList.EndOfList();
         pNode=pNode->GetNext()) {
        if (hash_to_remove==static_cast<QuickSpline*>(pNode->GetObject())->GetHash()) {
            LoadedSplineList.Remove(pNode);
            return;
        }
    }
}

// PC0065E550; separately proven UnloaderTable slot16.
int UnloaderQuickSpline(bChunk* pChunk)
{
    if (pChunk->ID == 0x8003B000u)
    {
        for (bChunk* c=pChunk+1;
             c<reinterpret_cast<bChunk*>(reinterpret_cast<char*>(pChunk+1)+pChunk->Size);
             c=reinterpret_cast<bChunk*>(reinterpret_cast<char*>(c+1)+c->Size))
        {
            QuickSpline* pSplineToRemove=reinterpret_cast<QuickSpline*>(
                (reinterpret_cast<unsigned int>(c+2)+15u)&~15u);
            unsigned int hash_to_remove=pSplineToRemove->GetHash();
            for (bPNode* pNode=LoadedSplineList.GetHead();pNode!=LoadedSplineList.EndOfList();
                 pNode=pNode->GetNext()) {
                if (hash_to_remove==static_cast<QuickSpline*>(pNode->GetObject())->GetHash()) {
                    LoadedSplineList.Remove(pNode);
                    break;
                }
            }
        }
        return 1;
    }
    return 0;
}


void QuickSpline::SetNumControlPoints(int num_control_points)
{
    ControlPointsDirty = 1;
    NumControlPoints = static_cast<unsigned short>(num_control_points);
    if (NumControlPoints)
    {
        switch (EndPointType)
        {
        case QUICKSPLINE_LOOP:
            MinParam = 0.0f;
            MaxParam = static_cast<float>(NumControlPoints);
            break;
        case QUICKSPLINE_LINE:
            MinParam = 0.0f;
            MaxParam = static_cast<float>(static_cast<int>(NumControlPoints) - 1);
            break;
        case QUICKSPLINE_EXTRAPOLATED:
            MinParam = -9999999.0f;
            MaxParam = 9999999.0f;
            break;
        }
    }
    else
    {
        MaxParam = 0.0f;
        MinParam = 0.0f;
    }
}


void QuickSpline::FixupEndpoints()
{
    const int num_control_points=NumControlPoints;
    if(!num_control_points)return;
    bVector4* control_points=pControlPoints;
    if(EndPointType==QUICKSPLINE_EXTRAPOLATED)
    {
        __declspec(align(16)) bVector4 v;
        v.x=control_points[1].x-control_points[0].x;
        v.y=control_points[1].y-control_points[0].y;
        v.z=control_points[1].z-control_points[0].z;
        v.w=control_points[1].w-control_points[0].w;
        PcScaleAddVector4(control_points-1,control_points,&v,-1.0f);
        v.x=control_points[num_control_points-1].x-control_points[num_control_points-2].x;
        v.y=control_points[num_control_points-1].y-control_points[num_control_points-2].y;
        v.z=control_points[num_control_points-1].z-control_points[num_control_points-2].z;
        v.w=control_points[num_control_points-1].w-control_points[num_control_points-2].w;
        PcScaleAddVector4(control_points+num_control_points,control_points+num_control_points-1,&v,1.0f);
    }
    else if(EndPointType==QUICKSPLINE_LINE)
    {
        control_points[-1]=control_points[0];
        control_points[num_control_points]=control_points[num_control_points-1];
        if(Length!=0.0f)
        {
            control_points[-1].w=-control_points[1].w;
            control_points[num_control_points].w=static_cast<float>((Length)*2.0f-control_points[num_control_points-1].w);
        }
    }
    else if(EndPointType==QUICKSPLINE_LOOP)
    {
        control_points[-1]=control_points[num_control_points-1];
        control_points[num_control_points]=control_points[0];
        control_points[num_control_points+1]=control_points[1];
        if(Length!=0.0f)
        {
            control_points[-1].w=control_points[num_control_points-1].w-Length;
            control_points[num_control_points].w=Length+control_points[0].w;
            control_points[num_control_points+1].w=control_points[1].w+Length;
        }
    }
}


void QuickSpline::EvaluateSpline(bVector4* point,float t,int deriv,const bVector4* control_points)
{
    const float pc_square=(t)*t;
    const float t2=static_cast<float>(pc_square),t3=static_cast<float>(pc_square*t);
    __declspec(align(16)) bVector4 t_vector={1.0f,t,t2,t3},b_vector;
    bMulMatrix(&b_vector,pBasisMatricies+deriv,&t_vector);
    bMulMatrix(point,reinterpret_cast<const bMatrix4*>(control_points),&b_vector);
}


float QuickSpline::ClampParam(float param)
{
    if(EndPointType==QUICKSPLINE_LOOP)return bFMod(param,MaxParam);
    if(EndPointType==QUICKSPLINE_LINE)
    {
        const float pc_upper=static_cast<float>((MaxParam)-1.0000000116860974e-7f);
        return bMath::Clamp(param,MinParam,pc_upper);
    }
    return param;
}


void QuickSpline::GenerateExtrapolatedControlPoints(bVector4* extrapolated_control_points,int control_point_num)
{
    bVector4* control_points=pControlPoints;
    const int num_control_points=NumControlPoints;
    int param=control_point_num;
    for(int n=0;n<4;++n,param=static_cast<int>(static_cast<unsigned int>(param)+1u))
    {
        if(param < -1)
        {
            __declspec(align(16)) bVector4 v;
            v.x=control_points[0].x-control_points[1].x;
            v.y=control_points[0].y-control_points[1].y;
            v.z=control_points[0].z-control_points[1].z;
            v.w=control_points[0].w-control_points[1].w;
            const float pc_scale=static_cast<float>(static_cast<int>(0u-static_cast<unsigned int>(param)));
            PcScaleAddVector4(extrapolated_control_points+n,control_points,&v,pc_scale);
        }
        else if(param>num_control_points)
        {
            __declspec(align(16)) bVector4 v;
            v.x=control_points[num_control_points-1].x-control_points[num_control_points-2].x;
            v.y=control_points[num_control_points-1].y-control_points[num_control_points-2].y;
            v.z=control_points[num_control_points-1].z-control_points[num_control_points-2].z;
            v.w=control_points[num_control_points-1].w-control_points[num_control_points-2].w;
            const float pc_scale=static_cast<float>(static_cast<int>(static_cast<unsigned int>(param)+1u-static_cast<unsigned int>(num_control_points)));
            PcScaleAddVector4(extrapolated_control_points+n,control_points+num_control_points-1,&v,pc_scale);
        }
        else extrapolated_control_points[n]=control_points[param];
    }
}


bVector4* QuickSpline::GetPoint(bVector4* point,float param,int deriv)
{
    if(ControlPointsDirty){FixupEndpoints();ControlPointsDirty=0;}
    if(!NumControlPoints){point->x=0.0f;point->y=0.0f;point->z=0.0f;point->w=0.0f;return point;}
    const float pc_clamped=ClampParam(param);
    float pc_floor=static_cast<int>(pc_clamped);
    if(pc_floor>pc_clamped)pc_floor-=1.0f;
    const int floor_param=static_cast<int>(pc_floor);
    const float t=static_cast<float>(pc_clamped-pc_floor);
    if(EndPointType==QUICKSPLINE_EXTRAPOLATED && (floor_param<0 || floor_param>=static_cast<int>(NumControlPoints)-1))
    {
        __declspec(align(16)) bVector4 temp_control_points[4];
        GenerateExtrapolatedControlPoints(temp_control_points,static_cast<int>(static_cast<unsigned int>(floor_param)-1u));
        EvaluateSpline(point,t,deriv,temp_control_points);
    }
    else EvaluateSpline(point,t,deriv,pControlPoints+floor_param-1);
    return point;
}


int QuickSpline::FindClosestControlPoint(const bVector3& point,int start_point_number)
{
    int best_point_number=start_point_number;
    float best_distance=PcDistanceVector3(&point,reinterpret_cast<const bVector3*>(pControlPoints+start_point_number));
    for(int point_number=start_point_number+1;point_number<static_cast<int>(NumControlPoints);++point_number)
    {
        const float pc_distance=PcDistanceVector3(&point,reinterpret_cast<const bVector3*>(pControlPoints+point_number));
        if(pc_distance>=best_distance)break;
        best_distance=static_cast<float>(pc_distance);best_point_number=point_number;
    }
    for(int point_number=start_point_number-1;point_number>=0;--point_number)
    {
        const float pc_distance=PcDistanceVector3(&point,reinterpret_cast<const bVector3*>(pControlPoints+point_number));
        if(pc_distance>=best_distance)break;
        best_distance=static_cast<float>(pc_distance);best_point_number=point_number;
    }
    return best_point_number;
}


int QuickSpline::FindClosestControlPoint(const bVector3& point)
{
    int best_point_num=-1;float best_distance=0.0f;
    for(int point_num=0;point_num<static_cast<int>(NumControlPoints);++point_num)
    {
        const float pc_distance=PcDistanceVector3(&point,reinterpret_cast<const bVector3*>(pControlPoints+point_num));
        if(best_point_num<0 || pc_distance<best_distance)
        {best_distance=static_cast<float>(pc_distance);best_point_num=point_num;}
    }
    return best_point_num;
}


void QuickSpline::ZeroAllZValues()
{ for(int i=0;i<static_cast<int>(MaxControlPoints)+3;++i)pControlPointBuffer[i].z=0.0f; }

#include "../Misc/Table.hpp"
#include <cmath>
#include <cstring>

// Original globals012CC0D4/012CC0E0; native009257E4/E8 zero-fill.
int nQuickSplineDistanceWorstCaseIterations=0;
float fQuickSplineDistanceWorstCaseError=0.0f;

// PC00657D90..00657DDE.
void QuickSpline::Init(QuickSplineEndPointType endpoint_type,QuickSplineBasisType basis_type)
{
    EndPointType=endpoint_type;
    BasisType=basis_type;
    pBasisMatricies=0;
    if(basis_type==QUICKSPLINE_OVERHAUSER) pBasisMatricies=OverhauserBasisMatricies;
    pControlPoints=pControlPointBuffer+1;
    MinControlPoints=2;
    if(endpoint_type==QUICKSPLINE_LOOP) MinControlPoints=3;
    Length=0.0f;
    ControlPointsDirty=1;
    NumControlPoints=0;
    MaxParam=0.0f;
    MinParam=0.0f;
    InitBasisMatricies();
}

// PC0065D3B0..0065D424. The count is truncated to unsigned short before allocation.
QuickSpline::QuickSpline(QuickSplineEndPointType endpoint_type,QuickSplineBasisType basis_type,int max_control_points)
{
    MaxControlPoints=static_cast<unsigned short>(max_control_points);
    nHash=0;
    BufferWasAllocated=1;
    const std::size_t count = static_cast<unsigned int>(MaxControlPoints) + 3u;
    pControlPointBuffer = static_cast<bVector4*>(std::malloc(count * sizeof(bVector4)));
    EndPointType=endpoint_type;
    BasisType=basis_type;
    pBasisMatricies=0;
    if(basis_type==QUICKSPLINE_OVERHAUSER) pBasisMatricies=OverhauserBasisMatricies;
    pControlPoints=pControlPointBuffer+1;
    MinControlPoints=2;
    if(endpoint_type==QUICKSPLINE_LOOP) MinControlPoints=3;
    Length=0.0f;
    ControlPointsDirty=1;
    NumControlPoints=0;
    MaxParam=0.0f;
    MinParam=0.0f;
    InitBasisMatricies();
}

// PC0065D430..0065D498. The supplied buffer includes3endpoint entries.
QuickSpline::QuickSpline(QuickSplineEndPointType endpoint_type,QuickSplineBasisType basis_type,bVector4* control_point_buffer,int num_buffer_entries)
{
    MaxControlPoints=static_cast<unsigned short>(static_cast<unsigned int>(num_buffer_entries)-3u);
    nHash=0;
    BufferWasAllocated=0;
    pControlPointBuffer=control_point_buffer;
    EndPointType=endpoint_type;
    BasisType=basis_type;
    pBasisMatricies=0;
    if(basis_type==QUICKSPLINE_OVERHAUSER) pBasisMatricies=OverhauserBasisMatricies;
    pControlPoints=pControlPointBuffer+1;
    MinControlPoints=2;
    if(endpoint_type==QUICKSPLINE_LOOP) MinControlPoints=3;
    Length=0.0f;
    ControlPointsDirty=1;
    NumControlPoints=0;
    MaxParam=0.0f;
    MinParam=0.0f;
    InitBasisMatricies();
}

// PC00657D70..00657D82; actual array allocator/deallocator boundaries are SDK0.
QuickSpline::~QuickSpline()
{
    if (BufferWasAllocated)
        std::free(pControlPointBuffer);
}

// PC00657D30..00657D53. The fourth spline component is its calibrated distance.
float QuickSpline::PcGetDistanceAtParameter(float param)
{
    __declspec(align(16)) bVector4 point;
    GetPoint(&point,param,0);
    return point.w;
}

// PC00657E00..00658046; native early-return behavior is intentionally retained.
float QuickSpline::FindClosestParam(const bVector3& point,float initial_param,float error_tolerance,int use_euans_hack )
{
    if(ControlPointsDirty) { FixupEndpoints();ControlPointsDirty=0; }
    if(!NumControlPoints) return 0.0f;
    float param=initial_param;
    float max_param_adjust=1.0f;
    float last_param_adjust=0.0f;
    float last_distance=0.0f;
    float distance=0.0f; // No displacement has been calculated at the initial tangent.
    int max_tries=998;
    do
    {
        __declspec(align(16)) bVector4 spline_point,spline_deriv;
        GetPoint(&spline_point,param,0);
        GetPoint(&spline_deriv,param,1);
        float spline_speed=std::sqrt(
            ((spline_deriv.z)*spline_deriv.z+
             (spline_deriv.y)*spline_deriv.y)+
             (spline_deriv.x)*spline_deriv.x);
        if(spline_speed==0.0f) return distance;
        const float pc_distance=(
            (((point.z)-spline_point.z)*spline_deriv.z+
             ((point.y)-spline_point.y)*spline_deriv.y)+
             ((point.x)-spline_point.x)*spline_deriv.x)/spline_speed;
        distance=static_cast<float>(pc_distance);
        if(std::fabs(pc_distance)<(error_tolerance)) return distance;
        if(last_param_adjust!=0.0f)
        {
            spline_speed=-((distance)-last_distance)/last_param_adjust;
            if(spline_speed==0.0f) return distance;
        }
        float pc_adjust=(distance)/spline_speed;
        const float pc_lower_adjust=-max_param_adjust;
        if(!(pc_adjust>pc_lower_adjust)) pc_adjust=pc_lower_adjust;
        if((max_param_adjust)<pc_adjust) pc_adjust=max_param_adjust;
        const float param_adjust=static_cast<float>(pc_adjust);
        float pc_next_param=(param)+param_adjust;
        if(EndPointType==QUICKSPLINE_LOOP)
            pc_next_param=bFMod(static_cast<float>(pc_next_param),MaxParam);
        else if(EndPointType==QUICKSPLINE_LINE)
        {
            const float pc_max_param=static_cast<float>((MaxParam)-1.0e-7f);
            if(!(pc_next_param>(MinParam))) pc_next_param=MinParam;
            if((pc_max_param)<pc_next_param) pc_next_param=pc_max_param;
        }
        param=static_cast<float>(pc_next_param);
        if((param_adjust)*last_param_adjust<0.0f)
            max_param_adjust=static_cast<float>((max_param_adjust)*0.5f);
        last_param_adjust=param_adjust;
        last_distance=distance;
    } while(--max_tries);
    return param;
}

// PC00658050..0065813F. GetPoint and both vector calls are actual native callees.
float QuickSpline::FindClosestLateralOffset(const bVector3& point,float initial_param,float* closest_param,float error_tolerance,int use_euans_hack)
{
    const float closest_param_local=FindClosestParam(point,initial_param,error_tolerance,use_euans_hack);
    __declspec(align(16)) bVector4 pc_point,pc_derivative;
    GetPoint(&pc_point,closest_param_local,0);
    GetPoint(&pc_derivative,closest_param_local,1);
    bVector3 spline_slope(pc_derivative.x, pc_derivative.y, pc_derivative.z, 0.0f);
    bVector3 v_to_point(point.x-pc_point.x, point.y-pc_point.y, point.z-pc_point.z, 0.0f);
    bVector3 v_up(0.0f, 0.0f, 1.0f, 0.0f),v_left;
    PcCrossVector3(&v_left,&v_up,&spline_slope);
    PcNormalizeVector3(&v_left,&v_left);
    const float closest_offset_local=((v_left.z)*v_to_point.z+
        (v_left.y)*v_to_point.y)+(v_to_point.x)*v_left.x;
    if(closest_param) *closest_param=closest_param_local;
    return static_cast<float>(closest_offset_local);
}

// PC00658140..006582F6. Both comparison ordering and the native lower-bound return are retained.
float QuickSpline::GetParam(float f_distance)
{
    float f_param_lo=MinParam,f_param_hi=MaxParam;
    if(EndPointType==QUICKSPLINE_LOOP)
        f_param_hi=static_cast<float>((f_param_hi)-0.001f);
    else if(EndPointType==QUICKSPLINE_EXTRAPOLATED)
    {
        f_param_lo=static_cast<float>(-static_cast<int>(NumControlPoints));
        f_param_hi=static_cast<float>(static_cast<int>(NumControlPoints)*2);
    }
    if(f_param_lo>=f_param_hi) return f_param_lo;
    __declspec(align(16)) bVector4 pc_lo,pc_hi,temp;
    GetPoint(&pc_lo,f_param_lo,0);
    GetPoint(&pc_hi,f_param_hi,0);
    float f_distance_lo=pc_lo.w,f_distance_hi=pc_hi.w;
    if(f_distance_lo==f_distance_hi || f_distance<=f_distance_lo) return f_param_lo;
    if(f_distance>=f_distance_hi) return f_param_hi;
    int n_iterations=0;
    float f_error;
    do
    {
        const float f_blend=((f_distance)-f_distance_lo)/
            ((f_distance_hi)-f_distance_lo);
        const float f_param_new=static_cast<float>((1.0f-f_blend)*f_param_lo+f_blend*f_param_hi);
        GetPoint(&temp,f_param_new,0);
        const float f_distance_new=temp.w;
        f_error=std::fabs((f_distance)-f_distance_new);
        ++n_iterations;
        if(f_error<=(0.001f)) break;
        if(f_distance<f_distance_new) { f_param_hi=f_param_new;f_distance_hi=f_distance_new; }
        if(f_distance>f_distance_new) { f_param_lo=f_param_new;f_distance_lo=f_distance_new; }
    } while(n_iterations<40);
    if(nQuickSplineDistanceWorstCaseIterations>n_iterations)
        n_iterations=nQuickSplineDistanceWorstCaseIterations;
    nQuickSplineDistanceWorstCaseIterations=n_iterations;
    if((fQuickSplineDistanceWorstCaseError)>f_error)
        f_error=fQuickSplineDistanceWorstCaseError;
    fQuickSplineDistanceWorstCaseError=static_cast<float>(f_error);
    return f_param_lo;
}

// PC00658300..0065847F. Each control point W receives the running arc length before its segment.
#pragma optimize("s", on)
#pragma inline_depth(1)
void QuickSpline::CalibrateLength(int num_steps)
{
    float length=0.0f;
    for(int control_point_num=0;control_point_num<static_cast<int>(NumControlPoints);++control_point_num)
    {
        bVector4 control_point=pControlPoints[control_point_num];
        pControlPoints[control_point_num].x=control_point.x;
        pControlPoints[control_point_num].y=control_point.y;
        pControlPoints[control_point_num].z=control_point.z;
        pControlPoints[control_point_num].w=length;
        const float param=static_cast<float>(control_point_num);
        ControlPointsDirty=1;
        const float max_param=EndPointType==QUICKSPLINE_EXTRAPOLATED
            ? static_cast<float>(static_cast<int>(NumControlPoints)-1) : MaxParam;
        if(param<max_param)
        {
            __declspec(align(16)) bVector4 temp;
            GetPoint(&temp,param,0);
            bVector3 prev_point(temp.x, temp.y, temp.z, 0.0f);
            for(int step_num=1;step_num<=num_steps;++step_num)
            {
                const float pc_sample_param=static_cast<float>((step_num)/
                    static_cast<float>(num_steps)+param);
                GetPoint(&temp,pc_sample_param,0);
                bVector3 point(temp.x, temp.y, temp.z, 0.0f);
                length=static_cast<float>((PcDistanceVector3(&point,&prev_point))+length);
                prev_point=point;
            }
        }
    }
    Length=length;
    FixupEndpoints();
    ControlPointsDirty=0;
}
#pragma inline_depth()
#pragma optimize("", on)

// PC006586B0..006588A6, including both allocation/free pairs and all4passes.
void QuickSpline::MakeControlPointsEquiDistant()
{
    const int pc_table_count=EndPointType==QUICKSPLINE_LINE ? NumControlPoints : NumControlPoints+1;
    const int pc_parameter_count=EndPointType==QUICKSPLINE_LINE ? NumControlPoints-1 : NumControlPoints;
    const float pc_reciprocal=static_cast<float>(1.0f/(pc_parameter_count));
    bVector2* pc_distance_table=new bVector2[pc_table_count];
    bVector4* pc_new_points=new bVector4[NumControlPoints];
    Graph pc_distance_graph(pc_distance_table,pc_table_count);
    for(int pc_pass=0;pc_pass<4;++pc_pass)
    {
        CalibrateLength(16);
        for(int i=0;i<pc_table_count;++i)
        {
            pc_distance_table[i].x=pControlPoints[i].w;
            pc_distance_table[i].y=static_cast<float>(i);
        }
        const float pc_total_distance=pc_distance_table[pc_table_count-1].x;
        for(int i=0;i<static_cast<int>(NumControlPoints);++i)
        {
            const float pc_distance=static_cast<float>((i)*pc_total_distance*pc_reciprocal);
            const float pc_parameter=pc_distance_graph.GetValue(pc_distance);
            GetPoint(pc_new_points+i,pc_parameter,0);
        }
        std::memcpy(pControlPoints,pc_new_points,static_cast<unsigned int>(NumControlPoints)*sizeof(bVector4));
    }
    CalibrateLength(16);
    delete[] pc_distance_table;
    delete[] pc_new_points;
}

// PC006588B0..006588D6; original loaded-spline list and hash field.
QuickSpline* GetSpline(unsigned int hash)
{
    for(bPNode* node=LoadedSplineList.GetHead();node!=LoadedSplineList.EndOfList();node=node->GetNext())
    {
        QuickSpline* spline=static_cast<QuickSpline*>(node->GetObject());
        if(hash==spline->GetHash()) return spline;
    }
    return 0;
}

#include "Replay.hpp"

// PC00657DE0..00657DF9. Release PC performs no MoveData operations here.
void QuickSpline::DoSnapshot(ReplaySnapshot* snapshot,int num_fields )
{
    const int restoring=snapshot->IsRestoringSnapshot();
    const int taking=snapshot->IsTakingSnapshot();
    if(restoring | taking) SetNumControlPoints(NumControlPoints);
}
