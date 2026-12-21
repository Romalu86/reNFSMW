#pragma once
enum eREVERBFX;
struct TrackPathZone;
#include "../EAXSndUtil.h"
enum eTrackPathZoneType;
#include "SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_Tunnel : public SFXCTL
{
public:
    SFXCTL_Tunnel();
    virtual ~SFXCTL_Tunnel();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    static eTrackPathZoneType m_PlayerZoneType;
    int GetController(int index) ;
    void AttachController(SFXCTL* control) ;
    void SetupSFX(CSTATE_Base* state) ;
    void Destroy() ;
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsInTunnel();
    void EndTunnelVerb();
    TrackPathZone* GetTunnelType(bVector3& pos, eTrackPathZoneType zonetype);
    void AdjustReverbOffset(int reverboffset);
    void SetCurrentReverbType(eREVERBFX ereverbtype, int reverboffset);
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
    void UpdateIsInTunnel(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateOcclusion(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateDriveBySnds(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateCityVerb(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateReflectionParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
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
    void UpdateMixerOutputs();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    bool IsReadyForSwitch();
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
public:
    // Complete original/native storage, including previously registered PC-only fields.
    bool m_bIsInTunnel;
    bool m_bWasInTunnel;
    float m_LastOcclusionTest;
    bool IsOccluded;
    eTrackPathZoneType FutureZoneType;
    eTrackPathZoneType CurZoneType;
    bool bPlayDriveBy;
    __declspec(align(16)) bVector3 vDriveByLoc;
    float m_fIntensity;
    float tTimeToWaitBeforeAnotherDriveBy;
    TrackPathZone* pLastZoneWePlayedWooshFor;
    bool bPlayTunnelExit;
    float m_fExitIntensity;
    float tTimeToWaitBeforeAnotherExitDriveBy;
    TrackPathZone* pLastZoneWePlayedExitWooshFor;
    bool bIsTunnelRamping;
    int m_PrevReverbZone;
    int m_CurReverbZone;
    cInterpLine ReflRamp;
    bool bFadingOut;
    bool bFadingIn;
    bool bIsReadyForSwitch;
    bool m_IsLeadCar;
    eREVERBFX m_ReverbType;
    float m_ReverbOffset;
    eREVERBFX m_TargetType;
    float m_CurWetGinsu;
    float m_CurDryGinsu;
    float m_CurWetAems;
    float m_CurDryAems;
    float m_CurWetGinsuTarget;
    float m_CurWetAemsTarget;
    float m_CurDryGinsuTarget;
    float m_CurDryAemsTarget;
    int m_GinsuWetVol;
    int m_GinsuDryVol;
    int m_AEMSWetVol;
    int m_AEMSDryVol;
    bool bToggleOffset;
};


inline bool SFXCTL_Tunnel::IsInTunnel()
{
    return m_bIsInTunnel;
}


inline bool SFXCTL_Tunnel::IsReadyForSwitch()
{
    return bIsReadyForSwitch;
}


inline SndBase::TypeInfo* SFXCTL_Tunnel::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_Tunnel) == 0xe0, "PC SFXCTL_Tunnel size");
static_assert(__alignof(SFXCTL_Tunnel) == 16, "PC SFXCTL_Tunnel alignment");
static_assert(offsetof(SFXCTL_Tunnel, m_bIsInTunnel) == 0x28, "PC SFXCTL_Tunnel m_bIsInTunnel offset");
static_assert(offsetof(SFXCTL_Tunnel, m_bWasInTunnel) == 0x29, "PC SFXCTL_Tunnel m_bWasInTunnel offset");
static_assert(offsetof(SFXCTL_Tunnel, m_LastOcclusionTest) == 0x2c, "PC SFXCTL_Tunnel m_LastOcclusionTest offset");
static_assert(offsetof(SFXCTL_Tunnel, IsOccluded) == 0x30, "PC SFXCTL_Tunnel IsOccluded offset");
static_assert(offsetof(SFXCTL_Tunnel, FutureZoneType) == 0x34, "PC SFXCTL_Tunnel FutureZoneType offset");
static_assert(offsetof(SFXCTL_Tunnel, CurZoneType) == 0x38, "PC SFXCTL_Tunnel CurZoneType offset");
static_assert(offsetof(SFXCTL_Tunnel, bPlayDriveBy) == 0x3c, "PC SFXCTL_Tunnel bPlayDriveBy offset");
static_assert(offsetof(SFXCTL_Tunnel, vDriveByLoc) == 0x40, "PC SFXCTL_Tunnel vDriveByLoc offset");
static_assert(offsetof(SFXCTL_Tunnel, m_fIntensity) == 0x50, "PC SFXCTL_Tunnel m_fIntensity offset");
static_assert(offsetof(SFXCTL_Tunnel, tTimeToWaitBeforeAnotherDriveBy) == 0x54, "PC SFXCTL_Tunnel tTimeToWaitBeforeAnotherDriveBy offset");
static_assert(offsetof(SFXCTL_Tunnel, pLastZoneWePlayedWooshFor) == 0x58, "PC SFXCTL_Tunnel pLastZoneWePlayedWooshFor offset");
static_assert(offsetof(SFXCTL_Tunnel, bPlayTunnelExit) == 0x5c, "PC SFXCTL_Tunnel bPlayTunnelExit offset");
static_assert(offsetof(SFXCTL_Tunnel, m_fExitIntensity) == 0x60, "PC SFXCTL_Tunnel m_fExitIntensity offset");
static_assert(offsetof(SFXCTL_Tunnel, tTimeToWaitBeforeAnotherExitDriveBy) == 0x64, "PC SFXCTL_Tunnel tTimeToWaitBeforeAnotherExitDriveBy offset");
static_assert(offsetof(SFXCTL_Tunnel, pLastZoneWePlayedExitWooshFor) == 0x68, "PC SFXCTL_Tunnel pLastZoneWePlayedExitWooshFor offset");
static_assert(offsetof(SFXCTL_Tunnel, bIsTunnelRamping) == 0x6c, "PC SFXCTL_Tunnel bIsTunnelRamping offset");
static_assert(offsetof(SFXCTL_Tunnel, m_PrevReverbZone) == 0x70, "PC SFXCTL_Tunnel m_PrevReverbZone offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurReverbZone) == 0x74, "PC SFXCTL_Tunnel m_CurReverbZone offset");
static_assert(offsetof(SFXCTL_Tunnel, ReflRamp) == 0x78, "PC SFXCTL_Tunnel ReflRamp offset");
static_assert(offsetof(SFXCTL_Tunnel, bFadingOut) == 0x94, "PC SFXCTL_Tunnel bFadingOut offset");
static_assert(offsetof(SFXCTL_Tunnel, bFadingIn) == 0x95, "PC SFXCTL_Tunnel bFadingIn offset");
static_assert(offsetof(SFXCTL_Tunnel, bIsReadyForSwitch) == 0x96, "PC SFXCTL_Tunnel bIsReadyForSwitch offset");
static_assert(offsetof(SFXCTL_Tunnel, m_IsLeadCar) == 0x97, "PC SFXCTL_Tunnel m_IsLeadCar offset");
static_assert(offsetof(SFXCTL_Tunnel, m_ReverbType) == 0x98, "PC SFXCTL_Tunnel m_ReverbType offset");
static_assert(offsetof(SFXCTL_Tunnel, m_ReverbOffset) == 0x9c, "PC SFXCTL_Tunnel m_ReverbOffset offset");
static_assert(offsetof(SFXCTL_Tunnel, m_TargetType) == 0xa0, "PC SFXCTL_Tunnel m_TargetType offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurWetGinsu) == 0xa4, "PC SFXCTL_Tunnel m_CurWetGinsu offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurDryGinsu) == 0xa8, "PC SFXCTL_Tunnel m_CurDryGinsu offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurWetAems) == 0xac, "PC SFXCTL_Tunnel m_CurWetAems offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurDryAems) == 0xb0, "PC SFXCTL_Tunnel m_CurDryAems offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurWetGinsuTarget) == 0xb4, "PC SFXCTL_Tunnel m_CurWetGinsuTarget offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurWetAemsTarget) == 0xb8, "PC SFXCTL_Tunnel m_CurWetAemsTarget offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurDryGinsuTarget) == 0xbc, "PC SFXCTL_Tunnel m_CurDryGinsuTarget offset");
static_assert(offsetof(SFXCTL_Tunnel, m_CurDryAemsTarget) == 0xc0, "PC SFXCTL_Tunnel m_CurDryAemsTarget offset");
static_assert(offsetof(SFXCTL_Tunnel, m_GinsuWetVol) == 0xc4, "PC SFXCTL_Tunnel m_GinsuWetVol offset");
static_assert(offsetof(SFXCTL_Tunnel, m_GinsuDryVol) == 0xc8, "PC SFXCTL_Tunnel m_GinsuDryVol offset");
static_assert(offsetof(SFXCTL_Tunnel, m_AEMSWetVol) == 0xcc, "PC SFXCTL_Tunnel m_AEMSWetVol offset");
static_assert(offsetof(SFXCTL_Tunnel, m_AEMSDryVol) == 0xd0, "PC SFXCTL_Tunnel m_AEMSDryVol offset");
static_assert(offsetof(SFXCTL_Tunnel, bToggleOffset) == 0xd4, "PC SFXCTL_Tunnel bToggleOffset offset");
