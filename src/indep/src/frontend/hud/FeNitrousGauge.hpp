#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class NitrousGauge : public HudElement, public INos {

    float mNos;
    FEObject* mpDataNosMeterIcon;
    FEMultiImage* mpNosMeterBar;
public:
    NitrousGauge(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~NitrousGauge();
    void Update(IPlayer* player) ;
    void SetNos(float nos) ;
};

inline NitrousGauge::~NitrousGauge()
{}
