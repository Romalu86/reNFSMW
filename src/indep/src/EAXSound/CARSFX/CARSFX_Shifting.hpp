#pragma once
namespace Attrib { namespace Gen { class shiftpattern; class engineaudio; } }
namespace Csis { class CAR_WHINE; }
namespace Csis { class CAR_SWTN; }
namespace Csis { class FX_SHIFTING_01; }
class SFXCTL_3DCarPos;
class SFXCTL_AccelTrans;
class SFXCTL_Shifting;
#include "../SFX_base.hpp"

class CARSFX_Shift : public CARSFX
{
public:
    CARSFX_Shift();
    virtual ~CARSFX_Shift();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

    void UpdateMixerOutputs();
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

    void Destroy();
public:

    void SetupLoadData();
public:

    void SetupSFX(CSTATE_Base* state);
public:

    void PlayDisengageSnd();
public:

    void PlayEngageSnd();
public:

    void PlayAccelSnd();
public:

    void PlayDecelSnd();
public:

    void PlayShiftSnd();
public:

    void PlayGearWhine();
public:

    void PlayBrakesMashed();
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    Csis::FX_SHIFTING_01* m_ShiftGear;
    Csis::FX_SHIFTING_01* m_BrakePedal;
    Csis::CAR_SWTN* m_DeccelSnd;
    Csis::CAR_SWTN* m_AccelSnd;
    Csis::CAR_SWTN* m_Disengage;
    Csis::CAR_SWTN* m_Engage;
    Csis::CAR_WHINE* m_Whine;
    SFXCTL_3DCarPos* m_p3DCarPosCtl;
    SFXCTL_Shifting* m_pShiftCtl;
    SFXCTL_AccelTrans* m_pAccelTransCtl;
    Attrib::Gen::shiftpattern* m_pShiftingPatternData;
    Attrib::Gen::engineaudio* m_pSweetnersData;
};

inline SndBase::TypeInfo* CARSFX_Shift::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
