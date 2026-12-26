#pragma once
#include "../EAXSndUtil.h"
#include "../eaxcar.hpp"
enum FX_ACCEL_STATE;
class SFXCTL_Engine;
class SFXCTL_Shifting;
#include "../sfxctl/SFXCTL.hpp"

class SFXCTL_AccelTrans : public SFXCTL
{
public:
    SFXCTL_AccelTrans();
    virtual ~SFXCTL_AccelTrans();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Destroy() ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

    bool IsActive();
public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

public:

    bool ShouldBeginAccelTrans_Idle();
public:

    void BeginAccelTrans_Idle();
public:

    bool ShouldBeginAccelTrans();
public:

    void BeginAccelTrans();
public:

    bool ShouldPlayEngOffSweet();
public:

    void UpdateState(float t);
public:

    void UpdateParams(float t);
public:

    void UpdateRPM(float t);
public:

    void UpdateTRQ(float t);
public:

    SFXCTL_Engine* m_pEngineCtl;
    SFXCTL_Shifting* m_pShiftCtl;
    cInterpLine m_InterpEngRPM;
    cInterpLine m_InterpEngVol;
    cInterpLine m_InterpEngTorque;
    FX_ACCEL_STATE eAccelTransFxState;
    float t_LastAccelTrans;
    bool IsAccelerating;
    bool OldIsAccelerating;
    Attrib::Gen::acceltrans* m_pAccelTransDataSet;
    bool PlayEngOffSweet;
};

inline bool SFXCTL_AccelTrans::IsActive()
{
    return eAccelTransFxState != static_cast<FX_ACCEL_STATE>(0);
}

inline SndBase::TypeInfo* SFXCTL_AccelTrans::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
