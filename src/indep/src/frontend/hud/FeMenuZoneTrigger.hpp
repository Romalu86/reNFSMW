#pragma once
#include "FeHudElement.hpp"
#include "../../misc/Timer.hpp"
#include "../../interfaces/IFengHud.h"

class MenuZoneTrigger : public HudElement, public IMenuZoneTrigger {
    FEGroup* pcMechanicGroup;
    FEImage* mEventIcon;
    FEGroup* pcAutoSaveGroup;
    const char* mZoneType;
    GRuntimeInstance* mpRaceActivity;
    bool mbShowingForAutoSave,mbInsideTrigger;
    Timer pcAutoSaveTimestamp;

    void HideDPadButtonPC();
    void PulseDPadButtonPC(int direction,FEObject* icon);

public:
    MenuZoneTrigger(UTL::COM::Object* pOuter, const char* pkg_name, int player_number);
    virtual ~MenuZoneTrigger();
    void Update(IPlayer* player) ;
    bool ShouldSeeMenuZoneCluster() ; bool IsPlayerInsideTrigger() ;
    bool IsType(const char* t) ; void EnterTriggerForAutoSave() ;

    void ExitTriggerForAutoSave(); void EnterTrigger(GRuntimeInstance* pRaceActivity) ;
    void EnterTrigger(const char* zoneType) ; void ExitTrigger() ;
    void RequestEventInfoDialog(int port) ; void RequestZoneInfoDialog(int port) ;
    void RequestDoAction() ;
};

inline MenuZoneTrigger::~MenuZoneTrigger()
{}
