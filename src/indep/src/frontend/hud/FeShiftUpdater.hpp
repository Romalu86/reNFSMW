#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class ShiftUpdater : public HudElement, public IShiftUpdater {
    FEImage* pShiftIndicator;
    FEGroup* pShiftIndicatorOverheatGroup; FEGroup* pShiftMsgGroup;
    FEString* pShiftMsg; FEString* pShiftMsgShadow;
    GearID mGear; ShiftPotential mShiftPotential;
    int mGearChanged; ShiftStatus mLastShiftStatus;
    bool mIsEngineBlown; float mEngineTemp;
public:
    ShiftUpdater(UTL::COM::Object*, const char*, int);
    virtual ~ShiftUpdater();
    void Update(IPlayer*) ;
    void SetGear(GearID,ShiftStatus,ShiftPotential,bool) ;
    void SetEngineBlown(bool) ; void SetEngineTemp(float) ;
};

// PC 005A0E60 | PS2 _$_12ShiftUpdater
inline ShiftUpdater::~ShiftUpdater()
{}

// PC 005A0DB0 | PS2 SetGear__12ShiftUpdater6GearID11ShiftStatus14ShiftPotentialb
inline void ShiftUpdater::SetGear(GearID gear, ShiftStatus status, ShiftPotential potential, bool manual)
{
    if (gear!=mGear) {
        mGearChanged=gear>mGear ? 1 : -1;
        mGear=gear; mShiftPotential=static_cast<ShiftPotential>(0);
        if (manual) mLastShiftStatus=status;
        else mLastShiftStatus=static_cast<ShiftStatus>(1);
    } else mShiftPotential=manual ? potential : static_cast<ShiftPotential>(0);
}

// PC 005A0E10 | PS2 SetEngineBlown__12ShiftUpdaterb
inline void ShiftUpdater::SetEngineBlown(bool blown)
{ mIsEngineBlown=blown; }

// PC 005A0E20 | PS2 SetEngineTemp__12ShiftUpdaterf
inline void ShiftUpdater::SetEngineTemp(float temperature)
{ mEngineTemp=temperature; }
