#include <new>
#include "EAXTrafficCar.hpp"

// PC StateInfo 0x8ee628; all four original fields traced.
CSTATE_Base::StateInfo EAXTrafficCar::s_StateInfo = {static_cast<int>(0x50000u), "EAXTrafficCar", &CSTATE_Base::s_StateInfo, &EAXTrafficCar::CreateState};


CSTATE_Base::StateInfo* EAXTrafficCar::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* EAXTrafficCar::GetStateName() const
{
    return s_StateInfo.stateName;
}


#pragma inline_depth(0)
void EAXTrafficCar::Attach(void* pAttachment)
{
    m_pCar = static_cast<EAX_CarState*>(pAttachment);
    IsLargeTrafficCar = false;
    CSTATE_Base::Attach(pAttachment);
}


bool EAXTrafficCar::Detach()
{
    CSTATE_Base::Detach();
    m_pCar = 0;
    return true;
}
#pragma inline_depth()


#pragma optimize("s", on)
EAXTrafficCar::~EAXTrafficCar()
{

}
#pragma optimize("", on)


#pragma inline_depth(0)
EAXTrafficCar::EAXTrafficCar()
{

}
#pragma inline_depth()

// PC 004B9D10; native allocation, null result and constructor unwind path.
CSTATE_Base* EAXTrafficCar::CreateState(unsigned int allocator)
{
    const char* debug_name = s_StateInfo.stateName;
    void* memory = AudioMemBase::operator new(sizeof(EAXTrafficCar), debug_name, allocator != 0);
    if (!memory) return 0;
    try {
        return ::new (memory) EAXTrafficCar;
    } catch (...) {
        AudioMemBase::operator delete(memory, debug_name, allocator != 0);
        throw;
    }
}
