#pragma once
#include "../../generated/attribsys/classes/simsurface.h"
#include "../../../bware/inc/bMath.hpp"
struct bVector3;
#include "../sfxctl/SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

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
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateTireParams();
    void GenerateWheelPosition();
    void GenerateTerrainTypes();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    bVector3* GetWheelPos(int side, int type);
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
    void InitSFX();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Complete original/native storage, including previously registered PC-only fields.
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

static_assert(sizeof(SFXCTL_Wheel) == 0x100, "PC SFXCTL_Wheel size");
static_assert(__alignof(SFXCTL_Wheel) == 16, "PC SFXCTL_Wheel alignment");
static_assert(offsetof(SFXCTL_Wheel, m_NormWheelSlip) == 0x28, "PC SFXCTL_Wheel m_NormWheelSlip offset");
static_assert(offsetof(SFXCTL_Wheel, m_bvTotalRightWheelSlip) == 0x48, "PC SFXCTL_Wheel m_bvTotalRightWheelSlip offset");
static_assert(offsetof(SFXCTL_Wheel, m_bvTotalLeftWheelSlip) == 0x50, "PC SFXCTL_Wheel m_bvTotalLeftWheelSlip offset");
static_assert(offsetof(SFXCTL_Wheel, m_fWheelTractionMag) == 0x58, "PC SFXCTL_Wheel m_fWheelTractionMag offset");
static_assert(offsetof(SFXCTL_Wheel, m_fLoad) == 0x68, "PC SFXCTL_Wheel m_fLoad offset");
static_assert(offsetof(SFXCTL_Wheel, LeftSideTerrain) == 0x78, "PC SFXCTL_Wheel LeftSideTerrain offset");
static_assert(offsetof(SFXCTL_Wheel, RightSideTerrain) == 0x8c, "PC SFXCTL_Wheel RightSideTerrain offset");
static_assert(offsetof(SFXCTL_Wheel, PrevLeftSideTerrain) == 0xa0, "PC SFXCTL_Wheel PrevLeftSideTerrain offset");
static_assert(offsetof(SFXCTL_Wheel, PrevRightSideTerrain) == 0xb4, "PC SFXCTL_Wheel PrevRightSideTerrain offset");
static_assert(offsetof(SFXCTL_Wheel, v3NewPosLeft) == 0xd0, "PC SFXCTL_Wheel v3NewPosLeft offset");
static_assert(offsetof(SFXCTL_Wheel, v3NewPosRight) == 0xe0, "PC SFXCTL_Wheel v3NewPosRight offset");
static_assert(offsetof(SFXCTL_Wheel, LeftSideTouchingGround) == 0xf0, "PC SFXCTL_Wheel LeftSideTouchingGround offset");
static_assert(offsetof(SFXCTL_Wheel, RightSideTouchingGround) == 0xf1, "PC SFXCTL_Wheel RightSideTouchingGround offset");

static_assert(sizeof(Attrib::Gen::simsurface) == 0x14, "PC value member Attrib::Gen::simsurface size");
