#pragma once
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/libs/support/utility/UStandard.h"
#include "../../../dependencies/DirectX9/D3DX26Math.hpp"

typedef UTL::Std::NativeVector<D3DXVECTOR3,UTL::Std::StlAllocator<D3DXVECTOR3> > ShadowPointVector;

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

extern ShadowCullingFrustum shadowCullingFrustum;
extern bMatrix4* shadowCullingTransform;
extern float shadowSweepDirection[3];
extern int shadowCullingEnabled,renderingShadowPass;
extern unsigned int sweptShadowVisibilityCount;
bool IsShadowBoundsVisible(const bVector3* minimum,const bVector3* maximum);
