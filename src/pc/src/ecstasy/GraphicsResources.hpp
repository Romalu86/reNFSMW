#pragma once
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d9.h>
#include "eViewPlat.hpp"

// Actual PC resource stores. Descriptive names and this counterpart path are
// provisional; the native creation/release interfaces establish their types.
extern HWND gameWindow;
extern IDirect3D9* direct3D;
extern IDirect3DDevice9* graphicsDevice;
extern unsigned int eFrameCounter;
extern unsigned int selectedGraphicsAdapter;
extern int ScreenWidth, ScreenHeight;
extern IUnknown* additionalBackBufferResource;
extern IDirect3DSurface9* backBufferSurface;
extern IDirect3DSurface9* backBufferDepthSurface;
extern IDirect3DCubeTexture9* environmentCubeTexture;
extern IDirect3DCubeTexture9* environmentCubeStagingTexture;
extern IDirect3DSurface9* environmentCubeSurfaces[6];
extern IDirect3DSurface9* environmentCubeDepthSurfaces[6];
extern IDirect3DTexture9* roadReflectionTexture;
extern IDirect3DSurface9* roadReflectionSurface;
extern IDirect3DTexture9* alternateRoadReflectionTexture;
extern IDirect3DSurface9* alternateRoadReflectionSurface;
extern IDirect3DSurface9* roadReflectionDepthSurface;
extern IDirect3DTexture9* rearViewTexture;
extern IDirect3DSurface9* rearViewSurface;
extern IDirect3DSurface9* rearViewDepthSurface;
extern IDirect3DTexture9* auxiliaryRearViewTexture;
extern IDirect3DSurface9* auxiliaryRearViewSurface;
extern IDirect3DTexture9* shadowColourTexture;
extern IDirect3DSurface9* shadowColourSurface;
extern IDirect3DTexture9* shadowDepthTexture;
extern IDirect3DSurface9* shadowDepthSurface;
extern IDirect3DTexture9* postProcessTextures[2];
extern IDirect3DSurface9* postProcessSurfaces[2];
extern IDirect3DTexture9* downsampleTextures[4];
extern IDirect3DSurface9* downsampleSurfaces[4];
extern IDirect3DTexture9* sceneCaptureTexture;
extern IDirect3DSurface9* sceneCaptureSurface;
extern IDirect3DSurface9* multisampleSceneCaptureSurface;
extern IDirect3DVertexBuffer9* postProcessGridVertices;
extern IDirect3DIndexBuffer9* postProcessGridIndices;
extern eRenderTarget* currentRenderTarget;
class GraphicsEffect;
extern GraphicsEffect* currentGraphicsEffect;
extern unsigned int pcVideoSettingsWords[33];
extern unsigned int pcMaximumVideoSettingsWords[33];
extern int shadowDepthFormatMode, auxiliaryRearViewMode;
extern bool cubeMapsSupported, renderTargetsInitialized;
extern unsigned int environmentMapSize, rearViewWidth, rearViewHeight;
extern D3DFORMAT environmentColourFormat, environmentDepthFormat;
extern D3DFORMAT reflectionColourFormat, reflectionDepthFormat;

HRESULT AcquireBackBufferSurfaces();
void CreateRoadReflectionResources();
void CreateRearViewResources();
void CreateEnvironmentMapResources();
HRESULT CreateShadowMapResources();
void ReleaseShadowMapResources();
void ReleaseInitialRenderTargetResources();
unsigned int GetShadowMapWidth();
unsigned int GetShadowMapHeight();
void InitializeRenderTargets();
void CreateRenderTargetResources();
void ReleaseRenderTargetResources();
void ReleasePostProcessingResources();
void SelectRenderTarget(eRenderTarget* target, int clear);
void ShutdownGraphicsAndFileQueues();

// Independently read native boundaries. These declarations retain the calls
// while their complete dependency families are restored in the same PC lane.
void CreatePostProcessingResources();               //006C2E60
void ReleaseGraphicsEffects();                      //006C5D20
void ReleaseAllTextureResources();                  //006DE040
void ReleaseAllGeometryResources();                 //006DDCA0
void FlushGraphicsSubmission();                     //006E2F50
void FinishRenderTargetCreation();                  //006C3A30, exact RET
void BeginRenderTargetCleanup();                    //006C3A40, exact RET

extern int postProcessWidth, postProcessHeight;
extern D3DFORMAT postProcessFormat, sceneCaptureFormat;
extern int downsampleWidths[4], downsampleHeights[4];
extern bool postProcessLookupsInitialized;
extern IDirect3DTexture9* postProcessLookupTexture;
extern IDirect3DTexture9* verticalLookupTexture;
extern IDirect3DTexture9* pairedLookupTexture;
extern IDirect3DTexture9* horizontalLookupTexture;
extern D3DFORMAT postProcessLookupFormat, pairedLookupFormat, horizontalLookupFormat;
extern unsigned int postProcessLookupSize, verticalLookupHeight;
extern unsigned int pairedLookupWidth, horizontalLookupWidth;
void CreatePostProcessGrid();

extern int captureMode, captureSequenceRequested, captureSingleRequested;
void CaptureBackBuffer(const char* filename);
void UpdateFrameCapture();
void SelectPostProcessTone();
