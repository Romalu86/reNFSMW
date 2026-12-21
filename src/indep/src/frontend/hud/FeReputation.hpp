#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class Reputation : public HudElement, public IReputation {
    int mReputationCareer, mNumFramesLeftToShow;
    FEString* mDataReputationCareer;
    FEString* mDataTitle;
    FEObject* mDataReputationGrp;
public:
    Reputation(UTL::COM::Object*, const char*, int);
    virtual ~Reputation();
    void Update(IPlayer*) ;
    void SetReputationCareer(int) ;
    void SetReputationPursuit(int) ;
};

// PC 0059D3B0 | PS2 _$_10Reputation
inline Reputation::~Reputation()
{}
