#pragma once
#include "../../libs/support/utility/UMath.h"
#include "../../libs/support/utility/UCrc.h"
#include "WSurfaceTypes.h"
namespace Attrib { class Collection; }
struct WCollisionTri {
    UMath::Vector3 fPt0; const Attrib::Collection* fSurfaceRef; // PC+0C; provisional name in R20 database.
    UMath::Vector3 fPt1; unsigned int fFlags;
    UMath::Vector3 fPt2; WSurface fSurface; unsigned short PAD;
    void PcGetNormal(UMath::Vector3*) const; // actual native00402690; exact original member binding pending.
    void GetNormalVU(UMath::Vector3*) const;
    void GetNormal(UMath::Vector3*) const;
    void GetCP(UMath::Vector3&) const;
    float MinY() const;
    bool PointInShaft(const UMath::Vector3*,float*) const;
};


inline float WCollisionTri::MinY() const
{
    const float minimum=fPt0.y<fPt1.y?fPt0.y:fPt1.y;
    return minimum<fPt2.y?minimum:fPt2.y;
}

extern "C" void v3unit(const UMath::Vector3*,UMath::Vector3*);

// Native00402690..004027B7. First edge differences remain extended during cross product.
inline void WCollisionTri::PcGetNormal(UMath::Vector3* norm) const
{
    const float x=fPt1.x-fPt0.x;
    const float y=fPt1.y-fPt0.y;
    const float z=fPt1.z-fPt0.z;
    const float otherX=fPt0.x-fPt2.x;
    const float otherY=fPt0.y-fPt2.y;
    const float otherZ=fPt0.z-fPt2.z;
    UMath::Vector3 normal;
    normal.x=static_cast<float>(y*otherZ-z*otherY);
    normal.y=static_cast<float>(z*otherX-x*otherZ);
    normal.z=static_cast<float>(x*otherY-y*otherX);
    if(normal.x==0.0f && normal.y==0.0f && normal.z==0.0f)
    {
        norm->x=0.0f;norm->y=1.0f;norm->z=0.0f;
    }
    else v3unit(&normal,norm);
    if(norm->y<0.0f)
    {
        norm->x=-norm->x;norm->y=-norm->y;norm->z=-norm->z;
    }
    if(norm->y>=0.99989998340606689453125f) norm->y=0.99989998340606689453125f;
}
