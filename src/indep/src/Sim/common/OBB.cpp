#include "../OBB.h"
#include "../../../libs/support/utility/UVector.h"
#include <cmath>
#include <cstring>


OBB::OBB()
{}


OBB::~OBB()
{}


void OBB::Reset(const UMath::Matrix4& orientation, const UMath::Vector3& pos, const UMath::Vector3& dimensions)
{
    shape=BOX;
    position.x=pos.x;position.y=pos.y;position.z=pos.z;
    dimension.x=dimensions.x;dimension.y=dimensions.y;dimension.z=dimensions.z;
    normal[0].x=orientation.v0.x;
    const float firstExtentX=static_cast<float>(normal[0].x)*dimension.x;
    normal[0].y=orientation.v0.y;normal[0].z=orientation.v0.z;
    normal[1].x=orientation.v1.x;normal[1].y=orientation.v1.y;normal[1].z=orientation.v1.z;
    normal[2].x=orientation.v2.x;normal[2].y=orientation.v2.y;
    const float lastNormalZ=orientation.v2.z;
    extent[0].x=static_cast<float>(firstExtentX);
    const float firstExtentY=static_cast<float>(normal[0].y)*dimension.x;
    normal[2].z=lastNormalZ;
    collision_normal.w=0.0f;
    collision_point.w=0.0f;
    extent[0].y=static_cast<float>(firstExtentY);
    best_projected_interval=-100000.0f;
    extent[0].z=static_cast<float>(static_cast<float>(dimension.x)*normal[0].z);
    extent[1].x=static_cast<float>(static_cast<float>(dimension.y)*normal[1].x);
    extent[1].y=static_cast<float>(static_cast<float>(normal[1].y)*dimension.y);
    extent[1].z=static_cast<float>(static_cast<float>(normal[1].z)*dimension.y);
    extent[2].x=static_cast<float>(static_cast<float>(dimension.z)*normal[2].x);
    extent[2].y=static_cast<float>(static_cast<float>(dimension.z)*normal[2].y);
    extent[2].z=static_cast<float>(static_cast<float>(dimension.z)*normal[2].z);
}


void OBB::Reset(const UMath::Vector3& pos, float radius)
{
    shape=SPHERE;
    normal[0]=UMath::Vector4::kIdentity;
    normal[1]=UMath::Vector4::kIdentity;
    normal[2]=UMath::Vector4::kIdentity;
    extent[0]=UMath::Vector4::kIdentity;
    extent[1]=UMath::Vector4::kIdentity;
    extent[2]=UMath::Vector4::kIdentity;
    const float x=pos.x,y=pos.y,z=pos.z;
    position.x=x;position.y=y;position.z=z;position.w=1.0f;
    dimension.z=radius;dimension.x=radius;dimension.w=radius;dimension.y=radius;
    collision_normal.w=0.0f;collision_point.w=0.0f;
    best_projected_interval=-100000.0f;
}


bool OBB::CheckOBBOverlap(OBB* other)
{
    if (shape!=BOX||other->shape!=BOX)
        return CheckOBBOverlapAndFindIntersection(other);
    for (int cycle=0;cycle<2;++cycle)
    {
        OBB* a=cycle==0?this:other;
        OBB* b=cycle==0?other:this;
        const long double dx=static_cast<float>(a->position.x)-b->position.x;
        const long double dy=static_cast<float>(a->position.y)-b->position.y;
        const float dz=static_cast<float>(static_cast<float>(a->position.z)-b->position.z);
        for (int index=0;index<3;++index)
        {
            const int axis=index==1?2:(index==2?1:0);
            const UMath::Vector4& n=a->normal[axis];
            const float size=axis==0?a->dimension.x:(axis==1?a->dimension.y:a->dimension.z);
            long double separation=std::fabs((static_cast<float>(n.z)*dz+static_cast<float>(n.y)*dy)+dx*n.x)-size;
            separation-=std::fabs((static_cast<float>(n.y)*b->extent[0].y+static_cast<float>(n.z)*b->extent[0].z)+static_cast<float>(n.x)*b->extent[0].x);
            separation-=std::fabs((static_cast<float>(n.y)*b->extent[1].y+static_cast<float>(n.z)*b->extent[1].z)+static_cast<float>(n.x)*b->extent[1].x);
            separation-=std::fabs((static_cast<float>(n.z)*b->extent[2].z+static_cast<float>(n.x)*b->extent[2].x)+static_cast<float>(n.y)*b->extent[2].y);
            if (separation>0.0f)
                return false;
        }
    }
    return true;
}


bool OBB::CheckOBBOverlapAndFindIntersection(OBB* other)
{
    const char firstShape=shape;
    best_projected_interval=-100000.0f;
    if (firstShape==BOX)
    {
        if (other->shape==BOX)
            return BoxVsBox(this,other,this);
        if (other->shape==SPHERE)
            return SphereVsBox(other,this,this);
    }
    else if (firstShape==SPHERE)
    {
        if (other->shape==SPHERE)
            return SphereVsSphere(this,other,this);
        if (other->shape==BOX)
            return SphereVsBox(this,other,this);
    }
    return false;
}


bool OBB::BoxVsBox(OBB* obbA, OBB* obbB, OBB* result)
{
    for (int cycle=0;cycle<2;++cycle)
    {
        OBB* a=cycle==0?obbA:obbB;
        OBB* b=cycle==0?obbB:obbA;
        for (int index=0;index<3;++index)
        {
            const int axis=index==1?2:(index==2?1:0);
            UMath::Vector4 n;
            n.x=a->normal[axis].x;n.y=a->normal[axis].y;n.z=a->normal[axis].z;
            const long double dx=static_cast<long double>(a->position.x)-b->position.x;
            const long double dy=static_cast<long double>(a->position.y)-b->position.y;
            const long double dz=static_cast<long double>(a->position.z)-b->position.z;
            long double projected=(dz*n.z+dx*n.x)+dy*n.y;
            UMath::Vector4 point;
            point.x=b->position.x;point.y=b->position.y;point.z=b->position.z;
            // Native MOV copies an otherwise possibly uninitialized w as bits.
            std::memcpy(&point.w,&b->position.w,sizeof(float));
            if (projected<0.0f)
                projected=-projected;
            else
            { n.x=-n.x;n.y=-n.y;n.z=-n.z; }
            const float size=axis==0?a->dimension.x:(axis==1?a->dimension.y:a->dimension.z);
            projected-=size;
            float interval=0.0f;
            for (int side=0;side<3;++side)
            {
                const UMath::Vector4& e=b->extent[side];
                const long double dot=(static_cast<long double>(n.y)*e.y+static_cast<long double>(n.z)*e.z)+static_cast<long double>(n.x)*e.x;
                interval=static_cast<float>((side==0?projected:static_cast<long double>(interval))-std::fabs(dot));
                // The first sign test reloads the explicitly rounded native store.
                const long double signValue=side==0?static_cast<long double>(static_cast<float>(dot)):dot;
                if (signValue>0.0f)
                {
                    point.x=static_cast<float>(static_cast<long double>(point.x)-e.x);
                    point.y=static_cast<float>(static_cast<long double>(point.y)-e.y);
                    point.z=static_cast<float>(static_cast<long double>(point.z)-e.z);
                }
                else if (signValue<0.0f)
                {
                    point.x=static_cast<float>(static_cast<long double>(point.x)+e.x);
                    point.y=static_cast<float>(static_cast<long double>(point.y)+e.y);
                    point.z=static_cast<float>(static_cast<long double>(point.z)+e.z);
                }
            }
            if (interval>0.0f)
                return false;
            if (interval>result->best_projected_interval)
            {
                result->best_projected_interval=interval;
                result->collision_point.x=point.x;result->collision_point.y=point.y;result->collision_point.z=point.z;
                std::memcpy(&result->collision_point.w,&point.w,sizeof(float));
                if (result==a)
                { result->collision_normal.x=n.x;result->collision_normal.y=n.y;result->collision_normal.z=n.z; }
                else
                { result->collision_normal.x=-n.x;result->collision_normal.y=-n.y;result->collision_normal.z=-n.z; }
            }
        }
    }
    return true;
}


bool OBB::SphereVsBox(OBB* sphereA, OBB* boxB, OBB* result)
{
    UMath::Vector3 rPos;
    rPos.x=static_cast<float>(static_cast<long double>(sphereA->position.x)-boxB->position.x);
    rPos.y=static_cast<float>(static_cast<long double>(sphereA->position.y)-boxB->position.y);
    rPos.z=static_cast<float>(static_cast<long double>(sphereA->position.z)-boxB->position.z);
    const float radius=sphereA->dimension.x;
    result->collision_point=UMath::Vector4::kIdentity;
    float dists[3],abs_dists[3],penetration[3];
    for (int axis=0;axis<3;++axis)
    {
        const UMath::Vector4& n=boxB->normal[axis];
        const float size=axis==0?boxB->dimension.x:(axis==1?boxB->dimension.y:boxB->dimension.z);
        const long double dot=(static_cast<long double>(rPos.y)*n.y+static_cast<long double>(rPos.x)*n.x)+static_cast<long double>(rPos.z)*n.z;
        dists[axis]=static_cast<float>(dot);
        const long double absolute=dot<0.0f?-dot:dot;
        abs_dists[axis]=static_cast<float>(absolute);
        const long double bound=static_cast<long double>(size)+radius;
        if (absolute>=bound)
            return false;
        penetration[axis]=static_cast<float>(absolute-bound);
    }
    if (abs_dists[0]<boxB->dimension.x&&abs_dists[1]<boxB->dimension.y&&abs_dists[2]<boxB->dimension.z)
    {
        int axis=0;
        if (penetration[1]>penetration[0])axis=1;
        if (penetration[2]>penetration[axis])axis=2;
        const UMath::Vector4& n=boxB->normal[axis];
        const float sign=dists[axis]>0.0f?-1.0f:1.0f;
        result->penetration_depth=penetration[axis];
        result->collision_normal.x=static_cast<float>(static_cast<long double>(sign)*n.x);
        result->collision_normal.y=static_cast<float>(static_cast<long double>(sign)*n.y);
        result->collision_normal.z=static_cast<float>(static_cast<long double>(sign)*n.z);
        const long double offset=(static_cast<long double>(radius)+penetration[axis])*sign;
        result->collision_point.x=static_cast<float>(offset*n.x+sphereA->position.x);
        result->collision_point.y=static_cast<float>(offset*n.y+sphereA->position.y);
        result->collision_point.z=static_cast<float>(offset*n.z+sphereA->position.z);
    }
    else
    {
        for (int axis=0;axis<3;++axis)
        {
            const float size=axis==0?boxB->dimension.x:(axis==1?boxB->dimension.y:boxB->dimension.z);
            if (abs_dists[axis]>=size)
            {
                const UMath::Vector4& n=boxB->normal[axis];
                const float sign=dists[axis]>0.0f?-1.0f:1.0f;
                const long double offset=(static_cast<long double>(penetration[axis])+radius)*sign;
                result->collision_point.x=static_cast<float>(offset*n.x+result->collision_point.x);
                result->collision_point.y=static_cast<float>(offset*n.y+result->collision_point.y);
                result->collision_point.z=static_cast<float>(offset*n.z+result->collision_point.z);
            }
        }
        const long double x=result->collision_point.x,y=result->collision_point.y,z=result->collision_point.z;
        const float squared=static_cast<float>((x*x+y*y)+z*z);
        const long double length=rsqrt(squared);
        const float storedLength=static_cast<float>(length);
        if (length>radius||storedLength==0.0f)
            return false;
        result->penetration_depth=static_cast<float>(static_cast<long double>(storedLength)-radius);
        PcNormalizeUMathVector4(result->collision_point,result->collision_normal);
        result->collision_point.x=static_cast<float>(static_cast<long double>(sphereA->position.x)+result->collision_point.x);
        result->collision_point.y=static_cast<float>(static_cast<long double>(result->collision_point.y)+sphereA->position.y);
        result->collision_point.z=static_cast<float>(static_cast<long double>(result->collision_point.z)+sphereA->position.z);
    }
    if (result!=sphereA)
    {
        result->collision_normal.x=static_cast<float>(static_cast<long double>(result->collision_normal.x)*-1.0f);
        result->collision_normal.y=static_cast<float>(static_cast<long double>(result->collision_normal.y)*-1.0f);
        result->collision_normal.z=static_cast<float>(static_cast<long double>(result->collision_normal.z)*-1.0f);
    }
    return true;
}


#pragma optimize("s", on)
bool OBB::SphereVsSphere(OBB* a, OBB* b, OBB* result)
{
    UMath::Vector3 rPos;
    rPos.x=static_cast<float>(static_cast<float>(a->position.x)-b->position.x);
    rPos.y=static_cast<float>(static_cast<float>(a->position.y)-b->position.y);
    rPos.z=static_cast<float>(static_cast<float>(a->position.z)-b->position.z);
    const float squared=static_cast<float>((static_cast<float>(rPos.y)*rPos.y+static_cast<float>(rPos.z)*rPos.z)+static_cast<float>(rPos.x)*rPos.x);
    const float length=rsqrt(squared);
    const float radius_total=static_cast<float>(static_cast<float>(a->dimension.x)+b->dimension.x);
    if (length==0.0f)
    {
        result->collision_normal.x=0.0f;result->collision_normal.y=-1.0f;result->collision_normal.z=0.0f;
        // These three native stores all target+70. Preserve the observed PC bug.
        result->collision_point.x=a->position.x;
        result->collision_point.x=static_cast<float>(static_cast<float>(a->dimension.x)+a->position.y);
        result->collision_point.x=a->position.z;
        result->penetration_depth=-a->dimension.x;
    }
    else
    {
        if (!(length<radius_total))
            return false;
        UMath::Vector3 normalized;
        PcNormalizeUMathVector3(rPos,normalized);
        result->collision_normal.x=normalized.x;result->collision_normal.y=normalized.y;result->collision_normal.z=normalized.z;
        const float penetration=static_cast<float>(length)-radius_total;
        result->penetration_depth=static_cast<float>(penetration);
        const float offset=penetration+b->dimension.x;
        result->collision_point.x=static_cast<float>(offset*result->collision_normal.x+b->position.x);
        result->collision_point.y=static_cast<float>(offset*result->collision_normal.y+b->position.y);
        result->collision_point.z=static_cast<float>(offset*result->collision_normal.z+b->position.z);
    }
    if (a==result)
    {
        result->collision_normal.x=static_cast<float>(static_cast<float>(result->collision_normal.x)*-1.0f);
        result->collision_normal.y=static_cast<float>(static_cast<float>(result->collision_normal.y)*-1.0f);
        result->collision_normal.z=static_cast<float>(static_cast<float>(result->collision_normal.z)*-1.0f);
    }
    // Native006ECAA8 unconditionally XORs AL after the contact writes.
    return false;
}
#pragma optimize("", on)

