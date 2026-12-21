#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class CostToState : public HudElement, public ICostToState {
    bool mCostToStateOn;
    int mCostToState;
    bool mInPursuit;
    int mNumFramesLeftToShow;
    FEString* mDataCostToState;
    FEString* mDataTitle;
public:
    CostToState(UTL::COM::Object*, const char*, int);
    virtual ~CostToState();
    void Update(IPlayer*) ;
    void SetCostToState(int) ;
    void SetInPursuit(bool) ;
};

// PC 0059D210 | PS2 _$_11CostToState
inline CostToState::~CostToState()
{}

// PC 0059D1D0 | PS2 SetInPursuit__11CostToStateb
inline void CostToState::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }
