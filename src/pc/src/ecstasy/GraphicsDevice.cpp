#include "../../../indep/src/Identifiers/MediaLimits.hpp"
#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0501
#endif
#ifndef WINVER
#define WINVER 0x0501
#endif
#include "GraphicsDevice.hpp"
#include "../../../indep/src/Misc/GameFlow.hpp"
#include "../WindowsVersion.hpp"
#include "GraphicsEffect.hpp"
#include "GraphicsSubmission.hpp"
#include "../GraphicsEncodedIntegers.h"
#include "../../../indep/bware/inc/bSlotPool.hpp"
#include "../../../indep/src/world/Scenery.hpp"
#include <cstdint>
#include <cstring>
#include <float.h>

#pragma bss_seg(push, ".bss$Z17")
D3DPRESENT_PARAMETERS graphicsPresentation;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$800")
RECT graphicsWindowRect;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$796")
RECT graphicsClientRect;
#pragma bss_seg(pop)
D3DFORMAT backBufferFormat = D3DFMT_A8R8G8B8;
#pragma bss_seg(push, ".bss$821")
int windowedMode;
#pragma bss_seg(pop)
int useSixteenBitDepth;
int graphicsDeviceConfigured;
#pragma bss_seg(push, ".bss$797")
IDirect3DVertexDeclaration9* geometryVertexDeclaration;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$798")
IDirect3DVertexDeclaration9* screenVertexDeclaration;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$Z17")
SlotPool* textureHeaderPool;
#pragma bss_seg(pop)
SlotPool* vertexBufferHeaderPool;
extern SlotPool* StripSlotPool;

extern bool synthesizeMouseMove;

namespace { void PositionGameWindow(); }

void ConfigureGraphicsPresentation(int width, int height, unsigned int refreshRate)
{
    std::memset(&graphicsPresentation, 0, sizeof(graphicsPresentation));
    if (windowedMode)
    {
        GetWindowRect(gameWindow, &graphicsWindowRect);
        GetClientRect(gameWindow, &graphicsClientRect);
        graphicsPresentation.FullScreen_RefreshRateInHz = 0;
    }
    graphicsPresentation.Windowed = windowedMode;
    graphicsPresentation.BackBufferWidth = static_cast<UINT>(width);
    graphicsPresentation.BackBufferHeight = static_cast<UINT>(height);
    graphicsPresentation.SwapEffect = ((graphicsCapabilities.Caps3 & D3DCAPS3_ALPHA_FULLSCREEN_FLIP_OR_DISCARD)
        || forceDiscardSwapEffect) ? D3DSWAPEFFECT_DISCARD : D3DSWAPEFFECT_COPY;
    graphicsPresentation.BackBufferFormat = backBufferFormat;
    graphicsPresentation.AutoDepthStencilFormat = useSixteenBitDepth ? D3DFMT_D16 : D3DFMT_D24S8;
    graphicsPresentation.PresentationInterval = pcVideoSettingsWords[29]
        ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    graphicsPresentation.hDeviceWindow = gameWindow;
    graphicsPresentation.EnableAutoDepthStencil = TRUE;
    graphicsPresentation.Flags = 0;
    ScreenHeight = height;
    ScreenWidth = width;
    if (static_cast<int>(pcVideoSettingsWords[22]) > 0)
    {
        graphicsPresentation.MultiSampleType = D3DMULTISAMPLE_NONMASKABLE;
        graphicsPresentation.MultiSampleQuality = pcVideoSettingsWords[22];
    }
    else
    {
        graphicsPresentation.MultiSampleType = D3DMULTISAMPLE_NONE;
        graphicsPresentation.MultiSampleQuality = 0;
    }
}

HRESULT CreateGraphicsDevice()
{
    unsigned int adapter = selectedGraphicsAdapter;
    D3DDEVTYPE type = D3DDEVTYPE_HAL;
    D3DADAPTER_IDENTIFIER9 identifier;
    for (unsigned int i = 0; i < direct3D->GetAdapterCount(); ++i)
    {
        direct3D->GetAdapterIdentifier(i, 0, &identifier);
        if (std::memcmp(identifier.Description, "NVIDIA NVPerfHUD", 17) == 0)
        {
            adapter = i;
            type = D3DDEVTYPE_REF;
            break;
        }
    }

    HRESULT result = direct3D->CreateDevice(adapter, type, gameWindow,
        D3DCREATE_HARDWARE_VERTEXPROCESSING, &graphicsPresentation, &graphicsDevice);

    if (result != 0)
    {
        result = direct3D->CreateDevice(selectedGraphicsAdapter, D3DDEVTYPE_HAL,
            gameWindow, D3DCREATE_SOFTWARE_VERTEXPROCESSING,
            &graphicsPresentation, &graphicsDevice);

    }
    if (result == 0)
    {

        graphicsDevice->BeginScene();
        graphicsDevice->Clear(0, 0,
            D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0, 1.0f, 0);
        graphicsDevice->EndScene();

        graphicsDevice->Present(0, 0, 0, 0);

    }
    return result;
}

void CreateImmediateVertexDeclarations()
{
    const D3DVERTEXELEMENT9 geometry[] = {
        {0,0,D3DDECLTYPE_FLOAT3,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITION,0},
        {0,12,D3DDECLTYPE_FLOAT3,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_NORMAL,0},
        {0,24,D3DDECLTYPE_D3DCOLOR,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_COLOR,0},
        {0,28,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,0},
        D3DDECL_END()
    };
    graphicsDevice->CreateVertexDeclaration(geometry, &geometryVertexDeclaration);
    const D3DVERTEXELEMENT9 screen[] = {
        {0,0,D3DDECLTYPE_FLOAT4,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_POSITIONT,0},
        {0,16,D3DDECLTYPE_D3DCOLOR,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_COLOR,0},
        {0,20,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,0},
        D3DDECL_END()
    };
    graphicsDevice->CreateVertexDeclaration(screen, &screenVertexDeclaration);
}

void FinishGraphicsDeviceSetup()
{
    OSVERSIONINFOA version;
    version.dwOSVersionInfoSize = sizeof(version);
    QueryApplicationWindowsVersion(&version);
    synthesizeMouseMove = version.dwMajorVersion != 4;
    if (!graphicsDeviceConfigured)
    {
        graphicsDevice->GetDeviceCaps(&graphicsCapabilities);
        ConfigureMaximumGraphicsSettings();
        if (pcVideoSettingsWords[28] == 1)
        {
            ApplyHardwareGraphicsDefaults();
            SaveGraphicsSettings();
        }
        if (graphicsCapabilities.MaxActiveLights != GRAPHICS_NO_LIGHT_LIMIT)
            for (unsigned int i = 0; i < graphicsCapabilities.MaxActiveLights; ++i)
                graphicsDevice->LightEnable(i, FALSE);
    }
    graphicsDeviceConfigured = 1;
}

int eInitEnginePlat()
{
#if defined(_MSC_VER) && _MSC_VER == 1310
    windowedMode = 0;
#endif
    if (forceGraphicsDefaults)
        pcVideoSettingsWords[28] = 1;
    EncodedIntegerRegistration deviceRegistration = {
        &graphicsDeviceMutation, &graphicsDeviceAllocation
    };
    PrecullerMode = PRECULLER_MODE_ON;
    const unsigned int deviceRegistrationAddress = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&deviceRegistration));
    ApplyGraphicsDeviceCommand(GRAPHICS_DEVICE_CMD_REGISTER_DEVICE,
        EncodeGraphicsDeviceInteger(deviceRegistrationAddress, deviceRegistrationAddress));

    direct3D = Direct3DCreate9(D3D_SDK_VERSION);

    ApplyGraphicsDeviceCommand(GRAPHICS_DEVICE_CMD_INITIALIZE_DEVICE, EncodeGraphicsDeviceInteger(43,43));

    EnumerateGraphicsCapabilities();

    if (!pcVideoSettingsWords[28])
        LoadGraphicsSettings();
    _controlfp(3, GRAPHICS_FLOAT_CONTROL_MASK);
    textureHeaderPool = bNewSlotPool(4,1024,"g_textureHeaderPool",0);
    textureHeaderPool->Flags &= ~2u;
    vertexBufferHeaderPool = bNewSlotPool(4,1024,"g_vertexBufferHeaderPool",0);
    vertexBufferHeaderPool->Flags &= ~2u;
    HICON icon = LoadIconA(GetModuleHandleA(0), "IDI_ICON1");
    WNDCLASSEXA windowClass;
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_CLASSDC;
    windowClass.lpfnWndProc = GameWindowProcedure;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = GetModuleHandleA(0);
    windowClass.hIcon = icon;
    windowClass.hCursor = LoadCursorA(0, MAKEINTRESOURCEA(32512));
    windowClass.hbrBackground = 0;
    windowClass.lpszMenuName = 0;
    windowClass.lpszClassName = "GameFrame";
    windowClass.hIconSm = 0;
    RegisterClassExA(&windowClass);
backBufferFormat = D3DFMT_A8R8G8B8;
    if (pcVideoSettingsWords[28])
    {
        hardwarePerformanceLevel = static_cast<int>(static_cast<long long>(
            RateGraphicsSystem(&graphicsAdapterIdentifier)));
        if (hardwarePerformanceLevel > 3)
        {
            pcVideoSettingsWords[22] = 1;
            const int rating = static_cast<short>(static_cast<long long>(
                RateGraphicsCard(graphicsAdapterIdentifier.VendorId, graphicsAdapterIdentifier.DeviceId)));
            const unsigned int encoded = EncodeGraphicsShort(
                static_cast<unsigned int>(rating), static_cast<unsigned int>(rating));
            if (GreaterEncodedGraphicsShorts(encoded, GRAPHICS_DEVICE_VALUE_ADAPTER_RATING_THRESHOLD) != GRAPHICS_DEVICE_VALUE_COMPARISON_FALSE)
                pcVideoSettingsWords[27] = 1;
        }
    }
    int width, height;
    GetSelectedDisplayDimensions(&width, &height);
    const unsigned int refresh = maximumDisplayRefreshRates[pcVideoSettingsWords[27]];
    RECT rectangle = {100,100,width+100,height+100};
    ScreenWidth = width;
    ScreenHeight = height;
    EncodedIntegerRegistration integerRegistration = {
        &graphicsIntegerMutation, &graphicsIntegerAllocation
    };
    const unsigned int integerRegistrationAddress = static_cast<unsigned int>(
        reinterpret_cast<std::uintptr_t>(&integerRegistration));
    ApplyGraphicsIntegerCommand(GRAPHICS_WINDOW_COMMAND_ID_REGISTER_WINDOW,
        EncodeGraphicsInteger(integerRegistrationAddress, integerRegistrationAddress));
    AdjustWindowRect(&rectangle, DecodeGraphicsInteger(GRAPHICS_WINDOW_VALUE_WINDOW_STYLE,GRAPHICS_WINDOW_VALUE_WINDOW_STYLE), FALSE);
    ApplyGraphicsIntegerCommand(GRAPHICS_WINDOW_COMMAND_ID_PREPARE_WINDOW_STYLE, EncodeGraphicsInteger(13,13));
    const unsigned int style = DecodeGraphicsInteger(GRAPHICS_WINDOW_VALUE_WINDOW_STYLE,GRAPHICS_WINDOW_VALUE_WINDOW_STYLE);

    gameWindow = CreateWindowExA(0, "GameFrame", "Need for Speed\x99 Most Wanted", style,
        rectangle.left, rectangle.top, rectangle.right-rectangle.left, rectangle.bottom-rectangle.top,
        0, 0, windowClass.hInstance, 0);

    UpdateWindow(gameWindow);
    if (!windowedMode)
    {
        SetCursor(0);
        ShowCursor(FALSE);
    }
    SetFocus(gameWindow);
    SetForegroundWindow(gameWindow);
    GetWindowRect(gameWindow, &graphicsWindowRect);
    GetClientRect(gameWindow, &graphicsClientRect);
    ConfigureGraphicsPresentation(width,height,refresh);
    HRESULT result = CreateGraphicsDevice();
    if (result != 0 && static_cast<int>(pcVideoSettingsWords[22]) > 0)
    {
        pcVideoSettingsWords[22] = 0;
        pcMaximumVideoSettingsWords[22] = 0;
        pcVideoSettingsWords[27] = 0;
        ConfigureGraphicsPresentation(width,height,refresh);
        CreateGraphicsDevice();
    }
    MultiplyEncodedGraphicsIntegers(GRAPHICS_WINDOW_VALUE_WINDOW_STYLE,GRAPHICS_WINDOW_VALUE_WINDOW_STYLE_FACTOR);
    ApplyGraphicsIntegerCommand(GRAPHICS_WINDOW_COMMAND_ID_COMPLETE_WINDOW_SETUP, EncodeGraphicsInteger(1,1));
    graphicsDevice->GetAvailableTextureMem();
    ShowWindow(gameWindow,1);
    SetWindowLongA(gameWindow,GWL_STYLE,GRAPHICS_WINDOW_STYLE_VISIBLE);
#if defined(_MSC_VER) && _MSC_VER == 1310
    PositionGameWindow();
#endif

    CreateImmediateVertexDeclarations();

    InitializeGraphicsEffects();

    FinishGraphicsDeviceSetup();

    ClampGraphicsSettings();

    UpdateGraphicsEffectTechniques();

    InitializeGraphicsSubmissionPools();

    sunOcclusionQueries.Initialize();

    CreateRenderTargetResources();

    graphicsDevice->GetAvailableTextureMem();
    unsigned int format = 0, quads = 1024;
    graphicsQuadStream.Allocate(&format,&quads);

    StripSlotPool = bNewSlotPool(GRAPHICS_STRIP_SLOT_BYTES,32,"eStripSlotPool",0);
    StripSlotPool->Flags &= ~2u;
    AddEncodedGraphicsDeviceIntegers(GRAPHICS_DEVICE_VALUE_DEVICE_SETUP_BASE,GRAPHICS_DEVICE_VALUE_DEVICE_SETUP_OFFSET);
    ApplyGraphicsDeviceCommand(GRAPHICS_DEVICE_CMD_COMPLETE_DEVICE_SETUP, EncodeGraphicsDeviceInteger(4,4));

    InitializeShadowMapMeshManager();

    return 0;
}

int multisampleStateEnabled = 1;
void eInitFEEnvMapPlat();

void ClearBoundGraphicsTextures()
{
    boundGraphicsTextures[0] = 0;
    boundGraphicsTextures[1] = 0;
    boundGraphicsTextures[2] = 0;
    boundGraphicsTextures[3] = 0;
    boundGraphicsTextures[4] = 0;
}

void InitializeGraphicsRenderStates()
{
    graphicsDevice->SetRenderState(D3DRS_ZENABLE, 1);
    graphicsDevice->SetRenderState(D3DRS_ZWRITEENABLE, 1);
    graphicsDevice->SetRenderState(D3DRS_ZFUNC, 4);
    graphicsDevice->SetRenderState(D3DRS_ALPHAFUNC, 5);
    graphicsDevice->SetRenderState(D3DRS_SPECULARENABLE, 1);
    graphicsDevice->SetRenderState(D3DRS_LIGHTING, 0);
    graphicsDevice->SetRenderState(D3DRS_FOGENABLE, 0);
    textureCullMode = 2;
    graphicsDevice->SetRenderState(D3DRS_COLORWRITEENABLE, 15);
    for (unsigned int i = 0; i < graphicsCapabilities.MaxTextureBlendStages; ++i)
    {
        unsigned int filter = 2;
        if (pcVideoSettingsWords[26] == 2 && (graphicsCapabilities.TextureFilterCaps & GRAPHICS_FILTER_CAPABILITY_MINIFICATION_ANISOTROPIC))
            filter = graphicsAdapterIdentifier.VendorId != GPU_VENDOR_MATROX ? 3 : 2;
        graphicsDevice->SetSamplerState(i, D3DSAMP_MINFILTER, filter);
        filter = 2;
        if (pcVideoSettingsWords[26] == 2 && (graphicsCapabilities.TextureFilterCaps & GRAPHICS_FILTER_CAPABILITY_MAGNIFICATION_ANISOTROPIC))
            filter = graphicsAdapterIdentifier.VendorId != GPU_VENDOR_MATROX ? 3 : 2;
        graphicsDevice->SetSamplerState(i, D3DSAMP_MAGFILTER, filter);
        graphicsDevice->SetSamplerState(i, D3DSAMP_MIPFILTER, pcVideoSettingsWords[26] ? 2 : 1);
        graphicsDevice->SetSamplerState(i, D3DSAMP_MAXANISOTROPY,
            pcVideoSettingsWords[26] == 2 ? graphicsCapabilities.MaxAnisotropy : 1);
    }
    graphicsDevice->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS,
        multisampleStateEnabled && static_cast<int>(pcVideoSettingsWords[22]) > 0 ? 1 : 0);
    for (unsigned int i = 0; i < graphicsCapabilities.MaxTextureBlendStages; ++i)
    {
        graphicsDevice->SetTextureStageState(i, D3DTSS_COLOROP, 1);
        graphicsDevice->SetTextureStageState(i, D3DTSS_ALPHAOP, 1);
        graphicsDevice->SetTextureStageState(i, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
        graphicsDevice->SetTextureStageState(i, D3DTSS_TEXCOORDINDEX, i);
    }
    graphicsEffects[0]->Effect->SetInt(graphicsEffects[0]->Parameters[9].Handle, 7);
    ClearBoundGraphicsTextures();
}

static void ReleaseGraphicsForReset()
{
    ConfigureMaximumGraphicsSettings();
    for (int i = 0; i < 31; ++i)
        graphicsEffects[i]->Effect->OnLostDevice();

    if (RenderTargets[0].DepthSurface==backBufferDepthSurface && backBufferDepthSurface)
        backBufferDepthSurface->AddRef();
    ReleaseRenderTargetResources();
    for (int i = 0; i < 4; ++i)
    {
        if (sunOcclusionQueries.Queries[i])
        {
            sunOcclusionQueries.Queries[i]->Release();
            sunOcclusionQueries.Queries[i] = 0;
        }
    }
    ReleasePostProcessingResources();
    ReleaseQuadStreamResources();
    RenderTargets[0].DepthSurface=0;
    RenderTargets[0].ColourSurface=0;
    graphicsQuadStream.VertexBuffer=0;
    if (auxiliaryRearViewSurface)
    {
        auxiliaryRearViewSurface->Release();
        auxiliaryRearViewSurface=0;
    }
    if (auxiliaryRearViewTexture)
    {
        auxiliaryRearViewTexture->Release();
        auxiliaryRearViewTexture=0;
    }
    if (graphicsQuadStream.IndexBuffer)
    {
        graphicsQuadStream.IndexBuffer->Release();
        graphicsQuadStream.IndexBuffer=0;
    }
    if (environmentCubeStagingTexture)
    {
        environmentCubeStagingTexture->Release();
        environmentCubeStagingTexture=0;
    }
}

static void RestoreGraphicsAfterReset()
{
    sunOcclusionQueries.Initialize();
    CreateRenderTargetResources();
    eInitFEEnvMapPlat();
    const unsigned int format = 0, quads = 1024;
    graphicsQuadStream.Allocate(&format, &quads);
    InitializeGraphicsRenderStates();
    for (int i = 0; i < 31; ++i)
    {
        graphicsEffects[i]->Effect->OnResetDevice();
        graphicsEffects[i]->BindParameters();
    }
}

namespace {
#pragma bss_seg(push, ".bss$Z18")
bool toggleRequested;
bool restoreModePending;
LONG fullscreenStyle;
POINT lastWindowPosition;
bool haveWindowPosition;
#pragma bss_seg(pop)

void RememberGameWindowPosition()
{
    if (!IsIconic(gameWindow))
    {
        RECT rect={};
        if (GetWindowRect(gameWindow,&rect))
        {
            lastWindowPosition.x=rect.left;
            lastWindowPosition.y=rect.top;
            haveWindowPosition=true;
        }
    }
}

void PositionGameWindow()
{
#if defined(_MSC_VER) && _MSC_VER == 1310
    if (!fullscreenStyle)
        fullscreenStyle = GetWindowLongA(gameWindow,GWL_STYLE);
#endif
    const LONG style = WS_VISIBLE | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    SetWindowLongA(gameWindow,GWL_STYLE,style);
    MONITORINFO display={};
    display.cbSize=sizeof(display);
    if (!GetMonitorInfoA(MonitorFromWindow(gameWindow,MONITOR_DEFAULTTONEAREST),&display))
        SystemParametersInfoA(SPI_GETWORKAREA,0,&display.rcWork,0);
    const RECT& work=display.rcWork;
    const int maxWidth=work.right-work.left;
    const int maxHeight=work.bottom-work.top;
    RECT frame={};
    AdjustWindowRectEx(&frame,style,FALSE,static_cast<DWORD>(GetWindowLongA(gameWindow,GWL_EXSTYLE)));
    const int borderX=frame.right-frame.left, borderY=frame.bottom-frame.top;
    int width=ScreenWidth, height=ScreenHeight;
    if (maxWidth>borderX && maxHeight>borderY && width>0 && height>0)
    {
        if (width>maxWidth-borderX)
        {
            width=maxWidth-borderX;
            height=MulDiv(width,ScreenHeight,ScreenWidth);
        }
        if (height>maxHeight-borderY)
        {
            height=maxHeight-borderY;
            width=MulDiv(height,ScreenWidth,ScreenHeight);
        }
    }
    width+=borderX;
    height+=borderY;
    int left=work.left+(maxWidth-width)/2, top=work.top+(maxHeight-height)/2;
    if (haveWindowPosition && lastWindowPosition.x>=work.left && lastWindowPosition.y>=work.top &&
        lastWindowPosition.x+width<=work.right && lastWindowPosition.y+height<=work.bottom)
    {
        left=lastWindowPosition.x;
        top=lastWindowPosition.y;
    }
    SetWindowPos(gameWindow,HWND_NOTOPMOST,left,top,width,height,SWP_FRAMECHANGED|SWP_SHOWWINDOW);
    GetWindowRect(gameWindow,&graphicsWindowRect);
    GetClientRect(gameWindow,&graphicsClientRect);
}

HRESULT ResetPresentation()
{
    if (!windowedMode)
        return graphicsDevice->Reset(&graphicsPresentation);
    D3DPRESENT_PARAMETERS parameters = graphicsPresentation;
    return graphicsDevice->Reset(&parameters);
}
}

HRESULT ResetGraphicsDevice()
{
    if (windowedMode)
        RememberGameWindowPosition();
    ReleaseGraphicsForReset();
    if (!windowedMode)
        graphicsDevice->Reset(&graphicsPresentation);
    HRESULT result = ResetPresentation();
    if (windowedMode && result == D3DERR_DEVICELOST)
    {
        restoreModePending = true;
        return result;
    }
    if (result != 0)
    {
        if (static_cast<int>(pcVideoSettingsWords[22]) > 0)
            pcVideoSettingsWords[22] = 0;
        int width, height;
        GetSelectedDisplayDimensions(&width, &height);
        ConfigureGraphicsPresentation(width, height, maximumDisplayRefreshRates[pcVideoSettingsWords[27]]);
        for (int attempt = 0; attempt < 3; ++attempt)
        {
            result = ResetPresentation();
            if (result == 0 || (windowedMode && result == D3DERR_DEVICELOST))
                break;
        }
        if (result != 0)
        {
            while (pcVideoSettingsWords[27] != 0 && !(windowedMode && result == D3DERR_DEVICELOST))
            {
                --pcVideoSettingsWords[27];
                GetSelectedDisplayDimensions(&width, &height);
                ConfigureGraphicsPresentation(width, height, maximumDisplayRefreshRates[pcVideoSettingsWords[27]]);
                result = ResetPresentation();
                if (result == 0)
                    break;
            }
            if (result != 0)
            {
                restoreModePending = true;
                return result;
            }
        }
    }
    RestoreGraphicsAfterReset();
    if (windowedMode)
        PositionGameWindow();
    return result;
}

void RequestGraphicsWindowToggle()
{
    toggleRequested=!toggleRequested;
}

BOOL ToggleGraphicsWindowedMode()
{
    const int previous=windowedMode;
    const unsigned int refreshRate=maximumDisplayRefreshRates[pcVideoSettingsWords[27]];
    if (previous)
    {
        RememberGameWindowPosition();
        SetWindowLongA(gameWindow,GWL_STYLE,fullscreenStyle);
    }
    else
        fullscreenStyle=GetWindowLongA(gameWindow,GWL_STYLE);
    windowedMode=!previous;
    ConfigureGraphicsPresentation(ScreenWidth,ScreenHeight,refreshRate);
    ReleaseGraphicsForReset();
    HRESULT result=ResetPresentation();
    if (FAILED(result))
    {
        windowedMode=previous;
        if (previous) PositionGameWindow();
        ConfigureGraphicsPresentation(ScreenWidth,ScreenHeight,refreshRate);
        result=ResetPresentation();
        if (FAILED(result))
        {
            restoreModePending=true;
            return FALSE;
        }
    }
    RestoreGraphicsAfterReset();
    if (windowedMode) PositionGameWindow();
    if (windowedMode!=previous)
        ShowCursor(windowedMode ? TRUE : FALSE);
    GetWindowRect(gameWindow,&graphicsWindowRect);
    return GetClientRect(gameWindow,&graphicsClientRect);
}

bool ServiceGraphicsWindowToggle(bool allowNewRequest)
{
    if (restoreModePending)
    {
        if (IsIconic(gameWindow) || graphicsDevice->TestCooperativeLevel()==D3DERR_DEVICELOST)
            return false;
        ConfigureGraphicsPresentation(ScreenWidth,ScreenHeight,
            maximumDisplayRefreshRates[pcVideoSettingsWords[27]]);
        if (FAILED(ResetPresentation()))
            return false;
        restoreModePending=false;
        RestoreGraphicsAfterReset();
        if (windowedMode) PositionGameWindow();
        else
        {
            GetWindowRect(gameWindow,&graphicsWindowRect);
            GetClientRect(gameWindow,&graphicsClientRect);
        }
    }
    if (!allowNewRequest || !toggleRequested || !graphicsDeviceConfigured || !graphicsDevice || IsIconic(gameWindow))
        return true;
    if (!TheGameFlowManager.IsInFrontend() && !TheGameFlowManager.IsInGame())
        return true;
    if (graphicsDevice->TestCooperativeLevel()!=D3D_OK)
        return true;
    toggleRequested=false;
    ToggleGraphicsWindowedMode();
    return !restoreModePending;
}
