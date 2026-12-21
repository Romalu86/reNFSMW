#include "GraphicsTimeOfDay.hpp"
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include "../../../indep/src/world/OnlineManager.hpp"
#include <cstring>
#include <new>

unsigned char* pcTimeOfDayState;         //009B392C, single shared storage
float timeOfDaySunDistance=100000.0f;    //00905D44
float timeOfDayCloudOverride=-1.0f;      //00905CE8
extern float RealTimeElapsed;
extern unsigned int pcVideoSettingsWords[33];

// PC00770CF0..00770D61. Generated constructor support receives no authored
// credit. A throw in DefaultDataArea unwinds the already constructed base.
TimeOfDayLightingAttributes::TimeOfDayLightingAttributes(unsigned int key,
    unsigned int port,UTL::COM::IUnknown* owner)
    : Attrib::Instance(Attrib::FindCollection(0x399ED882u,key),port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(100);
}
static_assert(sizeof(TimeOfDayLightingAttributes)==20,"Native Instance stride");

// PC006C0A20..006C0A2E. This is the existing visual-treatment setting,
// not a second shader capability or a separate settings allocation.
bool IsVisualTreatmentEnabled()
{
    return pcVideoSettingsWords[30]!=0;
}

// PC00768EE0..0076918A. The native160-byte output has selected scalar and
// three-component writes only; fourth components and the+30 region survive.
void TimeOfDayLighting::InterpolateTimeOfDayAttributeLighting(float blend,
    const Attrib::Instance* first,const Attrib::Instance* second)
{
    const float* source = static_cast<const float*>(first->mLayoutPtr) + 4;
    const float* destination = static_cast<const float*>(second->mLayoutPtr) + 4;
    values[0] = (destination[0] - source[0]) * blend + source[0];
    values[1] = (destination[1] - source[1]) * blend + source[1];
    values[2] = (destination[2] - source[2]) * blend + source[2];

    source = static_cast<const float*>(first->mLayoutPtr) + 8;
    destination = static_cast<const float*>(second->mLayoutPtr) + 8;
    values[4] = (destination[0] - source[0]) * blend + source[0];
    values[5] = (destination[1] - source[1]) * blend + source[1];
    values[6] = (destination[2] - source[2]) * blend + source[2];

    source = static_cast<const float*>(first->mLayoutPtr);
    destination = static_cast<const float*>(second->mLayoutPtr);
    values[8] = (destination[0] - source[0]) * blend + source[0];
    values[9] = (destination[1] - source[1]) * blend + source[1];
    values[10] = (destination[2] - source[2]) * blend + source[2];

    source = static_cast<const float*>(first->mLayoutPtr) + 24;
    destination = static_cast<const float*>(second->mLayoutPtr) + 24;
    values[16] = (destination[0] - source[0]) * blend + source[0];

    source = static_cast<const float*>(first->mLayoutPtr) + 23;
    destination = static_cast<const float*>(second->mLayoutPtr) + 23;
    values[17] = (destination[0] - source[0]) * blend + source[0];

    destination = static_cast<const float*>(second->GetAttributePointer(0x1D76EA96u,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(16));
    source = static_cast<const float*>(first->GetAttributePointer(0x1D76EA96u,0));
    if (!source) source = static_cast<const float*>(Attrib::DefaultDataArea(16));
    values[20] = (destination[0] - source[0]) * blend + source[0];
    values[21] = (destination[1] - source[1]) * blend + source[1];
    values[22] = (destination[2] - source[2]) * blend + source[2];

    source = static_cast<const float*>(first->mLayoutPtr) + 12;
    destination = static_cast<const float*>(second->mLayoutPtr) + 12;
    values[24] = (destination[0] - source[0]) * blend + source[0];
    values[25] = (destination[1] - source[1]) * blend + source[1];
    values[26] = (destination[2] - source[2]) * blend + source[2];

    source = static_cast<const float*>(first->mLayoutPtr) + 22;
    destination = static_cast<const float*>(second->mLayoutPtr) + 22;
    values[28] = (destination[0] - source[0]) * blend + source[0];

    source = static_cast<const float*>(first->mLayoutPtr) + 21;
    destination = static_cast<const float*>(second->mLayoutPtr) + 21;
    values[29] = (destination[0] - source[0]) * blend + source[0];

    destination = static_cast<const float*>(second->GetAttributePointer(0x00756239u,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(4));
    source = static_cast<const float*>(first->GetAttributePointer(0x00756239u,0));
    if (!source) source = static_cast<const float*>(Attrib::DefaultDataArea(4));
    values[30] = (destination[0] - source[0]) * blend + source[0];

    destination = static_cast<const float*>(second->GetAttributePointer(0x2EF8A8BFu,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(4));
    source = static_cast<const float*>(first->GetAttributePointer(0x2EF8A8BFu,0));
    if (!source) source = static_cast<const float*>(Attrib::DefaultDataArea(4));
    values[31] = (destination[0] - source[0]) * blend + source[0];

    source = static_cast<const float*>(first->mLayoutPtr) + 20;
    destination = static_cast<const float*>(second->mLayoutPtr) + 20;
    values[32] = (destination[0] - source[0]) * blend + source[0];

    source = static_cast<const float*>(first->mLayoutPtr) + 16;
    destination = static_cast<const float*>(second->mLayoutPtr) + 16;
    values[36] = (destination[0] - source[0]) * blend + source[0];
    values[37] = (destination[1] - source[1]) * blend + source[1];
    values[38] = (destination[2] - source[2]) * blend + source[2];
}

// PC00769190..00769357. Same ordered scalar stores, with no blanket copy or
// initialization of the other bytes in the native160-byte lighting region.
void TimeOfDayLighting::InterpolateTimeOfDayLighting(float blend,const float* first,const float* second)
{
    values[0] = (second[0] - first[0]) * blend + first[0];
    values[1] = (second[1] - first[1]) * blend + first[1];
    values[2] = (second[2] - first[2]) * blend + first[2];

    values[4] = (second[4] - first[4]) * blend + first[4];
    values[5] = (second[5] - first[5]) * blend + first[5];
    values[6] = (second[6] - first[6]) * blend + first[6];

    values[8] = (second[8] - first[8]) * blend + first[8];
    values[9] = (second[9] - first[9]) * blend + first[9];
    values[10] = (second[10] - first[10]) * blend + first[10];

    values[16] = (second[16] - first[16]) * blend + first[16];
    values[17] = (second[17] - first[17]) * blend + first[17];

    values[20] = (second[20] - first[20]) * blend + first[20];
    values[21] = (second[21] - first[21]) * blend + first[21];
    values[22] = (second[22] - first[22]) * blend + first[22];

    values[24] = (second[24] - first[24]) * blend + first[24];
    values[25] = (second[25] - first[25]) * blend + first[25];
    values[26] = (second[26] - first[26]) * blend + first[26];

    values[28] = (second[28] - first[28]) * blend + first[28];
    values[29] = (second[29] - first[29]) * blend + first[29];
    values[30] = (second[30] - first[30]) * blend + first[30];
    values[31] = (second[31] - first[31]) * blend + first[31];

    values[32] = (second[32] - first[32]) * blend + first[32];

    values[36] = (second[36] - first[36]) * blend + first[36];
    values[37] = (second[37] - first[37]) * blend + first[37];
    values[38] = (second[38] - first[38]) * blend + first[38];
}

static const unsigned int timeOfDayRuntimeSize=400;
static_assert(sizeof(TimeOfDaySunState)==32,"PC sun vector pair");

TimeOfDaySunState& GetTimeOfDaySunState(unsigned char* memory)
{
    return *reinterpret_cast<TimeOfDaySunState*>(memory+
        (timeOfDayRuntimeSize-sizeof(TimeOfDaySunState)));
}

// PC00769360..0076957E. Preserve the float stores and repeated native sine
// calls. Lower clamping selects the boundary for unordered input.
void TimeOfDayRuntime::UpdateTimeOfDaySunPosition()
{
    TimeOfDaySunState& sun=GetTimeOfDaySunState(memory);
    float* control=reinterpret_cast<float*>(memory);
    int* direction=reinterpret_cast<int*>(memory+4);
    const float boundary=TheGameFlowManager.GetState()==GAMEFLOW_STATE_IN_FRONTEND?0.35f:0.05f;
    if (!TheOnlineManager.IsOnlineRace())
    {
        const float elapsed = RealTimeElapsed * 0.01666666753590107f;
        const float delta = elapsed * (*direction) * control[0];
        const float progressed = delta * 0.05000000074505806f + control[2];
        const float phase=static_cast<float>(progressed);
        control[2]=phase;
        if (progressed<boundary)
        {
            control[2]=boundary;
            *direction=static_cast<int>(0u-static_cast<unsigned int>(*direction));
        }
        else if (phase>1.0f-boundary)
        {
            control[2]=static_cast<float>(1.0f-boundary);
            *direction=static_cast<int>(0u-static_cast<unsigned int>(*direction));
        }
    }
    else
        control[2]=TheOnlineManager.GetSynchronizedSunPhase();

    const float upper=static_cast<float>(1.0f-boundary);
    long double phase=control[2]>boundary?control[2]:boundary;
    if (upper<phase) phase=upper;
    const float angle=static_cast<float>((phase-0.5)*3.1415927410125732);
    const float horizontal=control[3];
    const float vertical=control[4];
    const float horizontalQuarter=static_cast<float>(horizontal+1.5707963705062866f);
    float cosHorizontal=bSin(horizontalQuarter);
    const float phaseQuarter=static_cast<float>(angle+1.5707963705062866f);
    float cosPhase=bSin(phaseQuarter);
    const float sinVertical=bSin(vertical);
    const float firstTerm=static_cast<float>(static_cast<long double>(bSin(horizontal))*sinVertical*cosPhase);
    sun.position.x=static_cast<float>(
        (static_cast<long double>(bSin(angle))*cosHorizontal+firstTerm)*timeOfDaySunDistance);
    cosPhase=bSin(phaseQuarter);
    cosHorizontal=bSin(horizontalQuarter);
    const float sinHorizontal=bSin(horizontal);
    const float secondTerm=static_cast<float>(static_cast<long double>(bSin(angle))*sinHorizontal);
    sun.position.y=static_cast<float>(
        (static_cast<long double>(bSin(vertical))*cosHorizontal*cosPhase+secondTerm)*timeOfDaySunDistance);
    const float cosVertical=bSin(static_cast<float>(vertical+1.5707963705062866f));
    const long double projected=static_cast<long double>(bSin(phaseQuarter))*timeOfDaySunDistance;
    sun.position.pad=1.0f;
    sun.position.z=static_cast<float>(projected*cosVertical);
    sun.direction.pad=0.0f;
    PcNormalizeVector3(&sun.direction,&sun.position);
}

// PC00769580..007696AB. Two actual160-byte stack work areas are deliberately
// left uninitialized; the interpolation callees write only their known fields.
void TimeOfDayRuntime::UpdateTimeOfDayLighting(float cloudAmount)
{
    float phase=GetTimeOfDaySunState(memory).direction.z;
    if (!(phase>0.25f)) phase=0.25f;
    if (0.5f<phase) phase=0.5f;
    *reinterpret_cast<float*>(memory+0x160)=cloudAmount;
    *reinterpret_cast<float*>(memory+0x164)=static_cast<float>(1.0f-(phase-0.25f)*4.0f);
    if (timeOfDayCloudOverride>=0.0f)
        *reinterpret_cast<float*>(memory+0x160)=timeOfDayCloudOverride;
    __declspec(align(16)) TimeOfDayLighting firstLighting;
    __declspec(align(16)) TimeOfDayLighting secondLighting;
    if (IsVisualTreatmentEnabled())
    {
        firstLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+0x160),
            reinterpret_cast<const Attrib::Instance*>(memory+0xD4),
            reinterpret_cast<const Attrib::Instance*>(memory+0xFC));
        secondLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+0x160),
            reinterpret_cast<const Attrib::Instance*>(memory+0xC0),
            reinterpret_cast<const Attrib::Instance*>(memory+0xE8));
    }
    else
    {
        firstLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+0x160),
            reinterpret_cast<const Attrib::Instance*>(memory+0x124),
            reinterpret_cast<const Attrib::Instance*>(memory+0x14C));
        secondLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+0x160),
            reinterpret_cast<const Attrib::Instance*>(memory+0x110),
            reinterpret_cast<const Attrib::Instance*>(memory+0x138));
    }
    reinterpret_cast<TimeOfDayLighting*>(memory+0x20)->InterpolateTimeOfDayLighting(
        *reinterpret_cast<float*>(memory+0x164),secondLighting.values,firstLighting.values);
    *reinterpret_cast<float*>(memory+0x3C)=4.0f;
}

// PC00770D70..00770F86. All eight actual Instance constructions and unwind
// actions are retained. Literal stores preserve their exact binary values.
unsigned char* ConstructTimeOfDayRuntime(unsigned char* memory)
{
    new (memory) TimeOfDayRuntime;
    new (memory+0x20) TimeOfDayLighting;
    const unsigned int keys[]={0x3DCFA673u,0xB902CFADu,0x59C373C3u,0xD835D0C8u,
        0xA01A3942u,0x0E1C797Cu,0x94ABDFF0u,0x919B6689u};
    unsigned int constructed=0;
    try
    {
        for (;constructed<8;++constructed)
            new(memory+0xC0+constructed*20) TimeOfDayLightingAttributes(keys[constructed],0,0);
        const unsigned int values[][2]={
            {0x20,0x3F1C28F6},{0x24,0x3EFAE148},{0x28,0x3E6B851F},{0x2C,0x3F800000},
            {0x30,0x3E0F5C29},{0x34,0x3E23D70A},{0x38,0x3E6147AE},{0x3C,0x3F800000},
            {0x40,0x3F147AE1},{0x44,0x3F07AE14},{0x48,0x3ED70A3D},{0x4C,0x3F800000},
            {0x60,0x3F800000},{0x64,0x40200000},{0x70,0x3E8A3D71},{0x74,0x3EEB851F},
            {0x78,0x3F75C28F},{0x7C,0x3F800000},{0x80,0x3E428F5C},{0x84,0x3E800000},
            {0x88,0x3EC28F5C},{0x8C,0x3F800000},{0x90,0x40000000},{0x94,0},
            {0x98,0x41000000},{0x9C,0xBE23D70A},{0x2C,0x3F800000},{0x3C,0x40800000},
            {0,0x3F800000},{8,0x3EE66666},{0xC,0x4051EB85},{0x10,0x3F000000},{4,0xFFFFFFFF}};
        for (unsigned int index=0;index<sizeof(values)/sizeof(values[0]);++index) std::memcpy(memory+values[index][0],&values[index][1],4);
        new(memory+(timeOfDayRuntimeSize-sizeof(TimeOfDaySunState))) TimeOfDaySunState;
        reinterpret_cast<TimeOfDayRuntime*>(memory)->UpdateTimeOfDaySunPosition();
        reinterpret_cast<TimeOfDayRuntime*>(memory)->UpdateTimeOfDayLighting(0.1f);
        const unsigned int colour[]={0x3F1C28F6,0x3EFAE148,0x3E6B851F};
        *reinterpret_cast<float*>(memory+0xBC)=1.0f;
        std::memcpy(memory+0xB0,colour,sizeof(colour));
        return memory;
    }
    catch (...)
    {
        while (constructed)
        {
            --constructed;
            reinterpret_cast<TimeOfDayLightingAttributes*>(memory+0xC0+constructed*20)
                ->~TimeOfDayLightingAttributes();
        }
        throw;
    }
}

// PC006BF290..006BF2F3. Exactly one400-byte ordinary allocation, including
// the native null branch and operator-delete cleanup on construction failure.
void InitializeTimeOfDayRuntime()
{
    unsigned char* memory=static_cast<unsigned char*>(::operator new(timeOfDayRuntimeSize));
    if (!memory)
    {
        pcTimeOfDayState=0;
        return;
    }
    try { pcTimeOfDayState=ConstructTimeOfDayRuntime(memory); }
    catch (...) { ::operator delete(memory); throw; }
}
