#include "GraphicsDevice.hpp"
#include "../WindowsVersion.hpp"
#include "GraphicsEffect.hpp"
#include <cstring>

unsigned int supportedDisplayResolutions[6]; //0093DBEC
#pragma bss_seg(push, ".bss$806")
unsigned int maximumDisplayRefreshRates[6];  //009829FC
#pragma bss_seg(pop)
const unsigned int displayResolutionWidths[6] = {640,800,1024,1280,1280,1600}; //008F9414
const unsigned int displayResolutionHeights[6] = {480,600,768,960,1024,1200};   //008F942C
#pragma bss_seg(push, ".bss$823")
int hardwarePerformanceLevel;               //00982C00, also used by audio initialization
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$824")
int forceGraphicsDefaults;                  //00982C34
#pragma bss_seg(pop)
int forceDiscardSwapEffect;                 //00982C04
bool lowPerformanceLegacyWindows;           //00982C31
unsigned int visualTreatmentMode;            //00982C78
unsigned int graphicsCompatibilityFlag = 1;   //008F944C: observed Intel-specific clearing only

// PC006C1510..006C1772. Mode enumeration uses X8R8G8B8; the separate
// multisample query uses A8R8G8B8, as supplied by the native calls.
void EnumerateGraphicsCapabilities()
{
    direct3D->GetDeviceCaps(0, D3DDEVTYPE_HAL, &graphicsCapabilities);
    direct3D->GetAdapterIdentifier(selectedGraphicsAdapter, 0, &graphicsAdapterIdentifier);
    for (int i = 0; i < 6; ++i)
    {
        supportedDisplayResolutions[i] = 0;
        maximumDisplayRefreshRates[i] = 0;
    }
    const int count = static_cast<int>(direct3D->GetAdapterModeCount(
        selectedGraphicsAdapter, D3DFMT_X8R8G8B8));
    for (int modeIndex = 0; modeIndex < count; ++modeIndex)
    {
        D3DDISPLAYMODE mode;
        if (direct3D->EnumAdapterModes(selectedGraphicsAdapter, D3DFMT_X8R8G8B8,
            static_cast<unsigned int>(modeIndex), &mode) != 0)
            continue;
        unsigned int vendor = graphicsAdapterIdentifier.VendorId;
        unsigned int refresh = mode.RefreshRate;
        for (int index = 0; index < 6; ++index)
        {
            if (vendor == 0x10DEu)
            {
                const unsigned int device = graphicsAdapterIdentifier.DeviceId;
                if (device == 0x01A0u && index > 1) break;
                if (device == 0x01F0u && index > 4) break;
                if (IsKnownGraphicsCard(0x10DEu, device)
                    && RateGraphicsCard(0x10DEu, device) <= 2.0f && index > 2)
                    break;
                refresh = mode.RefreshRate;
                vendor = graphicsAdapterIdentifier.VendorId;
            }
            else if (vendor != 0x1002u && index > 4)
                break;
            if (vendor == 0x18CAu && index > 2)
                break;
            if (mode.Width == displayResolutionWidths[index]
                && mode.Height == displayResolutionHeights[index])
            {
                supportedDisplayResolutions[index] = 1;
                if (refresh > maximumDisplayRefreshRates[index])
                    maximumDisplayRefreshRates[index] = refresh;
            }
        }
    }
    direct3D->CheckDeviceMultiSampleType(selectedGraphicsAdapter, D3DDEVTYPE_HAL,
        D3DFMT_A8R8G8B8, FALSE, D3DMULTISAMPLE_NONMASKABLE,
        reinterpret_cast<DWORD*>(&pcMaximumVideoSettingsWords[22]));
    --pcMaximumVideoSettingsWords[22];
    if (graphicsAdapterIdentifier.VendorId == 0x1002u && IsWindows9x())
        pcMaximumVideoSettingsWords[22] = 0;
    shadowDepthFormatMode = 0;
    if (graphicsAdapterIdentifier.VendorId == 0x10DEu)
    {
        if (direct3D->CheckDeviceFormat(selectedGraphicsAdapter, D3DDEVTYPE_HAL,
            D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, D3DFMT_D24S8) == 0)
            shadowDepthFormatMode = 1;
    }
    else if (graphicsAdapterIdentifier.VendorId == 0x1002u)
    {
        if (direct3D->CheckDeviceFormat(selectedGraphicsAdapter, D3DDEVTYPE_HAL,
            D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE,
            static_cast<D3DFORMAT>(0x36314644u)) == 0)
            shadowDepthFormatMode = 2;
    }
}

// PC006C1780..006C1985. Only these indices are clamped, in native order.
// Native reads supportedDisplayResolutions before testing a negative index.
void ClampGraphicsSettings()
{
    if (static_cast<int>(pcMaximumVideoSettingsWords[2]) < static_cast<int>(pcVideoSettingsWords[2]))
        pcVideoSettingsWords[2] = pcMaximumVideoSettingsWords[2];
    if (static_cast<int>(pcMaximumVideoSettingsWords[3]) < static_cast<int>(pcVideoSettingsWords[3]))
        pcVideoSettingsWords[3] = pcMaximumVideoSettingsWords[3];
    if (static_cast<int>(pcMaximumVideoSettingsWords[4]) < static_cast<int>(pcVideoSettingsWords[4]))
        pcVideoSettingsWords[4] = pcMaximumVideoSettingsWords[4];
    if (static_cast<int>(pcMaximumVideoSettingsWords[5]) < static_cast<int>(pcVideoSettingsWords[5]))
        pcVideoSettingsWords[5] = pcMaximumVideoSettingsWords[5];
    if (static_cast<int>(pcMaximumVideoSettingsWords[6]) < static_cast<int>(pcVideoSettingsWords[6]))
        pcVideoSettingsWords[6] = pcMaximumVideoSettingsWords[6];
    if (static_cast<int>(pcMaximumVideoSettingsWords[7]) < static_cast<int>(pcVideoSettingsWords[7]))
        pcVideoSettingsWords[7] = pcMaximumVideoSettingsWords[7];
    if (static_cast<int>(pcMaximumVideoSettingsWords[8]) < static_cast<int>(pcVideoSettingsWords[8]))
        pcVideoSettingsWords[8] = pcMaximumVideoSettingsWords[8];
    if (static_cast<int>(pcMaximumVideoSettingsWords[9]) < static_cast<int>(pcVideoSettingsWords[9]))
        pcVideoSettingsWords[9] = pcMaximumVideoSettingsWords[9];
    if (static_cast<int>(pcMaximumVideoSettingsWords[10]) < static_cast<int>(pcVideoSettingsWords[10]))
        pcVideoSettingsWords[10] = pcMaximumVideoSettingsWords[10];
    if (static_cast<int>(pcMaximumVideoSettingsWords[11]) < static_cast<int>(pcVideoSettingsWords[11]))
        pcVideoSettingsWords[11] = pcMaximumVideoSettingsWords[11];
    if (static_cast<int>(pcMaximumVideoSettingsWords[12]) < static_cast<int>(pcVideoSettingsWords[12]))
        pcVideoSettingsWords[12] = pcMaximumVideoSettingsWords[12];
    if (static_cast<int>(pcMaximumVideoSettingsWords[13]) < static_cast<int>(pcVideoSettingsWords[13]))
        pcVideoSettingsWords[13] = pcMaximumVideoSettingsWords[13];
    if (static_cast<int>(pcMaximumVideoSettingsWords[14]) < static_cast<int>(pcVideoSettingsWords[14]))
        pcVideoSettingsWords[14] = pcMaximumVideoSettingsWords[14];
    if (static_cast<int>(pcMaximumVideoSettingsWords[15]) < static_cast<int>(pcVideoSettingsWords[15]))
        pcVideoSettingsWords[15] = pcMaximumVideoSettingsWords[15];
    if (static_cast<int>(pcMaximumVideoSettingsWords[16]) < static_cast<int>(pcVideoSettingsWords[16]))
        pcVideoSettingsWords[16] = pcMaximumVideoSettingsWords[16];
    if (static_cast<int>(pcMaximumVideoSettingsWords[17]) < static_cast<int>(pcVideoSettingsWords[17]))
        pcVideoSettingsWords[17] = pcMaximumVideoSettingsWords[17];
    if (static_cast<int>(pcMaximumVideoSettingsWords[18]) < static_cast<int>(pcVideoSettingsWords[18]))
        pcVideoSettingsWords[18] = pcMaximumVideoSettingsWords[18];
    if (static_cast<int>(pcMaximumVideoSettingsWords[22]) < static_cast<int>(pcVideoSettingsWords[22]))
        pcVideoSettingsWords[22] = pcMaximumVideoSettingsWords[22];
    if (static_cast<int>(pcMaximumVideoSettingsWords[20]) < static_cast<int>(pcVideoSettingsWords[20]))
        pcVideoSettingsWords[20] = pcMaximumVideoSettingsWords[20];
    if (static_cast<int>(pcMaximumVideoSettingsWords[19]) < static_cast<int>(pcVideoSettingsWords[19]))
        pcVideoSettingsWords[19] = pcMaximumVideoSettingsWords[19];
    if (static_cast<int>(pcMaximumVideoSettingsWords[23]) < static_cast<int>(pcVideoSettingsWords[23]))
        pcVideoSettingsWords[23] = pcMaximumVideoSettingsWords[23];
    if (static_cast<int>(pcMaximumVideoSettingsWords[24]) < static_cast<int>(pcVideoSettingsWords[24]))
        pcVideoSettingsWords[24] = pcMaximumVideoSettingsWords[24];
    if (static_cast<int>(pcMaximumVideoSettingsWords[25]) < static_cast<int>(pcVideoSettingsWords[25]))
        pcVideoSettingsWords[25] = pcMaximumVideoSettingsWords[25];
    if (static_cast<int>(pcMaximumVideoSettingsWords[26]) < static_cast<int>(pcVideoSettingsWords[26]))
        pcVideoSettingsWords[26] = pcMaximumVideoSettingsWords[26];
    if (static_cast<int>(pcMaximumVideoSettingsWords[30]) < static_cast<int>(pcVideoSettingsWords[30]))
        pcVideoSettingsWords[30] = pcMaximumVideoSettingsWords[30];
    if (static_cast<int>(pcMaximumVideoSettingsWords[32]) < static_cast<int>(pcVideoSettingsWords[32]))
        pcVideoSettingsWords[32] = pcMaximumVideoSettingsWords[32];
    int resolution = static_cast<int>(pcVideoSettingsWords[27]);
    if (supportedDisplayResolutions[resolution])
        return;
    if (resolution < 0)
        return;
    for (; resolution >= 0; --resolution)
        if (supportedDisplayResolutions[resolution])
        {
            pcVideoSettingsWords[27] = static_cast<unsigned int>(resolution);
            return;
        }
}

// PC006C1C00..006C1F02. Failed individual queries retain the current word.
void LoadGraphicsSettings()
{
    HKEY key;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "Software\\EA Games\\Need for Speed Most Wanted", 0, KEY_READ, &key) != 0)
        return;
    DWORD type, size;
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "VERSION", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[0]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "SIZE", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[1]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_CarEnvironmentMapEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[2]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_CarEnvironmentMapUpdateData", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[3]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_RoadReflectionEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[9]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_MotionBlurEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[11]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_ParticleSystemEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[15]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_WorldLodLevel", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[17]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_CarLodLevel", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[18]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_OverBrightEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[19]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_FSAALevel", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[22]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_RainEnable", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[24]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_TextureFiltering", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[26]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_RacingResolution", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[27]), &size);
    // The saved index is used for refresh-rate lookup before device setup.
    if (pcVideoSettingsWords[27] >= 6)
        pcVideoSettingsWords[27] = 0;
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_PerformanceLevel", 0, &type, reinterpret_cast<BYTE*>(&hardwarePerformanceLevel), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_VSyncOn", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[29]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_ShadowDetail", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[32]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "g_VisualTreatment", 0, &type, reinterpret_cast<BYTE*>(&pcVideoSettingsWords[30]), &size);
    type = REG_DWORD; size = sizeof(DWORD);
    RegQueryValueExA(key, "VTMode", 0, &type, reinterpret_cast<BYTE*>(&visualTreatmentMode), &size);
    RegCloseKey(key);
}

// PC006C1F10..006C2132. The original creation handle is intentionally not
// closed before the second open.
void SaveGraphicsSettings()
{
    HKEY key;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
        "Software\\EA Games\\Need for Speed Most Wanted", 0, KEY_ALL_ACCESS, &key) != 0)
    {
        RegCreateKeyA(HKEY_LOCAL_MACHINE,
            "Software\\EA Games\\Need for Speed Most Wanted", &key);
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE,
            "Software\\EA Games\\Need for Speed Most Wanted", 0, KEY_ALL_ACCESS, &key) != 0)
            return;
    }
    RegSetValueExA(key, "VERSION", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[0]), sizeof(DWORD));
    RegSetValueExA(key, "SIZE", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[1]), sizeof(DWORD));
    RegSetValueExA(key, "g_CarEnvironmentMapEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[2]), sizeof(DWORD));
    RegSetValueExA(key, "g_CarEnvironmentMapUpdateData", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[3]), sizeof(DWORD));
    RegSetValueExA(key, "g_RoadReflectionEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[9]), sizeof(DWORD));
    RegSetValueExA(key, "g_MotionBlurEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[11]), sizeof(DWORD));
    RegSetValueExA(key, "g_ParticleSystemEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[15]), sizeof(DWORD));
    RegSetValueExA(key, "g_WorldLodLevel", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[17]), sizeof(DWORD));
    RegSetValueExA(key, "g_CarLodLevel", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[18]), sizeof(DWORD));
    RegSetValueExA(key, "g_OverBrightEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[19]), sizeof(DWORD));
    RegSetValueExA(key, "g_FSAALevel", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[22]), sizeof(DWORD));
    RegSetValueExA(key, "g_RainEnable", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[24]), sizeof(DWORD));
    RegSetValueExA(key, "g_TextureFiltering", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[26]), sizeof(DWORD));
    RegSetValueExA(key, "g_RacingResolution", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[27]), sizeof(DWORD));
    RegSetValueExA(key, "FirstTime", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[28]), sizeof(DWORD));
    RegSetValueExA(key, "g_PerformanceLevel", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&hardwarePerformanceLevel), sizeof(DWORD));
    RegSetValueExA(key, "g_VSyncOn", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[29]), sizeof(DWORD));
    RegSetValueExA(key, "g_ShadowDetail", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[32]), sizeof(DWORD));
    RegSetValueExA(key, "g_VisualTreatment", 0, REG_DWORD, reinterpret_cast<const BYTE*>(&pcVideoSettingsWords[30]), sizeof(DWORD));
    RegCloseKey(key);
}

// PC006D2100..006D24DD. Effect pointers are required, as in native code.
void ConfigureMaximumGraphicsSettings()
{
    const unsigned int vendor = graphicsAdapterIdentifier.VendorId;
    GraphicsEffect* bone = graphicsEffects[2];
    GraphicsEffect* filter = graphicsEffects[11];
    const unsigned int device = graphicsAdapterIdentifier.DeviceId;
    GraphicsEffect* rain = graphicsEffects[14];
    GraphicsEffect* glow = graphicsEffects[12];
    GraphicsEffect* screenFilter = graphicsEffects[13];
    if (vendor == 0x8086u && device == 0x2572u)
        graphicsCompatibilityFlag = 0;
    pcMaximumVideoSettingsWords[2] = vendor == 0x102Bu ? 0u : 3u;
    pcMaximumVideoSettingsWords[3] = vendor == 0x102Bu ? 0u : 1u;
    pcMaximumVideoSettingsWords[5] = 0;
    if (!bone->Technique || (vendor == 0x10DEu && device >= 0x170u && device <= 0x182u))
        pcMaximumVideoSettingsWords[8] = 0;
    else
        pcMaximumVideoSettingsWords[8] = filter->Technique != 0;
    pcMaximumVideoSettingsWords[9] = graphicsEffects[1]->Technique
        ? static_cast<unsigned int>(filter->Technique != 0) + 2u : 0u;
    const DWORD sourceBlendCaps = graphicsCapabilities.SrcBlendCaps;
    pcMaximumVideoSettingsWords[19] = filter->Technique && glow->Technique
        && (sourceBlendCaps & D3DPBLENDCAPS_BLENDFACTOR) ? 1u : 0u;
    pcMaximumVideoSettingsWords[11] = filter->Technique
        && (sourceBlendCaps & D3DPBLENDCAPS_BLENDFACTOR) ? 1u : 0u;
    pcMaximumVideoSettingsWords[12] = 0;
    pcMaximumVideoSettingsWords[21] = 1;
    pcMaximumVideoSettingsWords[23] = 1;
    pcMaximumVideoSettingsWords[16] = 0;
    pcMaximumVideoSettingsWords[20] = screenFilter->Technique != 0;
    pcMaximumVideoSettingsWords[25] = 1;
    pcMaximumVideoSettingsWords[26] = 0;
    pcMaximumVideoSettingsWords[24] = rain->Technique != 0;
    if (graphicsCapabilities.TextureFilterCaps & 0x20000u)
        pcMaximumVideoSettingsWords[26] = 1;
    if (graphicsCapabilities.TextureFilterCaps & 0x400u)
        ++pcMaximumVideoSettingsWords[26];
    pcMaximumVideoSettingsWords[4] = 2;
    pcMaximumVideoSettingsWords[13] = 1;
    pcMaximumVideoSettingsWords[14] = 1;
    pcMaximumVideoSettingsWords[15] = 1;
    pcMaximumVideoSettingsWords[17] = 3;
    pcMaximumVideoSettingsWords[18] = 1;
    pcMaximumVideoSettingsWords[10] = graphicsEffects[0]->UsesPixelShader == true;
    const DWORD textureCaps = graphicsCapabilities.TextureCaps;
    pcMaximumVideoSettingsWords[29] = 1;
    if ((textureCaps & 2u) && !(textureCaps & 0x100u))
    {
        pcMaximumVideoSettingsWords[20] = 0;
        pcMaximumVideoSettingsWords[16] = 0;
        pcMaximumVideoSettingsWords[22] = 0;
        pcMaximumVideoSettingsWords[12] = 0;
        pcMaximumVideoSettingsWords[11] = 0;
        pcMaximumVideoSettingsWords[19] = 0;
        pcMaximumVideoSettingsWords[9] = 0;
    }
    if (!textureCaps)
        pcMaximumVideoSettingsWords[5] = 0;
    if (vendor == 0x1002u)
    {
        if (IsWindows9x()) pcMaximumVideoSettingsWords[22] = 0;
        if (device == 0x5834u) pcMaximumVideoSettingsWords[9] = 0;
    }
    else if (vendor == 0x18CAu)
        pcMaximumVideoSettingsWords[22] = 0;
    else if (vendor == 0x10DEu)
    {
        if (IsKnownGraphicsCard(vendor, device) && RateGraphicsCard(0x10DEu, device) <= 2.0f)
            pcMaximumVideoSettingsWords[22] = 0;
    }
    else if (vendor == 0x1039u || (vendor == 0x8086u && device == 0x2572u))
        pcMaximumVideoSettingsWords[9] = 0;
    else if (vendor == 0x102Bu)
        forceDiscardSwapEffect = 1;
    else if (vendor == 0x5333u && device == 0x8E00u)
    {
        pcMaximumVideoSettingsWords[20] = 0;
        pcMaximumVideoSettingsWords[19] = 0;
        pcMaximumVideoSettingsWords[12] = 0;
    }
    if (graphicsEffects[16]->Technique)
    {
        pcMaximumVideoSettingsWords[30] = 1;
        pcMaximumVideoSettingsWords[31] = 0;
    }
    if (shadowDepthFormatMode)
    {
        int level = graphicsEffects[0]->MaximumShadowLevel;
        if (graphicsEffects[1]->MaximumShadowLevel > level) level = graphicsEffects[1]->MaximumShadowLevel;
        if (graphicsEffects[3]->MaximumShadowLevel > level) level = graphicsEffects[3]->MaximumShadowLevel;
        if (graphicsEffects[4]->MaximumShadowLevel > level) level = graphicsEffects[4]->MaximumShadowLevel;
        if (graphicsEffects[18]->MaximumShadowLevel > level) level = graphicsEffects[18]->MaximumShadowLevel;
        if (graphicsEffects[5]->MaximumShadowLevel > level) level = graphicsEffects[5]->MaximumShadowLevel;
        if (graphicsEffects[6]->MaximumShadowLevel > level) level = graphicsEffects[6]->MaximumShadowLevel;
        selectedShadowLevel = level;
    }
    if (selectedShadowLevel > 2)
    {
        selectedShadowLevel = 2;
        pcMaximumVideoSettingsWords[32] = 2;
    }
    else
        pcMaximumVideoSettingsWords[32] = selectedShadowLevel > 0 ? 2u : 0u;
}

// PC006C1990..006C1B53.
void ApplyPerformanceGraphicsSettings()
{
    int performance = hardwarePerformanceLevel;
    pcVideoSettingsWords[27] = 0;
    pcVideoSettingsWords[2] = 0;
    pcVideoSettingsWords[3] = 0;
    pcVideoSettingsWords[4] = 1;
    pcVideoSettingsWords[5] = 0;
    pcVideoSettingsWords[8] = 1;
    pcVideoSettingsWords[9] = 0;
    pcVideoSettingsWords[15] = 1;
    pcVideoSettingsWords[17] = 0;
    pcVideoSettingsWords[18] = 0;
    pcVideoSettingsWords[24] = 1;
    pcVideoSettingsWords[11] = 1;
    pcVideoSettingsWords[12] = 1;
    pcVideoSettingsWords[13] = 1;
    pcVideoSettingsWords[16] = 0;
    pcVideoSettingsWords[19] = 0;
    pcVideoSettingsWords[21] = 0;
    pcVideoSettingsWords[23] = 1;
    pcVideoSettingsWords[22] = 0;
    pcVideoSettingsWords[26] = 0;
    pcVideoSettingsWords[10] = 0;
    pcVideoSettingsWords[29] = 0;
    pcVideoSettingsWords[30] = 0;
    pcVideoSettingsWords[32] = 0;
    if (performance > 1)
    {
        pcVideoSettingsWords[4] = 2;
        pcVideoSettingsWords[5] = 1;
        pcVideoSettingsWords[17] = 1;
    }
    if (performance > 2)
    {
        pcVideoSettingsWords[2] = 1;
        pcVideoSettingsWords[26] = 1;
        pcVideoSettingsWords[9] = 1;
        pcVideoSettingsWords[10] = 1;
        pcVideoSettingsWords[15] = 1;
        pcVideoSettingsWords[17] = 2;
        pcVideoSettingsWords[23] = 1;
        pcVideoSettingsWords[16] = 1;
        pcVideoSettingsWords[13] = 1;
    }
    if (performance > 3)
    {
        pcVideoSettingsWords[24] = 1;
        pcVideoSettingsWords[20] = 1;
        pcVideoSettingsWords[3] = 1;
        RateGraphicsCard(graphicsAdapterIdentifier.VendorId, graphicsAdapterIdentifier.DeviceId);
        performance = hardwarePerformanceLevel;
        pcVideoSettingsWords[27] = 1;
        pcVideoSettingsWords[22] = 1;
        pcVideoSettingsWords[30] = 1;
        pcVideoSettingsWords[32] = 1;
        pcVideoSettingsWords[19] = 1;
        pcVideoSettingsWords[12] = 1;
        pcVideoSettingsWords[11] = 1;
    }
    if (performance >= 4)
    {
        pcVideoSettingsWords[3] = 2;
        pcVideoSettingsWords[9] = 2;
        pcVideoSettingsWords[18] = 1;
    }
    if (pcMaximumVideoSettingsWords[30])
        pcVideoSettingsWords[30] = 1;
    pcVideoSettingsWords[20] = 0;
    pcVideoSettingsWords[16] = 0;
    pcVideoSettingsWords[21] = 0;
    MEMORYSTATUSEX status;
    status.dwLength = sizeof(status);
    GlobalMemoryStatusEx(&status);
    if (status.ullTotalPhys < 0x19000000ull)
    {
        pcVideoSettingsWords[17] = 0;
        pcVideoSettingsWords[18] = 0;
    }
}

// PC006DF8F0..006DF9BA.
void ApplyHardwareGraphicsDefaults()
{
    if (!forceGraphicsDefaults)
        hardwarePerformanceLevel = static_cast<int>(static_cast<long long>(RateGraphicsSystem(&graphicsAdapterIdentifier)));
    else
        hardwarePerformanceLevel = 0;
    if (graphicsAdapterIdentifier.VendorId == 0x10DEu)
    {
        unsigned int device = graphicsAdapterIdentifier.DeviceId;
        if ((device == 0x322u || device == 0x312u) && static_cast<float>(hardwarePerformanceLevel) > 3.0f)
            hardwarePerformanceLevel = 3;
    }
    else if (graphicsAdapterIdentifier.VendorId == 0x1039u && graphicsAdapterIdentifier.DeviceId == 0x6330u)
        hardwarePerformanceLevel = 0;
    if (GetCpuMHzLow() < 1024 && IsWindows9x())
        lowPerformanceLegacyWindows = true;
    pcVideoSettingsWords[27] = 0;
    ApplyPerformanceGraphicsSettings();
    if (graphicsAdapterIdentifier.VendorId == 0x1002u && IsWindows9x())
        pcVideoSettingsWords[22] = 0;
    ClampGraphicsSettings();
}

// PC006C2760..006C27C2. The second attempt changes the size in the same
// zeroed extended buffer, matching the older148-byte API view.
bool IsWindows9x()
{
    OSVERSIONINFOEXA version;
    std::memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    if (!QueryApplicationWindowsVersion(reinterpret_cast<OSVERSIONINFOA*>(&version)))
    {
        version.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
        if (!QueryApplicationWindowsVersion(reinterpret_cast<OSVERSIONINFOA*>(&version)))
            return false;
    }
    return version.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS;
}

// PC006C27D0..006C286F. Native ECX is unused; the two stack arguments are
// callee-cleaned. Invalid resolution indices leave both outputs unchanged.
void __stdcall GetSelectedDisplayDimensions(int* width, int* height)
{
    switch (pcVideoSettingsWords[27])
    {
    case 0: *width = 640; *height = 480; break;
    case 1: *width = 800; *height = 600; break;
    case 2: *width = 1024; *height = 768; break;
    case 3: *width = 1280; *height = 960; break;
    case 4: *width = 1280; *height = 1024; break;
    case 5: *width = 1600; *height = 1200; break;
    }
}
