#pragma once
class cStichWrapper;
#include "../SFX_base.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class CARSFX_BottomOut : public CARSFX
{
public:
    CARSFX_BottomOut();
    virtual ~CARSFX_BottomOut();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Destroy();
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
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    // R20 provisional field spelling; native 0x38..0x43; partial ABI.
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
public:
    // Original named declaration subset; complete derived ABI remains open.
    void LandJumpPlay(float Intensity, bool HardLanding);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void BottomOutPlay(unsigned int Intensity);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void ProcessUpdate();
public:
    // Complete original/native storage, including previously registered PC-only fields.
    cStichWrapper* m_pBottomOut;
    cStichWrapper* m_pStichLandJump[3];
    float mPcLandingIntensity[3];
    cStichWrapper* m_pJumpCamCrash;
    bool FrontWheelsTouched;
    float FrontHangTime;
    bool RearWheelsTouched;
    float RearHangTime;
    bool RightWheelsTouched;
    float RightHangTime;
    bool LeftWheelsTouched;
    float LeftHangTime;
    bool IsCarLeaningHeavily;
};


inline SndBase::TypeInfo* CARSFX_BottomOut::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(CARSFX_BottomOut) == 0x6c, "PC CARSFX_BottomOut size");
static_assert(__alignof(CARSFX_BottomOut) == 4, "PC CARSFX_BottomOut alignment");
static_assert(offsetof(CARSFX_BottomOut, m_pBottomOut) == 0x28, "PC CARSFX_BottomOut m_pBottomOut offset");
static_assert(offsetof(CARSFX_BottomOut, m_pStichLandJump) == 0x2c, "PC CARSFX_BottomOut m_pStichLandJump offset");
static_assert(offsetof(CARSFX_BottomOut, mPcLandingIntensity) == 0x38, "PC CARSFX_BottomOut mPcLandingIntensity offset");
static_assert(offsetof(CARSFX_BottomOut, m_pJumpCamCrash) == 0x44, "PC CARSFX_BottomOut m_pJumpCamCrash offset");
static_assert(offsetof(CARSFX_BottomOut, FrontWheelsTouched) == 0x48, "PC CARSFX_BottomOut FrontWheelsTouched offset");
static_assert(offsetof(CARSFX_BottomOut, FrontHangTime) == 0x4c, "PC CARSFX_BottomOut FrontHangTime offset");
static_assert(offsetof(CARSFX_BottomOut, RearWheelsTouched) == 0x50, "PC CARSFX_BottomOut RearWheelsTouched offset");
static_assert(offsetof(CARSFX_BottomOut, RearHangTime) == 0x54, "PC CARSFX_BottomOut RearHangTime offset");
static_assert(offsetof(CARSFX_BottomOut, RightWheelsTouched) == 0x58, "PC CARSFX_BottomOut RightWheelsTouched offset");
static_assert(offsetof(CARSFX_BottomOut, RightHangTime) == 0x5c, "PC CARSFX_BottomOut RightHangTime offset");
static_assert(offsetof(CARSFX_BottomOut, LeftWheelsTouched) == 0x60, "PC CARSFX_BottomOut LeftWheelsTouched offset");
static_assert(offsetof(CARSFX_BottomOut, LeftHangTime) == 0x64, "PC CARSFX_BottomOut LeftHangTime offset");
static_assert(offsetof(CARSFX_BottomOut, IsCarLeaningHeavily) == 0x68, "PC CARSFX_BottomOut IsCarLeaningHeavily offset");
