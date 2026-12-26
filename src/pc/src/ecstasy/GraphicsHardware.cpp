#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#include "GraphicsDevice.hpp"
#include <CpuInstructions.h>
#include <cstdint>

struct GraphicsCardRating
{
    unsigned int Vendor;
    unsigned int Device;
    float Rating;
};
static const GraphicsCardRating graphicsCardRatings[135] = {
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_7800_GTX, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_GTNV40, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_ULTRA, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_NV40, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_NV48, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_LE, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6800_GTNV48, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_NVIDIA_HIGH_END_BRIDGE, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_NVIDIA_HIGH_END_BRIDGE, 4.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6600_GT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6600_GT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6600, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6600, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6200, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_6200, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5700, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5700_ULTRA, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5950_ULTRA_UINT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_FX_3000, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5900_UINT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5900_ULTRA_UINT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5600, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5600_ULTRA, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5200_LE, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5200_ALTERNATE, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5200_ULTRA, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5200, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5900_XT_UINT, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4800_SE, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4800, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5800, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_FX_1000, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_FX_5800_ULTRA, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_FX_2000, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_NVS_280_SD, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_NVIDIA_MX_FAMILY, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_440_AGP_8X, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_440_SEAGP_8X, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4200_AGP_8X, 3.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_780_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_980_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4200_GO_AGP_8X, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MXIGP, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_460, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_440, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_420, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_MX_440_SE, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_440_GO, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_420_GO, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_420_GO32_M, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_440_GO64_M, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_NVS, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_550_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_550_XGL_ALTERNATE, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4200, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4400, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE4_TI_4600, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_700_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_750_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO4_900_XGL, 2.0f },
    { GPU_VENDOR_NVIDIA, GPU_XGPU, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_TI, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_MX_INTEGRATED, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_MX_INTEGRATED, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE3_TI_200, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE3_TI_500, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO_DCC, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO2_MXR, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE3, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GO, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GO, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GO, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_ULTRA, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO2_PRO, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_MX_200, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_MX_200, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_MX, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GTS, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GTS, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE2_GTS, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_256_DDR, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_NVIDIA_LEGACY_ADAPTER, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_QUADRO, 1.0f },
    { GPU_VENDOR_NVIDIA, GPU_GEFORCE_256_SDR, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9800_XT_SECONDARY, 4.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9800_XXL, 4.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9800, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9800_PRO_SECONDARY, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9700, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9700_PRO_SECONDARY, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500_PRO, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500_PRO_SECONDARY_NE, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9600_RV_350_SECONDARY, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9600_RV_360, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9550, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9550_SECONDARY, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9600_RV_360, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9600_RV_350, 3.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9600_RV_350_SECONDARY, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500_PRO, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500_PRO_SECONDARY_NE, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500_PRO_SECONDARY_AD, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9500, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9200_PRO, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9200_PRO_SECONDARY, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9200, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9200_SECONDARY, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9100_IGP, 0.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9000, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9000_SECONDARY, 2.0f },
    { GPU_VENDOR_ATI, GPU_MOBILITY_FIRE_GL_9000, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_MOBILE_LD, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_8500, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_9100, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_LEGACY_QN, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_LEGACY_QO, 2.0f },
    { GPU_VENDOR_ATI, GPU_ALL_IN_WONDER_RADEON_8500_DV, 2.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_7500, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_7500, 1.0f },
    { GPU_VENDOR_ATI, GPU_MOBILITY_RADEON_7500, 1.0f },
    { GPU_VENDOR_ATI, GPU_MOBILITY_FIRE_GL_7800, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_7200, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_LEGACY_QE, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_LEGACY_QF, 1.0f },
    { GPU_VENDOR_ATI, GPU_RADEON_LEGACY_QG, 1.0f },
    { GPU_VENDOR_SI_S, GPU_SIS_315, 1.0f },
    { GPU_VENDOR_SI_S, GPU_UNSPECIFIED_DEVICE, 1.0f },
    { GPU_VENDOR_SI_S, GPU_UNSPECIFIED_DEVICE, 1.0f },
    { GPU_VENDOR_SI_S, GPU_UNSPECIFIED_DEVICE, 1.0f },
    { GPU_VENDOR_SI_S, GPU_UNSPECIFIED_DEVICE, 1.0f },
    { GPU_VENDOR_MATROX, GPU_MATROX_PARHELIA, 1.0f },
    { GPU_VENDOR_THREE_D_LABS, GPU_UNSPECIFIED_DEVICE, 1.0f },
    { GPU_VENDOR_INTEL, GPU_UNSPECIFIED_DEVICE, 0.0f },
    { GPU_VENDOR_S3, GPU_UNSPECIFIED_DEVICE, 0.0f },
    { GRAPHICS_END_OF_VENDOR_RATINGS, GPU_UNSPECIFIED_DEVICE, 0.0f },
};
int graphicsCpuClass;
long long measuredCpuMHz;

float RateGraphicsCard(unsigned int vendor, unsigned int device)
{
    for (const GraphicsCardRating* entry = graphicsCardRatings; entry->Vendor; ++entry)
        if (entry->Vendor == vendor && entry->Device == device)
            return entry->Rating;
    return 1.0f;
}

bool IsKnownGraphicsCard(unsigned int vendor, unsigned int device)
{
    for (const GraphicsCardRating* entry = graphicsCardRatings; entry->Vendor; ++entry)
        if (entry->Vendor == vendor && entry->Device == device)
            return true;
    return false;
}

#pragma inline_depth(0)
long long MeasureCpuMHz(unsigned int milliseconds)
{
    if (milliseconds < 1)
        return measuredCpuMHz > 0 ? measuredCpuMHz : 0;
    if (!CpuInstructions::ToggleIdFlag())
        return 0;
    int registers[4];
    CpuInstructions::Identify(registers, 1);
    if (!(registers[3] & CPU_FEATURE_TIMESTAMP_COUNTER))
        return 0;
    LARGE_INTEGER frequency;
    if (!QueryPerformanceFrequency(&frequency))
        return 0;
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();
    DWORD processPriority = GetPriorityClass(process);
    int threadPriority = GetThreadPriority(thread);
    DWORD_PTR processAffinity, systemAffinity;
    GetProcessAffinityMask(process, &processAffinity, &systemAffinity);
    SetPriorityClass(process, REALTIME_PRIORITY_CLASS);
    SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);
    int serializationLeaf = SetProcessAffinityMask(process, 1);
    CpuInstructions::Identify(registers, serializationLeaf);
    LARGE_INTEGER begin, end;
    QueryPerformanceCounter(&begin);
    const unsigned long long firstCycles = CpuInstructions::ReadTimestamp();
    Sleep(milliseconds);
    QueryPerformanceCounter(&end);
    const unsigned long long lastCycles = CpuInstructions::ReadTimestamp();
    SetProcessAffinityMask(process, processAffinity);
    SetThreadPriority(thread, threadPriority);
    SetPriorityClass(process, processPriority);
    const unsigned long long cycles = lastCycles - firstCycles;
    const unsigned long long elapsed = static_cast<unsigned long long>(end.QuadPart)
        - static_cast<unsigned long long>(begin.QuadPart);
    const float hz = static_cast<float>(cycles)
        / (static_cast<float>(elapsed)
            / static_cast<float>(static_cast<unsigned long long>(frequency.QuadPart)));
    const long long integerHz = static_cast<long long>(hz);

    measuredCpuMHz = static_cast<long long>(static_cast<float>(integerHz) * 1.0e-6f);
    return measuredCpuMHz;
}
#pragma inline_depth()

#pragma optimize("s", on)
#pragma auto_inline(off)
void ClassifyIntelCpu()
{
    if (!CpuInstructions::ToggleIdFlag())
        return;
    int registers[4];
    CpuInstructions::Identify(registers, 1);
    switch (static_cast<unsigned int>(registers[1]) & 15u)
    {
    case 0: graphicsCpuClass = 0; break;
    case 1: case 2: case 3: case 4: case 6: case 7:
        graphicsCpuClass = 2; break;
    case 8: case 9: case 10: case 11: case 14:
        graphicsCpuClass = 3; break;
    default: graphicsCpuClass = 5; break;
    }
}
#pragma auto_inline(on)
#pragma optimize("", on)

void ClassifyAmdCpu()
{
    if (!CpuInstructions::ToggleIdFlag())
        return;
    int registers[4];
    CpuInstructions::Identify(registers, 1);
    unsigned int family = (static_cast<unsigned int>(registers[0]) >> 8) & 15u;
    if (family == 4 || family == 5)
        graphicsCpuClass = 0;
    else if (family == 6)
        graphicsCpuClass = 4;
    else
        graphicsCpuClass = 5;
}

#pragma inline_depth(0)
float RateCpuAndInitialize()
{
    if (!CpuInstructions::ToggleIdFlag())
        return 0.0f;
    int registers[4];
    CpuInstructions::Identify(registers, 0);
    switch (static_cast<unsigned int>(registers[1]))
    {
    case CPU_VENDOR_PREFIX_GENUINE_INTEL:
        MeasureCpuMHz(50);
        ClassifyIntelCpu();
        break;
    case CPU_VENDOR_PREFIX_AUTHENTIC_AMD:
        MeasureCpuMHz(50);
        ClassifyAmdCpu();
        break;
    case CPU_VENDOR_PREFIX_CYRIX_INSTEAD:
        graphicsCpuClass = 1;
        measuredCpuMHz = 0;
        break;
    default:
        graphicsCpuClass = 5;
        measuredCpuMHz = 0;
        break;
    }
    switch (graphicsCpuClass)
    {
    case 2:
        return measuredCpuMHz < 900 ? 0.0f
            : static_cast<float>((static_cast<float>(measuredCpuMHz) - 900.0f)
                * 0.0003809523768723011f);
    case 3: case 4:
        return measuredCpuMHz < 900 ? 0.0f
            : static_cast<float>((static_cast<float>(measuredCpuMHz) - 900.0f)
                * 0.0004761904710903764f);
    case 5: return 1.0f;
    default: return 0.0f;
    }
}
#pragma inline_depth()

float RateGraphicsSystem(const D3DADAPTER_IDENTIFIER9* adapter)
{
    const float gpu = RateGraphicsCard(adapter->VendorId, adapter->DeviceId);
    RateCpuAndInitialize();
    float rating;
    if (measuredCpuMHz < 1400) rating = 1.0f;
    else if (measuredCpuMHz < 1800) rating = 2.0f;
    else if (measuredCpuMHz < 2400) rating = 3.0f;
    else rating = 4.0f;
    if (!(rating < gpu))
        rating = gpu;
    if (adapter->VendorId == GPU_VENDOR_XGI || adapter->VendorId == GPU_VENDOR_INTEL
        || (adapter->VendorId == GPU_VENDOR_ATI && adapter->DeviceId == GPU_RADEON_9100_IGP))
        rating = 0.0f;
    return rating;
}

int GetCpuMHzLow()
{
    return static_cast<int>(static_cast<unsigned int>(measuredCpuMHz));
}

int DrawWireframe=0;
int EnableTexturing=0;
int egAlphaA=0;
int egAlphaB=0;
int egAlphaC=0;
int egAlphaD=0;
int egAlphaF=0;

int eClampTopLeft(bool bOnOff,int value)
{
    return value;
}
