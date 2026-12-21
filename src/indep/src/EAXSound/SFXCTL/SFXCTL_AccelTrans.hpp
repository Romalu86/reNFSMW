#pragma once
#include "../EAXSndUtil.h"
#include "../eaxcar.hpp"
enum FX_ACCEL_STATE;
class SFXCTL_Engine;
class SFXCTL_Shifting;
#include "../sfxctl/SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void AttachController(SFXCTL* control);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsActive();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original member construction order, verified against PC.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool ShouldBeginAccelTrans_Idle();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void BeginAccelTrans_Idle();
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool ShouldBeginAccelTrans();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void BeginAccelTrans();
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool ShouldPlayEngOffSweet();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateState(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateRPM(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateTRQ(float t);
public:
    // Complete original/native storage, including previously registered PC-only fields.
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

static_assert(sizeof(SFXCTL_AccelTrans) == 0x98, "PC SFXCTL_AccelTrans size");
static_assert(__alignof(SFXCTL_AccelTrans) == 4, "PC SFXCTL_AccelTrans alignment");
static_assert(offsetof(SFXCTL_AccelTrans, m_pEngineCtl) == 0x28, "PC SFXCTL_AccelTrans m_pEngineCtl offset");
static_assert(offsetof(SFXCTL_AccelTrans, m_pShiftCtl) == 0x2c, "PC SFXCTL_AccelTrans m_pShiftCtl offset");
static_assert(offsetof(SFXCTL_AccelTrans, m_InterpEngRPM) == 0x30, "PC SFXCTL_AccelTrans m_InterpEngRPM offset");
static_assert(offsetof(SFXCTL_AccelTrans, m_InterpEngVol) == 0x4c, "PC SFXCTL_AccelTrans m_InterpEngVol offset");
static_assert(offsetof(SFXCTL_AccelTrans, m_InterpEngTorque) == 0x68, "PC SFXCTL_AccelTrans m_InterpEngTorque offset");
static_assert(offsetof(SFXCTL_AccelTrans, eAccelTransFxState) == 0x84, "PC SFXCTL_AccelTrans eAccelTransFxState offset");
static_assert(offsetof(SFXCTL_AccelTrans, t_LastAccelTrans) == 0x88, "PC SFXCTL_AccelTrans t_LastAccelTrans offset");
static_assert(offsetof(SFXCTL_AccelTrans, IsAccelerating) == 0x8c, "PC SFXCTL_AccelTrans IsAccelerating offset");
static_assert(offsetof(SFXCTL_AccelTrans, OldIsAccelerating) == 0x8d, "PC SFXCTL_AccelTrans OldIsAccelerating offset");
static_assert(offsetof(SFXCTL_AccelTrans, m_pAccelTransDataSet) == 0x90, "PC SFXCTL_AccelTrans m_pAccelTransDataSet offset");
static_assert(offsetof(SFXCTL_AccelTrans, PlayEngOffSweet) == 0x94, "PC SFXCTL_AccelTrans PlayEngOffSweet offset");
