#include "../WWorldMath.h"
#include "../WCollisionTri.h"
#include <cmath>
extern "C" float rsqrt(float);
extern "C" float v3length(const UMath::Vector3*);
extern "C" void v3crossprod(const UMath::Vector3*,const UMath::Vector3*,UMath::Vector3*);
bool PcCollisionTriangleContainsXZ(const UMath::Vector3&,const WCollisionTri&);

bool WWorldMath::InTri(const UMath::Vector3& point,const UMath::Vector4* vertices)
{
    WCollisionTri triangle;
    { const UMath::Vector3 initial={vertices[0].x,vertices[0].y,vertices[0].z}; triangle.fPt0=initial; }
    { const UMath::Vector3 initial={vertices[1].x,vertices[1].y,vertices[1].z}; triangle.fPt1=initial; }
    { const UMath::Vector3 initial={vertices[2].x,vertices[2].y,vertices[2].z}; triangle.fPt2=initial; }
    return PcCollisionTriangleContainsXZ(point,triangle);
}

void WWorldMath::CalcBoundingBox(const UMath::Vector4* points,unsigned int count,UMath::Vector3& min,UMath::Vector3& max)
{
    if(!count)
    {
        max.z=0.0f;max.y=0.0f;max.x=0.0f;
        min.z=0.0f;min.y=0.0f;min.x=0.0f;
        return;
    }
    min.x=min.y=min.z=9999999.0f;
    max.x=max.y=max.z=-9999999.0f;
    for(unsigned int i=0;i<count;++i)
    {
        min.x=min.x<points[i].x?min.x:points[i].x;
        max.x=max.x>points[i].x?max.x:points[i].x;
        min.y=min.y<points[i].y?min.y:points[i].y;
        max.y=max.y>points[i].y?max.y:points[i].y;
        min.z=min.z<points[i].z?min.z:points[i].z;
        max.z=max.z>points[i].z?max.z:points[i].z;
    }
}
bool WWorldMath::SegmentIntersect(const UMath::Vector4* a,const UMath::Vector4* b,UMath::Vector4* intersection)
{
    const float ax=a[0].x,az=a[0].z;
    const float dx=a[1].x-ax,dz=a[1].z-az;
    const float bx=b[0].x,bz=b[0].z;
    const float ex=b[1].x-bx,ez=b[1].z-bz;
    const float denominator=ez*dx-ex*dz;
    if(denominator==0.0f)return false;
    const float rz=az-bz,rx=ax-bx;
    const float numerator=rz*ex-rx*ez;
    if(!((numerator>=-0.0001f && numerator<=denominator)||(numerator<=0.0001f && numerator>=denominator)))return false;
    const float otherNumerator=rz*dx-rx*dz;
    if(!((otherNumerator>=-0.0001f && otherNumerator<=denominator)||(otherNumerator<=0.0001f && otherNumerator>=denominator)))return false;
    if(intersection)
    {
        const float u=numerator/denominator;
        intersection->x=dx*u+ax;
        intersection->y=(a[1].y-a[0].y)*u+a[0].y;
        intersection->w=1.0f;
        intersection->z=u*dz+az;
    }
    return true;
}
bool WWorldMath::IntersectCircle(float x1,float y1,float x2,float y2,float cx,float cy,float radius,float& u1,float& u2)
{
    const float radiusSquared=radius*radius;
    const float px=cx-x1,py=cy-y1;
    if(px*px+py*py<radiusSquared)
    {
        const float qx=cx-x2,qy=cy-y2;
        if(qx*qx+qy*qy<radiusSquared){u2=0.0f;u1=0.0f;return true;}
    }
    x1-=cx;x2-=cx;static_cast<volatile float&>(y1)-=cy;y2-=cy;
    const volatile float dx=x2-x1;
    const float dy=y2-static_cast<const volatile float&>(y1);
    const float a=dx*dx+dy*dy;
    if(a==0.0f){u2=0.0f;u1=0.0f;return true;}
    float b=dx*x1+dy*y1;b+=b;
    const float discriminant=b*b-((x1*x1+y1*y1-radiusSquared)*a)*4.0f;
    if(discriminant<0.0f)return false;
    const float root=rsqrt(discriminant);
    const float inverse=1.0f/(a+a);
    u1=(-b-root)*inverse;
    u2=(root-b)*inverse;
    if(u1>=0.0f && u1<=1.0f)return true;
    return u2>=0.0f && u2<=1.0f;
}
void WWorldMath::NearestPointLine2D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearest)
{
    const float dx=line[1].x-line[0].x,dz=line[1].z-line[0].z;
    const float squared=dx*dx+dz*dz;
    float u=0.0f;
    if(squared>0.000001f)u=((point.z-line[0].z)*dz+(point.x-line[0].x)*dx)/squared;
    const float z=dz*u+line[0].z,x=dx*u+line[0].x;
    nearest.y=0.0f;nearest.x=x;nearest.z=z;
}
UMath::Vector3 WWorldMath::CalcNormal(const UMath::Vector3* points)
{
    UMath::Vector3 a,b,normal;
    a.x=points[1].x-points[0].x;a.y=points[1].y-points[0].y;a.z=points[1].z-points[0].z;
    b.x=points[0].x-points[2].x;b.y=points[0].y-points[2].y;b.z=points[0].z-points[2].z;
    v3crossprod(&a,&b,&normal);
    const float length=v3length(&normal);
    if(length<0.0001f)normal.y=0.9999f;
    else
    {
        const float inverse=1.0f/length;
        normal.x*=inverse;normal.y*=inverse;normal.z*=inverse;
        if(normal.y>=0.9999f)normal.y=0.9999f;
    }
    return normal;
}
float WWorldMath::GetPlaneY(const UMath::Vector3& normal,const UMath::Vector3& planePoint,const UMath::Vector3& point)
{
    if(normal.y==0.0f)return planePoint.y;
    return planePoint.y-((point.z-planePoint.z)*normal.z+(point.x-planePoint.x)*normal.x)/normal.y;
}
bool WWorldMath::IntersectSegPlane(const UMath::Vector3& start,const UMath::Vector3& end,const UMath::Vector3& planePoint,const UMath::Vector3& normal,UMath::Vector3& intersection,float& t)
{
    const float px=planePoint.x-start.x,py=planePoint.y-start.y,pz=planePoint.z-start.z;
    const float dx=end.x-start.x,dy=end.y-start.y,dz=end.z-start.z;
    const volatile float denominator=(dy*normal.y+dz*normal.z)+dx*normal.x;
    if(denominator==0.0f)return false;
    t=((py*normal.y+pz*normal.z)+px*normal.x)/denominator;
    intersection.x=end.x-start.x;
    intersection.y=end.y-start.y;
    intersection.z=end.z-start.z;
    intersection.x=t*intersection.x+start.x;
    intersection.y=t*intersection.y+start.y;
    intersection.z=t*intersection.z+start.z;
    return t>=0.0f && t<=1.0f;
}
float WWorldMath::CalcQuadNonCoPlanarIndex(const UMath::Vector4** points)
{
    UMath::Vector3 triangle[4];
    for(int i=0;i<4;++i)
    {triangle[i].x=points[i]->x;triangle[i].y=points[i]->y;triangle[i].z=points[i]->z;}
    UMath::Vector3 normal=CalcNormal(triangle);
    return std::fabs(triangle[3].y-GetPlaneY(normal,triangle[0],triangle[3]));
}
void WWorldMath::NearestPointLine3D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearest)
{
    const float dx=line[1].x-line[0].x,dy=line[1].y-line[0].y;
    float dz;
    static_cast<volatile float&>(dz)=line[1].z-line[0].z;
    const float px=point.x-line[0].x,py=point.y-line[0].y,pz=point.z-line[0].z;
    const volatile float u=((pz*dz+px*dx)+py*dy)/((dz*dz+dx*dx)+dy*dy);
    float x;
    static_cast<volatile float&>(x)=dx*u;
    const float y=dy*u,z=dz*u;
    nearest.x=x+line[0].x;nearest.y=y+line[0].y;nearest.z=z+line[0].z;
}
#pragma optimize("y", off)
float WWorldMath::DistanceAlongLine(const UMath::Vector4& point,const UMath::Vector4* line)
{
    const float dx=line[1].x-line[0].x,dy=line[1].y-line[0].y,dz=line[1].z-line[0].z;
    const float px=point.x-line[0].x,py=point.y-line[0].y,pz=point.z-line[0].z;
    return ((pz*dz+px*dx)+py*dy)/((dz*dz+dx*dx)+dy*dy);
}
#pragma optimize("", on)
void WWorldMath::Quatern_VecInterpolate(const UMath::Vector3* a,const UMath::Vector3* b,float t,UMath::Vector3* result)
{
    result->x=(b->x-a->x)*t+a->x;
    result->y=(b->y-a->y)*t+a->y;
    result->z=(b->z-a->z)*t+a->z;
}
void WWorldMath::Quatern_Interpolate(const UMath::Vector4* a,const UMath::Vector4* b,const UMath::Vector3* pa,const UMath::Vector3* pb,float t,UMath::Vector4* rotation,UMath::Vector3* position)
{
    rotation->x=(b->x-a->x)*t+a->x;
    rotation->y=(b->y-a->y)*t+a->y;
    rotation->z=(b->z-a->z)*t+a->z;
    rotation->w=(b->w-a->w)*t+a->w;
    position->x=(pb->x-pa->x)*t+pa->x;
    position->y=(pb->y-pa->y)*t+pa->y;
    position->z=(pb->z-pa->z)*t+pa->z;
}
void WWorldMath::Quatern_QuatToMat(const UMath::Vector4* q,UMath::Matrix3* matrix)
{
    const float x2=q->x+q->x,y2=q->y+q->y,z2=q->z+q->z;
    const float wx=x2*q->w,wy=y2*q->w,wz=z2*q->w;
    const float xx=x2*q->x,xy=y2*q->x,xz=z2*q->x;
    const float yy=y2*q->y,yz=z2*q->y,zz=z2*q->z;
    matrix->v0.x=(1.0f-yy)-zz;
    matrix->v0.y=xy+wz;
    matrix->v0.z=xz-wy;
    matrix->v1.x=xy-wz;
    const float oneMinusXX=1.0f-xx;
    matrix->v1.y=oneMinusXX-zz;
    matrix->v1.z=wx+yz;
    matrix->v2.x=xz+wy;
    matrix->v2.y=yz-wx;
    matrix->v2.z=oneMinusXX-yy;
}

// PC00767A80..00767C70; original native binding provisional.
bool WWorldMath::MakeSegSpaceMatrix(const UMath::Vector3& startPt, const UMath::Vector3& endPt, UMath::Matrix4& mat)
{
    const float dx = static_cast<float>(startPt.x) - endPt.x;
    const float kTolerance = 0.0000999999974737875163555145263671875f;
    if (std::fabs(dx) < kTolerance &&
        std::fabs(static_cast<float>(startPt.y) - endPt.y) < kTolerance &&
        std::fabs(static_cast<float>(startPt.z) - endPt.z) < kTolerance)
        return false;
    UMath::Vector4& up = mat.v1;
    UMath::Vector4& forward = mat.v2;
    UMath::Vector4& trans = mat.v3;
    up.x = static_cast<float>(dx);
    up.y = static_cast<float>(static_cast<float>(startPt.y) - endPt.y);
    up.z = static_cast<float>(static_cast<float>(startPt.z) - endPt.z);
    up.w = 0.0f;
    float lensq = static_cast<float>((static_cast<float>(up.x) * up.x + static_cast<float>(up.y) * up.y) + static_cast<float>(up.z) * up.z);
    const float length = rsqrt(lensq);
    float rLen = length == 0.0f ? 0.0f : 1.0f / length;
    up.x = static_cast<float>(rLen * up.x);
    const float normalizedY = rLen * up.y;
    up.y = static_cast<float>(normalizedY);
    up.z = static_cast<float>(rLen * up.z);
    if (std::fabs(normalizedY) > 0.7070000171661376953125f)
    {
        mat.v0.x = 1.0f;
        mat.v0.y = 0.0f;
    }
    else
    {
        mat.v0.x = 0.0f;
        mat.v0.y = 1.0f;
    }
    mat.v0.z = 0.0f;
    mat.v0.w = 0.0f;
    PcCrossUMathVector4XYZ(mat.v0, up, forward);
    forward.w = 0.0f;
    lensq = static_cast<float>((static_cast<float>(forward.x) * forward.x + static_cast<float>(forward.y) * forward.y) + static_cast<float>(forward.z) * forward.z);
    rLen = 0.0f;
    if (lensq != 0.0f)
    {
        const float forwardLength = rsqrt(lensq);
        rLen = forwardLength == 0.0f ? 0.0f : 1.0f / forwardLength;
    }
    forward.x = static_cast<float>(rLen * forward.x);
    forward.y = static_cast<float>(rLen * forward.y);
    forward.z = static_cast<float>(rLen * forward.z);
    PcCrossUMathVector4XYZ(up, forward, mat.v0);
    UMath::Vector4 res;
    res.x = startPt.x;
    res.y = startPt.y;
    res.z = startPt.z;
    res.w = 1.0f;
    trans = res;
    return true;
}


void PcPrepareSegmentProjectionXZ(const UMath::Vector3& first,const UMath::Vector3& second,float& inverseSquare,UMath::Vector3& direction)
{
    direction.x=second.x-first.x;
    direction.y=second.y-first.y;
    direction.z=second.z-first.z;
    direction.y=0.0f;
    const float dz=direction.z,dx=direction.x;
    const float square=dx*dx+dz*dz;
    if(square>0.0f) inverseSquare=1.0f/square;
    else inverseSquare=0.0f;
}


void PcProjectPointOnPreparedSegmentXZ(const UMath::Vector3& point,const UMath::Vector3& start,float inverseSquare,const UMath::Vector3& direction,UMath::Vector3& result)
{
    const long double projected=((static_cast<long double>(point.z)-start.z)*direction.z+(static_cast<long double>(point.x)-start.x)*direction.x)*inverseSquare;
    const float storedProjection=static_cast<float>(projected);
    long double fraction;
    if(projected<1.0L)fraction=storedProjection>0.0f?storedProjection:0.0f;
    else fraction=1.0L;
    result.x=static_cast<float>(fraction*direction.x+start.x);
    result.z=static_cast<float>(fraction*direction.z+start.z);
}


PcCollisionBoundsXZ& PcCollisionBoundsXZ::SetFromSphere(const UMath::Vector3& center,float radius)
{ minimumX=center.x-radius;minimumZ=center.z-radius;maximumX=radius+center.x;maximumZ=radius+center.z;return *this; }


bool PcCollisionBoundsXZ::Intersects(const PcCollisionBoundsXZ& other) const
{
    if(other.minimumX>maximumX)return false;
    if(other.minimumZ>maximumZ)return false;
    if(other.maximumX<minimumX)return false;
    if(other.maximumZ<minimumZ)return false;
    return true;
}


#pragma optimize("s", on)
void PcProjectPointOnInfiniteLineXZ(const UMath::Vector3& point,const UMath::Vector3& start,const UMath::Vector3& end,UMath::Vector3& result)
{
    const long double dx=static_cast<long double>(end.x)-start.x;
    const long double dz=static_cast<long double>(end.z)-start.z;
    const float storedZ=static_cast<float>(dz);
    const long double squared=dz*dz+dx*dx;
    long double parameter=0.0L;
    if(squared>9.999999974752427e-7f)
        parameter=((static_cast<long double>(point.z)-start.z)*storedZ
                   +(static_cast<long double>(point.x)-start.x)*dx)/squared;
    const long double z=static_cast<long double>(storedZ)*parameter+start.z;
    const long double x=dx*parameter+start.x;
    result.y=0.0f;result.x=static_cast<float>(x);result.z=static_cast<float>(z);
}
#pragma optimize("", on)
