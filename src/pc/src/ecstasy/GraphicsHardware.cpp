#include "GraphicsDevice.hpp"
#include <CpuInstructions.h>
#include <cstdint>

// The exact ordered native table at008FAF20. Duplicate PCI identifiers and
// the first-match scan are retained. These names describe PC-only data.
struct GraphicsCardRating
{
    unsigned int Vendor;
    unsigned int Device;
    float Rating;
};
static const GraphicsCardRating graphicsCardRatings[135] = {
    { 0x10DEu, 0x0091u, 4.0f },
    { 0x10DEu, 0x0045u, 4.0f },
    { 0x10DEu, 0x0040u, 4.0f },
    { 0x10DEu, 0x0041u, 4.0f },
    { 0x10DEu, 0x0211u, 4.0f },
    { 0x10DEu, 0x0212u, 4.0f },
    { 0x10DEu, 0x0215u, 4.0f },
    { 0x10DEu, 0x00F0u, 4.0f },
    { 0x10DEu, 0x00F0u, 4.0f },
    { 0x10DEu, 0x00F1u, 3.0f },
    { 0x10DEu, 0x00F1u, 3.0f },
    { 0x10DEu, 0x00F2u, 3.0f },
    { 0x10DEu, 0x00F2u, 3.0f },
    { 0x10DEu, 0x00F3u, 3.0f },
    { 0x10DEu, 0x00F3u, 3.0f },
    { 0x10DEu, 0x0342u, 3.0f },
    { 0x10DEu, 0x0341u, 3.0f },
    { 0x10DEu, 0x0333u, 3.0f },
    { 0x10DEu, 0x0338u, 3.0f },
    { 0x10DEu, 0x0331u, 3.0f },
    { 0x10DEu, 0x0330u, 3.0f },
    { 0x10DEu, 0x0312u, 3.0f },
    { 0x10DEu, 0x0311u, 3.0f },
    { 0x10DEu, 0x0323u, 2.0f },
    { 0x10DEu, 0x0322u, 2.0f },
    { 0x10DEu, 0x0321u, 2.0f },
    { 0x10DEu, 0x0320u, 2.0f },
    { 0x10DEu, 0x0332u, 3.0f },
    { 0x10DEu, 0x0282u, 3.0f },
    { 0x10DEu, 0x0280u, 3.0f },
    { 0x10DEu, 0x0302u, 3.0f },
    { 0x10DEu, 0x0309u, 3.0f },
    { 0x10DEu, 0x0301u, 3.0f },
    { 0x10DEu, 0x0308u, 3.0f },
    { 0x10DEu, 0x018Au, 2.0f },
    { 0x10DEu, 0x0180u, 2.0f },
    { 0x10DEu, 0x0181u, 2.0f },
    { 0x10DEu, 0x0182u, 2.0f },
    { 0x10DEu, 0x0281u, 3.0f },
    { 0x10DEu, 0x0289u, 2.0f },
    { 0x10DEu, 0x0288u, 2.0f },
    { 0x10DEu, 0x0286u, 2.0f },
    { 0x10DEu, 0x01F0u, 2.0f },
    { 0x10DEu, 0x0170u, 2.0f },
    { 0x10DEu, 0x0171u, 2.0f },
    { 0x10DEu, 0x0172u, 2.0f },
    { 0x10DEu, 0x0173u, 2.0f },
    { 0x10DEu, 0x0174u, 2.0f },
    { 0x10DEu, 0x0175u, 2.0f },
    { 0x10DEu, 0x0176u, 2.0f },
    { 0x10DEu, 0x0179u, 2.0f },
    { 0x10DEu, 0x017Au, 2.0f },
    { 0x10DEu, 0x0178u, 2.0f },
    { 0x10DEu, 0x017Bu, 2.0f },
    { 0x10DEu, 0x0253u, 2.0f },
    { 0x10DEu, 0x0251u, 2.0f },
    { 0x10DEu, 0x0250u, 2.0f },
    { 0x10DEu, 0x025Bu, 2.0f },
    { 0x10DEu, 0x0259u, 2.0f },
    { 0x10DEu, 0x0258u, 2.0f },
    { 0x10DEu, 0x02A0u, 1.0f },
    { 0x10DEu, 0x0151u, 1.0f },
    { 0x10DEu, 0x01A0u, 1.0f },
    { 0x10DEu, 0x01A0u, 1.0f },
    { 0x10DEu, 0x0201u, 1.0f },
    { 0x10DEu, 0x0202u, 1.0f },
    { 0x10DEu, 0x0203u, 1.0f },
    { 0x10DEu, 0x0113u, 1.0f },
    { 0x10DEu, 0x0200u, 1.0f },
    { 0x10DEu, 0x0112u, 1.0f },
    { 0x10DEu, 0x0112u, 1.0f },
    { 0x10DEu, 0x0112u, 1.0f },
    { 0x10DEu, 0x0152u, 1.0f },
    { 0x10DEu, 0x0153u, 1.0f },
    { 0x10DEu, 0x0111u, 1.0f },
    { 0x10DEu, 0x0111u, 1.0f },
    { 0x10DEu, 0x0110u, 1.0f },
    { 0x10DEu, 0x0150u, 1.0f },
    { 0x10DEu, 0x0150u, 1.0f },
    { 0x10DEu, 0x0150u, 1.0f },
    { 0x10DEu, 0x0101u, 1.0f },
    { 0x10DEu, 0x0102u, 1.0f },
    { 0x10DEu, 0x0103u, 1.0f },
    { 0x10DEu, 0x0100u, 1.0f },
    { 0x1002u, 0x4E6Au, 4.0f },
    { 0x1002u, 0x4E4Au, 4.0f },
    { 0x1002u, 0x4E48u, 3.0f },
    { 0x1002u, 0x4E68u, 3.0f },
    { 0x1002u, 0x4E44u, 3.0f },
    { 0x1002u, 0x4E64u, 3.0f },
    { 0x1002u, 0x4E45u, 3.0f },
    { 0x1002u, 0x4E65u, 3.0f },
    { 0x1002u, 0x4172u, 3.0f },
    { 0x1002u, 0x4152u, 3.0f },
    { 0x1002u, 0x4150u, 3.0f },
    { 0x1002u, 0x4170u, 3.0f },
    { 0x1002u, 0x4152u, 3.0f },
    { 0x1002u, 0x4151u, 3.0f },
    { 0x1002u, 0x4172u, 2.0f },
    { 0x1002u, 0x4E45u, 2.0f },
    { 0x1002u, 0x4E65u, 2.0f },
    { 0x1002u, 0x4164u, 2.0f },
    { 0x1002u, 0x4144u, 2.0f },
    { 0x1002u, 0x5960u, 2.0f },
    { 0x1002u, 0x5940u, 2.0f },
    { 0x1002u, 0x5961u, 2.0f },
    { 0x1002u, 0x5941u, 2.0f },
    { 0x1002u, 0x5834u, 0.0f },
    { 0x1002u, 0x4966u, 2.0f },
    { 0x1002u, 0x496Eu, 2.0f },
    { 0x1002u, 0x4C66u, 2.0f },
    { 0x1002u, 0x4C64u, 2.0f },
    { 0x1002u, 0x514Cu, 2.0f },
    { 0x1002u, 0x514Du, 2.0f },
    { 0x1002u, 0x514Eu, 2.0f },
    { 0x1002u, 0x514Fu, 2.0f },
    { 0x1002u, 0x4242u, 2.0f },
    { 0x1002u, 0x5157u, 1.0f },
    { 0x1002u, 0x5157u, 1.0f },
    { 0x1002u, 0x4C57u, 1.0f },
    { 0x1002u, 0x4C58u, 1.0f },
    { 0x1002u, 0x5144u, 1.0f },
    { 0x1002u, 0x5145u, 1.0f },
    { 0x1002u, 0x5146u, 1.0f },
    { 0x1002u, 0x5147u, 1.0f },
    { 0x1039u, 0x0315u, 1.0f },
    { 0x1039u, 0x0000u, 1.0f },
    { 0x1039u, 0x0000u, 1.0f },
    { 0x1039u, 0x0000u, 1.0f },
    { 0x1039u, 0x0000u, 1.0f },
    { 0x102Bu, 0x0527u, 1.0f },
    { 0x3D3Du, 0x0000u, 1.0f },
    { 0x8086u, 0x0000u, 0.0f },
    { 0x5333u, 0x0000u, 0.0f },
    { 0x0000u, 0x0000u, 0.0f },
};
int graphicsCpuClass;       //00982910
long long measuredCpuMHz;  //00982918

// PC006CB190..006CB1DA.
float RateGraphicsCard(unsigned int vendor, unsigned int device)
{
    for (const GraphicsCardRating* entry = graphicsCardRatings; entry->Vendor; ++entry)
        if (entry->Vendor == vendor && entry->Device == device)
            return entry->Rating;
    return 1.0f;
}

// PC006CB1E0..006CB212.
bool IsKnownGraphicsCard(unsigned int vendor, unsigned int device)
{
    for (const GraphicsCardRating* entry = graphicsCardRatings; entry->Vendor; ++entry)
        if (entry->Vendor == vendor && entry->Device == device)
            return true;
    return false;
}

// Leave the toggled ID bit in place and use the return value from
// SetProcessAffinityMask as the serializing CPUID leaf.
#pragma inline_depth(0)
long long MeasureCpuMHz(unsigned int milliseconds)
{
    if (milliseconds < 1)
        return measuredCpuMHz > 0 ? measuredCpuMHz : 0;
    if (!CpuInstructions::ToggleIdFlag())
        return 0;
    int registers[4];
    CpuInstructions::Identify(registers, 1);
    if (!(registers[3] & 0x10))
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
    // Native rounds to signed integer Hz before multiplying by this float.
    measuredCpuMHz = static_cast<long long>(static_cast<float>(integerHz) * 1.0e-6f);
    return measuredCpuMHz;
}
#pragma inline_depth()

// PC006D9850..006D98DF. The actual dispatch uses the low nibble of EBX,
// not the CPU family bits of EAX. It is deliberately retained as observed.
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

// PC006D9900..006D997F.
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

// PC006DD230..006DD365.
#pragma inline_depth(0)
float RateCpuAndInitialize()
{
    if (!CpuInstructions::ToggleIdFlag())
        return 0.0f;
    int registers[4];
    CpuInstructions::Identify(registers, 0);
    switch (static_cast<unsigned int>(registers[1]))
    {
    case 0x756E6547u:
        MeasureCpuMHz(50);
        ClassifyIntelCpu();
        break;
    case 0x68747541u:
        MeasureCpuMHz(50);
        ClassifyAmdCpu();
        break;
    case 0x69727943u:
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


// PC006DD380..006DD43B. The x87 status test keeps the CPU rating only
// when it is less than the GPU rating; equal/unordered selects the latter.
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
    if (adapter->VendorId == 0x18CAu || adapter->VendorId == 0x8086u
        || (adapter->VendorId == 0x1002u && adapter->DeviceId == 0x5834u))
        rating = 0.0f;
    return rating;
}

// PC006CB240..006CB246, low DWORD of the actual cached signed64-bit value.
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

int eClampTopLeft(bool,int value)
{
    return value;
}
