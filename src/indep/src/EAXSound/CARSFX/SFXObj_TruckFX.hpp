#pragma once
#include "../../World/WorldConn.h"
namespace Csis { class FX_TRUCK_FX; }
class SFXCTL_3DCarPos;
#include "../SFX_base.hpp"
#include "CARSFX_TrafficFX.hpp"
#include "../sfxctl/SFXCTL_3DCarPos.hpp"

class SFXObj_TruckFX : public CARSFX
{
public:
    SFXObj_TruckFX();
    virtual ~SFXObj_TruckFX();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void AttachController(SFXCTL* psfxctl) ;
    void Detach() ;
protected:
    static TypeInfo s_TypeInfo;
public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

    void Destroy();
public:

    void InitSFX();
public:

public:

public:

    void ProcessUpdate();
public:

    void UpdateParams(float t);
public:

    Csis::FX_TRUCK_FX* m_pTruckFX;
    float m_fSpeed;
    bool m_bStopped;
};

class CARSFX_TruckWoosh : public CARSFX_TrafficWoosh
{
public:
    CARSFX_TruckWoosh();
    virtual ~CARSFX_TruckWoosh();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    void InitSFX();
public:

    bool IsPlayerCarInRadius();
    eDRIVE_BY_TYPE GetWooshSample() ;
public:

public:

    void UpdateParams(float t);
public:

    SFXCTL_3DCarPos* m_p3DTrailerPos;
    __declspec(align(16)) bVector3 m_vTrailerPos;
    __declspec(align(16)) bVector3 m_vTrailerVel;
    WorldConn::Reference m_TrailerRef;
};

class SFXCTL_3DTrailerPos : public SFXCTL_3DCarPos
{
public:

    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
};

inline SndBase::TypeInfo* SFXObj_TruckFX::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* CARSFX_TruckWoosh::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SndBase::TypeInfo* SFXCTL_3DTrailerPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
