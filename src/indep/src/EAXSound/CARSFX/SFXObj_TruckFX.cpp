#include <DMixInputs.hpp>
#include <cmath>
#include <cmath>
#include "../../../bware/inc/bMath.hpp"
#include "../EAXCarState.hpp"
#include "../EAXSound.hpp"
#include "../EAXSndUtil.h"
extern int IsSoundEnabled;
#include "../SND_GEN/ENVIRO_AEMS.h"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"
#include "../carsfx/SFXObj_TruckFX.hpp"

// PC TypeInfo 0x8efdd4; all four original fields traced.
SndBase::TypeInfo SFXObj_TruckFX::s_TypeInfo = {static_cast<int>(0x20130u), const_cast<char*>("SFXObj_TruckFX"), &SndBase::s_TypeInfo, &SFXObj_TruckFX::CreateObject};


SndBase::TypeInfo* SFXObj_TruckFX::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXObj_TruckFX::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efde4; all four original fields traced.
SndBase::TypeInfo CARSFX_TruckWoosh::s_TypeInfo = {static_cast<int>(0xc00e0u), const_cast<char*>("CARSFX_TruckWoosh"), &CARSFX_TrafficWoosh::s_TypeInfo, &CARSFX_TruckWoosh::CreateObject};


SndBase::TypeInfo* CARSFX_TruckWoosh::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* CARSFX_TruckWoosh::GetTypeName() const
{
    return s_TypeInfo.typeName;
}
// PC TypeInfo 0x8efdf4; all four original fields traced.
SndBase::TypeInfo SFXCTL_3DTrailerPos::s_TypeInfo = {static_cast<int>(0xc00f0u), const_cast<char*>("SFXCTL_3DTrailerPos"), &SFXCTL_3DCarPos::s_TypeInfo, &SFXCTL_3DTrailerPos::CreateObject};


SndBase::TypeInfo* SFXCTL_3DTrailerPos::GetTypeInfo() const
{
    return &s_TypeInfo;
}


const char* SFXCTL_3DTrailerPos::GetTypeName() const
{
    return s_TypeInfo.typeName;
}


int SFXObj_TruckFX::GetController(int index )
{
    return -1;
}


void SFXObj_TruckFX::AttachController(SFXCTL* control )
{

}


void SFXObj_TruckFX::Detach()
{
    Destroy();
}


int CARSFX_TruckWoosh::GetController(int index)
{
    return index == 0 ? 15 : -1;
}


void SFXObj_TruckFX::SetupSFX(CSTATE_Base* state)
{
    BindSoundState(state);
}


void CARSFX_TruckWoosh::AttachController(SFXCTL* control)
{
    switch (control->GetObjectIndex())
    {
    case 15: m_p3DTrailerPos = static_cast<SFXCTL_3DCarPos*>(control); break;
    }
}


void SFXObj_TruckFX::Destroy()
{
    delete m_pTruckFX;
    m_pTruckFX = 0;
}


void SFXObj_TruckFX::InitSFX()
{
    if (IsSoundEnabled) SndBase::InitSFX();
}


void CARSFX_TruckWoosh::InitSFX()
{
    SndBase::InitSFX();
    m_p3DTrailerPos->AssignPositionVector(&m_vTrailerPos);
    m_p3DTrailerPos->AssignVelocityVector(&m_vTrailerVel);
}


bool CARSFX_TruckWoosh::IsPlayerCarInRadius()
{
    return GetPlayerCarInRadius(m_vTrailerPos, 10.0f) != 0;
}


SFXObj_TruckFX::~SFXObj_TruckFX()
{
    Destroy();
}


CARSFX_TruckWoosh::~CARSFX_TruckWoosh()
{

}


SFXObj_TruckFX::SFXObj_TruckFX()
{
    m_pTruckFX=0;
    m_fSpeed=0.0f;
    m_bStopped=true;
}


#pragma optimize("y", off)
CARSFX_TruckWoosh::CARSFX_TruckWoosh()
    : m_TrailerRef(0)
{
    m_p3DTrailerPos=0;
    m_vTrailerPos.x=0.0f;
    m_vTrailerPos.y=0.0f;
    m_vTrailerPos.z=0.0f;
    m_vTrailerVel.x=0.0f;
    m_vTrailerVel.y=0.0f;
    m_vTrailerVel.z=0.0f;
}
#pragma optimize("", on)


#pragma optimize("s", on)
#pragma inline_depth(1)
void CARSFX_TruckWoosh::UpdateParams(float t)
{
    EAX_CarState* pcar=GetPhysCar();
    if (pcar->GetContext()==Sound::CONTEXT_TRACTOR && pcar->mTrailerID) {
        m_TrailerRef.Set(pcar->mTrailerID);
        if (m_TrailerRef.IsValid()) {
            m_vTrailerPos.x=m_TrailerRef.GetMatrix()->v3.x;
            m_vTrailerPos.y=m_TrailerRef.GetMatrix()->v3.y;
            m_vTrailerPos.z=m_TrailerRef.GetMatrix()->v3.z;
            pcar=GetPhysCar();
            m_vTrailerVel.x=pcar->GetVelocity()->x;
            m_vTrailerVel.y=pcar->GetVelocity()->y;
            m_vTrailerVel.z=pcar->GetVelocity()->z;
        }
    }
    CARSFX_TrafficWoosh::UpdateParams(t);
}
#pragma inline_depth()
#pragma optimize("", on)


void SFXObj_TruckFX::ProcessUpdate()
{
    int x;
    if (!m_pTruckFX) return;
    if (m_pTruckFX->GetRefCount()==1) {
        delete m_pTruckFX;
        m_pTruckFX=0;
        return;
    }
    m_pTruckFX->SetVolume((GetInputBlockPtr() ? ((static_cast<volatile int&>(GetInputBlockPtr()[0]) >> 16) & 0x7fff) : 0));
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[0];
        if (!(g_pEAXSound->GetCurAudioSettings()->AudioMode)) x=0;
        else x&=0xffff;
    } else x=0;
    m_pTruckFX->SetAzimuth(x);
    if (GetInputBlockPtr()) {
        x=GetInputBlockPtr()[1];
        x=NFSMixShape::GetIntPitchMultFromCents(x & 0xffff);
    } else x=0;
    m_pTruckFX->SetPitch_OFFSET(x-4096);
    m_pTruckFX->CommitMemberData();
}


void SFXObj_TruckFX::UpdateParams(float t )
{
    if (!m_pTruckFX) {
        if (GetPhysCar()->IsShifting()) {
            int rand_puff_ID=bRandom(4)+2;
            g_pEAXSound->SetCsisName(const_cast<char*>("Csis::Tractor air puff SFX"));
            m_pTruckFX=new Csis::FX_TRUCK_FX(rand_puff_ID,0,0,GetDMixAzimuthOutput(0),25000,0,32767,0);
            if (!m_pTruckFX || m_pTruckFX->GetRefCount()<3) {
                delete m_pTruckFX; m_pTruckFX=0; return;
            }
        } else if (GetPhysCar()->GetBrake()>0.5f || GetPhysCar()->GetEBrake()>0.0f) {
            const bVector3* velocity=GetPhysCar()->GetVelocity();
            long double speed=std::sqrt(static_cast<long double>(velocity->x)*velocity->x+
                                        static_cast<long double>(velocity->y)*velocity->y+
                                        static_cast<long double>(velocity->z)*velocity->z)*2.236989974975586f;
            if (speed<1.0f && m_fSpeed>=1.0f && !m_bStopped) {
                int rand_brake_ID=bRandom(2);
                g_pEAXSound->SetCsisName(const_cast<char*>("Csis::Tractor brake SFX"));
                m_pTruckFX=new Csis::FX_TRUCK_FX(rand_brake_ID,0,0,GetDMixAzimuthOutput(0),25000,0,32767,0);
                if (!m_pTruckFX || m_pTruckFX->GetRefCount()<3) {
                    delete m_pTruckFX; m_pTruckFX=0; return;
                }
                m_bStopped=true;
            }
        }
    }
    if (m_bStopped) {
        const bVector3* velocity=GetPhysCar()->GetVelocity();
        long double speed=std::sqrt(static_cast<long double>(velocity->y)*velocity->y+
                                    static_cast<long double>(velocity->z)*velocity->z+
                                    static_cast<long double>(velocity->x)*velocity->x)*2.236989974975586f;
        if (speed>m_fSpeed) m_bStopped=false;
    }
    const bVector3* velocity=GetPhysCar()->GetVelocity();
    m_fSpeed=static_cast<float>(std::sqrt(static_cast<long double>(velocity->x)*velocity->x+
                                        static_cast<long double>(velocity->y)*velocity->y+
                                        static_cast<long double>(velocity->z)*velocity->z)*2.236989974975586f);
}


SndBase* SFXCTL_3DTrailerPos::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXCTL_3DTrailerPos;
    return new (GetStaticTypeInfo()->typeName, true) SFXCTL_3DTrailerPos;
}


SndBase* SFXObj_TruckFX::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) SFXObj_TruckFX;
    return new (GetStaticTypeInfo()->typeName, true) SFXObj_TruckFX;
}


SndBase* CARSFX_TruckWoosh::CreateObject(unsigned int allocator)
{
    if (allocator == 0)
        return new (GetStaticTypeInfo()->typeName, false) CARSFX_TruckWoosh;
    return new (GetStaticTypeInfo()->typeName, true) CARSFX_TruckWoosh;
}

// R25 complete PC reconstruction; see lane/evidence audit.
#pragma optimize("y", off)
#pragma inline_depth(0)
eDRIVE_BY_TYPE CARSFX_TruckWoosh::GetWooshSample()
{
    EAX_CarState* pcar = GetClosestPlayerCar(GetPhysCar()->GetPosition());
    if (!pcar) return static_cast<eDRIVE_BY_TYPE>(1);
    bVector3 normalvel;
    PcNormalizeVector3(&normalvel, &m_vTrailerVel);
    const bVector3& nativeForward = *pcar->GetForwardVector();
    const float nativeDot =
        (static_cast<float>(normalvel.y) * nativeForward.y +
         static_cast<float>(normalvel.z) * nativeForward.z) +
         static_cast<float>(normalvel.x) * nativeForward.x;
    if (std::fabs(nativeDot) < 0.2) {
        GetOutputBlockPtr()[6] = 32767;
        return GetPhysCar()->GetAttributes()->WooshType();
    }
    GetOutputBlockPtr()[6] = 0;
    return static_cast<eDRIVE_BY_TYPE>(8);
}
#pragma inline_depth()
#pragma optimize("", on)
