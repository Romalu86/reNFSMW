#pragma once
enum eREVERBFX;
struct TrackPathZone;
#include "../EAXSndUtil.h"
enum eTrackPathZoneType;
#include "SFXCTL.hpp"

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
    void AttachController(SFXCTL* psfxctl) ;
    void SetupSFX(CSTATE_Base* state) ;
    void Destroy() ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

    bool IsInTunnel();
    void EndTunnelVerb();
    TrackPathZone* GetTunnelType(bVector3& pos, eTrackPathZoneType zonetype);
    void AdjustReverbOffset(int reverboffset);
    void SetCurrentReverbType(eREVERBFX ereverbtype, int reverboffset);
public:

public:

public:

public:

    void InitSFX();
public:

    void UpdateIsInTunnel(float t);
public:

    void UpdateOcclusion(float t);
public:

    void UpdateDriveBySnds(float t);
public:

    void UpdateCityVerb(float t);
public:

    void UpdateReflectionParams(float t);
public:

    void UpdateParams(float t);
public:

public:

public:

public:

public:

    void UpdateMixerOutputs();
public:

public:

public:

    bool IsReadyForSwitch();
public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

public:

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
