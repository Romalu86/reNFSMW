#pragma once
#include "FeHudElement.hpp"
#include "../../interfaces/IFengHud.h"

class RaceOverMessage : public HudElement, public IRaceOverMessage {
    bool bShowMessage, bShowTotalledMessage;
public:
    RaceOverMessage(UTL::COM::Object* pOutter, const char* pkg_name, int player_number);
    virtual ~RaceOverMessage();
    void Update(IPlayer* player) ;
    void RequestRaceOverMessage(IPlayer* player) ;
    void DismissRaceOverMessage() ;
    bool ShouldShowRaceOverMessage() ;
};

inline RaceOverMessage::~RaceOverMessage()
{}

inline bool RaceOverMessage::ShouldShowRaceOverMessage()
{ return bShowMessage; }
