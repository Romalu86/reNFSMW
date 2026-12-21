#pragma once
#include "../../../bware/inc/bMath.hpp"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "STATE_Base.hpp"

class EAXCar;
// Complete native DriveBy payload: vector at10, UniqueID20, size30, alignment10.
struct stDriveByInfo {
    eDRIVE_BY_TYPE eDriveByType;
    EAXCar* pEAXCar;
    float ClosingVelocity;
    __declspec(align(16)) bVector3 vLocation;
    unsigned int UniqueID;
};
// Complete native state storage for the original base and all derived fields.
// Modern compiler bytes and linked runtime behavior remain unverified.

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
    // Original field/method declaration; native state storage audited in R23.
    stDriveByInfo m_DriveByInfo;
public:
    // Original field/method declaration; native state storage audited in R23.
    void Attach(void* pAttachment);
public:
    // Original field/method declaration; native state storage audited in R23.
    bool Detach();
};


inline CSTATE_Base::StateInfo* CSTATE_DriveBy::GetStaticStateInfo()
{
    return &s_StateInfo;
}

static_assert(sizeof(stDriveByInfo) == 0x30, "PC DriveBy payload size");
static_assert(__alignof(stDriveByInfo) == 0x10, "PC DriveBy payload alignment");
static_assert(offsetof(stDriveByInfo, vLocation) == 0x10, "PC DriveBy vector offset");
static_assert(offsetof(stDriveByInfo, UniqueID) == 0x20, "PC DriveBy ID offset");

static_assert(sizeof(CSTATE_DriveBy) == 0x80, "PC CSTATE_DriveBy size");
static_assert(__alignof(CSTATE_DriveBy) == 0x10, "PC CSTATE_DriveBy alignment");
