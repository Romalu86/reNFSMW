#pragma once
enum eAemsUpgradeLevel;
#include "SndBase.hpp"

class SFX_Base : public SndBase
{
public:
    SFX_Base();
    virtual ~SFX_Base();
};
// Original CARSFX declaration subset. Its explicit lifecycle is recovered;
// complete derived allocation ABI remains unverified.
class CARSFX : public SFX_Base
{
public:
    CARSFX();
    virtual ~CARSFX();
    float GetPhysRPM();
public:
    // Original named declaration subset; complete derived ABI remains open.
    eAemsUpgradeLevel m_UGL;
};


inline SFX_Base::SFX_Base()
{

}


inline SFX_Base::~SFX_Base()
{

}

static_assert(sizeof(SFX_Base) == 0x24, "PC SFX_Base size");
static_assert(__alignof(SFX_Base) == 4, "PC SFX_Base alignment");

static_assert(sizeof(CARSFX) == 0x28, "PC CARSFX size");
static_assert(__alignof(CARSFX) == 4, "PC CARSFX alignment");
static_assert(offsetof(CARSFX, m_UGL) == 0x24, "PC CARSFX m_UGL offset");


inline CARSFX::CARSFX()
{
    m_UGL = static_cast<eAemsUpgradeLevel>(0);
}


inline CARSFX::~CARSFX()
{

}
