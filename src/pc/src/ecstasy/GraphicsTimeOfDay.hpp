#pragma once
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/tools/attribsys/runtime/attribsys.h"

extern unsigned char* pcTimeOfDayState;
extern float timeOfDaySunDistance, timeOfDayCloudOverride;

struct TimeOfDaySunState
{
    bVector3 position;
    bVector3 direction;
};
TimeOfDaySunState& GetTimeOfDaySunState(unsigned char* memory);

class TimeOfDayLightingAttributes : public Attrib::Instance
{
public:
    TimeOfDayLightingAttributes(unsigned int key,unsigned int port,UTL::COM::IUnknown* owner);
};

void InitializeTimeOfDayRuntime();
unsigned char* ConstructTimeOfDayRuntime(unsigned char* memory);
struct TimeOfDayLighting
{
    float values[40];

    void InterpolateTimeOfDayAttributeLighting(float blend,
        const Attrib::Instance* first,const Attrib::Instance* second);
    void InterpolateTimeOfDayLighting(float blend,const float* first,const float* second);
};

struct TimeOfDayRuntime
{
    unsigned char memory[400];

    void UpdateTimeOfDaySunPosition();
    void UpdateTimeOfDayLighting(float cloudAmount);
};
bool IsVisualTreatmentEnabled();
