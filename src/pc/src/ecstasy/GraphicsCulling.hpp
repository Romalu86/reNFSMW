#pragma once
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/libs/support/utility/UStandard.h"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"

typedef UTL::Std::NativeVector<D3DXVECTOR3,UTL::Std::StlAllocator<D3DXVECTOR3> > ShadowPointVector;

// Native compact XYZ bounds and sphere used by the PC shadow pass. These
// are actual24/16-byte values, independent of the original16-byte bVector3.
struct ShadowBoundingBox
{
    float Minimum[3],Maximum[3];
    ShadowBoundingBox() {}
    explicit ShadowBoundingBox(const ShadowPointVector* points);
    void IncludePoint(const D3DXVECTOR3* point);
};
struct ShadowBoundingSphere
{
    float Centre[3],Radius;
    explicit ShadowBoundingSphere(const ShadowBoundingBox* bounds);
};

// Six planes, six sign masks and eight compact corners are independently
// written by006C8CD0.006E493E copies all54DWORDs into the shared object.
class ShadowCullingFrustum
{
public:
    bVector4 Planes[6];
    unsigned int SignMasks[6];
    float Corners[8][3];
    ShadowCullingFrustum();
    explicit ShadowCullingFrustum(const bMatrix4* matrix);
    int ClassifyBox(const ShadowBoundingBox* bounds);
    bool IntersectsSphere(const ShadowBoundingSphere* sphere);
    bool IntersectsSweptSphere(const ShadowBoundingSphere* sphere,const float* direction);
};
static_assert(sizeof(ShadowBoundingBox)==24,"Native compact shadow box");
static_assert(sizeof(ShadowBoundingSphere)==16,"Native shadow sphere");
static_assert(sizeof(ShadowCullingFrustum)==216,"Native whole frustum copy");

extern ShadowCullingFrustum shadowCullingFrustum;
extern bMatrix4* shadowCullingTransform;
extern float shadowSweepDirection[3];
extern int shadowCullingEnabled,renderingShadowPass;
extern unsigned int sweptShadowVisibilityCount;
bool IsShadowBoundsVisible(const bVector3* minimum,const bVector3* maximum);
