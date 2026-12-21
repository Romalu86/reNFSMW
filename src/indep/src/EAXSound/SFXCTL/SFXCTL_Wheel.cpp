#include "../EAXCarState.hpp"
#include "SFXCTL_Wheel.hpp"

// PC TypeInfo 0x8ee698; all four original fields traced.
#pragma data_seg(push, ".data$457")
SndBase::TypeInfo SFXCTL_Wheel::s_TypeInfo = {static_cast<int>(0x20010u), const_cast<char*>("SFXCTL_Wheel"), &SFXCTL::s_TypeInfo, &SFXCTL_Wheel::CreateObject};
#pragma data_seg(pop)


SndBase::TypeInfo* SFXCTL_Wheel::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_Wheel::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


void SFXCTL_Wheel::UpdateParams(float t )
{
    UpdateTireParams();
}


bVector3* SFXCTL_Wheel::GetWheelPos(int wheelID, int numtires)
{
    switch (numtires) {
    case 1: return GetPhysCar()->GetPosition();
    case 2:
        if (!wheelID) return &v3NewPosLeft;
        return &v3NewPosRight;
    default: return GetPhysCar()->GetPosition();
    }
}


SFXCTL_Wheel::SFXCTL_Wheel()
    : LeftSideTerrain(static_cast<const Attrib::Collection*>(0), 0, 0),
      RightSideTerrain(static_cast<const Attrib::Collection*>(0), 0, 0),
      PrevLeftSideTerrain(static_cast<const Attrib::Collection*>(0), 0, 0),
      PrevRightSideTerrain(static_cast<const Attrib::Collection*>(0), 0, 0)
{
    RightSideTouchingGround = true;
    LeftSideTouchingGround = true;
    LeftSideTerrain = Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0);
    RightSideTerrain = Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0);
    PrevLeftSideTerrain = Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0);
    PrevRightSideTerrain = Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0), 0, 0);
}


SFXCTL_Wheel::~SFXCTL_Wheel()
{

}


void SFXCTL_Wheel::InitSFX()
{
    LeftSideTerrain=Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0),0,0);
    RightSideTerrain=Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0),0,0);
    PrevLeftSideTerrain=Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0),0,0);
    PrevRightSideTerrain=Attrib::Gen::simsurface(static_cast<const Attrib::Collection*>(0),0,0);
}


SndBase* SFXCTL_Wheel::CreateObject(unsigned int allocator)
{
    return new (s_TypeInfo.typeName, allocator != 0) SFXCTL_Wheel;
}

float gfTireOffsetDist = 5.0f;
float gfTireFwdOffsetDist = 3.0f;

// PC 004BB580; R24 independent native audit in evidence.
void SFXCTL_Wheel::GenerateWheelPosition()
{
    EAX_CarState* nativeForwardCar = GetPhysCar();
    if (static_cast<int>(nativeForwardCar->GetContext()) == 3) return;
    EAX_CarState* nativePositionCar = GetPhysCar();
    const long double nativeLeftX = static_cast<float>(gfTireOffsetDist) * nativePositionCar->GetLeftVector()->x;
    bVector3 pv3LeftDir;
    pv3LeftDir.y = static_cast<float>(static_cast<float>(gfTireOffsetDist) * nativePositionCar->GetLeftVector()->y);
    pv3LeftDir.z = static_cast<float>(static_cast<float>(gfTireOffsetDist) * nativePositionCar->GetLeftVector()->z);
    bVector3 FwdOffsetVec;
    FwdOffsetVec.x = static_cast<float>(static_cast<float>(gfTireFwdOffsetDist) * nativeForwardCar->GetForwardVector()->x);
    FwdOffsetVec.y = static_cast<float>(static_cast<float>(gfTireFwdOffsetDist) * nativeForwardCar->GetForwardVector()->y);
    FwdOffsetVec.z = static_cast<float>(static_cast<float>(gfTireFwdOffsetDist) * nativeForwardCar->GetForwardVector()->z);
    const long double nativeRightX = static_cast<float>(nativePositionCar->GetPosition()->x) - nativeLeftX;
    const long double nativeRightY = static_cast<float>(nativePositionCar->GetPosition()->y) - pv3LeftDir.y;
    const float nativeRightZ = static_cast<float>(static_cast<float>(nativePositionCar->GetPosition()->z) - pv3LeftDir.z);
    v3NewPosRight.z = nativeRightZ;
    v3NewPosRight.x = static_cast<float>(nativeRightX);
    v3NewPosRight.y = static_cast<float>(nativeRightY);
    v3NewPosRight.x = static_cast<float>((FwdOffsetVec.x) + v3NewPosRight.x);
    v3NewPosRight.y = static_cast<float>((FwdOffsetVec.y) + v3NewPosRight.y);
    v3NewPosRight.z = static_cast<float>((FwdOffsetVec.z) + v3NewPosRight.z);
    const long double nativeLeftPositionX = nativeLeftX + nativePositionCar->GetPosition()->x;
    const long double nativeLeftPositionY = (pv3LeftDir.y) + nativePositionCar->GetPosition()->y;
    const float nativeLeftPositionZ = static_cast<float>((pv3LeftDir.z) + nativePositionCar->GetPosition()->z);
    v3NewPosLeft.z = nativeLeftPositionZ;
    v3NewPosLeft.x = static_cast<float>(nativeLeftPositionX);
    v3NewPosLeft.y = static_cast<float>(nativeLeftPositionY);
    v3NewPosLeft.x = static_cast<float>((FwdOffsetVec.x) + v3NewPosLeft.x);
    v3NewPosLeft.y = static_cast<float>((FwdOffsetVec.y) + v3NewPosLeft.y);
    v3NewPosLeft.z = static_cast<float>((FwdOffsetVec.z) + v3NewPosLeft.z);
}

#include "../EAXSndUtil.h"
#include <cmath>

// Original two-element tuning array and named slope dependency.
float gWheelSlipSensitivity[2] = {200.0f, 81.0f};
// Exact initialized native data; do not invoke endpoint-adjusting Initialize.
Slope g_WheelLoadSlope(Slope::PreserveFields,0.0f,1023.0f,0.0f,0.0f,0.0f,0.0f,false);

// PC 004BB6B0; R24 independent native audit in evidence.
void SFXCTL_Wheel::GenerateTerrainTypes()
{
    Attrib::Gen::simsurface FLTerrainType(GetPhysCar()->GetWheelTerrain(0));
    Attrib::Gen::simsurface FRTerrainType(GetPhysCar()->GetWheelTerrain(1));
    Attrib::Gen::simsurface RRTerrainType(GetPhysCar()->GetWheelTerrain(2));
    Attrib::Gen::simsurface RLTerrainType(GetPhysCar()->GetWheelTerrain(3));
    unsigned int nativeRearKey = RRTerrainType.GetCollection();
    Attrib::Gen::simsurface CurRight(FRTerrainType.GetCollection() == nativeRearKey
        ? FRTerrainType : RightSideTerrain);
    nativeRearKey = RLTerrainType.GetCollection();
    Attrib::Gen::simsurface CurLeft(FLTerrainType.GetCollection() == nativeRearKey
        ? FLTerrainType : LeftSideTerrain);
    PrevRightSideTerrain = RightSideTerrain;
    PrevLeftSideTerrain = LeftSideTerrain;
    if (GetPhysCar()->TireState(1) != static_cast<eTireDamage>(2) &&
        GetPhysCar()->TireState(2) != static_cast<eTireDamage>(2))
        RightSideTerrain = CurRight;
    else
        RightSideTerrain = Attrib::Gen::simsurface(0x8EE645B3u, 0, 0);
    if (GetPhysCar()->TireState(0) != static_cast<eTireDamage>(2) &&
        GetPhysCar()->TireState(3) != static_cast<eTireDamage>(2))
        LeftSideTerrain = CurLeft;
    else
        LeftSideTerrain = Attrib::Gen::simsurface(0x8EE645B3u, 0, 0);
}

// PC 004C4B90; R24 independent native audit in evidence.
void SFXCTL_Wheel::UpdateTireParams()
{
    GenerateWheelPosition();
    GenerateTerrainTypes();
    LeftSideTouchingGround = true;
    if (!GetPhysCar()->IsWheelTouchingGround(0) && !GetPhysCar()->IsWheelTouchingGround(3))
        LeftSideTouchingGround = false;
    RightSideTouchingGround = true;
    if (!GetPhysCar()->IsWheelTouchingGround(1) && !GetPhysCar()->IsWheelTouchingGround(2))
        RightSideTouchingGround = false;
    m_bvTotalRightWheelSlip.x = 0.0f;
    m_bvTotalRightWheelSlip.y = 0.0f;
    m_bvTotalLeftWheelSlip.x = 0.0f;
    m_bvTotalLeftWheelSlip.y = 0.0f;
    bVector2 wheelslip[4];
    for (int nloop = 0; nloop < 4; ++nloop) {
        m_fWheelTractionMag[nloop] = std::fabs(GetPhysCar()->GetWheelTractionUsage(nloop));
        wheelslip[nloop] = GetPhysCar()->GetWheelSlip(nloop);
        m_fLoad[nloop] = g_WheelLoadSlope.GetValue(GetPhysCar()->GetWheelLoad(nloop));
        if (nloop > 0 && nloop < 3) {
            if (GetPhysCar()->IsWheelTouchingGround(nloop)) {
                m_bvTotalRightWheelSlip.x = static_cast<float>((wheelslip[nloop].x) + m_bvTotalRightWheelSlip.x);
                m_bvTotalRightWheelSlip.y = static_cast<float>((wheelslip[nloop].y) + m_bvTotalRightWheelSlip.y);
            }
        } else if (GetPhysCar()->IsWheelTouchingGround(nloop)) {
            m_bvTotalLeftWheelSlip.x = static_cast<float>((m_bvTotalLeftWheelSlip.x) + wheelslip[nloop].x);
            m_bvTotalLeftWheelSlip.y = static_cast<float>((wheelslip[nloop].y) + m_bvTotalLeftWheelSlip.y);
        }
        long double nativeScaledSlip = static_cast<long double>(gWheelSlipSensitivity[0]) * wheelslip[nloop].x;
        float nativeRoundedSlip = static_cast<float>(nativeScaledSlip);
        m_NormWheelSlip[nloop].x = !(nativeScaledSlip > -1023.0f) ? -1023.0f
            : (nativeRoundedSlip > 1023.0f ? 1023.0f : nativeRoundedSlip);
        nativeScaledSlip = static_cast<long double>(gWheelSlipSensitivity[1]) * wheelslip[nloop].y;
        nativeRoundedSlip = static_cast<float>(nativeScaledSlip);
        m_NormWheelSlip[nloop].y = !(nativeScaledSlip > -1023.0f) ? -1023.0f
            : (nativeRoundedSlip > 1023.0f ? 1023.0f : nativeRoundedSlip);
    }
}
