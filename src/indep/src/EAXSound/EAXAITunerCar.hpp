#pragma once
struct emEvent;
#include "eaxcar.hpp"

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

    static void ProcessEvent(emEvent* event);
public:

    int m_PitchOffset;
    bool mPhysicsChangedGear;
public:

    void UpdatAIDriveBy(float t);
public:

    void UpdateParams(float t);
public:

    int SFXMessage(eSFXMessageType SFXMessageType, unsigned int param1, unsigned int param2);
public:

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

    void UpdateParams(float t);
};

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
