#pragma once
#include "FeHudElement.hpp"
#include "../../misc/Timer.hpp"
#include "../../interfaces/IFengHud.h"
// Original named members; PC layout and operations govern platform differences.
class MenuZoneTrigger : public HudElement, public IMenuZoneTrigger {
    FEGroup* pcMechanicGroup;
    FEImage* mEventIcon;
    FEGroup* pcAutoSaveGroup;
    const char* mZoneType;
    GRuntimeInstance* mpRaceActivity;
    bool mbShowingForAutoSave,mbInsideTrigger;
    Timer pcAutoSaveTimestamp;
    // Native complete object88 bytes: HudElement48, interface8, fields+38..50.
    void HideDPadButtonPC();
    void PulseDPadButtonPC(int,FEObject*);

public:
    MenuZoneTrigger(UTL::COM::Object*, const char*, int);
    virtual ~MenuZoneTrigger();
    void Update(IPlayer*) ;
    bool ShouldSeeMenuZoneCluster() ; bool IsPlayerInsideTrigger() ;
    bool IsType(const char*) ; void EnterTriggerForAutoSave() ;
    // Original PS2-only method has no PC virtual slot.
    void ExitTriggerForAutoSave(); void EnterTrigger(GRuntimeInstance*) ;
    void EnterTrigger(const char*) ; void ExitTrigger() ;
    void RequestEventInfoDialog(int) ; void RequestZoneInfoDialog(int) ;
    void RequestDoAction() ;
};

// PC 005A0680 | PS2 _$_15MenuZoneTrigger
inline MenuZoneTrigger::~MenuZoneTrigger()
{}
