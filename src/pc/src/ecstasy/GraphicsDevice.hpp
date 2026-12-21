#pragma once
#include "GraphicsResources.hpp"

extern D3DPRESENT_PARAMETERS graphicsPresentation;
extern RECT graphicsWindowRect, graphicsClientRect;
extern D3DFORMAT backBufferFormat;
extern unsigned int supportedDisplayResolutions[6];
extern unsigned int maximumDisplayRefreshRates[6];
extern const unsigned int displayResolutionWidths[6];
extern const unsigned int displayResolutionHeights[6];
extern int windowedMode, forceGraphicsDefaults, forceDiscardSwapEffect;
extern int useSixteenBitDepth, graphicsDeviceConfigured;
extern int hardwarePerformanceLevel, graphicsCpuClass;
extern long long measuredCpuMHz;
extern bool lowPerformanceLegacyWindows;
extern unsigned int visualTreatmentMode, graphicsCompatibilityFlag;
extern IDirect3DVertexDeclaration9* geometryVertexDeclaration;
extern IDirect3DVertexDeclaration9* screenVertexDeclaration;

void ConfigureGraphicsPresentation(int width, int height, unsigned int refreshRate);
HRESULT CreateGraphicsDevice();
void CreateImmediateVertexDeclarations();
void FinishGraphicsDeviceSetup();
void EnumerateGraphicsCapabilities();
void ClampGraphicsSettings();
void LoadGraphicsSettings();
void SaveGraphicsSettings();
void ConfigureMaximumGraphicsSettings();
void ApplyPerformanceGraphicsSettings();
void ApplyHardwareGraphicsDefaults();
bool IsWindows9x();
void __stdcall GetSelectedDisplayDimensions(int* width, int* height);
float RateGraphicsCard(unsigned int vendor, unsigned int device);
bool IsKnownGraphicsCard(unsigned int vendor, unsigned int device);
long long MeasureCpuMHz(unsigned int milliseconds);
void ClassifyIntelCpu();
void ClassifyAmdCpu();
float RateCpuAndInitialize();
float RateGraphicsSystem(const D3DADAPTER_IDENTIFIER9* adapter);
int GetCpuMHzLow();
LRESULT CALLBACK GameWindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
void MoveTextCursor(int distance);
void HandleTextInputCharacter(int key);
bool IsAllowedTextCharacter(int key);

// The actual remaining startup calls; their native bodies are restored in
// this same dependency family, without replacement calls or empty fallbacks.
void InitializeGraphicsSubmissionPools(); //006E42B0
void InitializeShadowMapMeshManager();   //006DC510
int eInitEnginePlat();
HRESULT ResetGraphicsDevice();
BOOL ToggleGraphicsWindowedMode();
void RequestGraphicsWindowToggle();
bool ServiceGraphicsWindowToggle(bool allowNewRequest);
void InitializeGraphicsRenderStates();
void ClearBoundGraphicsTextures();
extern int multisampleStateEnabled;
