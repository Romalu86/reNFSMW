#include "../../Identifiers/FrontEnd.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeGetawayMeter.hpp"

GetAwayMeter::GetAwayMeter(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_GETAWAY_METER), IGetAwayMeter(owner), mGetawayDistance(0.0f) {
    RegisterGroup(FEHashUpper("GetawayDistanceMeter"));
    mpDataDistanceBar=FEngFindObject(pkg_name,FEHashUpper("Getaway_Distance_Bar"));
    mpDataDistanceString=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("Distance_Number")));
}

void GetAwayMeter::Update(IPlayer* player )
{}
