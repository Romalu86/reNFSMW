#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class ShiftUpdater : public HudElement, public IShiftUpdater {
    FEImage* pShiftIndicator;
    FEGroup* pShiftIndicatorOverheatGroup; FEGroup* pShiftMsgGroup;
    FEString* pShiftMsg; FEString* pShiftMsgShadow;
    GearID mGear; ShiftPotential mShiftPotential;
    int mGearChanged; ShiftStatus mLastShiftStatus;
    bool mIsEngineBlown; float mEngineTemp;
public:
    ShiftUpdater(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~ShiftUpdater();
    void Update(IPlayer* player) ;
    void SetGear(GearID gear,ShiftStatus status,ShiftPotential potential,bool hasGoodEnoughTraction) ;
    void SetEngineBlown(bool isBlown) ; void SetEngineTemp(float temp) ;
};

inline ShiftUpdater::~ShiftUpdater()
{}

inline void ShiftUpdater::SetGear(GearID gear, ShiftStatus status, ShiftPotential potential, bool hasGoodEnoughTraction)
{
    if (gear!=mGear) {
        mGearChanged=gear>mGear ? 1 : -1;
        mGear=gear; mShiftPotential=static_cast<ShiftPotential>(0);
        if (hasGoodEnoughTraction) mLastShiftStatus=status;
        else mLastShiftStatus=static_cast<ShiftStatus>(1);
    } else mShiftPotential=hasGoodEnoughTraction ? potential : static_cast<ShiftPotential>(0);
}

inline void ShiftUpdater::SetEngineBlown(bool isBlown)
{ mIsEngineBlown=isBlown; }

inline void ShiftUpdater::SetEngineTemp(float temperature)
{ mEngineTemp=temperature; }
