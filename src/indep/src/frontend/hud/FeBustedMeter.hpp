#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class BustedMeter : public HudElement, public IBustedMeter {
    bool mInPursuit;
    float mTimeUntilBusted;
    bool mIsHiding;
    FEObject* mpDataBustedCountdownGroup;
    FEObject* mpDataBustedCountdownBar;
    float mBustedCountdownBarOriginalWidth;
    bool mIsBusted, mBustedFlasherShown;
public:
    BustedMeter(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~BustedMeter();
    void Update(IPlayer* player) ;
    void SetInPursuit(bool inPursuit) ;
    void SetIsHiding(bool isHiding) ;
    void SetTimeUntilBusted(float timeUntilBusted) ;
    void SetIsBusted(bool isBusted) ;
};

inline BustedMeter::~BustedMeter()
{}

inline void BustedMeter::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }

inline void BustedMeter::SetIsHiding(bool isHiding)
{ mIsHiding=isHiding; }

inline void BustedMeter::SetTimeUntilBusted(float time)
{ mTimeUntilBusted=time; }

inline void BustedMeter::SetIsBusted(bool isBusted)
{ mIsBusted=isBusted; if (!isBusted && mBustedFlasherShown) mBustedFlasherShown=false; }
