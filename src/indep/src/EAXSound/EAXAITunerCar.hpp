#pragma once
struct emEvent;
#include "eaxcar.hpp"

// Original state classes and fields, placed in their native PC order.

class EAXAITunerCar : public EAXCar
{
public:
    EAXAITunerCar();
    virtual ~EAXAITunerCar();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    static void ProcessEvent(emEvent* event);
public:
    // Original named declaration subset; complete derived ABI remains open.
    int m_PitchOffset;
    bool mPhysicsChangedGear;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdatAIDriveBy(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    int SFXMessage(eSFXMessageType message, unsigned int param1, unsigned int param2);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateCarPhysics();
};

class EAXCopCar : public EAXAITunerCar
{
public:
    EAXCopCar();
    virtual ~EAXCopCar();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Attach(void* pAttachment) ;
    void UpdateParams(float t);
};

class EAXTruck : public EAXAITunerCar
{
public:
    EAXTruck();
    virtual ~EAXTruck();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
};

static_assert(sizeof(EAXAITunerCar) == 0x130, "PC AI audio state");
static_assert(sizeof(EAXCopCar) == 0x130, "PC cop audio state");
static_assert(sizeof(EAXTruck) == 0x130, "PC truck audio state");


inline CSTATE_Base::StateInfo* EAXAITunerCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}


inline CSTATE_Base::StateInfo* EAXTruck::GetStaticStateInfo()
{
    return &s_StateInfo;
}


inline CSTATE_Base::StateInfo* EAXCopCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}
