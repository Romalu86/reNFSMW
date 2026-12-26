#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class Reputation : public HudElement, public IReputation {
    int mReputationCareer, mNumFramesLeftToShow;
    FEString* mDataReputationCareer;
    FEString* mDataTitle;
    FEObject* mDataReputationGrp;
public:
    Reputation(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~Reputation();
    void Update(IPlayer* player) ;
    void SetReputationCareer(int rep) ;
    void SetReputationPursuit(int rep) ;
};

inline Reputation::~Reputation()
{}
