#include "GraphicsCulling.hpp"
#include <cmath>
#include <cstring>

ShadowCullingFrustum shadowCullingFrustum; //00987CE0, CRT00888E40
bMatrix4* shadowCullingTransform;          //00982D04
float shadowSweepDirection[3];            //00988000
int shadowCullingEnabled=1;               //008FAF14
int renderingShadowPass;                  //00982B38
unsigned int sweptShadowVisibilityCount;  //00982D08

// PC006C93A0..006C9432. Equal and unordered comparisons select the input.
// The three minima are updated before the three maxima, including aliasing.
void ShadowBoundingBox::IncludePoint(const D3DXVECTOR3* point)
{
    Minimum[0]=Minimum[0]<point->x ? Minimum[0] : point->x;
    Minimum[1]=Minimum[1]<point->y ? Minimum[1] : point->y;
    Minimum[2]=Minimum[2]<point->z ? Minimum[2] : point->z;
    Maximum[0]=Maximum[0]>point->x ? Maximum[0] : point->x;
    Maximum[1]=Maximum[1]>point->y ? Maximum[1] : point->y;
    Maximum[2]=Maximum[2]>point->z ? Maximum[2] : point->z;
}

// PC006E0E30..006E0E8F. Native finite sentinels are literal bit patterns;
// the vector's begin/size are read again after each point operation.
#pragma optimize("s", on)
#pragma inline_depth(1)
ShadowBoundingBox::ShadowBoundingBox(const ShadowPointVector* points)
{
    const unsigned int minimumBits=0x76453719u,maximumBits=0xF6453719u;
    for (int index=0;index<3;++index)
        std::memcpy(&Minimum[index],&minimumBits,4);
    for (int index=0;index<3;++index)
        std::memcpy(&Maximum[index],&maximumBits,4);
    for (unsigned int index=0;points->data() && index<points->size();++index)
        IncludePoint(points->data()+index);
}
#pragma inline_depth()
#pragma optimize("", on)

// PC006C8B60..006C8CCE. Default member construction has no stores to the
// six sign masks or eight corners. Compiler/member-construction support0.
ShadowCullingFrustum::ShadowCullingFrustum()
{
    for (int index=0;index<6;++index)
    {
        Planes[index].x=0.0f;
        Planes[index].y=0.0f;
        Planes[index].z=0.0f;
        Planes[index].w=0.0f;
    }
}

// PC006C85F0..006C86A1. The Z sum has a separate native float store.
#pragma optimize("y", off)
ShadowBoundingSphere::ShadowBoundingSphere(const ShadowBoundingBox* bounds)
{
    const float sumZ=bounds->Maximum[2]+bounds->Minimum[2];
    Centre[0]=static_cast<float>((bounds->Minimum[0]+bounds->Maximum[0])*0.5f);
    Centre[1]=static_cast<float>((bounds->Maximum[1]+bounds->Minimum[1])*0.5f);
    Centre[2]=sumZ*0.5f;
    float offset[3];
    offset[0]=bounds->Maximum[0]-Centre[0];
    offset[1]=bounds->Maximum[1]-Centre[1];
    offset[2]=bounds->Maximum[2]-Centre[2];
    Radius=static_cast<float>(std::sqrt(offset[2]*offset[2]
        +offset[1]*offset[1]
        +offset[0]*offset[0]));
}
#pragma optimize("", on)

// PC006C88D0..006C8B54. The old optimizer passes the three plane inputs
// in EAX/ECX/EDX and output in EDI. This is one real internal call boundary.
// Zero, subnormal, infinite and NaN determinants leave output untouched.
bool IntersectShadowPlanes(float* output,const bVector4* first,
    const bVector4* second,const bVector4* third)
{
    float crossFirst[3],crossSecond[3],crossThird[3];
    crossFirst[0]=static_cast<float>(static_cast<long double>(first->z)*second->y
        -static_cast<long double>(first->y)*second->z);
    crossFirst[1]=static_cast<float>(static_cast<long double>(first->x)*second->z
        -static_cast<long double>(first->z)*second->x);
    crossFirst[2]=static_cast<float>(static_cast<long double>(first->y)*second->x
        -static_cast<long double>(second->y)*first->x);
    crossSecond[0]=static_cast<float>(static_cast<long double>(first->y)*third->z
        -static_cast<long double>(first->z)*third->y);
    crossSecond[1]=static_cast<float>(static_cast<long double>(first->z)*third->x
        -static_cast<long double>(third->z)*first->x);
    crossSecond[2]=static_cast<float>(static_cast<long double>(third->y)*first->x
        -static_cast<long double>(first->y)*third->x);
    crossThird[0]=static_cast<float>(static_cast<long double>(second->z)*third->y
        -static_cast<long double>(second->y)*third->z);
    crossThird[1]=static_cast<float>(static_cast<long double>(third->z)*second->x
        -static_cast<long double>(second->z)*third->x);
    crossThird[2]=static_cast<float>(static_cast<long double>(second->y)*third->x
        -static_cast<long double>(third->y)*second->x);
    const float determinant=static_cast<float>(static_cast<long double>(crossFirst[2])*third->z
        +static_cast<long double>(crossFirst[1])*third->y
        +static_cast<long double>(third->x)*crossFirst[0]);
    unsigned int determinantBits;
    std::memcpy(&determinantBits,&determinant,4);
    determinantBits&=0x7F800000u;
    if (determinantBits==0 || determinantBits==0x7F800000u)
        return false;
    const long double reciprocal=1.0L/determinant;
    for (int index=0;index<3;++index)
        crossFirst[index]=static_cast<float>(static_cast<long double>(crossFirst[index])*third->w);
    for (int index=0;index<3;++index)
        crossSecond[index]=static_cast<float>(static_cast<long double>(crossSecond[index])*second->w);
    for (int index=0;index<3;++index)
        crossThird[index]=static_cast<float>(static_cast<long double>(crossThird[index])*first->w);
    const float sumZ=crossSecond[2]+crossFirst[2];
    const float sumX=static_cast<float>(static_cast<long double>(crossSecond[0])+crossFirst[0]+crossThird[0]);
    const float sumY=static_cast<float>(-(static_cast<long double>(crossSecond[1])+crossFirst[1]+crossThird[1]));
    output[0]=static_cast<float>(static_cast<long double>(-sumX)*reciprocal);
    output[1]=static_cast<float>(static_cast<long double>(sumY)*reciprocal);
    output[2]=static_cast<float>(-(static_cast<long double>(sumZ)+crossThird[2])*reciprocal);
    return true;
}

// PC006C8CD0..006C939E. All six normalized planes and sign masks precede
// the eight actual three-plane intersection calls. A failed call keeps that
// corner unwritten, as in the native constructor.
ShadowCullingFrustum::ShadowCullingFrustum(const bMatrix4* matrix)
{
    const float columns[4][4]={
        {matrix->v0.x,matrix->v1.x,matrix->v2.x,matrix->v3.x},
        {matrix->v0.y,matrix->v1.y,matrix->v2.y,matrix->v3.y},
        {matrix->v0.z,matrix->v1.z,matrix->v2.z,matrix->v3.z},
        {matrix->v0.w,matrix->v1.w,matrix->v2.w,matrix->v3.w}
    };
    bVector4 plane[6];
    for (int index=0;index<3;++index)
    {
        plane[index*2].x=columns[3][0]-columns[index][0];
        plane[index*2].y=columns[3][1]-columns[index][1];
        plane[index*2].z=columns[3][2]-columns[index][2];
        plane[index*2].w=columns[3][3]-columns[index][3];
        plane[index*2+1].x=columns[index][0]+columns[3][0];
        plane[index*2+1].y=columns[index][1]+columns[3][1];
        plane[index*2+1].z=columns[index][2]+columns[3][2];
        plane[index*2+1].w=columns[index][3]+columns[3][3];
    }
    for (int index=0;index<6;++index)
    {
        const long double reciprocal=1.0L/std::sqrt(
            static_cast<long double>(plane[index].x)*plane[index].x
            +static_cast<long double>(plane[index].y)*plane[index].y
            +static_cast<long double>(plane[index].z)*plane[index].z);
        plane[index].x=static_cast<float>(reciprocal*plane[index].x);
        plane[index].y=static_cast<float>(reciprocal*plane[index].y);
        plane[index].z=static_cast<float>(reciprocal*plane[index].z);
        plane[index].w=static_cast<float>(reciprocal*plane[index].w);
    }
    std::memcpy(Planes,plane,sizeof(Planes));
    for (int index=0;index<6;++index)
        SignMasks[index]=(plane[index].x<0.0f?1u:0u)
            |(plane[index].y<0.0f?2u:0u)|(plane[index].z<0.0f?4u:0u);
    for (int index=0;index<8;++index)
        IntersectShadowPlanes(Corners[index],&Planes[(index&4)?0:1],
            &Planes[(index&2)?3:2],&Planes[(index&1)?4:5]);
}

// PC006C9440..006C9501. Parallel motion uses the native one-sided radius
// comparison. Its very large second time is the exact stored0x749DC5AE.
bool FindSpherePlaneSweepTimes(float* firstTime,float* secondTime,
    const bVector4* plane,const ShadowBoundingSphere* sphere,const float* direction)
{
    const float distance=static_cast<float>(sphere->Centre[1])*plane->y
        +static_cast<float>(sphere->Centre[2])*plane->z
        +static_cast<float>(plane->x)*sphere->Centre[0]+plane->w;
    const float speed=static_cast<float>(direction[1])*plane->y
        +static_cast<float>(direction[2])*plane->z
        +static_cast<float>(plane->x)*direction[0];
    if (speed==0.0f)
    {
        if (distance<=sphere->Radius)
        {
            *firstTime=0.0f;
            const unsigned int farTimeBits=0x749DC5AEu;
            std::memcpy(secondTime,&farTimeBits,4);
            return true;
        }
        return false;
    }
    const float reciprocal=1.0f/speed;
    const float nearTime=static_cast<float>((sphere->Radius-distance)*reciprocal);
    const float farTime=(-static_cast<float>(sphere->Radius)-distance)*reciprocal;
    *firstTime=static_cast<float>(nearTime<farTime?nearTime:farTime);
    *secondTime=static_cast<float>(nearTime>farTime?nearTime:farTime);
    return true;
}

// PC006C9510..006C956B. Ordered >= comparison rejects NaN as the actual
// x87 C0 branch does; the loop stops after the first rejected plane.
bool ShadowCullingFrustum::IntersectsSphere(const ShadowBoundingSphere* sphere)
{
    bool intersects=true;
    const float radius=sphere->Radius;
    for (int index=0;index<6 && intersects;++index)
    {
        const bVector4& plane=Planes[index];
        const float distance=plane.z*sphere->Centre[2]+plane.x*sphere->Centre[0]+sphere->Centre[1]*plane.y+plane.w+radius;
        intersects=static_cast<bool>(intersects & (distance>=0.0f));
    }
    return intersects;
}

// PC006C9570..006C967F. All nonnegative endpoints are tested; a successful
// sphere test does not short-circuit the remaining endpoint calls.
bool ShadowCullingFrustum::IntersectsSweptSphere(const ShadowBoundingSphere* sphere,
    const float* direction)
{
    float times[12];
    int count=0;
    for (int index=0;index<6;++index)
    {
        float firstTime,secondTime;
        if (FindSpherePlaneSweepTimes(&firstTime,&secondTime,&Planes[index],sphere,direction))
        {
            if (firstTime>=0.0f)
                times[count++]=firstTime;
            if (secondTime>=0.0f)
                times[count++]=secondTime;
        }
    }
    bool intersects=false;
    for (int index=0;index<count;++index)
    {
        const float time=times[index];
        ShadowBoundingSphere shifted=*sphere;
        const float deltaY=static_cast<float>(time*direction[1]);
        const float deltaZ=static_cast<float>(time*direction[2]);
        shifted.Centre[0]=static_cast<float>(time*direction[0]+sphere->Centre[0]);
        shifted.Centre[1]=sphere->Centre[1]+deltaY;
        shifted.Centre[2]=sphere->Centre[2]+deltaZ;
        shifted.Radius=static_cast<float>(sphere->Radius*1.1000000238418579f);
        intersects=static_cast<bool>(intersects|IntersectsSphere(&shifted));
    }
    return intersects;
}

// PC006C9680..006C9778. The result convention of this PC frustum is
// outside0, fully inside1, intersecting2 (different from eVisibleState).
int ShadowCullingFrustum::ClassifyBox(const ShadowBoundingBox* bounds)
{
    bool partial=false;
    for (int index=0;index<6;++index)
    {
        const bVector4& plane=Planes[index];
        const unsigned int mask=SignMasks[index];
        const float farZ=(mask&4)?bounds->Minimum[2]:bounds->Maximum[2];
        const float farY=(mask&2)?bounds->Minimum[1]:bounds->Maximum[1];
        const float farX=(mask&1)?bounds->Minimum[0]:bounds->Maximum[0];
        const float nearZ=(mask&4)?bounds->Maximum[2]:bounds->Minimum[2];
        const float nearY=(mask&2)?bounds->Maximum[1]:bounds->Minimum[1];
        const float nearX=(mask&1)?bounds->Maximum[0]:bounds->Minimum[0];
        const float distance=farX*plane.x
            +farZ*plane.z+farY*plane.y+plane.w;
        if (distance<0.0f)
            return 0;
        if (nearX*plane.x
            +nearZ*plane.z+nearY*plane.y+plane.w<0.0f)
            partial=true;
    }
    return partial?2:1;
}

// PC006D7A40..006D7B0A. The native code repeats maximum.x for all three
// upper coordinates. The duplicate reads are not replaced by an ideal box.
bool IsShadowBoundsVisible(const bVector3* minimum,const bVector3* maximum)
{
    if (!shadowCullingEnabled)
        return true;
    ShadowBoundingBox bounds;
    bounds.Minimum[0]=minimum->x;
    bounds.Minimum[1]=minimum->y;
    bounds.Minimum[2]=minimum->z;
    bounds.Maximum[0]=maximum->x;
    bounds.Maximum[1]=maximum->x;
    bounds.Maximum[2]=maximum->x;
    const int result=shadowCullingFrustum.ClassifyBox(&bounds);
    if (result==1 || result==2)
        return true;
    ShadowBoundingSphere sphere(&bounds);
    const float direction[3]={shadowSweepDirection[0]*-1.0f,
        shadowSweepDirection[1]*-1.0f,shadowSweepDirection[2]*-1.0f};
    const bool intersects=shadowCullingFrustum.IntersectsSweptSphere(&sphere,direction);
    if (intersects)
        ++sweptShadowVisibilityCount;
    return intersects;
}
