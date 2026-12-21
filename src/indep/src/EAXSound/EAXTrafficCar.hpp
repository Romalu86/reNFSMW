#pragma once
#include "States/STATE_Base.hpp"

// Original state class; PC construction and allocation establish its layout.

class EAXTrafficCar : public CSTATE_Base
{
public:
    EAXTrafficCar();
    virtual ~EAXTrafficCar();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Attach(void* pAttachment);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsLargeTrafficCar;
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool Detach();
};

static_assert(sizeof(EAXTrafficCar) == 0x48, "PC traffic audio state");


inline CSTATE_Base::StateInfo* EAXTrafficCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}
