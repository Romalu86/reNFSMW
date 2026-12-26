#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class CostToState : public HudElement, public ICostToState {
    bool mCostToStateOn;
    int mCostToState;
    bool mInPursuit;
    int mNumFramesLeftToShow;
    FEString* mDataCostToState;
    FEString* mDataTitle;
public:
    CostToState(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~CostToState();
    void Update(IPlayer* player) ;
    void SetCostToState(int cts) ;
    void SetInPursuit(bool inPursuit) ;
};

inline CostToState::~CostToState()
{}

inline void CostToState::SetInPursuit(bool inPursuit)
{ mInPursuit=inPursuit; }
