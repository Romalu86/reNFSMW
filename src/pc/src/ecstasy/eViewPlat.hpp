#pragma once
#include "../../../indep/src/ecstasy/Ecstasy.hpp"
#include "../../../indep/src/ecstasy/eEnvMap.hpp"
struct IDirect3DSurface9;

struct __declspec(align(16)) eViewPlatInfo
{
    bMatrix4 WorldViewMatrix;
    bMatrix4 ViewScreenMatrix;
    bMatrix4 WorldScreenMatrix;
    bMatrix4 AlternateViewScreenMatrix;
    bMatrix4 AlternateWorldScreenMatrix;
    bVector4 FrustumPlanes[6];

    void CalculateViewMatricies(eView* view,float nearOverride,float farOverride,
                               float unused,bool buildPlanes);
};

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
