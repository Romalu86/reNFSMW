#include "../../misc/Timer.hpp"
#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class WrongWIndi : public HudElement, public IWrongWay {
    FEImage* mpWrongWayImage; bool mIsWrongWay;
    Timer mTimeBeforeDisplaying, mTimeBeforeClosing;
public:
    WrongWIndi(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~WrongWIndi();
    void Update(IPlayer* player) ;
    void SetWrongWay(bool isWrongWay) ;
};

inline WrongWIndi::~WrongWIndi()
{}
