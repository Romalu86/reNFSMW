#include "../../../indep/src/ecstasy/EcstasyData.hpp"
#include "../../../pc/src/ecstasy/eViewPlat.hpp"
#include <cmath>

extern int ScreenWidth,ScreenHeight;

eVisibleState eViewPlatInterface::GetVisibleStateSB(const bVector3* position,bMatrix4* local_world)
{
    for (unsigned index=0;index<sizeof(PlatInfo->FrustumPlanes)/sizeof(PlatInfo->FrustumPlanes[0]);++index)
    {
        const bVector4& plane=PlatInfo->FrustumPlanes[index];
        const float distance = plane.z*position->z
            + plane.x*position->x
            + plane.y*position->y + plane.w;
        if (!(distance > 0.0f)) return EVISIBLESTATE_NOT;
    }
    return EVISIBLESTATE_FULL;
}

int eViewPlatInterface::GetPixelWidth() { return ScreenWidth; }

int eViewPlatInterface::GetPixelHeight() { return ScreenHeight; }

void TransformBound(bMatrix4* mat,bVector3* minimum,bVector3* maximum)
{
    float min_x=mat->v3.x,min_y=mat->v3.y,min_z=mat->v3.z;
    float max_x=mat->v3.x,max_y=mat->v3.y,max_z=mat->v3.z;
    const bVector4* rows=&mat->v0;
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
