#pragma once
#include "GRuntimeInstance.h"
#include "../../bware/inc/bware.hpp"

// Original declaration: PS2 FDR 17, record 0x010C56BC.
// GState.h owner: IsTerminalState/GetType records 0x0116ADC4/0x0116AEC0.
class GState : public GRuntimeInstance
{
public:
    GState(const unsigned int& collection);
    virtual ~GState();
    virtual GameplayObjType GetType() const { return kGameplayObjType_State; }
    bool IsTerminalState() const { return bStrCmp(Name(), "done") == 0; }
};
