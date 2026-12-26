#include "../WWorldMath.h"
#include "../WCollisionTri.h"
#include <cmath>
extern "C" float rsqrt(float x);
extern "C" float v3length(const UMath::Vector3* v);
extern "C" void v3crossprod(const UMath::Vector3* p1,const UMath::Vector3* p2,UMath::Vector3* result);
bool PcCollisionTriangleContainsXZ(const UMath::Vector3& point,const WCollisionTri& triangle);

bool WWorldMath::InTri(const UMath::Vector3& point,const UMath::Vector4* vertices)
{
    WCollisionTri triangle;
    { const UMath::Vector3 initial={vertices[0].x,vertices[0].y,vertices[0].z}; triangle.fPt0=initial; }
    { const UMath::Vector3 initial={vertices[1].x,vertices[1].y,vertices[1].z}; triangle.fPt1=initial; }
    { const UMath::Vector3 initial={vertices[2].x,vertices[2].y,vertices[2].z}; triangle.fPt2=initial; }
    return PcCollisionTriangleContainsXZ(point,triangle);
}

void WWorldMath::CalcBoundingBox(const UMath::Vector4* inPts,unsigned int numPts,UMath::Vector3& min,UMath::Vector3& max)
{
    if(!numPts)
    {
        max.z=0.0f;max.y=0.0f;max.x=0.0f;
        min.z=0.0f;min.y=0.0f;min.x=0.0f;
        return;
    }
    min.x=min.y=min.z=9999999.0f;
    max.x=max.y=max.z=-9999999.0f;
    for(unsigned int i=0;i<numPts;++i)
    {
        min.x=min.x<inPts[i].x?min.x:inPts[i].x;
        max.x=max.x>inPts[i].x?max.x:inPts[i].x;
        min.y=min.y<inPts[i].y?min.y:inPts[i].y;
        max.y=max.y>inPts[i].y?max.y:inPts[i].y;
        min.z=min.z<inPts[i].z?min.z:inPts[i].z;
        max.z=max.z>inPts[i].z?max.z:inPts[i].z;
    }
}
bool WWorldMath::SegmentIntersect(const UMath::Vector4* line1,const UMath::Vector4* line2,UMath::Vector4* intersectPt)
{
    const float ax=line1[0].x,az=line1[0].z;
    const float dx=line1[1].x-ax,dz=line1[1].z-az;
    const float bx=line2[0].x,bz=line2[0].z;
    const float ex=line2[1].x-bx,ez=line2[1].z-bz;
    const float denominator=ez*dx-ex*dz;
    if(denominator==0.0f)return false;
    const float rz=az-bz,rx=ax-bx;
    const float numerator=rz*ex-rx*ez;
    if(!((numerator>=-0.0001f && numerator<=denominator)||(numerator<=0.0001f && numerator>=denominator)))return false;
    const float otherNumerator=rz*dx-rx*dz;
    if(!((otherNumerator>=-0.0001f && otherNumerator<=denominator)||(otherNumerator<=0.0001f && otherNumerator>=denominator)))return false;
    if(intersectPt)
    {
        const float u=numerator/denominator;
        intersectPt->x=dx*u+ax;
        intersectPt->y=(line1[1].y-line1[0].y)*u+line1[0].y;
        intersectPt->w=1.0f;
        intersectPt->z=u*dz+az;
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
void WWorldMath::NearestPointLine2D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearPt)
{
    const float dx=line[1].x-line[0].x,dz=line[1].z-line[0].z;
    const float squared=dx*dx+dz*dz;
    float u=0.0f;
    if(squared>0.000001f)u=((point.z-line[0].z)*dz+(point.x-line[0].x)*dx)/squared;
    const float z=dz*u+line[0].z,x=dx*u+line[0].x;
    nearPt.y=0.0f;nearPt.x=x;nearPt.z=z;
}
UMath::Vector3 WWorldMath::CalcNormal(const UMath::Vector3* pts)
{
    UMath::Vector3 a,b,normal;
    a.x=pts[1].x-pts[0].x;a.y=pts[1].y-pts[0].y;a.z=pts[1].z-pts[0].z;
    b.x=pts[0].x-pts[2].x;b.y=pts[0].y-pts[2].y;b.z=pts[0].z-pts[2].z;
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
float WWorldMath::GetPlaneY(const UMath::Vector3& normal,const UMath::Vector3& pointOnPlane,const UMath::Vector3& testPoint)
{
    if(normal.y==0.0f)return pointOnPlane.y;
    return pointOnPlane.y-((testPoint.z-pointOnPlane.z)*normal.z+(testPoint.x-pointOnPlane.x)*normal.x)/normal.y;
}
bool WWorldMath::IntersectSegPlane(const UMath::Vector3& start,const UMath::Vector3& end,const UMath::Vector3& PtOnPlane,const UMath::Vector3& normal,UMath::Vector3& intersectionPt,float& t)
{
    const float px=PtOnPlane.x-start.x,py=PtOnPlane.y-start.y,pz=PtOnPlane.z-start.z;
    const float dx=end.x-start.x,dy=end.y-start.y,dz=end.z-start.z;
    const volatile float denominator=(dy*normal.y+dz*normal.z)+dx*normal.x;
    if(denominator==0.0f)return false;
    t=((py*normal.y+pz*normal.z)+px*normal.x)/denominator;
    intersectionPt.x=end.x-start.x;
    intersectionPt.y=end.y-start.y;
    intersectionPt.z=end.z-start.z;
    intersectionPt.x=t*intersectionPt.x+start.x;
    intersectionPt.y=t*intersectionPt.y+start.y;
    intersectionPt.z=t*intersectionPt.z+start.z;
    return t>=0.0f && t<=1.0f;
}
float WWorldMath::CalcQuadNonCoPlanarIndex(const UMath::Vector4** pts)
{
    UMath::Vector3 triangle[4];
    for(int i=0;i<4;++i)
    {triangle[i].x=pts[i]->x;triangle[i].y=pts[i]->y;triangle[i].z=pts[i]->z;}
    UMath::Vector3 normal=CalcNormal(triangle);
    return std::fabs(triangle[3].y-GetPlaneY(normal,triangle[0],triangle[3]));
}
void WWorldMath::NearestPointLine3D(const UMath::Vector4& point,const UMath::Vector4* line,UMath::Vector4& nearPt)
{
    const float dx=line[1].x-line[0].x,dy=line[1].y-line[0].y;
    float dz;
    static_cast<volatile float&>(dz)=line[1].z-line[0].z;
    const float px=point.x-line[0].x,py=point.y-line[0].y,pz=point.z-line[0].z;
    const volatile float u=((pz*dz+px*dx)+py*dy)/((dz*dz+dx*dx)+dy*dy);
    float x;
    static_cast<volatile float&>(x)=dx*u;
    const float y=dy*u,z=dz*u;
    nearPt.x=x+line[0].x;nearPt.y=y+line[0].y;nearPt.z=z+line[0].z;
}
#pragma optimize("y", off)
float WWorldMath::DistanceAlongLine(const UMath::Vector4& point,const UMath::Vector4* line)
{
    const float dx=line[1].x-line[0].x,dy=line[1].y-line[0].y,dz=line[1].z-line[0].z;
    const float px=point.x-line[0].x,py=point.y-line[0].y,pz=point.z-line[0].z;
    return ((pz*dz+px*dx)+py*dy)/((dz*dz+dx*dx)+dy*dy);
}
#pragma optimize("", on)
void WWorldMath::Quatern_VecInterpolate(const UMath::Vector3* cp0,const UMath::Vector3* cp1,float weight,UMath::Vector3* result)
{
    result->x=(cp1->x-cp0->x)*weight+cp0->x;
    result->y=(cp1->y-cp0->y)*weight+cp0->y;
    result->z=(cp1->z-cp0->z)*weight+cp0->z;
}
void WWorldMath::Quatern_Interpolate(const UMath::Vector4* a,const UMath::Vector4* b,const UMath::Vector3* cp0,const UMath::Vector3* cp1,float weight,UMath::Vector4* rotation,UMath::Vector3* position)
{
    rotation->x=(b->x-a->x)*weight+a->x;
    rotation->y=(b->y-a->y)*weight+a->y;
    rotation->z=(b->z-a->z)*weight+a->z;
    rotation->w=(b->w-a->w)*weight+a->w;
    position->x=(cp1->x-cp0->x)*weight+cp0->x;
    position->y=(cp1->y-cp0->y)*weight+cp0->y;
    position->z=(cp1->z-cp0->z)*weight+cp0->z;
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
