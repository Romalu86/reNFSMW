#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeGetawayMeter.hpp"

// PC 0059CA80 | PS2 __12GetAwayMeterPQ33UTL3COM6ObjectPCci
GetAwayMeter::GetAwayMeter(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x200ULL), IGetAwayMeter(owner), mGetawayDistance(0.0f) {
    RegisterGroup(FEHashUpper("GetawayDistanceMeter"));
    mpDataDistanceBar=FEngFindObject(package,FEHashUpper("Getaway_Distance_Bar"));
    mpDataDistanceString=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("Distance_Number")));
}

// PC 00565B10 | PS2 Update__12GetAwayMeterP7IPlayer
void GetAwayMeter::Update(IPlayer* player )
{}
