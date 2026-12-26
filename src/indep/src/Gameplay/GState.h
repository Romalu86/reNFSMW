#pragma once
#include "GRuntimeInstance.h"
#include "../../bware/inc/bware.hpp"

class GState : public GRuntimeInstance
{
public:
    GState(const unsigned int& collection);
    virtual ~GState();
    virtual GameplayObjType GetType() const { return kGameplayObjType_State; }
    bool IsTerminalState() const { return bStrCmp(Name(), "done") == 0; }
};
