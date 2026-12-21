#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class WrongWIndi : public HudElement, public IWrongWay {
    FEImage* mpWrongWayImage; bool mIsWrongWay;
    Timer mTimeBeforeDisplaying, mTimeBeforeClosing;
public:
    WrongWIndi(UTL::COM::Object*, const char*, int);
    virtual ~WrongWIndi();
    void Update(IPlayer*) ;
    void SetWrongWay(bool) ;
};

// PC 0059ED80 | PS2 _$_10WrongWIndi
inline WrongWIndi::~WrongWIndi()
{}
