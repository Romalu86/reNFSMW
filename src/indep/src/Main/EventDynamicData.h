#pragma once
#include "../../libs/support/utility/UMath.h"
#include <cstring>
class WTrigger;

struct EventDynamicData
{

    void Clear() { std::memset(this, 0, sizeof(*this)); }
    UMath::Vector4 fPosition;
    UMath::Vector4 fVector;
    UMath::Vector4 fVelocity;
    UMath::Vector4 fAngularVelocity;
    WTrigger* fTrigger;
    int fTriggerStimulus;
    unsigned int fhSimable;
    unsigned int fhActivity;
    unsigned int fWorldID;
    unsigned int fhModel;
    unsigned int fEventSeqEngine;
    unsigned int fEventSeqSystem;
    unsigned int fEventSeqState;
};

extern EventDynamicData gEventDynamicData;
