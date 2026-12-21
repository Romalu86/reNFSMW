#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class RaceOverMessage : public HudElement, public IRaceOverMessage {
    bool bShowMessage, bShowTotalledMessage;
public:
    RaceOverMessage(UTL::COM::Object*, const char*, int);
    virtual ~RaceOverMessage();
    void Update(IPlayer*) ;
    void RequestRaceOverMessage(IPlayer*) ;
    void DismissRaceOverMessage() ;
    bool ShouldShowRaceOverMessage() ;
};

// PC 0059E1D0 | PS2 _$_15RaceOverMessage
inline RaceOverMessage::~RaceOverMessage()
{}

// PC 0059E190 | PS2 ShouldShowRaceOverMessage__15RaceOverMessage
inline bool RaceOverMessage::ShouldShowRaceOverMessage()
{ return bShowMessage; }
