#include "../../../indep/src/Identifiers/GraphicsValues.hpp"
#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#include <C99Format.h>
#include "GraphicsResources.hpp"
#include "GraphicsSubmission.hpp"
#include "../../../indep/src/misc/bFile.hpp"
#include <cstring>

#pragma bss_seg(push, ".bss$822")
HWND gameWindow;
#pragma bss_seg(pop)
IDirect3D9* direct3D;
#pragma bss_seg(".bss$458")
IDirect3DDevice9* graphicsDevice;
#pragma bss_seg()

#pragma bss_seg(".bss$455")
unsigned int eFrameCounter;
#pragma bss_seg()
unsigned int selectedGraphicsAdapter;

#pragma bss_seg(".bss$439")
IUnknown* additionalBackBufferResource;
#pragma bss_seg()
#pragma bss_seg(".bss$440")
IDirect3DSurface9* backBufferSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$441")
IDirect3DSurface9* backBufferDepthSurface;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$V05")
IDirect3DCubeTexture9* environmentCubeTexture;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$V05")
IDirect3DSurface9* environmentCubeSurfaces[6];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$V05")
IDirect3DSurface9* environmentCubeDepthSurfaces[6];
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$V05")
IDirect3DCubeTexture9* environmentCubeStagingTexture;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$444")
IDirect3DSurface9* roadReflectionSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$445")
IDirect3DTexture9* roadReflectionTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$105")
IDirect3DSurface9* alternateRoadReflectionSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$106")
IDirect3DTexture9* alternateRoadReflectionTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$447")
IDirect3DSurface9* roadReflectionDepthSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$448")
IDirect3DTexture9* rearViewTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$449")
IDirect3DSurface9* rearViewSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$450")
IDirect3DSurface9* rearViewDepthSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$109")
IDirect3DTexture9* auxiliaryRearViewTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$108")
IDirect3DSurface9* auxiliaryRearViewSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$469")
IDirect3DSurface9* shadowColourSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$470")
IDirect3DTexture9* shadowColourTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$471")
IDirect3DSurface9* shadowDepthSurface;
#pragma bss_seg()
#pragma bss_seg(".bss$472")
IDirect3DTexture9* shadowDepthTexture;
#pragma bss_seg()
#pragma bss_seg(".bss$088")
IDirect3DSurface9* postProcessSurfaces[2];
#pragma bss_seg()
#pragma bss_seg(".bss$089")
IDirect3DTexture9* postProcessTextures[2];
#pragma bss_seg()
#pragma bss_seg(".bss$436")
IDirect3DSurface9* downsampleSurfaces[4];
#pragma bss_seg()
#pragma bss_seg(".bss$434")
IDirect3DTexture9* downsampleTextures[4];
#pragma bss_seg()
IDirect3DSurface9* sceneCaptureSurface;
IDirect3DTexture9* sceneCaptureTexture;
IDirect3DSurface9* multisampleSceneCaptureSurface;
#pragma bss_seg(push, ".bss$V04")
IDirect3DVertexBuffer9* postProcessGridVertices;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$V04")
IDirect3DIndexBuffer9* postProcessGridIndices;
#pragma bss_seg(pop)

#pragma data_seg(push, ".data$D10")
unsigned int pcVideoSettingsWords[33] = { 1, 132, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0 };
unsigned int pcMaximumVideoSettingsWords[33] = { 1, 132, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0, 0, 0, 0 };
#pragma data_seg(pop)
#pragma bss_seg(".bss$463")
int shadowDepthFormatMode;
#pragma bss_seg()
#pragma bss_seg(".bss$107")
int auxiliaryRearViewMode;
#pragma bss_seg()
bool cubeMapsSupported = true;
bool renderTargetsInitialized;
unsigned int environmentMapSize = 256;
#pragma data_seg(push, ".data$557")
unsigned int rearViewWidth = 256, rearViewHeight = 256;
#pragma data_seg(pop)
D3DFORMAT environmentColourFormat = D3DFMT_A8R8G8B8;
D3DFORMAT environmentDepthFormat = D3DFMT_D16;
#pragma data_seg(push, ".data$555")
D3DFORMAT reflectionColourFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$556")
D3DFORMAT reflectionDepthFormat = D3DFMT_D16;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$V02")
eRenderTarget* currentRenderTarget;
#pragma bss_seg(pop)
#pragma bss_seg(".bss$467")
GraphicsEffect* currentGraphicsEffect;
#pragma bss_seg()

void FinishRenderTargetCreation() {}
void BeginRenderTargetCleanup() {}

HRESULT AcquireBackBufferSurfaces()
{
    additionalBackBufferResource = 0;
    graphicsDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBufferSurface);
    return graphicsDevice->GetDepthStencilSurface(&backBufferDepthSurface);
}

void CreateRoadReflectionResources()
{
    unsigned int width, height;
    HRESULT result;
    if (pcVideoSettingsWords[9])
    {
        width = 320;
        height = 240;
        result = graphicsDevice->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET,
            reflectionColourFormat, D3DPOOL_DEFAULT, &roadReflectionTexture, 0);
    }
    else
    {
        width = height = 1;
        result = graphicsDevice->CreateTexture(width, height, 1, 0,
            reflectionColourFormat, D3DPOOL_MANAGED, &roadReflectionTexture, 0);
        if (result != 0)
            goto failed;
        D3DLOCKED_RECT locked;
        if (roadReflectionTexture->LockRect(0, &locked, 0, 0) == 0)
        {
            *static_cast<unsigned int*>(locked.pBits) = ROAD_REFLECTION_FALLBACK_COLOUR;
            roadReflectionTexture->UnlockRect(0);
        }
    }
    if (result != 0)
        goto failed;
    if (roadReflectionTexture->GetSurfaceLevel(0, &roadReflectionSurface) != 0)
        goto failed;
    if (graphicsDevice->CreateDepthStencilSurface(width, height, reflectionDepthFormat,
            D3DMULTISAMPLE_NONE, 0, FALSE, &roadReflectionDepthSurface, 0) != 0)
        goto failed;
    if (static_cast<int>(pcMaximumVideoSettingsWords[9]) == 3 && pcVideoSettingsWords[9])
    {
        if (graphicsDevice->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET,
                reflectionColourFormat, D3DPOOL_DEFAULT,
                &alternateRoadReflectionTexture, 0) != 0)
            goto failed;
        if (alternateRoadReflectionTexture->GetSurfaceLevel(0, &alternateRoadReflectionSurface) != 0)
            goto failed;
    }
    return;
failed:
    pcVideoSettingsWords[9] = 0;
    pcMaximumVideoSettingsWords[9] = 0;
    if (roadReflectionTexture) { roadReflectionTexture->Release(); roadReflectionTexture = 0; }
    if (roadReflectionSurface) { roadReflectionSurface->Release(); roadReflectionSurface = 0; }
    if (roadReflectionDepthSurface) { roadReflectionDepthSurface->Release(); roadReflectionDepthSurface = 0; }
    if (alternateRoadReflectionTexture) { alternateRoadReflectionTexture->Release(); alternateRoadReflectionTexture = 0; }
    if (alternateRoadReflectionSurface) { alternateRoadReflectionSurface->Release(); alternateRoadReflectionSurface = 0; }
}

void CreateRearViewResources()
{
    graphicsDevice->CreateTexture(rearViewWidth, rearViewHeight, 1, D3DUSAGE_RENDERTARGET,
        reflectionColourFormat, D3DPOOL_DEFAULT, &rearViewTexture, 0);
    rearViewTexture->GetSurfaceLevel(0, &rearViewSurface);
    graphicsDevice->CreateDepthStencilSurface(rearViewWidth, rearViewHeight,
        reflectionDepthFormat, D3DMULTISAMPLE_NONE, 0, FALSE, &rearViewDepthSurface, 0);
    if (auxiliaryRearViewMode > 0)
    {
        graphicsDevice->CreateTexture(320, 200, 1, D3DUSAGE_RENDERTARGET,
            reflectionColourFormat, D3DPOOL_DEFAULT, &auxiliaryRearViewTexture, 0);
        auxiliaryRearViewTexture->GetSurfaceLevel(0, &auxiliaryRearViewSurface);
    }
}

void CreateEnvironmentMapResources()
{
    environmentCubeTexture = 0;
    for (int i = 0; i < 6; ++i)
    {
        if (environmentCubeSurfaces[i]) environmentCubeSurfaces[i] = 0;
        if (environmentCubeDepthSurfaces[i]) environmentCubeDepthSurfaces[i] = 0;
    }
    environmentCubeStagingTexture = 0;
    if (cubeMapsSupported)
    {
        const unsigned int size = pcVideoSettingsWords[2] ? environmentMapSize : 16;
        HRESULT result = graphicsDevice->CreateCubeTexture(environmentMapSize, 1, 0,
            environmentColourFormat, D3DPOOL_MANAGED, &environmentCubeStagingTexture, 0);
        if (result != 0)
            goto failed;
        result = graphicsDevice->CreateCubeTexture(size, 1, D3DUSAGE_RENDERTARGET,
            environmentColourFormat, D3DPOOL_DEFAULT, &environmentCubeTexture, 0);
        if (result != 0)
            goto failed;
        for (int i = 0; i < 6; ++i)
        {
            result = environmentCubeTexture->GetCubeMapSurface(
                static_cast<D3DCUBEMAP_FACES>(i), 0, &environmentCubeSurfaces[i]);
            if (result == 0)
            {
                environmentCubeTexture->Release();
                result = graphicsDevice->CreateDepthStencilSurface(size, size,
                    environmentDepthFormat, D3DMULTISAMPLE_NONE, 0, FALSE,
                    &environmentCubeDepthSurfaces[i], 0);
                if (result != 0)
                    goto failed;
            }
        }
        if (result != 0)
            goto failed;
    }
    renderTargetsInitialized = true;
    return;
failed:
    cubeMapsSupported = false;
    pcVideoSettingsWords[2] = 0;
    pcMaximumVideoSettingsWords[2] = 0;
    if (environmentCubeTexture) { environmentCubeTexture->Release(); environmentCubeTexture = 0; }
    for (int i = 0; i < 6; ++i)
    {
        if (environmentCubeSurfaces[i]) environmentCubeSurfaces[i] = 0;
        if (environmentCubeDepthSurfaces[i])
        {
            environmentCubeDepthSurfaces[i]->Release();
            environmentCubeDepthSurfaces[i] = 0;
        }
    }
}

HRESULT CreateShadowMapResources()
{
    if (graphicsDevice->CreateTexture(1024, 1024, 1, D3DUSAGE_RENDERTARGET,
            D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &shadowColourTexture, 0) < 0)
        return E_FAIL;
    if (shadowDepthFormatMode == 1)
    {
        if (graphicsDevice->CreateTexture(1024, 1024, 1, D3DUSAGE_DEPTHSTENCIL,
                D3DFMT_D24S8, D3DPOOL_DEFAULT, &shadowDepthTexture, 0) < 0)
            return E_FAIL;
    }
    else if (shadowDepthFormatMode == 2)
    {
        if (graphicsDevice->CreateTexture(1024, 1024, 1, D3DUSAGE_DEPTHSTENCIL,
                static_cast<D3DFORMAT>(GRAPHICS_KEY_DEPTH_FORMAT_DF16), D3DPOOL_DEFAULT,
                &shadowDepthTexture, 0) < 0)
            return E_FAIL;
    }
    if (shadowColourTexture->GetSurfaceLevel(0, &shadowColourSurface) < 0)
        return E_FAIL;
    if (shadowDepthTexture->GetSurfaceLevel(0, &shadowDepthSurface) < 0)
        return E_FAIL;
    if (!shadowDepthTexture || !shadowDepthSurface)
        return E_FAIL;
    return 0;
}

void ReleaseShadowMapResources()
{
    if (shadowColourTexture) shadowColourTexture->Release();
    if (shadowDepthTexture) shadowDepthTexture->Release();
    if (shadowColourSurface) shadowColourSurface->Release();
    if (shadowDepthSurface) shadowDepthSurface->Release();
}

void ReleaseInitialRenderTargetResources()
{
    if (backBufferDepthSurface) backBufferDepthSurface->Release();
    if (roadReflectionDepthSurface) roadReflectionDepthSurface->Release();
    if (roadReflectionSurface) roadReflectionSurface->Release();
    if (roadReflectionTexture) roadReflectionTexture->Release();
    if (rearViewDepthSurface) rearViewDepthSurface->Release();
    if (rearViewSurface) rearViewSurface->Release();
    if (rearViewTexture) rearViewTexture->Release();
}

unsigned int GetShadowMapWidth() { return 1024; }
unsigned int GetShadowMapHeight() { return 1024; }

void InitializeRenderTargets()
{
    int environmentDetail = pcVideoSettingsWords[2];
    unsigned int cubeSize = environmentMapSize;
    IDirect3DSurface9* backSurface = backBufferSurface;
    unsigned int width = ScreenWidth;
    for (int i = 0; i < 11; ++i)
    {
        eRenderTarget& target = RenderTargets[i];
        target.ID = i;
        switch (i)
        {
        case 0:
            target.DepthSurface = backBufferDepthSurface;
            target.ColourSurface = backSurface;
            target.ViewID = 1;
            target.Enabled = 1;
            target.FrameWidth = width;
            target.FrameHeight = ScreenHeight;
            break;
        case 1:
            target.ColourSurface = roadReflectionSurface;
            target.DepthSurface = roadReflectionDepthSurface;
            target.ViewID = 4;
            target.Enabled = 1;
            target.FrameWidth = 320;
            target.FrameHeight = 240;
            break;
        case 2:
            target.ColourSurface = backSurface;
            target.ViewID = 0;
            target.Enabled = 1;
            target.FrameWidth = width;
            target.FrameHeight = ScreenHeight;
            break;
        case 3:
            target.ColourSurface = rearViewSurface;
            target.DepthSurface = rearViewDepthSurface;
            target.ViewID = 3;
            target.Enabled = 1;
            target.FrameWidth = rearViewWidth;
            target.FrameHeight = rearViewHeight;
            break;
        case 4:
            target.ColourSurface = shadowColourSurface;
            target.DepthSurface = shadowDepthSurface;
            target.ViewID = 15;
            target.Enabled = 1;
            target.FrameWidth = GetShadowMapWidth();
            target.FrameHeight = GetShadowMapHeight();
            environmentDetail = pcVideoSettingsWords[2];
            cubeSize = environmentMapSize;
            backSurface = backBufferSurface;
            width = ScreenWidth;
            break;
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            target.ColourSurface = environmentCubeSurfaces[i - 5];
            target.DepthSurface = environmentCubeDepthSurfaces[i - 5];
            switch (i)
            {
            case 5: target.ViewID = 19; break;
            case 6: target.ViewID = 21; break;
            case 7: target.ViewID = 22; break;
            case 8: target.ViewID = 23; break;
            case 9: target.ViewID = 18; break;
            case 10: target.ViewID = 20; break;
            }
            target.Enabled = 1;
            target.FrameWidth = environmentDetail ? cubeSize : 1;
            target.FrameHeight = environmentDetail ? cubeSize : 1;
            break;
        }
    }
}

void CreateRenderTargetResources()
{
    AcquireBackBufferSurfaces();
    if (static_cast<int>(pcVideoSettingsWords[32]) > 0)
        CreateShadowMapResources();
    CreatePostProcessingResources();
    CreateEnvironmentMapResources();
    CreateRoadReflectionResources();
    CreateRearViewResources();
    InitializeRenderTargets();
    FinishRenderTargetCreation();
    renderTargetsInitialized = true;
}

void ReleaseRenderTargetResources()
{
    BeginRenderTargetCleanup();
    for (int i = 0; i < 11; ++i)
    {
        RenderTargets[i].ID = i;
        if (i == 0)
            RenderTargets[i].DepthSurface->Release();
    }
    for (int i = 0; i < 6; ++i)
        if (environmentCubeDepthSurfaces[i])
        {
            environmentCubeDepthSurfaces[i]->Release();
            environmentCubeDepthSurfaces[i] = 0;
        }
    if (environmentCubeTexture) { environmentCubeTexture->Release(); environmentCubeTexture = 0; }
    if (additionalBackBufferResource) { additionalBackBufferResource->Release(); additionalBackBufferResource = 0; }
    if (backBufferSurface) { backBufferSurface->Release(); backBufferSurface = 0; }
    if (backBufferDepthSurface) { backBufferDepthSurface->Release(); backBufferDepthSurface = 0; }
    if (roadReflectionDepthSurface) { roadReflectionDepthSurface->Release(); roadReflectionDepthSurface = 0; }
    if (roadReflectionSurface) { roadReflectionSurface->Release(); roadReflectionSurface = 0; }
    if (roadReflectionTexture) { roadReflectionTexture->Release(); roadReflectionTexture = 0; }
    if (alternateRoadReflectionSurface) { alternateRoadReflectionSurface->Release(); alternateRoadReflectionSurface = 0; }
    if (alternateRoadReflectionTexture) { alternateRoadReflectionTexture->Release(); alternateRoadReflectionTexture = 0; }
    if (rearViewDepthSurface) { rearViewDepthSurface->Release(); rearViewDepthSurface = 0; }
    if (rearViewSurface) { rearViewSurface->Release(); rearViewSurface = 0; }
    if (rearViewTexture) { rearViewTexture->Release(); rearViewTexture = 0; }
    if (shadowColourTexture) { shadowColourTexture->Release(); shadowColourTexture = 0; }
    if (shadowColourSurface) { shadowColourSurface->Release(); shadowColourSurface = 0; }
    if (shadowDepthTexture) { shadowDepthTexture->Release(); shadowDepthTexture = 0; }
    if (shadowDepthSurface) { shadowDepthSurface->Release(); shadowDepthSurface = 0; }
}

void ReleasePostProcessingResources()
{
    for (int i = 0; i < 2; ++i)
    {
        if (postProcessSurfaces[i]) postProcessSurfaces[i]->Release();
        if (postProcessTextures[i]) postProcessTextures[i]->Release();
        postProcessSurfaces[i] = 0;
        postProcessTextures[i] = 0;
    }
    for (int i = 0; i < 4; ++i)
    {
        if (downsampleSurfaces[i]) { downsampleSurfaces[i]->Release(); downsampleSurfaces[i] = 0; }
        if (downsampleTextures[i]) { downsampleTextures[i]->Release(); downsampleTextures[i] = 0; }
    }
    if (sceneCaptureSurface) { sceneCaptureSurface->Release(); sceneCaptureSurface = 0; }
    if (sceneCaptureTexture) { sceneCaptureTexture->Release(); sceneCaptureTexture = 0; }
    if (multisampleSceneCaptureSurface) { multisampleSceneCaptureSurface->Release(); multisampleSceneCaptureSurface = 0; }
    if (postProcessGridVertices)
    {
        postProcessGridVertices->Release();
        postProcessGridVertices = 0;
        postProcessGridIndices->Release();
        postProcessGridIndices = 0;
    }
    BeginRenderTargetCleanup();
}

void SelectRenderTarget(eRenderTarget* target, int clear)
{
    FlushGraphicsSubmission();
    graphicsDevice->SetRenderTarget(0, target->ColourSurface);
    graphicsDevice->SetDepthStencilSurface(target->DepthSurface);
    if (clear)
    {
        if ((target->ID >= 5 && target->ID <= 10) || target->ID == 1 || target->ID == 3)
            graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, GRAPHICS_TARGET_CLEAR_COLOUR, 1.0f, 0);
        else if (target->ID == 2)
            graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET, GRAPHICS_TARGET_CLEAR_COLOUR, 1.0f, 0);
        else
            graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, GRAPHICS_TARGET_CLEAR_COLOUR, 1.0f, 0);
    }
    D3DVIEWPORT9 viewport;
    viewport.Y = viewport.X = 0;
    viewport.Width = target->FrameWidth;
    viewport.Height = target->FrameHeight;
    viewport.MinZ = 0.0f;
    viewport.MaxZ = 1.0f;
    graphicsDevice->SetViewport(&viewport);
    currentRenderTarget = target;
    currentGraphicsEffect = 0;
}

void ShutdownGraphicsAndFileQueues()
{
    DestroyWindow(gameWindow);
    ReleaseGraphicsEffects();
    ReleaseAllTextureResources();
    ReleaseAllGeometryResources();

    if (RenderTargets[0].DepthSurface)
        ReleaseRenderTargetResources();
    ReleasePostProcessingResources();
    for (int i = 0; i < 4; ++i)
        if (sunOcclusionQueries.Queries[i])
        {
            sunOcclusionQueries.Queries[i]->Release();
            sunOcclusionQueries.Queries[i] = 0;
        }
    graphicsDevice->Release();
    direct3D->Release();
    bCloseFileSystem();
}

int postProcessWidth = -1, postProcessHeight = -1;
D3DFORMAT postProcessFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(push, ".data$D02")
D3DFORMAT sceneCaptureFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(pop)
int downsampleWidths[4];
int downsampleHeights[4];
bool postProcessLookupsInitialized;
IDirect3DTexture9* postProcessLookupTexture;
IDirect3DTexture9* verticalLookupTexture;
IDirect3DTexture9* pairedLookupTexture;
#pragma bss_seg(push, ".bss$V01")
IDirect3DTexture9* horizontalLookupTexture;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$D02")
D3DFORMAT postProcessLookupFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D02")
D3DFORMAT pairedLookupFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D02")
D3DFORMAT horizontalLookupFormat = D3DFMT_A8R8G8B8;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D02")
unsigned int postProcessLookupSize = 32;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D02")
unsigned int verticalLookupHeight = 256;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D02")
unsigned int pairedLookupWidth = 256;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D01")
unsigned int horizontalLookupWidth = 256;
#pragma data_seg(pop)

void CreatePostProcessGrid()
{
    graphicsDevice->CreateVertexBuffer(2400, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
        0, D3DPOOL_DEFAULT, &postProcessGridVertices, 0);
    graphicsDevice->CreateIndexBuffer(972, 0, D3DFMT_INDEX16, D3DPOOL_MANAGED,
        &postProcessGridIndices, 0);
    void* memory = 0;
    postProcessGridIndices->Lock(0, 0, &memory, 0);
    unsigned short* indices = static_cast<unsigned short*>(memory);
    for (int row = 0; row < 9; ++row)
        for (int column = 0; column < 9; ++column)
        {
            const int vertex = row * 10 + column;
            *indices++ = static_cast<unsigned short>(vertex);
            *indices++ = static_cast<unsigned short>(vertex + 10);
            *indices++ = static_cast<unsigned short>(vertex + 11);
            *indices++ = static_cast<unsigned short>(vertex + 11);
            *indices++ = static_cast<unsigned short>(vertex + 1);
            *indices++ = static_cast<unsigned short>(vertex);
        }
    postProcessGridIndices->Unlock();
}

void CreatePostProcessingResources()
{
    postProcessWidth = ScreenWidth;
    postProcessHeight = ScreenHeight;
    const bool fullSize = pcVideoSettingsWords[11] || pcVideoSettingsWords[20] ||
        pcVideoSettingsWords[16] || pcVideoSettingsWords[24] ||
        pcVideoSettingsWords[30] || pcVideoSettingsWords[8];
    const bool capture = pcVideoSettingsWords[12] || pcVideoSettingsWords[19];
    postProcessSurfaces[0] = 0;
    postProcessTextures[0] = 0;
    postProcessSurfaces[1] = 0;
    postProcessTextures[1] = 0;
    if (fullSize)
    {
        for (int i = 0; i < 2; ++i)
        {
            if (graphicsDevice->CreateTexture(postProcessWidth, postProcessHeight, 1,
                    D3DUSAGE_RENDERTARGET, postProcessFormat, D3DPOOL_DEFAULT,
                    &postProcessTextures[i], 0) != 0)
                goto full_size_failed;
            if (postProcessTextures[i]->GetSurfaceLevel(0, &postProcessSurfaces[i]) != 0)
                goto full_size_failed;
            graphicsDevice->SetRenderTarget(0, postProcessSurfaces[i]);
            graphicsDevice->SetDepthStencilSurface(0);
            graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.0f, 0);
        }
        goto full_size_done;
full_size_failed:
        for (int i = 0; i < 2; ++i)
        {
            if (postProcessSurfaces[i]) { postProcessSurfaces[i]->Release(); postProcessSurfaces[i] = 0; }
            if (postProcessTextures[i]) { postProcessTextures[i]->Release(); postProcessTextures[i] = 0; }
        }
        pcVideoSettingsWords[24] = 0;
        pcVideoSettingsWords[16] = 0;
        pcVideoSettingsWords[20] = 0;
        pcVideoSettingsWords[11] = 0;
        pcMaximumVideoSettingsWords[24] = 0;
        pcMaximumVideoSettingsWords[16] = 0;
        pcMaximumVideoSettingsWords[20] = 0;
        pcMaximumVideoSettingsWords[11] = 0;
full_size_done:;
    }
    sceneCaptureTexture = 0;
    sceneCaptureSurface = 0;
    multisampleSceneCaptureSurface = 0;
    if (capture)
    {
        HRESULT result = graphicsDevice->CreateTexture(ScreenWidth, ScreenHeight,
            1, D3DUSAGE_RENDERTARGET, sceneCaptureFormat, D3DPOOL_DEFAULT,
            &sceneCaptureTexture, 0);
        if (result != 0)
            goto capture_failed;
        result = sceneCaptureTexture->GetSurfaceLevel(0, &sceneCaptureSurface);
        if (result == 0)
        {
            graphicsDevice->SetRenderTarget(0, sceneCaptureSurface);
            graphicsDevice->SetDepthStencilSurface(0);
            graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.0f, 0);
        }
        if (static_cast<int>(pcVideoSettingsWords[22]) > 0)
            result = graphicsDevice->CreateRenderTarget(ScreenWidth, ScreenHeight,
                sceneCaptureFormat, D3DMULTISAMPLE_NONMASKABLE, pcVideoSettingsWords[22],
                FALSE, &multisampleSceneCaptureSurface, 0);
        else
            multisampleSceneCaptureSurface = 0;
        if (result != 0)
            goto capture_failed;
        goto capture_done;
capture_failed:
        if (sceneCaptureSurface) { sceneCaptureSurface->Release(); sceneCaptureSurface = 0; }
        if (sceneCaptureTexture) { sceneCaptureTexture->Release(); sceneCaptureTexture = 0; }
        if (multisampleSceneCaptureSurface) { multisampleSceneCaptureSurface->Release(); multisampleSceneCaptureSurface = 0; }
        pcVideoSettingsWords[19] = 0;
        pcVideoSettingsWords[12] = 0;
        pcMaximumVideoSettingsWords[19] = 0;
        pcMaximumVideoSettingsWords[12] = 0;
capture_done:;
    }
    const int width = ScreenWidth;
    const int height = ScreenHeight;
    downsampleHeights[0] = height / 4;
    downsampleHeights[1] = height / 4;
    downsampleHeights[2] = height / 4;
    downsampleWidths[3] = width / 32;
    downsampleWidths[0] = width / 4;
    downsampleWidths[1] = width / 4;
    downsampleWidths[2] = width / 4;
    downsampleHeights[3] = height / 32;
    for (int i = 0; i < 4; ++i)
    {
        downsampleSurfaces[i] = 0;
        downsampleTextures[i] = 0;
    }
    for (int i = 0; i < 4; ++i)
    {
        if (graphicsDevice->CreateTexture(downsampleWidths[i], downsampleHeights[i],
                1, D3DUSAGE_RENDERTARGET, postProcessFormat, D3DPOOL_DEFAULT,
                &downsampleTextures[i], 0) != 0)
            goto downsample_failed;
        if (downsampleTextures[i]->GetSurfaceLevel(0, &downsampleSurfaces[i]) != 0)
            goto downsample_failed;
        graphicsDevice->SetRenderTarget(0, downsampleSurfaces[i]);
        graphicsDevice->SetDepthStencilSurface(0);
        graphicsDevice->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.0f, 0);
    }
    goto downsample_done;
downsample_failed:
    for (int i = 0; i < 4; ++i)
    {
        if (downsampleSurfaces[i]) { downsampleSurfaces[i]->Release(); downsampleSurfaces[i] = 0; }
        if (downsampleTextures[i]) { downsampleTextures[i]->Release(); downsampleTextures[i] = 0; }
    }
    pcVideoSettingsWords[16] = 0;
    pcVideoSettingsWords[19] = 0;
    pcMaximumVideoSettingsWords[16] = 0;
    pcMaximumVideoSettingsWords[19] = 0;
downsample_done:
    CreatePostProcessGrid();
    if (!postProcessLookupsInitialized)
    {
        postProcessLookupsInitialized = true;
        graphicsDevice->CreateTexture(postProcessLookupSize, postProcessLookupSize, 1,
            0, postProcessLookupFormat, D3DPOOL_MANAGED, &postProcessLookupTexture, 0);
        graphicsDevice->CreateTexture(1, verticalLookupHeight, 1, 0, postProcessLookupFormat,
            D3DPOOL_MANAGED, &verticalLookupTexture, 0);
        graphicsDevice->CreateTexture(pairedLookupWidth, 2, 1, 0, pairedLookupFormat,
            D3DPOOL_MANAGED, &pairedLookupTexture, 0);
        graphicsDevice->CreateTexture(horizontalLookupWidth, 1, 1, 0, horizontalLookupFormat,
            D3DPOOL_MANAGED, &horizontalLookupTexture, 0);
    }
}

bList geometryPlatformResources;
extern bPList<IUnknown> deferredGraphicsReleases;

#pragma optimize("s", on)
#pragma inline_depth(1)
void ReleaseAllGeometryResources()
{
    while (geometryPlatformResources.GetHead() != geometryPlatformResources.EndOfList())
    {
        bNode* node = geometryPlatformResources.GetHead();
        node->Remove();
        eSolidPlatInfo* platform=reinterpret_cast<eSolidPlatInfo*>(node);
        GeometryIndexData& indices=GetGeometryIndexData(platform);
        if (indices.Buffer)
        {
            indices.Buffer->Release();
            indices.Buffer=0;
        }
        GeometryMeshTable& table=GetGeometryMeshTable(platform);
        for (int i=0;i<table.Count;++i)
        {
            GeometryVertexData& vertices=table.Mesh(i).Vertices();
            if (vertices.Buffer && vertices.ByteCount>0)
            {
                vertices.Buffer->Release();
                vertices.ByteCount=0;
                vertices.Buffer=0;
            }
        }
    }
    bPNode* node = deferredGraphicsReleases.GetHead();
    while (node != deferredGraphicsReleases.EndOfList())
    {
        static_cast<IUnknown*>(node->Object)->Release();
        bPNode* removed = node;
        node = node->GetNext();
        removed->Remove();
        bPNode::Free(removed);
    }
}
#pragma inline_depth()
#pragma optimize("", on)

#include "../../../indep/src/world/ScreenEffects.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include <cstdio>
#include <share.h>
#include <shlobj.h>
#if defined(_MSC_VER)
#pragma comment(lib, "shfolder.lib")
#endif

#pragma bss_seg(push, ".bss$817")
int captureMode;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$819")
int captureSequenceRequested;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$818")
int captureSingleRequested;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$815")
int captureCountdown;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$816")
int captureSingleIndex;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$558")
int captureSequenceLength = 20;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$559")
int captureSequenceInterval = 4;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$560")
int captureSequenceIndex = -1;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$V03")
bool forcePostProcessAmount;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$D15")
float forcedPostProcessAmount = 0.2f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D08")
#pragma data_seg(push, ".data$X25")
float postProcessAmountMinimum = 0.2f;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$X24")
float postProcessAmountMaximum = 1.0f;
#pragma data_seg(pop)
#pragma data_seg(pop)
#pragma data_seg(push, ".data$D09")
float postProcessSmoothingWeight = 0.2f;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$843")
float smoothedPostProcessAmount;
#pragma bss_seg(pop)
#pragma data_seg(push, ".data$562")
int postProcessDarkLevel = 170;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$561")
int postProcessBrightLevel = 205;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$563")
int postProcessDarkMinimum = 10;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$564")
int postProcessDarkMaximum = 72;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$565")
int postProcessBrightMinimum = 216;
#pragma data_seg(pop)
#pragma data_seg(push, ".data$566")
int postProcessBrightMaximum = 62;
#pragma data_seg(pop)

void WriteCaptureTgaHeader(std::FILE* file, int width, int height)
{
    unsigned char header[18];
    header[0] = 0;
    header[1] = 0;
    header[2] = 2;
    for (int index = 3; index < 12; ++index)
        header[index] = 0;
    header[12] = static_cast<unsigned char>(width);
    header[13] = static_cast<unsigned char>(width >> 8);
    header[14] = static_cast<unsigned char>(height);
    header[15] = static_cast<unsigned char>(height >> 8);
    header[16] = 32;
    header[17] = 40;
    if (file)
        std::fwrite(header, 1, 18, file);
}

void WriteCaptureTgaFooter(std::FILE* file)
{
    unsigned char footer[28] = {};
    std::memcpy(footer + 8, "TRUEVISION-XFILE", 16);
    footer[24] = '.';
    if (file)
        std::fwrite(footer, 1, 26, file);
}

#pragma optimize("y", off)
void WriteCapturedSurface(const D3DSURFACE_DESC* description,
                          const D3DLOCKED_RECT* locked, const char* filename)
{
    unsigned char* pixels = new unsigned char[description->Width * description->Height * 4];
    if (!pixels)
        return;
    for (unsigned int row = 0; row < description->Height; ++row)
    {
        const unsigned char* source = static_cast<const unsigned char*>(locked->pBits)
            + static_cast<unsigned int>(locked->Pitch) * row;
        unsigned char* destination = pixels + description->Width * row * 4;
        for (unsigned int column = 0; column < description->Width; ++column)
        {
            destination[4 * column] = source[4 * column];
            destination[4 * column + 1] = source[4 * column + 1];
            destination[4 * column + 2] = source[4 * column + 2];
            destination[4 * column + 3] = 255;
        }
    }
    char folder[256];
    char generatedName[256];
    if (!filename)
    {
        SHGetFolderPathA(0, GRAPHICS_CAPTURE_MY_PICTURES_CREATE, 0, 0, folder);
        bStrCat(folder, folder, "\\nfsmw%03d.tga");
        int index = 0;
        for (;;)
        {
            C99Format::Print(generatedName, sizeof(generatedName), folder, index);
            ++index;
            std::FILE* file = _fsopen(generatedName, "rb", _SH_DENYNO);
            if (!file)
                break;
            std::fclose(file);
        }
        filename = generatedName;
    }
    std::FILE* file = _fsopen(filename, "wb", _SH_DENYNO);
    if (file)
    {
        WriteCaptureTgaHeader(file, description->Width, description->Height);
        const unsigned int count = description->Width * description->Height;
        const bool failed = std::fwrite(pixels, 4, count, file) != count;
        WriteCaptureTgaFooter(file);
        std::fclose(file);
        if (failed)
            DeleteFileA(filename);
    }
}
#pragma optimize("", on)

void CaptureBackBuffer(const char* filename)
{
    IDirect3DSurface9* surface;
    if (graphicsDevice->CreateRenderTarget(ScreenWidth, ScreenHeight,
            D3DFMT_A8R8G8B8, D3DMULTISAMPLE_NONE, 0, TRUE, &surface, 0) != 0)
        return;
    if (graphicsDevice->StretchRect(backBufferSurface, 0, surface,
            0, D3DTEXF_NONE) != 0)
        return;
    D3DLOCKED_RECT locked;
    if (surface->LockRect(&locked, 0, D3DLOCK_READONLY) != 0)
        return;
    D3DSURFACE_DESC description;
    surface->GetDesc(&description);
    if (description.Format >= D3DFMT_A8R8G8B8 && description.Format <= D3DFMT_X8R8G8B8)
        WriteCapturedSurface(&description, &locked, filename);
    surface->UnlockRect();
    surface->Release();
}

void UpdateFrameCapture()
{
    char filename[128];
    if (captureMode == 2)
    {
        if (captureSequenceLength < 1)
            captureSequenceLength = 1;
        if (captureSequenceInterval < 1)
            captureSequenceInterval = 1;
        --captureCountdown;
        if (captureCountdown <= 0)
        {
            captureCountdown = captureSequenceInterval;
            ++captureSequenceIndex;
            bSPrintf(filename, "StreamAnim%06d.tga", captureSequenceIndex);
            CaptureBackBuffer(filename);
        }
        if (captureSequenceIndex == captureSequenceLength - 1)
            captureSequenceRequested = 0;
    }
    else
    {
        captureSequenceIndex = -1;
        captureCountdown = 0;
    }
    if (captureMode == 1)
    {
        do
        {
            bSPrintf(filename, "Screenshot%03d.tga", captureSingleIndex);
            ++captureSingleIndex;
        } while (bFileExists(filename));
        CaptureBackBuffer(filename);
        captureSingleRequested = 0;
    }
}

void UpdatePostProcessTone(float value)
{
    smoothedPostProcessAmount =
        (1.0f - postProcessSmoothingWeight) * smoothedPostProcessAmount
        + postProcessSmoothingWeight * value;
    postProcessDarkLevel = static_cast<int>(
        (postProcessDarkMaximum - postProcessDarkMinimum) * smoothedPostProcessAmount
        + postProcessDarkMinimum);
    postProcessBrightLevel = static_cast<int>(
        (postProcessBrightMaximum - postProcessBrightMinimum) * smoothedPostProcessAmount
        + postProcessBrightMinimum);
}

void SelectPostProcessTone()
{
    float amount = 0.0f;
    ScreenEffectDB* effects = eViews[1].ScreenEffects;
    if (forcePostProcessAmount)
        amount = forcedPostProcessAmount;
    else if (!TheGameFlowManager.IsInGame())
        amount = 0.45f;
    else if (effects->IsActive(SE_GLARE))
        amount = effects->GetData(SE_GLARE)->intensity;
    UpdatePostProcessTone((postProcessAmountMaximum - postProcessAmountMinimum) * amount
                          + postProcessAmountMinimum);
}
