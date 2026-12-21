#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeBustedMeter.hpp"

// PC 005A01D0 | PS2 __11BustedMeterPQ33UTL3COM6ObjectPCci
BustedMeter::BustedMeter(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x800000ULL), IBustedMeter(owner), mInPursuit(false), mTimeUntilBusted(0.0f), mIsBusted(false), mBustedFlasherShown(false) {}

// PC 00568EB0 | PS2 Update__11BustedMeterP7IPlayer
void BustedMeter::Update(IPlayer* player )
{}
