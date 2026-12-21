#pragma once
#include "../../bware/inc/bMath.hpp"
#include "../generated/attribsys/classes/acceltrans.h"
#include "../generated/attribsys/classes/turbosfx.h"
#include "../generated/attribsys/classes/shiftpattern.h"
#include "../generated/attribsys/classes/engineaudio.h"
#include "States/STATE_Base.hpp"

enum eGINSU_ENG_TYPE { eGINSU_ENG_AEMS=0, eGINSU_ENG_SINGLE=1, eGINSU_ENG_DUAL=2 };
enum eSFXMessageType;
enum eAemsUpgradeLevel;
enum Gear;
class SFXCTL_Physics;
class DriverInfo;

class EAXCar : public CSTATE_Base
{
public:
    EAXCar();
    virtual ~EAXCar();
    StateInfo* GetStateInfo() const ;
    const char* GetStateName() const ;
    static StateInfo* GetStaticStateInfo();
    static CSTATE_Base* CreateState(unsigned int allocator);
    void PreLoadAssets() ;
    void Attach(void* attachment) ;
    bool Detach() ;
    void UpdateParams(float time) ;
    void ProcessUpdate() ;
    virtual void ProcessSoundSphere(unsigned int id, int mode, bVector3* position, float radius);
    virtual void UpdateCarPhysics() {}
    virtual void StartHonkHorn() {}
    virtual void StopHonkHorn() {}
    virtual bool IsHonking();
    virtual eAemsUpgradeLevel GetEngineUpgradeLevel();
    virtual int SFXMessage(eSFXMessageType message, unsigned int first, unsigned int second);
    virtual void UpdatePov();
    virtual int UpdateRotation();

    Attrib::Gen::engineaudio& GetEngineAttributes();
    void SetPhysicsCTLPtr(SFXCTL_Physics* control);
    SFXCTL_Physics* GetPhysicsCTL();
    float GetPhysTRQ();
    float GetPhysRPM();
    bool IsAccelerating();
    Gear GetCurGear();
    float GetThrottle();
    void SetPhysTRQ(float torque);
    void SetPhysRPM(float rpm);
    void SetIsAccelerating(float accelerating);
    void SetCurGear(Gear gear);
    void SetThrottle(float throttle);
    void SetFinalAudioRPM(float rpm);
    float GetFinalAudioRPM();
    int GetPOV();
    bool IsBumperCameraOn();
    bool IsRearCameraOn();
    bool IsHoodCameraOn();
    int GetRotation();
    float GetVelocityMagnitudeMPH();
    Attrib::Gen::engineaudio& GetAttributes();
    Attrib::Gen::shiftpattern& GetShiftInfo();
    Attrib::Gen::turbosfx& GetTurboInfo();
    Attrib::Gen::acceltrans& GetAccelInfo();

    // Original field order; PC construction and derived allocations establish
    // the vector member alignment. No unnamed storage is manufactured.
    int m_nHornState;
    Attrib::Gen::engineaudio m_FEEngineAttribs;
    SFXCTL_Physics* m_pPhysicsCTL;
    float PhysTRQ;
    float PhysRPM;
    bool bIsAccelerating;
    Gear CurGear;
    float fTrottle;
    float m_fAudioRPM;
    float t_CurTime;
    float t_DeltaTime;
    bool m_bIsInSoundSphere;
    __declspec(align(16)) bVector3 m_v3CurSpherePos;
    float m_fSphereRadius;
    DriverInfo* m_pDriverInfo;
    eGINSU_ENG_TYPE m_EngineType;
    eAemsUpgradeLevel m_nTrueEngineUpgradeLevel;
    eAemsUpgradeLevel m_EngUGL;
    eAemsUpgradeLevel m_TurboUGL;
    eAemsUpgradeLevel m_NOSUGL;
    eAemsUpgradeLevel m_TireUGL;
    eAemsUpgradeLevel m_TransmissionUGL;
    int m_PovType;
    int m_IsDriveCamera;
    int m_Rotation;
    Attrib::Gen::engineaudio mEngineInfo;
    Attrib::Gen::shiftpattern mShiftInfo;
    Attrib::Gen::turbosfx mTurboInfo;
    Attrib::Gen::acceltrans mAccelInfo;
    static Attrib::Gen::shiftpattern* g_ShiftInfo;
    static Attrib::Gen::turbosfx* g_TurboInfo;
protected:
    static StateInfo s_StateInfo;
};
static_assert(sizeof(EAXCar) == 0x120, "PC EAXCar allocation and member layout");


inline bool EAXCar::IsHonking()
{
    return false;
}


inline eAemsUpgradeLevel EAXCar::GetEngineUpgradeLevel()
{
    return m_EngUGL;
}


inline void EAXCar::SetPhysicsCTLPtr(SFXCTL_Physics* control)
{
    m_pPhysicsCTL = control;
}


inline SFXCTL_Physics* EAXCar::GetPhysicsCTL()
{
    return m_pPhysicsCTL;
}


inline float EAXCar::GetPhysTRQ()
{
    return PhysTRQ;
}


inline float EAXCar::GetPhysRPM()
{
    return PhysRPM;
}


inline bool EAXCar::IsAccelerating()
{
    return bIsAccelerating;
}


inline Gear EAXCar::GetCurGear()
{
    return CurGear;
}


inline float EAXCar::GetThrottle()
{
    return fTrottle;
}


inline void EAXCar::SetPhysTRQ(float torque)
{
    PhysTRQ = torque;
}


inline void EAXCar::SetPhysRPM(float rpm)
{
    PhysRPM = rpm;
}


inline void EAXCar::SetIsAccelerating(float accelerating)
{
    bIsAccelerating = accelerating != 0.0f;
}


inline void EAXCar::SetCurGear(Gear gear)
{
    CurGear = gear;
}


inline void EAXCar::SetThrottle(float throttle)
{
    fTrottle = throttle;
}


inline void EAXCar::SetFinalAudioRPM(float rpm)
{
    m_fAudioRPM = rpm;
}


inline float EAXCar::GetFinalAudioRPM()
{
    return m_fAudioRPM;
}


inline int EAXCar::GetPOV()
{
    return m_PovType;
}


inline int EAXCar::GetRotation()
{
    return m_Rotation;
}


inline Attrib::Gen::engineaudio& EAXCar::GetAttributes()
{
    return mEngineInfo;
}


inline Attrib::Gen::shiftpattern& EAXCar::GetShiftInfo()
{
    return mShiftInfo;
}


inline Attrib::Gen::turbosfx& EAXCar::GetTurboInfo()
{
    return mTurboInfo;
}


inline Attrib::Gen::acceltrans& EAXCar::GetAccelInfo()
{
    return mAccelInfo;
}


inline void EAXCar::PreLoadAssets()
{

}


inline void EAXCar::ProcessSoundSphere(unsigned int id , int mode , bVector3* position , float radius )
{

}

// R26 independent static accessor; dynamic GetStateInfo is a separate native body.
inline CSTATE_Base::StateInfo* EAXCar::GetStaticStateInfo()
{
    return &s_StateInfo;
}


inline Attrib::Gen::engineaudio& EAXCar::GetEngineAttributes()
{
    if (GetPhysCar()) return GetAttributes();
    return m_FEEngineAttribs;
}


inline bool EAXCar::IsBumperCameraOn()
{
    if (m_IsDriveCamera != 0 && m_PovType == 0) return true;
    return false;
}


inline bool EAXCar::IsHoodCameraOn()
{
    if (m_IsDriveCamera != 0 && m_PovType == 1) return true;
    return false;
}
