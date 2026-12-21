#include "../../../indep/src/ecstasy/EcstasyData.hpp"
#include "../../../pc/src/ecstasy/eViewPlat.hpp"
#include <cmath>

extern int ScreenWidth,ScreenHeight;

eVisibleState eViewPlatInterface::GetVisibleStateSB(const bVector3* world_position,bMatrix4*)
{
    for (unsigned index=0;index<sizeof(PlatInfo->FrustumPlanes)/sizeof(PlatInfo->FrustumPlanes[0]);++index)
    {
        const bVector4& plane=PlatInfo->FrustumPlanes[index];
        const float distance = plane.z*world_position->z
            + plane.x*world_position->x
            + plane.y*world_position->y + plane.w;
        if (!(distance > 0.0f)) return EVISIBLESTATE_NOT;
    }
    return EVISIBLESTATE_FULL;
}

// PC006BE6B0..006BE6B6; PS2 GetPixelWidth__18eViewPlatInterface.
int eViewPlatInterface::GetPixelWidth() { return ScreenWidth; }

// PC006BE6C0..006BE6C6; PS2 GetPixelHeight__18eViewPlatInterface.
int eViewPlatInterface::GetPixelHeight() { return ScreenHeight; }

// PC006BE800..006BE8ED; PS2 TransformBound__FP8bMatrix4P8bVector3T1.
void TransformBound(bMatrix4* matrix,bVector3* minimum,bVector3* maximum)
{
    float min_x=matrix->v3.x,min_y=matrix->v3.y,min_z=matrix->v3.z;
    float max_x=matrix->v3.x,max_y=matrix->v3.y,max_z=matrix->v3.z;
    const bVector4* rows=&matrix->v0;
    const float* lower=&minimum->x;
    const float* upper=&maximum->x;
    int i=3;
    do
    {
        float a=*lower*rows->x,b=*upper*rows->x;
        if (a<b) { min_x+=a;max_x+=b; } else { min_x+=b;max_x+=a; }
        a=*lower*rows->y;b=*upper*rows->y;
        if (a<b) { min_y+=a;max_y+=b; } else { min_y+=b;max_y+=a; }
        a=*lower*rows->z;b=*upper*rows->z;
        if (a<b) { min_z+=a;max_z+=b; } else { min_z+=b;max_z+=a; }
        ++lower;++upper;++rows;
    } while (--i);
    minimum->x=min_x;minimum->y=min_y;minimum->z=min_z;
    maximum->x=max_x;maximum->y=max_y;maximum->z=max_z;
}

// PC006CF2B0..006CF3FD; original own eViewPlat.cpp scope00CE846C.
eVisibleState eViewPlatInterface::GetVisibleStateSB(const bVector3* aabb_min,
    const bVector3* aabb_max,bMatrix4* local_world)
{
    bVector3 minimum,maximum,centre,extent;
    minimum.x=aabb_min->x;minimum.y=aabb_min->y;minimum.z=aabb_min->z;
    maximum.x=aabb_max->x;maximum.y=aabb_max->y;maximum.z=aabb_max->z;
    if (local_world)
        TransformBound(local_world,&minimum,&maximum);
    centre.x=(maximum.x+minimum.x)*0.5f;
    centre.y=(maximum.y+minimum.y)*0.5f;
    centre.z=(maximum.z+minimum.z)*0.5f;
    extent.x=maximum.x-centre.x;
    extent.y=maximum.y-centre.y;
    extent.z=maximum.z-centre.z;
    bool partial=false;
    for (int index=0;index<6;++index)
    {
        const bVector4& plane=PlatInfo->FrustumPlanes[index];
        const float radius=std::fabs(plane.y)*extent.y
            +std::fabs(plane.z)*extent.z
            +std::fabs(plane.x)*extent.x;
        const float distance=centre.y*plane.y
            +centre.z*plane.z
            +centre.x*plane.x+plane.w;
        if (distance+radius<0.0f)
            return EVISIBLESTATE_NOT;
        if (distance-radius<0.0f)
            partial=true;
    }
    return partial?EVISIBLESTATE_PARTIAL:EVISIBLESTATE_FULL;
}
