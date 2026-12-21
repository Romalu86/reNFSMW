#pragma once
#include "../../../../bware/inc/bMath.hpp"
#include "../../sfxctl/SFXCTL_3DCarPos.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_3DRearPos : public SFXCTL_3DCarPos
{
public:
    SFXCTL_3DRearPos();
    virtual ~SFXCTL_3DRearPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    __declspec(align(16)) bVector3 vRearPos;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void InitSFX() ;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t) ;
};

#include "STATEMGR_Base.hpp"
class CSTATEMGR_PlayerCar : public CSTATEMGR_Base
{
public:
    CSTATEMGR_PlayerCar();
    ~CSTATEMGR_PlayerCar() ;
    void EnterWorld(eSndGameMode mode) ;
    void UpdateParams(float t) ;
    static bool IsTruck;
};


inline SndBase::TypeInfo* SFXCTL_3DRearPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

static_assert(sizeof(SFXCTL_3DRearPos) == 0x70, "PC SFXCTL_3DRearPos size");
static_assert(__alignof(SFXCTL_3DRearPos) == 16, "PC SFXCTL_3DRearPos alignment");
static_assert(offsetof(SFXCTL_3DRearPos, vRearPos) == 0x60, "PC SFXCTL_3DRearPos vRearPos offset");


inline SFXCTL_3DRearPos::SFXCTL_3DRearPos()
{

}


inline SFXCTL_3DRearPos::~SFXCTL_3DRearPos()
{

}
