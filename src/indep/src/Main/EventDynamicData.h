#pragma once
#include "../../libs/support/utility/UMath.h"
#include <cstring>
class WTrigger;

// Original type record 0x011E4C6C; source N_SOL 0x012BC7E0.
// PC gEventDynamicData: 0x0091F170; actual factory reads establish this layout.
struct EventDynamicData
{
    // Original procedure0x012BC804; inline PC zeroing0x006385F9..0x00638608.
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
