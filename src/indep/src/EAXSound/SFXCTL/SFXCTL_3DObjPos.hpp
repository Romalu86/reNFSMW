#pragma once
enum eTP3DPosInputs;
struct bVector2;
struct bVector3;
struct bVector3;
struct bVector3;
#include "SFXCTL.hpp"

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

    virtual void Generate3DParams(int nplayer);
public:

    virtual void AssignPositionVector(bVector3* pV3ObjPos);
public:

public:

    virtual void AssignDirectionVector(const bVector3* pV3ObjDir);
public:

public:

    virtual void AssignVelocityVector(const bVector3* pV3ObjVel);
public:

public:

    void Detach();
public:

public:

    void SetPlayerRef(int player);
    void SetCameraAngle();
    static bVector2 m_v2ObjPosCopy;
    static bVector2* m_pv2AzimRefDir;
    static bVector2* m_pv2AzimRefPos;
    static unsigned short m_CameraAngle;
public:

    void GenerateTwoPlayerMix();
public:

    void GenerateTwoPlayerAzim(eTP3DPosInputs azimtype);
public:

public:

public:

public:

public:

    void UpdateDoppler(int PlayerNum, float t);
public:

    void UpdateParams(float t);
public:

    void GenerateSinglePlayerMix();
public:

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

inline SFXCTL_3DObjPos::~SFXCTL_3DObjPos()
{

}
