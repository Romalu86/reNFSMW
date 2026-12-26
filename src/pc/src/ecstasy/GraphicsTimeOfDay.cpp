#include "../../../indep/src/Identifiers/TimeOfDayValues.hpp"
#include "../../../indep/src/Identifiers/RenderingFlags.hpp"
#include "../../../indep/src/Identifiers/Attributes.hpp"
#include "../../../indep/src/Identifiers/Graphics.hpp"
#include "GraphicsTimeOfDay.hpp"
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/src/misc/GameFlow.hpp"
#include "../../../indep/src/world/OnlineManager.hpp"
#include <cstring>
#include <new>

unsigned char* pcTimeOfDayState;
float timeOfDaySunDistance=100000.0f;
float timeOfDayCloudOverride=-1.0f;
extern float RealTimeElapsed;
extern unsigned int pcVideoSettingsWords[33];

TimeOfDayLightingAttributes::TimeOfDayLightingAttributes(unsigned int key,
    unsigned int port,UTL::COM::IUnknown* owner)
    : Attrib::Instance(Attrib::FindCollection(ATTR_KEY_TIMEOFDAYLIGHTING,key),port,owner)
{
    if (!mLayoutPtr) mLayoutPtr=Attrib::DefaultDataArea(100);
}

bool IsVisualTreatmentEnabled()
{
    return pcVideoSettingsWords[30]!=0;
}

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

    destination = static_cast<const float*>(second->GetAttributePointer(ATTR_KEY_FOG_SKY_COLOUR,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(16));
    source = static_cast<const float*>(first->GetAttributePointer(ATTR_KEY_FOG_SKY_COLOUR,0));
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

    destination = static_cast<const float*>(second->GetAttributePointer(ATTR_KEY_FOG_IN_LIGHT_SCATTER,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(4));
    source = static_cast<const float*>(first->GetAttributePointer(ATTR_KEY_FOG_IN_LIGHT_SCATTER,0));
    if (!source) source = static_cast<const float*>(Attrib::DefaultDataArea(4));
    values[30] = (destination[0] - source[0]) * blend + source[0];

    destination = static_cast<const float*>(second->GetAttributePointer(ATTR_KEY_FOG_SUN_FALLOFF,0));
    if (!destination) destination = static_cast<const float*>(Attrib::DefaultDataArea(4));
    source = static_cast<const float*>(first->GetAttributePointer(ATTR_KEY_FOG_SUN_FALLOFF,0));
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

TimeOfDaySunState& GetTimeOfDaySunState(unsigned char* memory)
{
    return *reinterpret_cast<TimeOfDaySunState*>(memory+
        (timeOfDayRuntimeSize-sizeof(TimeOfDaySunState)));
}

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

void TimeOfDayRuntime::UpdateTimeOfDayLighting(float cloudAmount)
{
    float phase=GetTimeOfDaySunState(memory).direction.z;
    if (!(phase>0.25f)) phase=0.25f;
    if (0.5f<phase) phase=0.5f;
    *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT)=cloudAmount;
    *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_LIGHTING_BLEND)=static_cast<float>(1.0f-(phase-0.25f)*4.0f);
    if (timeOfDayCloudOverride>=0.0f)
        *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT)=timeOfDayCloudOverride;
    __declspec(align(16)) TimeOfDayLighting firstLighting;
    __declspec(align(16)) TimeOfDayLighting secondLighting;
    if (IsVisualTreatmentEnabled())
    {
        firstLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_FILTERED_FIRST_CLEAR),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_FILTERED_FIRST_CLOUDY));
        secondLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_FILTERED_SECOND_CLEAR),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_FILTERED_SECOND_CLOUDY));
    }
    else
    {
        firstLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_STANDARD_FIRST_CLEAR),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_STANDARD_FIRST_CLOUDY));
        secondLighting.InterpolateTimeOfDayAttributeLighting(*reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_CLOUD_AMOUNT),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_STANDARD_SECOND_CLEAR),
            reinterpret_cast<const Attrib::Instance*>(memory+TIME_OF_DAY_OFFSET_STANDARD_SECOND_CLOUDY));
    }
    reinterpret_cast<TimeOfDayLighting*>(memory+TIME_OF_DAY_OFFSET_LIGHTING)->InterpolateTimeOfDayLighting(
        *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_LIGHTING_BLEND),secondLighting.values,firstLighting.values);
    *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_AMBIENT_INTENSITY)=4.0f;
}

unsigned char* ConstructTimeOfDayRuntime(unsigned char* memory)
{
    new (memory) TimeOfDayRuntime;
    new (memory+TIME_OF_DAY_OFFSET_LIGHTING) TimeOfDayLighting;
    const unsigned int keys[]={TIME_OF_DAY_KEY_FILTERED_SECOND_CLEAR,TIME_OF_DAY_KEY_FILTERED_FIRST_CLEAR,TIME_OF_DAY_KEY_FILTERED_SECOND_CLOUDY,TIME_OF_DAY_KEY_FILTERED_FIRST_CLOUDY,
        TIME_OF_DAY_KEY_STANDARD_SECOND_CLEAR,TIME_OF_DAY_KEY_STANDARD_FIRST_CLEAR,TIME_OF_DAY_KEY_STANDARD_SECOND_CLOUDY,TIME_OF_DAY_KEY_STANDARD_FIRST_CLOUDY};
    unsigned int constructed=0;
    try
    {
        for (;constructed<8;++constructed)
            new(memory+TIME_OF_DAY_OFFSET_FILTERED_SECOND_CLEAR+constructed*20) TimeOfDayLightingAttributes(keys[constructed],0,0);
        const unsigned int values[][2]={
            {TIME_OF_DAY_OFFSET_LIGHTING,TIME_OF_DAY_INITIAL_DIFFUSE_RED_BITS},{TIME_OF_DAY_OFFSET_DIFFUSE_GREEN,TIME_OF_DAY_INITIAL_DIFFUSE_GREEN_BITS},{TIME_OF_DAY_OFFSET_DIFFUSE_BLUE,TIME_OF_DAY_INITIAL_DIFFUSE_BLUE_BITS},{TIME_OF_DAY_OFFSET_DIFFUSE_W,0x3F800000},
            {TIME_OF_DAY_OFFSET_AMBIENT,0x3E0F5C29},{TIME_OF_DAY_OFFSET_AMBIENT_GREEN,0x3E23D70A},{TIME_OF_DAY_OFFSET_AMBIENT_BLUE,0x3E6147AE},{TIME_OF_DAY_OFFSET_AMBIENT_INTENSITY,0x3F800000},
            {TIME_OF_DAY_OFFSET_SPECULAR,0x3F147AE1},{TIME_OF_DAY_OFFSET_SPECULAR_GREEN,0x3F07AE14},{TIME_OF_DAY_OFFSET_SPECULAR_BLUE,0x3ED70A3D},{TIME_OF_DAY_OFFSET_SPECULAR_W,0x3F800000},
            {TIME_OF_DAY_OFFSET_LIGHT_INTENSITY,0x3F800000},{TIME_OF_DAY_OFFSET_BRIGHTNESS,0x40200000},{TIME_OF_DAY_OFFSET_RAYLEIGH_COLOUR,0x3E8A3D71},{TIME_OF_DAY_OFFSET_RAYLEIGH_GREEN,0x3EEB851F},
            {TIME_OF_DAY_OFFSET_RAYLEIGH_BLUE,0x3F75C28F},{TIME_OF_DAY_OFFSET_RAYLEIGH_W,0x3F800000},{TIME_OF_DAY_OFFSET_MIE_COLOUR,0x3E428F5C},{TIME_OF_DAY_OFFSET_MIE_GREEN,0x3E800000},
            {TIME_OF_DAY_OFFSET_MIE_BLUE,0x3EC28F5C},{TIME_OF_DAY_OFFSET_MIE_W,0x3F800000},{TIME_OF_DAY_OFFSET_RAYLEIGH_PERCENT,0x40000000},{TIME_OF_DAY_OFFSET_MIE_PERCENT,0},
            {TIME_OF_DAY_OFFSET_IN_SCATTER,0x41000000},{TIME_OF_DAY_OFFSET_PHASE,0xBE23D70A},{TIME_OF_DAY_OFFSET_DIFFUSE_W,0x3F800000},{TIME_OF_DAY_OFFSET_AMBIENT_INTENSITY,0x40800000},
            {0,0x3F800000},{8,0x3EE66666},{TIME_OF_DAY_OFFSET_SUN_HORIZONTAL_ANGLE,0x4051EB85},{TIME_OF_DAY_OFFSET_SUN_VERTICAL_ANGLE,0x3F000000},{4,TIME_OF_DAY_INITIAL_REVERSE_DIRECTION}};
        for (unsigned int index=0;index<sizeof(values)/sizeof(values[0]);++index) std::memcpy(memory+values[index][0],&values[index][1],4);
        new(memory+(timeOfDayRuntimeSize-sizeof(TimeOfDaySunState))) TimeOfDaySunState;
        reinterpret_cast<TimeOfDayRuntime*>(memory)->UpdateTimeOfDaySunPosition();
        reinterpret_cast<TimeOfDayRuntime*>(memory)->UpdateTimeOfDayLighting(0.1f);
        const unsigned int colour[]={TIME_OF_DAY_INITIAL_DIFFUSE_RED_BITS,TIME_OF_DAY_INITIAL_DIFFUSE_GREEN_BITS,TIME_OF_DAY_INITIAL_DIFFUSE_BLUE_BITS};
        *reinterpret_cast<float*>(memory+TIME_OF_DAY_OFFSET_INITIAL_ALPHA)=1.0f;
        std::memcpy(memory+TIME_OF_DAY_OFFSET_INITIAL_COLOUR,colour,sizeof(colour));
        return memory;
    }
    catch (...)
    {
        while (constructed)
        {
            --constructed;
            reinterpret_cast<TimeOfDayLightingAttributes*>(memory+TIME_OF_DAY_OFFSET_FILTERED_SECOND_CLEAR+constructed*20)
                ->~TimeOfDayLightingAttributes();
        }
        throw;
    }
}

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
