#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class GetAwayMeter : public HudElement, public IGetAwayMeter {
    float mGetawayDistance;
    FEObject* mpDataDistanceBar;
    FEString* mpDataDistanceString;
public:
    GetAwayMeter(UTL::COM::Object*, const char*, int);
    virtual ~GetAwayMeter();
    void Update(IPlayer*) ;
    void SetGetAwayDistance(float) ;
};

// PC 0059CBA0 | PS2 _$_12GetAwayMeter
inline GetAwayMeter::~GetAwayMeter()
{}

// PC 0059CB60 | PS2 SetGetAwayDistance__12GetAwayMeterf
inline void GetAwayMeter::SetGetAwayDistance(float distance)
{ mGetawayDistance=distance; }
