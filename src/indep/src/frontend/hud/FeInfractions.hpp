#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class Infractions : public HudElement, public IInfractions {
    static const int mNumVisibleInfractions;
    FEObject* mpDataGenericIcon; FEGroup* mpDataInfractionStrings[4]; FEString* mpDataTotalInfractions;
public:
    Infractions(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~Infractions();
    void Update(IPlayer* player) ;
    void RequestInfraction(const char* infractionString) ;
};

inline Infractions::~Infractions()
{}
