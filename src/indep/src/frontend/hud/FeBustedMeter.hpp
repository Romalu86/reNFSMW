#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class BustedMeter : public HudElement, public IBustedMeter {
    bool mInPursuit;
    float mTimeUntilBusted;
    bool mIsHiding;
    FEObject* mpDataBustedCountdownGroup;
    FEObject* mpDataBustedCountdownBar;
    float mBustedCountdownBarOriginalWidth;
    bool mIsBusted, mBustedFlasherShown;
public:
    BustedMeter(UTL::COM::Object*, const char*, int);
    virtual ~BustedMeter();
    void Update(IPlayer*) ;
    void SetInPursuit(bool) ;
    void SetIsHiding(bool) ;
    void SetTimeUntilBusted(float) ;
    void SetIsBusted(bool) ;
};

// PC 005A02F0 | PS2 _$_11BustedMeter
inline BustedMeter::~BustedMeter()
{}

// PC 005A0270 | PS2 SetInPursuit__11BustedMeterb
inline void BustedMeter::SetInPursuit(bool value)
{ mInPursuit=value; }

// PC 005A0280 | PS2 SetIsHiding__11BustedMeterb
inline void BustedMeter::SetIsHiding(bool value)
{ mIsHiding=value; }

// PC 005A0290 | PS2 SetTimeUntilBusted__11BustedMeterf
inline void BustedMeter::SetTimeUntilBusted(float value)
{ mTimeUntilBusted=value; }

// PC 005A02A0 | PS2 SetIsBusted__11BustedMeterb
inline void BustedMeter::SetIsBusted(bool busted)
{ mIsBusted=busted; if (!busted && mBustedFlasherShown) mBustedFlasherShown=false; }
