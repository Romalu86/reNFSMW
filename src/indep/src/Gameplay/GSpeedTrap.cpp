#include "../Identifiers/Gameplay.hpp"
#include "GSpeedTrap.h"
#include "GManager.h"
#include "GRaceDatabase.h"
#include "GTrigger.h"
#include "GRuntimeInstance.h"

float GSpeedTrap::GetBounty() const
{
    Attrib::Gen::gameplay attributes(mSpeedTrapKey, 0, 0);
    if (attributes.mCollection) return static_cast<float>(attributes.Bounty());
    return 0.0f;
}

int GSpeedTrap::GetLocalizationTag() const
{
    Attrib::Gen::gameplay attributes(mSpeedTrapKey, 0, 0);
    if (attributes.mCollection) return attributes.LocalizationTag();
    return 0;
}

unsigned int GSpeedTrap::GetJumpMarkerKey() const
{
    Attrib::Gen::gameplay attributes(mSpeedTrapKey, 0, 0);
    return attributes.SpawnPoint();
}

GTrigger* GSpeedTrap::GetTrapTrigger() const
{
    return static_cast<GTrigger*>(GManager::Get().FindInstance(mSpeedTrapKey));
}

void GSpeedTrap::Unlock()
{
    SetFlag(kFlag_Unlocked);
}

void GSpeedTrap::Activate()
{
    SetFlag(kFlag_Active);
}

void GSpeedTrap::NotifyTriggered(float value)
{
    if (IsFlagClear(kFlag_Unlocked) || IsFlagClear(kFlag_Active)) return;
    ClearFlag(kFlag_Active);
    SetFlag(kFlag_Completed);
    mRecordedValue = value;
    GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(mBinNumber);
    if (bin) bin->RefreshProgress();
    GManager::Get().RefreshSpeedTrapIcons();
}

void GSpeedTrap::DebugForceComplete()
{
    if (GetIsLocked()) Unlock();
    if (GetIsActive()) NotifyTriggered(GetTriggerSpeed());
}

void GSpeedTrap::Init(unsigned int trapKey)
{
    mSpeedTrapKey=trapKey;
    Reset();
}

void GSpeedTrap::Reset()
{
    Attrib::Gen::gameplay trap(mSpeedTrapKey,0,0);
    unsigned int* pcAttribute=static_cast<unsigned int*>(trap.GetAttributePointer(GAMEPLAY_SYMBOL_SPEED_TRAP_CONFIGURATION,0));
    if(!pcAttribute) pcAttribute=static_cast<unsigned int*>(Attrib::DefaultDataArea(4));
    mTrapConfigurationValue=*pcAttribute;
    mFlags=0;
    mBinNumber=static_cast<unsigned short>(trap.BinIndex());
    const float _kph_=trap.ThreshholdSpeed();
    mRecordedValue=0.0f;
    mRequiredValue=static_cast<float>((_kph_)*0.277779996395111083984375f);
}

GSpeedTrap::GSpeedTrap()
    : mFlags(0),mBinNumber(0),mSpeedTrapKey(0),mTrapConfigurationValue(0),
      mRequiredValue(0.0f),mRecordedValue(0.0f)
{
}
