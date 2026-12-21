#pragma once
class SFXCTL_3DLeftWheelPos;
class SFXCTL_3DRightWheelPos;
class SFXCTL_Wheel;
namespace Csis { class FX_SKID; }
#include "../SFX_base.hpp"
#include "../sfxctl/SFXCTL_3DObjPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_Skids : public CARSFX
{
public:
    CARSFX_Skids();
    virtual ~CARSFX_Skids();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetupSFX(CSTATE_Base* state);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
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
    void SetupLoadData();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original instance storage in audited PC order.
    Csis::FX_SKID* m_pSkidControl;
    int SkidType;
    int m_SkidAzimuth[2];
    SFXCTL_Wheel* m_pWheelCtl;
    SFXCTL_3DLeftWheelPos* m_pLeftWheelPos;
    SFXCTL_3DRightWheelPos* m_pRightWheelPos;
    bool mDataLoaded;
};

class SFXCTL_3DRightWheelPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DRightWheelPos();
    virtual ~SFXCTL_3DRightWheelPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class SFXCTL_3DLeftWheelPos : public SFXCTL_3DObjPos
{
public:
    SFXCTL_3DLeftWheelPos();
    virtual ~SFXCTL_3DLeftWheelPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

class CARSFX_TrafficSkids : public CARSFX_Skids
{
public:
    CARSFX_TrafficSkids();
    virtual ~CARSFX_TrafficSkids();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Complete original instance storage in audited PC order.

};


inline SndBase::TypeInfo* CARSFX_Skids::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* CARSFX_TrafficSkids::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DRightWheelPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}


inline SndBase::TypeInfo* SFXCTL_3DLeftWheelPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_3DLeftWheelPos) == 0x5c, "PC SFXCTL_3DLeftWheelPos size");
static_assert(__alignof(SFXCTL_3DLeftWheelPos) == 4, "PC SFXCTL_3DLeftWheelPos alignment");

static_assert(sizeof(SFXCTL_3DRightWheelPos) == 0x5c, "PC SFXCTL_3DRightWheelPos size");
static_assert(__alignof(SFXCTL_3DRightWheelPos) == 4, "PC SFXCTL_3DRightWheelPos alignment");


inline SFXCTL_3DLeftWheelPos::SFXCTL_3DLeftWheelPos()
{

}


#pragma inline_depth(0)
inline SFXCTL_3DLeftWheelPos::~SFXCTL_3DLeftWheelPos()
{

}
#pragma inline_depth()


inline SFXCTL_3DRightWheelPos::SFXCTL_3DRightWheelPos()
{

}


#pragma inline_depth(0)
inline SFXCTL_3DRightWheelPos::~SFXCTL_3DRightWheelPos()
{

}
#pragma inline_depth()

static_assert(sizeof(CARSFX_Skids) == 0x48, "PC CARSFX_Skids size");
static_assert(__alignof(CARSFX_Skids) == 4, "PC CARSFX_Skids alignment");
static_assert(offsetof(CARSFX_Skids, m_pSkidControl) == 0x28, "PC CARSFX_Skids m_pSkidControl offset");
static_assert(offsetof(CARSFX_Skids, SkidType) == 0x2c, "PC CARSFX_Skids SkidType offset");
static_assert(offsetof(CARSFX_Skids, m_SkidAzimuth) == 0x30, "PC CARSFX_Skids m_SkidAzimuth offset");
static_assert(offsetof(CARSFX_Skids, m_pWheelCtl) == 0x38, "PC CARSFX_Skids m_pWheelCtl offset");
static_assert(offsetof(CARSFX_Skids, m_pLeftWheelPos) == 0x3c, "PC CARSFX_Skids m_pLeftWheelPos offset");
static_assert(offsetof(CARSFX_Skids, m_pRightWheelPos) == 0x40, "PC CARSFX_Skids m_pRightWheelPos offset");
static_assert(offsetof(CARSFX_Skids, mDataLoaded) == 0x44, "PC CARSFX_Skids mDataLoaded offset");

static_assert(sizeof(CARSFX_TrafficSkids) == 0x48, "PC CARSFX_TrafficSkids size");
static_assert(__alignof(CARSFX_TrafficSkids) == 4, "PC CARSFX_TrafficSkids alignment");
