#include "../../Identifiers/FrontEnd.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeBustedMeter.hpp"

BustedMeter::BustedMeter(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_BUSTED_METER), IBustedMeter(owner), mInPursuit(false), mTimeUntilBusted(0.0f), mIsBusted(false), mBustedFlasherShown(false) {}

void BustedMeter::Update(IPlayer* player )
{}
