#pragma once
#include "../../../bware/inc/bMath.hpp"
enum eVOL_COLLISION;
namespace Sound { class CollisionEvent; }
namespace Csis { class FX_Scrape; }
class cStichWrapper;
class CSTATE_Collision;
class SFXCTL_3DObjPos;
#include "../SFX_base.hpp"

class SFXObj_Collision : public CARSFX
{
public:
    SFXObj_Collision();
    virtual ~SFXObj_Collision();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    int GetController(int index) ;
    void Detach() ;
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
public:

public:

public:

    void AttachController(SFXCTL* psfxctl);
public:

public:

    void SetupSFX(CSTATE_Base* state);
public:

public:

public:

public:

    void Destroy();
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

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    CSTATE_Collision* m_pCollisionState;
    Sound::CollisionEvent* m_pCollisionEvent;
    cStichWrapper* m_pCollisionStich;
    float m_fScrapeFade;
    Csis::FX_Scrape* m_pcsisScrape;
    SFXCTL_3DObjPos* m_p3DColPos;
    SFXCTL_3DObjPos* m_p3DScrapePos;
    eVOL_COLLISION VolSlot;
    eVOL_COLLISION AzimSlot;
    eVOL_COLLISION PitchSlot;
    eVOL_COLLISION ReverbSlot;
    bool FirstUpdate;
    int InitialAz;
    __declspec(align(16)) bVector3 vCollisionPos;
    __declspec(align(16)) bVector3 vScrapePos;
    __declspec(align(16)) bVector3 vVelocity;
};

inline SndBase::TypeInfo* SFXObj_Collision::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
