#pragma once
class cStichWrapper;
#include "../SFX_base.hpp"

class CARSFX_BottomOut : public CARSFX
{
public:
    CARSFX_BottomOut();
    virtual ~CARSFX_BottomOut();
    TypeInfo* GetTypeInfo() const ;
    const char* GetTypeName() const ;
    static TypeInfo* GetStaticTypeInfo();
    static SndBase* CreateObject(unsigned int allocator);
    void InitSFX() ;
protected:
    static TypeInfo s_TypeInfo;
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

    void Detach();
public:

public:

public:

public:

public:

    void LandJumpPlay(float Intensity, bool HardLanding);
public:

    void BottomOutPlay(unsigned int Intensity);
public:

    void UpdateParams(float t);
public:

    void ProcessUpdate();
public:

    cStichWrapper* m_pBottomOut;
    cStichWrapper* m_pStichLandJump[3];
    float mPcLandingIntensity[3];
    cStichWrapper* m_pJumpCamCrash;
    bool FrontWheelsTouched;
    float FrontHangTime;
    bool RearWheelsTouched;
    float RearHangTime;
    bool RightWheelsTouched;
    float RightHangTime;
    bool LeftWheelsTouched;
    float LeftHangTime;
    bool IsCarLeaningHeavily;
};

inline SndBase::TypeInfo* CARSFX_BottomOut::GetStaticTypeInfo()
{
    return &s_TypeInfo;
}
