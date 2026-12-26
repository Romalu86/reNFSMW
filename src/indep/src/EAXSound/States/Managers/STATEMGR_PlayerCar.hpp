#pragma once
#include "../../../../bware/inc/bMath.hpp"
#include "../../sfxctl/SFXCTL_3DCarPos.hpp"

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

    __declspec(align(16)) bVector3 vRearPos;
public:

    void InitSFX() ;
public:

    void UpdateParams(float t) ;
};

#include "STATEMGR_Base.hpp"
class CSTATEMGR_PlayerCar : public CSTATEMGR_Base
{
public:
    CSTATEMGR_PlayerCar();
    ~CSTATEMGR_PlayerCar() ;
    void EnterWorld(eSndGameMode esgm) ;
    void UpdateParams(float t) ;
    static bool IsTruck;
};

inline SndBase::TypeInfo* SFXCTL_3DRearPos::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}

inline SFXCTL_3DRearPos::SFXCTL_3DRearPos()
{

}

inline SFXCTL_3DRearPos::~SFXCTL_3DRearPos()
{

}
