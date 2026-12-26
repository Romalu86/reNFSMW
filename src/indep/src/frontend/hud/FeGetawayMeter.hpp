#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class GetAwayMeter : public HudElement, public IGetAwayMeter {
    float mGetawayDistance;
    FEObject* mpDataDistanceBar;
    FEString* mpDataDistanceString;
public:
    GetAwayMeter(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~GetAwayMeter();
    void Update(IPlayer* player) ;
    void SetGetAwayDistance(float getawayDistance) ;
};

inline GetAwayMeter::~GetAwayMeter()
{}

inline void GetAwayMeter::SetGetAwayDistance(float getawayDistance)
{ mGetawayDistance=getawayDistance; }
