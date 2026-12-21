#pragma once
enum eTP3DPosInputs;
struct bVector2;
struct bVector3;
struct bVector3;
struct bVector3;
#include "SFXCTL.hpp"

// Original class/interface declaration subsets. The two recovered static-data
// accessors do not read instance storage. Full PC layouts, other overrides,
// constructors and factory bodies remain pending; do not instantiate these
// incomplete class reconstructions as final engine objects.

class SFXCTL_3DObjPos : public SFXCTL
{
public:
    SFXCTL_3DObjPos();
    virtual ~SFXCTL_3DObjPos();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
protected:
    static TypeInfo s_TypeInfo;
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void Generate3DParams(int player);
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void AssignPositionVector(bVector3* vector);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void AssignDirectionVector(const bVector3* vector);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    virtual void AssignVelocityVector(const bVector3* vector);
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void Detach();
public:
    // Original named declaration subset; complete derived ABI remains open.
public:
    // Original named declaration subset; complete derived ABI remains open.
    void SetPlayerRef(int player);
    void SetCameraAngle();
    static bVector2 m_v2ObjPosCopy;
    static bVector2* m_pv2AzimRefDir;
    static bVector2* m_pv2AzimRefPos;
    static unsigned short m_CameraAngle;
public:
    // Original named declaration subset; complete derived ABI remains open.
    void GenerateTwoPlayerMix();
public:
    // Original named declaration subset; complete derived ABI remains open.
    void GenerateTwoPlayerAzim(eTP3DPosInputs type);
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
    void UpdateDoppler(int player, float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void UpdateParams(float t);
public:
    // Original named declaration subset; complete derived ABI remains open.
    void GenerateSinglePlayerMix();
public:
    // Complete native field sequence, independently audited in R23.
    bVector3* m_pV3ObjPos;
    bVector3* m_pV3ObjDir;
    bVector3* m_pV3ObjVel;
    float m_fDistToRef[2][2];
    int m_PlayerRef;
    bool m_bIsInTwoPlayerTransitionZone;
    bool m_bDirectionClockwise;
    bool m_bIsOtherCamRightSide;
    float m_fdvelmag_car[2];
    float m_fdvelmag_cam[2];
};

static_assert(sizeof(SFXCTL_3DObjPos) == 0x5c, "PC SFXCTL_3DObjPos size");
static_assert(__alignof(SFXCTL_3DObjPos) == 4, "PC SFXCTL_3DObjPos alignment");
static_assert(offsetof(SFXCTL_3DObjPos, m_pV3ObjPos) == 0x28, "PC SFXCTL_3DObjPos m_pV3ObjPos offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_pV3ObjDir) == 0x2c, "PC SFXCTL_3DObjPos m_pV3ObjDir offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_pV3ObjVel) == 0x30, "PC SFXCTL_3DObjPos m_pV3ObjVel offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_fDistToRef) == 0x34, "PC SFXCTL_3DObjPos m_fDistToRef offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_PlayerRef) == 0x44, "PC SFXCTL_3DObjPos m_PlayerRef offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_bIsInTwoPlayerTransitionZone) == 0x48, "PC SFXCTL_3DObjPos m_bIsInTwoPlayerTransitionZone offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_bDirectionClockwise) == 0x49, "PC SFXCTL_3DObjPos m_bDirectionClockwise offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_bIsOtherCamRightSide) == 0x4a, "PC SFXCTL_3DObjPos m_bIsOtherCamRightSide offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_fdvelmag_car) == 0x4c, "PC SFXCTL_3DObjPos m_fdvelmag_car offset");
static_assert(offsetof(SFXCTL_3DObjPos, m_fdvelmag_cam) == 0x54, "PC SFXCTL_3DObjPos m_fdvelmag_cam offset");


inline SFXCTL_3DObjPos::~SFXCTL_3DObjPos()
{

}
