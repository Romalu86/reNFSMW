#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class NitrousGauge : public HudElement, public INos {
    // PC has no PS2 mNosChanged field: mNos+38, icon+3C, bar+40.
    float mNos;
    FEObject* mpDataNosMeterIcon;
    FEMultiImage* mpNosMeterBar;
public:
    NitrousGauge(UTL::COM::Object*, const char*, int);
    virtual ~NitrousGauge();
    void Update(IPlayer*) ;
    void SetNos(float) ;
};

// PC 0059E390 | PS2 _$_12NitrousGauge
inline NitrousGauge::~NitrousGauge()
{}
