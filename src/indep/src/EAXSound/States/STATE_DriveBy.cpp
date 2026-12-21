#include "STATE_DriveBy.hpp"

// PC StateInfo 0x8ef9e4; all four original fields traced.
CSTATE_Base::StateInfo CSTATE_DriveBy::s_StateInfo = {static_cast<int>(0x80000u), "CSTATE_DriveBy", &CSTATE_Base::s_StateInfo, &CSTATE_DriveBy::CreateState};


CSTATE_Base::StateInfo* CSTATE_DriveBy::GetStateInfo() const
{
    return &s_StateInfo;
}


const char* CSTATE_DriveBy::GetStateName() const
{
    return s_StateInfo.stateName;
}


CSTATE_DriveBy::~CSTATE_DriveBy()
{

}


void CSTATE_DriveBy::Attach(void* pAttachment)
{
    const stDriveByInfo* data = static_cast<const stDriveByInfo*>(pAttachment);
    m_DriveByInfo.eDriveByType = data->eDriveByType;
    m_DriveByInfo.pEAXCar = data->pEAXCar;
    m_DriveByInfo.ClosingVelocity = data->ClosingVelocity;
    const float y = data->vLocation.y;
    const float z = data->vLocation.z;
    m_DriveByInfo.vLocation.x = data->vLocation.x;
    m_DriveByInfo.vLocation.y = y;
    m_DriveByInfo.vLocation.z = z;
    m_DriveByInfo.UniqueID = data->UniqueID;
    CSTATE_Base::Attach(pAttachment);
}


#pragma optimize("s", on)
bool CSTATE_DriveBy::Detach()
{
    return CSTATE_Base::Detach() ? true : false;
}
#pragma optimize("", on)


CSTATE_DriveBy::CSTATE_DriveBy()
{
    m_DriveByInfo.eDriveByType = static_cast<eDRIVE_BY_TYPE>(2);
    m_DriveByInfo.pEAXCar = 0;
    m_DriveByInfo.ClosingVelocity = 0.0f;
    m_DriveByInfo.vLocation.x = 0.0f;
    m_DriveByInfo.vLocation.y = 0.0f;
    m_DriveByInfo.vLocation.z = 0.0f;
    m_DriveByInfo.UniqueID = 0;
}


CSTATE_Base* CSTATE_DriveBy::CreateState(unsigned int allocator)
{
    if (allocator == 0)
        return new (s_StateInfo.stateName, false) CSTATE_DriveBy;
    return new (s_StateInfo.stateName, true) CSTATE_DriveBy;
}
