#pragma once
#include "../../../indep/bware/inc/bMath.hpp"
#include "../../../indep/tools/attribsys/runtime/attribsys.h"

// Native009B392C owns the single ordinary-new allocation of400 bytes.
// This is a byte-storage view, not a recovered complete original class.
// Only observed float/int/Attrib::Instance members are accessed. The unknown
// sixteen bytes at lighting+30 and all other untouched bytes stay untouched.
extern unsigned char* pcTimeOfDayState;
extern float timeOfDaySunDistance, timeOfDayCloudOverride;

// The two homogeneous sun vectors end the runtime allocation. Their fourth
// lanes are stored as 1 and 0 before normalization of the direction.
struct TimeOfDaySunState
{
    bVector3 position;
    bVector3 direction;
};
TimeOfDaySunState& GetTimeOfDaySunState(unsigned char* memory);

// Generated-class equivalent at00770CF0: the original class spelling is
// unproved. Its base is the actual20-byte Instance; no extra fields exist.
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
