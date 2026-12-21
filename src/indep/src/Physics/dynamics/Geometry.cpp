#include "../../physics/dynamics/collision.h"
#include "../../../bware/inc/bMath.hpp"
#include <cmath>
namespace Dynamics { namespace Collision {

// Native00487500..004875A1. The original helper name and source binding
// are unconfirmed; its x87 result remains extended until the caller spills it.
static long double CalculateSphereExitDistance(const UMath::Vector3& center,float radius,
    const UMath::Vector3& point,const UMath::Vector3& direction)
{
    const long double x=static_cast<long double>(point.x)-center.x;
    const long double y=static_cast<long double>(point.y)-center.y;
    const long double z=static_cast<long double>(point.z)-center.z;
    const float b=static_cast<float>(2.0L*((z*direction.z+y*direction.y)+x*direction.x));
    const long double c=((x*x+z*z)+y*y)-static_cast<long double>(radius)*radius;
    if (c>=0.0L)
        return 0.0L;
    const long double discriminant=static_cast<long double>(b)*b-4.0L*c;
    const float roundedDiscriminant=static_cast<float>(discriminant);
    if (!(discriminant>=0.0L))
        return 0.0L;
    return (static_cast<long double>(rsqrt(roundedDiscriminant))-b)*0.5L;
}
Geometry::Geometry() : mShape(UNKNOWN) {}
Geometry::Geometry(const UMath::Matrix4& orient,const UMath::Vector3& position,const UMath::Vector3& dimension,Shape shape,const UMath::Vector3& delta)
{ Set(orient,position,dimension,shape,delta); }
void Geometry::Move(const UMath::Vector3& delta)
{
    mPosition.x+=delta.x;mPosition.y+=delta.y;mPosition.z+=delta.z;
    mDelta.x+=delta.x;mDelta.y+=delta.y;mDelta.z+=delta.z;
}
void Geometry::Set(const UMath::Matrix4& orient,const UMath::Vector3& position,const UMath::Vector3& dimension,Shape shape,const UMath::Vector3& delta)
{
    mShape=static_cast<unsigned short>(shape);
    if(shape==SPHERE)
    {
        mNormal[0]=UMath::Vector4::kIdentity;mNormal[1]=UMath::Vector4::kIdentity;mNormal[2]=UMath::Vector4::kIdentity;
        mExtent[0]=UMath::Vector4::kIdentity;mExtent[1]=UMath::Vector4::kIdentity;mExtent[2]=UMath::Vector4::kIdentity;
        mPosition.x=position.x;mPosition.y=position.y;mPosition.z=position.z;mPosition.w=1.0f;
        float radius=dimension.y>dimension.z?dimension.y:dimension.z;
        if(dimension.x>radius)radius=dimension.x;
        mDimension[2]=radius;mDimension[1]=radius;mDimension[0]=radius;
        mDelta=delta;
    }
    else if(shape==BOX)
    {
        mPosition.x=position.x;mPosition.y=position.y;mPosition.z=position.z;
        mDimension[0]=dimension.x;mDimension[1]=dimension.y;mDimension[2]=dimension.z;
        mDelta=delta;
        mNormal[0].x=orient.v0.x;mNormal[0].y=orient.v0.y;mNormal[0].z=orient.v0.z;
        mExtent[0].x=mDimension[0]*mNormal[0].x;mExtent[0].y=mDimension[0]*mNormal[0].y;mExtent[0].z=mDimension[0]*mNormal[0].z;
        mNormal[1].x=orient.v1.x;mNormal[1].y=orient.v1.y;mNormal[1].z=orient.v1.z;
        mExtent[1].x=mDimension[1]*mNormal[1].x;mExtent[1].y=mDimension[1]*mNormal[1].y;mExtent[1].z=mDimension[1]*mNormal[1].z;
        mNormal[2].x=orient.v2.x;mNormal[2].y=orient.v2.y;mNormal[2].z=orient.v2.z;
        mExtent[2].x=mDimension[2]*mNormal[2].x;mExtent[2].y=mDimension[2]*mNormal[2].y;mExtent[2].z=mDimension[2]*mNormal[2].z;
    }
    else mShape=UNKNOWN;
    mCollision_normal.w=0.0f;mCollision_point.w=0.0f;mPenetratesOther=0;mOverlap=-100000.0f;
}
bool Geometry::BoxVsSphere(const Geometry* a,const Geometry* b,Geometry* result)
{ return SphereVsBox(b,a,result); }

// Native004879B0..00488244, including the moving face/edge refinement.
bool Geometry::BoxVsBox(const Geometry* GeometryA,const Geometry* GeometryB,Geometry* result)
{
    const Geometry* penetrated=0;
    float best_interval=-100000.0f;
    int best_normal_index=-1;
    UMath::Vector4 best_penetrated_normal = {};
    const int index_map[3]={0,2,1};
    for (int cycle=0;cycle<2;++cycle)
    {
        const Geometry* a=cycle ? GeometryB : GeometryA;
        const Geometry* b=cycle ? GeometryA : GeometryB;
        const long double a_vel[3]={
            static_cast<long double>(a->mDelta.x)-b->mDelta.x,
            static_cast<long double>(a->mDelta.y)-b->mDelta.y,
            static_cast<long double>(a->mDelta.z)-b->mDelta.z};
        const long double rel_position[3]={
            static_cast<long double>(a->mPosition.x)-b->mPosition.x,
            static_cast<long double>(a->mPosition.y)-b->mPosition.y,
            static_cast<float>(static_cast<long double>(a->mPosition.z)-b->mPosition.z)};
        const UMath::Vector3 rel_position_prev={
            static_cast<float>(rel_position[0]-a_vel[0]),
            static_cast<float>(rel_position[1]-a_vel[1]),
            static_cast<float>(rel_position[2]-a_vel[2])};
        for (int a_lp=0;a_lp<3;++a_lp)
        {
            const int penetrated_index=index_map[a_lp];
            UMath::Vector4 penetrated_normal=a->mNormal[penetrated_index];
            UMath::Vector4 collision_point=b->mPosition;
            const long double previousProjection=
                (static_cast<long double>(rel_position_prev.z)*penetrated_normal.z
                 +static_cast<long double>(rel_position_prev.y)*penetrated_normal.y)
                 +static_cast<long double>(rel_position_prev.x)*penetrated_normal.x;
            if (previousProjection<0.0L)
            {
                penetrated_normal.x=-penetrated_normal.x;
                penetrated_normal.y=-penetrated_normal.y;
                penetrated_normal.z=-penetrated_normal.z;
            }
            long double projected_interval=
                ((rel_position[2]*penetrated_normal.z+rel_position[1]*penetrated_normal.y)
                  +rel_position[0]*penetrated_normal.x)-a->mDimension[penetrated_index];
            for (int b_normal_index=0;b_normal_index<3;++b_normal_index)
            {
                const UMath::Vector4& b_extent=b->mExtent[b_normal_index];
                const long double extentProjection=
                    (static_cast<long double>(penetrated_normal.x)*b_extent.x
                     +static_cast<long double>(penetrated_normal.y)*b_extent.y)
                     +static_cast<long double>(penetrated_normal.z)*b_extent.z;
                projected_interval=static_cast<float>(projected_interval-std::fabs(extentProjection));
                const long double signProjection=b_normal_index ? extentProjection
                    : static_cast<long double>(static_cast<float>(extentProjection));
                if (signProjection<0.0L)
                {
                    collision_point.x-=b_extent.x;
                    collision_point.y-=b_extent.y;
                    collision_point.z-=b_extent.z;
                }
                else if (signProjection>0.0L)
                {
                    collision_point.x+=b_extent.x;
                    collision_point.y+=b_extent.y;
                    collision_point.z+=b_extent.z;
                }
            }
            if (projected_interval>0.0L)
                return false;
            const long double interval=projected_interval-
                ((a_vel[2]*penetrated_normal.z+a_vel[0]*penetrated_normal.x)
                  +a_vel[1]*penetrated_normal.y);
            if (interval>best_interval)
            {
                best_interval=static_cast<float>(interval);
                result->mOverlap=static_cast<float>(projected_interval);
                result->mCollision_point=collision_point;
                best_penetrated_normal=penetrated_normal;
                penetrated=a;
                best_normal_index=penetrated_index;
                if (result!=a)
                {
                    result->mCollision_normal.x=-penetrated_normal.x;
                    result->mCollision_normal.y=-penetrated_normal.y;
                    result->mCollision_normal.z=-penetrated_normal.z;
                    result->mPenetratesOther=1;
                }
                else
                {
                    result->mCollision_normal.x=penetrated_normal.x;
                    result->mCollision_normal.y=penetrated_normal.y;
                    result->mCollision_normal.z=penetrated_normal.z;
                    result->mPenetratesOther=0;
                }
            }
        }
    }
    if (!penetrated || best_normal_index<0)
        return false;
    const int joinedfaces[3][2]={{1,2},{0,2},{0,1}};
    const Geometry* penetrator=penetrated==GeometryA ? GeometryB : GeometryA;
    UMath::Vector4& cpoint=result->mCollision_point;
    const UMath::Vector3 p_vel={
        penetrated->mDelta.x-penetrator->mDelta.x,
        penetrated->mDelta.y-penetrator->mDelta.y,
        penetrated->mDelta.z-penetrator->mDelta.z};
    const UMath::Vector3 r_cpoint={cpoint.x-penetrated->mPosition.x,
        cpoint.y-penetrated->mPosition.y,cpoint.z-penetrated->mPosition.z};
    const UMath::Vector3 r_cpoint_prev={r_cpoint.x+p_vel.x,
        r_cpoint.y+p_vel.y,r_cpoint.z+p_vel.z};
    int passed=0;
    for (int pi=0;pi<2;++pi)
    {
        const int p_normal_index=joinedfaces[best_normal_index][pi];
        UMath::Vector4 p_normal=penetrated->mNormal[p_normal_index];
        if ((static_cast<long double>(p_normal.z)*r_cpoint_prev.z
             +static_cast<long double>(p_normal.y)*r_cpoint_prev.y)
             +static_cast<long double>(p_normal.x)*r_cpoint_prev.x<0.0L)
        {
            p_normal.x*=-1.0f;p_normal.y*=-1.0f;p_normal.z*=-1.0f;
        }
        const float dim=penetrated->mDimension[p_normal_index];
        if ((static_cast<long double>(p_normal.z)*r_cpoint.z
             +static_cast<long double>(p_normal.y)*r_cpoint.y)
             +static_cast<long double>(p_normal.x)*r_cpoint.x<=dim)
        {
            ++passed;
            continue;
        }
        UMath::Vector4 plane_point;
        plane_point.x=static_cast<float>(static_cast<long double>(p_normal.x)*dim+penetrated->mPosition.x);
        plane_point.y=static_cast<float>(static_cast<long double>(p_normal.y)*dim+penetrated->mPosition.y);
        plane_point.z=static_cast<float>(static_cast<long double>(p_normal.z)*dim+penetrated->mPosition.z);
        const UMath::Vector3 arm={cpoint.x-penetrator->mPosition.x,
            cpoint.y-penetrator->mPosition.y,cpoint.z-penetrator->mPosition.z};
        for (int edge_index=0;edge_index<3;++edge_index)
        {
            const UMath::Vector4& edgeNormal=penetrator->mNormal[edge_index];
            const long double edge_len=-2.0L*
                ((static_cast<long double>(arm.z)*edgeNormal.z
                  +static_cast<long double>(arm.y)*edgeNormal.y)
                  +static_cast<long double>(arm.x)*edgeNormal.x);
            UMath::Vector4 edge_start;
            edge_start.x=static_cast<float>(edge_len*edgeNormal.x+cpoint.x);
            edge_start.y=static_cast<float>(edge_len*edgeNormal.y+cpoint.y);
            edge_start.z=static_cast<float>(edge_len*edgeNormal.z+cpoint.z);
            UMath::Vector4 edge_intersection;
            if (!PcIntersectPlaneSegment(reinterpret_cast<const bVector3*>(&plane_point),
                reinterpret_cast<const bVector3*>(&cpoint),
                reinterpret_cast<const bVector3*>(&p_normal),
                reinterpret_cast<bVector3*>(&edge_intersection),
                reinterpret_cast<const bVector3*>(&edge_start)))
                continue;
            const UMath::Vector3 r_edgepoint={
                edge_intersection.x-penetrated->mPosition.x,
                edge_intersection.y-penetrated->mPosition.y,
                edge_intersection.z-penetrated->mPosition.z};
            const long double projectedDistance=-
                ((static_cast<long double>(best_penetrated_normal.z)*r_edgepoint.z
                  +static_cast<long double>(best_penetrated_normal.y)*r_edgepoint.y)
                  +static_cast<long double>(best_penetrated_normal.x)*r_edgepoint.x);
            const float savedProjected=static_cast<float>(projectedDistance);
            const long double overlap=projectedDistance-penetrated->mDimension[best_normal_index];
            if (!(overlap<0.0L))
                continue;
            const UMath::Vector3 r_edgepoint_prev={r_edgepoint.x+p_vel.x,
                r_edgepoint.y+p_vel.y,r_edgepoint.z+p_vel.z};
            int fi=0;
            for (;fi<2;++fi)
            {
                const int face=joinedfaces[p_normal_index][fi];
                long double dist=savedProjected;
                if (face!=best_normal_index)
                {
                    const UMath::Vector4& normal=penetrated->mNormal[face];
                    dist=(static_cast<long double>(r_edgepoint.y)*normal.y
                          +static_cast<long double>(r_edgepoint.z)*normal.z)
                          +static_cast<long double>(r_edgepoint.x)*normal.x;
                    if ((static_cast<long double>(r_edgepoint_prev.y)*normal.y
                         +static_cast<long double>(r_edgepoint_prev.z)*normal.z)
                         +static_cast<long double>(r_edgepoint_prev.x)*normal.x<0.0L)
                        dist*=-1.0L;
                }
                if (dist>penetrated->mDimension[face])
                    break;
            }
            if (fi==2)
            {
                result->mOverlap=static_cast<float>(overlap);
                // Native copies all four words, although the plane helper
                // writes only xyz of this temporary.
                cpoint=edge_intersection;
                return true;
            }
        }
    }
    return passed==2;
}

// Native0048B5D0..0048BF4C. Both swept edge and zero-volume face paths
// retain their original comparisons and distinct collision-point choices.
bool Geometry::SphereVsBox(const Geometry* sphereA,const Geometry* boxB,Geometry* result)
{
    const float radius=sphereA->mDimension[0];
    const UMath::Vector3 sphere_vel={sphereA->mDelta.x-boxB->mDelta.x,
        sphereA->mDelta.y-boxB->mDelta.y,sphereA->mDelta.z-boxB->mDelta.z};
    const UMath::Vector3 sphere_rpos={sphereA->mPosition.x-boxB->mPosition.x,
        sphereA->mPosition.y-boxB->mPosition.y,sphereA->mPosition.z-boxB->mPosition.z};
    result->mCollision_point=UMath::Vector4::kIdentity;
    result->mCollision_normal=UMath::Vector4::kIdentity;
    const UMath::Vector3 sphere_rpos_prev={sphere_rpos.x-sphere_vel.x,
        sphere_rpos.y-sphere_vel.y,sphere_rpos.z-sphere_vel.z};
    float area_box[3];
    area_box[0]=static_cast<float>(static_cast<long double>(boxB->mDimension[2])*boxB->mDimension[1]*4.0L);
    area_box[1]=static_cast<float>(static_cast<long double>(boxB->mDimension[2])*boxB->mDimension[0]*4.0L);
    const long double lastArea=static_cast<long double>(boxB->mDimension[0])*boxB->mDimension[1]*4.0L;
    area_box[2]=static_cast<float>(lastArea);
    const float volume_box=static_cast<float>(lastArea*area_box[1]*area_box[0]);
    float dists[3],prev_dists[3],normal_dir[3],penetration[3],prev_penetration[3];
    int in=0;
    for (int a_lp=0;a_lp<3;++a_lp)
    {
        const UMath::Vector4& normal=boxB->mNormal[a_lp];
        const long double previousProjection=
            (static_cast<long double>(sphere_rpos_prev.z)*normal.z
             +static_cast<long double>(sphere_rpos_prev.y)*normal.y)
             +static_cast<long double>(sphere_rpos_prev.x)*normal.x;
        normal_dir[a_lp]=previousProjection>0.0L ? 1.0f : -1.0f;
        dists[a_lp]=static_cast<float>(
            ((static_cast<long double>(sphere_rpos.z)*normal.z
              +static_cast<long double>(sphere_rpos.y)*normal.y)
              +static_cast<long double>(sphere_rpos.x)*normal.x)*normal_dir[a_lp]);
        const long double previousDistance=previousProjection*normal_dir[a_lp];
        prev_dists[a_lp]=static_cast<float>(previousDistance);
        if (!(static_cast<long double>(boxB->mDimension[a_lp])+radius>dists[a_lp]))
            return false;
        if (dists[a_lp]<=boxB->mDimension[a_lp])
            ++in;
        penetration[a_lp]=static_cast<float>(boxB->mDimension[a_lp]
            -(static_cast<long double>(dists[a_lp])-radius));
        prev_penetration[a_lp]=static_cast<float>(boxB->mDimension[a_lp]
            -(previousDistance-radius));
    }
    UMath::Vector4 rel_collision_point=UMath::Vector4::kZero;
    float crossed_planes[3]={0.0f,0.0f,0.0f};
    int count=0;
    if (in<3)
    {
        for (int a_lp=0;a_lp<3;++a_lp)
        {
            if (prev_dists[a_lp]>boxB->mDimension[a_lp])
            {
                crossed_planes[a_lp]=1.0f;
                ++count;
                const long double arm=(static_cast<long double>(penetration[a_lp])-radius)*normal_dir[a_lp];
                rel_collision_point.x=static_cast<float>(arm*boxB->mNormal[a_lp].x+rel_collision_point.x);
                rel_collision_point.y=static_cast<float>(arm*boxB->mNormal[a_lp].y+rel_collision_point.y);
                rel_collision_point.z=static_cast<float>(arm*boxB->mNormal[a_lp].z+rel_collision_point.z);
            }
        }
    }
    if (in<3 && count>0)
    {
        result->mCollision_point.x=rel_collision_point.x+sphereA->mPosition.x;
        result->mCollision_point.y=rel_collision_point.y+sphereA->mPosition.y;
        result->mCollision_point.z=rel_collision_point.z+sphereA->mPosition.z;
        const UMath::Vector3 point_0={sphereA->mPosition.x-sphere_vel.x,
            sphereA->mPosition.y-sphere_vel.y,sphereA->mPosition.z-sphere_vel.z};
        const UMath::Vector3 v={sphereA->mPosition.x-point_0.x,
            sphereA->mPosition.y-point_0.y,sphereA->mPosition.z-point_0.z};
        const long double w[3]={static_cast<long double>(result->mCollision_point.x)-point_0.x,
            static_cast<long double>(result->mCollision_point.y)-point_0.y,
            static_cast<long double>(result->mCollision_point.z)-point_0.z};
        const float velocitySquared=static_cast<float>(
            (static_cast<long double>(v.x)*v.x+static_cast<long double>(v.z)*v.z)
            +static_cast<long double>(v.y)*v.y);
        const float projectedMotion=static_cast<float>((w[0]*v.x+w[2]*v.z)+w[1]*v.y);
        if (velocitySquared>1.0e-6f && projectedMotion<velocitySquared && projectedMotion>0.0f)
        {
            const long double t=static_cast<long double>(projectedMotion)/velocitySquared;
            const UMath::Vector3 point_c={
                static_cast<float>(static_cast<long double>(v.x)*t+point_0.x),
                static_cast<float>(static_cast<long double>(v.y)*t+point_0.y),
                static_cast<float>(static_cast<long double>(v.z)*t+point_0.z)};
            const long double distanceX=static_cast<long double>(point_c.x)-result->mCollision_point.x;
            const long double distanceY=static_cast<long double>(point_c.y)-result->mCollision_point.y;
            const long double distanceZ=static_cast<long double>(point_c.z)-result->mCollision_point.z;
            const float distanceSquared=static_cast<float>((distanceX*distanceX+distanceY*distanceY)+distanceZ*distanceZ);
            const long double rr_xx=static_cast<long double>(radius)*radius-distanceSquared;
            const float roundedRadiusDifference=static_cast<float>(rr_xx);
            if (rr_xx<1.0e-6f)
                return false;
            if (volume_box<=0.0f)
            {
                int a_lp=0;
                for (;a_lp<3;++a_lp)
                    if (static_cast<long double>(crossed_planes[a_lp])*area_box[a_lp]>0.0L)
                        break;
                if (a_lp==3)
                    return false;
                result->mCollision_normal.x=normal_dir[a_lp]*boxB->mNormal[a_lp].x;
                result->mCollision_normal.y=normal_dir[a_lp]*boxB->mNormal[a_lp].y;
                result->mCollision_normal.z=normal_dir[a_lp]*boxB->mNormal[a_lp].z;
                result->mOverlap=-penetration[a_lp];
            }
            else
            {
                const float f=rsqrt(roundedRadiusDifference);
                const long double inverseLength=1.0L/rsqrt(velocitySquared);
                const long double norm_motion_x=static_cast<long double>(v.x)*inverseLength;
                const float norm_motion_y=static_cast<float>(static_cast<long double>(v.y)*inverseLength);
                const float norm_motion_z=static_cast<float>(static_cast<long double>(v.z)*inverseLength);
                const long double point_t_x=norm_motion_x*(-f)+point_c.x;
                const long double point_t_y=static_cast<long double>(norm_motion_y)*(-f)+point_c.y;
                const float point_t_z=static_cast<float>(static_cast<long double>(norm_motion_z)*(-f)+point_c.z);
                result->mCollision_normal.x=static_cast<float>(point_t_x-result->mCollision_point.x);
                result->mCollision_normal.y=static_cast<float>(point_t_y-result->mCollision_point.y);
                result->mCollision_normal.z=point_t_z-result->mCollision_point.z;
                UMath::Vector3& normal=reinterpret_cast<UMath::Vector3&>(result->mCollision_normal);
                PcNormalizeUMathVector3(normal,normal);
                result->mOverlap=static_cast<float>(static_cast<long double>(rsqrt(distanceSquared))-radius);
            }
        }
        else if (volume_box<=0.0f)
        {
            const long double distanceSquared=
                ((static_cast<long double>(rel_collision_point.x)*rel_collision_point.x
                  +static_cast<long double>(rel_collision_point.w)*rel_collision_point.w)
                  +static_cast<long double>(rel_collision_point.z)*rel_collision_point.z)
                  +static_cast<long double>(rel_collision_point.y)*rel_collision_point.y;
            if (static_cast<long double>(radius)*radius<=distanceSquared)
                return false;
            int a_lp=0;
            for (;a_lp<3;++a_lp)
                if (static_cast<long double>(crossed_planes[a_lp])*area_box[a_lp]>0.0L)
                    break;
            if (a_lp==3)
                return false;
            result->mCollision_normal.x=normal_dir[a_lp]*boxB->mNormal[a_lp].x;
            result->mCollision_normal.y=normal_dir[a_lp]*boxB->mNormal[a_lp].y;
            result->mCollision_normal.z=normal_dir[a_lp]*boxB->mNormal[a_lp].z;
            result->mCollision_point.x=rel_collision_point.x+sphereA->mPosition.x;
            result->mCollision_point.y=rel_collision_point.y+sphereA->mPosition.y;
            result->mCollision_point.z=rel_collision_point.z+sphereA->mPosition.z;
            const UMath::Vector3 dd={result->mCollision_normal.x*-1.0f,
                result->mCollision_normal.y*-1.0f,result->mCollision_normal.z*-1.0f};
            const long double f=CalculateSphereExitDistance(
                reinterpret_cast<const UMath::Vector3&>(sphereA->mPosition),radius,
                reinterpret_cast<const UMath::Vector3&>(result->mCollision_point),dd);
            if (f<=1.0e-6f)
                return false;
            result->mOverlap=static_cast<float>(-f);
        }
        else
        {
            UMath::Vector3 colldir;
            PcNormalizeUMathVector3(reinterpret_cast<const UMath::Vector3&>(rel_collision_point),colldir);
            const long double length=rsqrt(static_cast<float>(
                (static_cast<long double>(rel_collision_point.x)*rel_collision_point.x
                 +static_cast<long double>(rel_collision_point.z)*rel_collision_point.z)
                 +static_cast<long double>(rel_collision_point.y)*rel_collision_point.y));
            const long double permitted=
                ((static_cast<long double>(colldir.x)*sphere_vel.x
                  +static_cast<long double>(colldir.y)*sphere_vel.y)
                  +static_cast<long double>(colldir.z)*sphere_vel.z)+radius;
            if (length>permitted || length<=1.0e-6f)
                return false;
            const long double overlap=
                ((static_cast<long double>(colldir.x)*rel_collision_point.x
                  +static_cast<long double>(colldir.z)*rel_collision_point.z)
                  +static_cast<long double>(colldir.y)*rel_collision_point.y)-radius;
            result->mOverlap=static_cast<float>(overlap);
            if (overlap>=0.0L)
                return false;
            result->mCollision_point.x=rel_collision_point.x+sphereA->mPosition.x;
            result->mCollision_point.y=rel_collision_point.y+sphereA->mPosition.y;
            result->mCollision_point.z=rel_collision_point.z+sphereA->mPosition.z;
            result->mCollision_normal.x=colldir.x*-1.0f;
            result->mCollision_normal.y=colldir.y*-1.0f;
            result->mCollision_normal.z=colldir.z*-1.0f;
        }
        if (result->mOverlap>=0.0f)
            return false;
    }
    else
    {
        int nearestface=-1;
        bool considerSecond=true;
        if (area_box[0]>0.0f)
        {
            nearestface=0;
            if (!(prev_penetration[1]<prev_penetration[0]))
                considerSecond=false;
        }
        if (considerSecond && area_box[1]>0.0f)
            nearestface=1;
        if (nearestface==-1 || prev_penetration[2]<prev_penetration[nearestface])
            if (area_box[2]>0.0f)
                nearestface=2;
        if (nearestface==-1)
            return false;
        result->mCollision_normal.x=normal_dir[nearestface]*boxB->mNormal[nearestface].x;
        result->mCollision_normal.y=normal_dir[nearestface]*boxB->mNormal[nearestface].y;
        result->mCollision_normal.z=normal_dir[nearestface]*boxB->mNormal[nearestface].z;
        result->mOverlap=-penetration[nearestface];
        result->mCollision_point.x=static_cast<float>(
            static_cast<long double>(penetration[nearestface])*result->mCollision_normal.x+sphereA->mPosition.x);
        result->mCollision_point.y=static_cast<float>(
            static_cast<long double>(penetration[nearestface])*result->mCollision_normal.y+sphereA->mPosition.y);
        result->mCollision_point.z=static_cast<float>(
            static_cast<long double>(penetration[nearestface])*result->mCollision_normal.z+sphereA->mPosition.z);
    }
    if (result!=sphereA)
    {
        result->mCollision_normal.x*=-1.0f;
        result->mCollision_normal.y*=-1.0f;
        result->mCollision_normal.z*=-1.0f;
        result->mPenetratesOther=1;
    }
    else
        result->mPenetratesOther=0;
    return true;
}

// Native0048BF50..0048C0D8. The repeated x stores in the coincident-center
// branch are present in the supplied executable and intentionally preserved.
bool Geometry::SphereVsSphere(const Geometry* a,const Geometry* b,Geometry* result)
{
    const UMath::Vector3 rPos={a->mPosition.x-b->mPosition.x,
        a->mPosition.y-b->mPosition.y,a->mPosition.z-b->mPosition.z};
    const float distance=rsqrt(static_cast<float>(
        (static_cast<float>(rPos.y)*rPos.y+static_cast<float>(rPos.z)*rPos.z)
        +static_cast<float>(rPos.x)*rPos.x));
    const float radius_total=a->mDimension[0]+b->mDimension[0];
    if (distance==0.0f)
    {
        result->mCollision_normal.x=0.0f;
        result->mCollision_normal.y=-1.0f;
        result->mCollision_normal.z=0.0f;
        result->mCollision_point.x=a->mPosition.x;
        result->mCollision_point.x=a->mDimension[0]+a->mPosition.y;
        result->mCollision_point.x=a->mPosition.z;
        result->mOverlap=-a->mDimension[0];
    }
    else
    {
        if (!(distance<radius_total))
            return false;
        PcNormalizeUMathVector3(rPos,reinterpret_cast<UMath::Vector3&>(result->mCollision_normal));
        const long double overlap=static_cast<float>(distance)-radius_total;
        result->mOverlap=static_cast<float>(overlap);
        const long double arm=overlap+b->mDimension[0];
        result->mCollision_point.x=static_cast<float>(arm*result->mCollision_normal.x+b->mPosition.x);
        result->mCollision_point.y=static_cast<float>(arm*result->mCollision_normal.y+b->mPosition.y);
        result->mCollision_point.z=static_cast<float>(arm*result->mCollision_normal.z+b->mPosition.z);
    }
    if (result==a)
        result->mPenetratesOther=1;
    else
    {
        result->mPenetratesOther=0;
        result->mCollision_normal.x*=-1.0f;
        result->mCollision_normal.y*=-1.0f;
        result->mCollision_normal.z*=-1.0f;
    }
    return true;
}
bool Geometry::FindIntersection(const Geometry* a,const Geometry* b,Geometry* result)
{
    // Original local name algos: raw FDR7/00A164C8, PC table00895408.
    static bool (*algos[MAXSHAPES][MAXSHAPES])(const Geometry*,const Geometry*,Geometry*)=
    { {0,0,0},{0,BoxVsBox,BoxVsSphere},{0,SphereVsBox,SphereVsSphere} };
    result->mCollision_normal.w=0.0f;result->mCollision_point.w=0.0f;
    result->mOverlap=-100000.0f;result->mPenetratesOther=0;
    if(!algos[a->mShape][b->mShape])return false;
    return algos[a->mShape][b->mShape](a,b,result);
}
}}
