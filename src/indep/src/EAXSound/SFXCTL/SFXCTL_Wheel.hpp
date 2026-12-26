#pragma once
#include "../../generated/attribsys/classes/simsurface.h"
#include "../../../bware/inc/bMath.hpp"
struct bVector3;
#include "../sfxctl/SFXCTL.hpp"

class SFXCTL_Wheel : public SFXCTL
{
public:
    SFXCTL_Wheel();
    virtual ~SFXCTL_Wheel();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:

    void UpdateTireParams();
    void GenerateWheelPosition();
    void GenerateTerrainTypes();
public:

    void UpdateParams(float t);
public:

    bVector3* GetWheelPos(int wheelID, int numtires);
public:

public:

public:

public:

public:

public:

public:

public:

public:

    void InitSFX();
public:

public:

public:

    bVector2 m_NormWheelSlip[4];
    bVector2 m_bvTotalRightWheelSlip;
    bVector2 m_bvTotalLeftWheelSlip;
    float m_fWheelTractionMag[4];
    float m_fLoad[4];
    Attrib::Gen::simsurface LeftSideTerrain;
    Attrib::Gen::simsurface RightSideTerrain;
    Attrib::Gen::simsurface PrevLeftSideTerrain;
    Attrib::Gen::simsurface PrevRightSideTerrain;
    __declspec(align(16)) bVector3 v3NewPosLeft;
    __declspec(align(16)) bVector3 v3NewPosRight;
    bool LeftSideTouchingGround;
    bool RightSideTouchingGround;
};

inline SndBase::TypeInfo* SFXCTL_Wheel::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
