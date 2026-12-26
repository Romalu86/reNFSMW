#pragma once
#include "../EAXSndUtil.h"
enum eSFX_NITROUS;
namespace Csis { class FX_PURGE; }
namespace Csis { class FX_NITROUS; }
class SFXCTL_3DCarPos;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

class CARSFX_Nitrous : public CARSFX
{
public:
    CARSFX_Nitrous();
    virtual ~CARSFX_Nitrous();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

public:

    void Destroy();
public:

    void InitSFX();
public:

public:

public:

    void SetupLoadData();
public:

    void SetupSFX(CSTATE_Base* state);
public:

    void Stop();
public:

    int Play(int type, int volume, int azimuth);
public:

    void PlayPurge();
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    Csis::FX_NITROUS* m_NitrousControl;
    Csis::FX_PURGE* m_NitrousPurge;
    eSFX_NITROUS eNitrousState;
    int m_NitrousPlayHandle;
    int CurVol;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    SFXCTL_Shifting* m_pShiftCtl;
    cInterpLine m_NitrousPitchBoost;
};

inline SndBase::TypeInfo* CARSFX_Nitrous::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
