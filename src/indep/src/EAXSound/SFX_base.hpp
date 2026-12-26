#pragma once
enum eAemsUpgradeLevel;
#include "SndBase.hpp"

class SFX_Base : public SndBase
{
public:
    SFX_Base();
    virtual ~SFX_Base();
};

class CARSFX : public SFX_Base
{
public:
    CARSFX();
    virtual ~CARSFX();
    float GetPhysRPM();
public:

    eAemsUpgradeLevel m_UGL;
};

inline SFX_Base::SFX_Base()
{

}

inline SFX_Base::~SFX_Base()
{

}

inline CARSFX::CARSFX()
{
    m_UGL = static_cast<eAemsUpgradeLevel>(0);
}

inline CARSFX::~CARSFX()
{

}
