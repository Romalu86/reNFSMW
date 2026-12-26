#pragma once
#include "../../../bware/inc/bMath.hpp"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "STATE_Base.hpp"

class EAXCar;

struct stDriveByInfo {
    eDRIVE_BY_TYPE eDriveByType;
    EAXCar* pEAXCar;
    float ClosingVelocity;
    __declspec(align(16)) bVector3 vLocation;
    unsigned int UniqueID;
};

class CSTATE_DriveBy : public CSTATE_Base
{
public:
    CSTATE_DriveBy();
    virtual ~CSTATE_DriveBy();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
protected:
    static StateInfo s_StateInfo;
public:

    stDriveByInfo m_DriveByInfo;
public:

    void Attach(void* pAttachment);
public:

    bool Detach();
};

inline CSTATE_Base::StateInfo* CSTATE_DriveBy::GetStaticStateInfo()
{
    return &s_StateInfo;
}
