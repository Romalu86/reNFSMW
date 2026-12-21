#pragma once
#include "../../../indep/src/ecstasy/Ecstasy.hpp"
#include "../../../indep/src/ecstasy/eEnvMap.hpp"
struct IDirect3DSurface9;

// The PC table's actual416-byte records: five complete64-byte matrices,
// followed by six16-byte clipping planes. The first three transform names
// follow their observed multiplication/projection roles. The alternate pair
// and clipping-plane identifiers are provisional PC names, recorded separately.
struct __declspec(align(16)) eViewPlatInfo
{
    bMatrix4 WorldViewMatrix;
    bMatrix4 ViewScreenMatrix;
    bMatrix4 WorldScreenMatrix;
    bMatrix4 AlternateViewScreenMatrix;
    bMatrix4 AlternateWorldScreenMatrix;
    bVector4 FrustumPlanes[6];
    // Original method spelling; the final bool is an observed PC argument.
    void CalculateViewMatricies(eView* view,float nearOverride,float farOverride,
                               float unused,bool buildPlanes);
};

// Full native28-byte render-target record, independently read from its
// eleven-case initializer and D3D SetRenderTarget/SetDepthStencil/viewport use.
// ViewID, surface names and Enabled are provisional PC field spellings.
struct eRenderTarget
{
    int ID;
    int ViewID;
    IDirect3DSurface9* ColourSurface;
    IDirect3DSurface9* DepthSurface;
    int Enabled;
    unsigned int FrameWidth;
    unsigned int FrameHeight;
};

extern eViewPlatInfo ViewPlatInfoTable[24];
extern eRenderTarget RenderTargets[11];
extern Camera FlailerCamera;
extern Camera Player1Camera;
extern Camera Player2Camera;
extern Camera Player1RVMCamera;
extern Camera SpecularCamera;
extern Camera ShadowMapCameras[3];
extern bMatrix4 environmentLightingMatrix;
void BuildGraphicsLookAtMatrix(bMatrix4* output,const bVector3* eye,
                               const bVector3* target,const bVector3* up);

static_assert(sizeof(eViewPlatInfo) == 0x1A0, "native view platform table stride");
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(eRenderTarget) == 28, "native render target stride");
static_assert(sizeof(eView) == 112, "native eView array stride");
#endif
