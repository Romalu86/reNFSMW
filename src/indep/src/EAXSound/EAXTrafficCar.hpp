#pragma once
#include "States/STATE_Base.hpp"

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

    void Attach(void* pAttachment);
public:

    bool IsLargeTrafficCar;
public:

    bool Detach();
};

inline CSTATE_Base::StateInfo* EAXTrafficCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}
