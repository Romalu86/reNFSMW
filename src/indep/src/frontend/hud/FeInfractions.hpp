#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class Infractions : public HudElement, public IInfractions {
    static const int mNumVisibleInfractions;
    FEObject* mpDataGenericIcon; FEGroup* mpDataInfractionStrings[4]; FEString* mpDataTotalInfractions;
public:
    Infractions(UTL::COM::Object*, const char*, int);
    virtual ~Infractions();
    void Update(IPlayer*) ;
    void RequestInfraction(const char*) ;
};

// PC 005A1520 | PS2 _$_11Infractions
inline Infractions::~Infractions()
{}
