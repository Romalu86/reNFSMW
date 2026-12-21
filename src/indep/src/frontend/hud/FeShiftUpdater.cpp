#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeShiftUpdater.hpp"

// PC 005A0C60 | PS2 __12ShiftUpdaterPQ33UTL3COM6ObjectPCci
ShiftUpdater::ShiftUpdater(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x20000000ULL), IShiftUpdater(owner), mGear(static_cast<GearID>(1)), mShiftPotential(static_cast<ShiftPotential>(0)), mGearChanged(0), mLastShiftStatus(static_cast<ShiftStatus>(0)), mIsEngineBlown(false), mEngineTemp(0.0f) {
    pShiftIndicator=RegisterImage("Shift_light");
    pShiftIndicatorOverheatGroup=RegisterGroup(FEHashUpper("ENGINE_HEAT_SHIFTLIGHT_GROUP"));
    pShiftMsgGroup=RegisterGroup(FEHashUpper("SHIFT_GROUP"));
    pShiftMsg=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("ShiftMessage")));
    pShiftMsgShadow=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("ShiftMessage_Shadow")));
}

void ShiftUpdater::Update(IPlayer*)
{
    struct ScriptUpdate { static void Apply(FEObject* object, const char* name) {
        if (!FEngIsScriptSet(object, FEHashUpper(name)))
            FEngSetScript(object, FEHashUpper(name), true);
    } };
    if (mShiftPotential < static_cast<ShiftPotential>(3) || mIsEngineBlown)
    {
        FEngSetInvisible(pShiftIndicator);
        FEngSetInvisible(pShiftIndicatorOverheatGroup);
    }
    else if (mShiftPotential == static_cast<ShiftPotential>(3))
    {
        ScriptUpdate::Apply(pShiftIndicator, "PulseBlue");
        FEngSetVisible(pShiftIndicator);
        FEngSetInvisible(pShiftIndicatorOverheatGroup);
    }
    else if (mShiftPotential == static_cast<ShiftPotential>(4))
    {
        ScriptUpdate::Apply(pShiftIndicator, "PulseGreen");
        FEngSetVisible(pShiftIndicator);
        FEngSetInvisible(pShiftIndicatorOverheatGroup);
    }
    else if (mShiftPotential == static_cast<ShiftPotential>(5))
    {
        if (mEngineTemp > 0.5f)
        {
            ScriptUpdate::Apply(pShiftIndicatorOverheatGroup, "OVERHEAT_PULSE");
            FEngSetInvisible(pShiftIndicator);
            FEngSetVisible(pShiftIndicatorOverheatGroup);
        }
        else
        {
            ScriptUpdate::Apply(pShiftIndicator, "PulseRed");
            FEngSetVisible(pShiftIndicator);
            FEngSetInvisible(pShiftIndicatorOverheatGroup);
        }
    }
    if (mGear > static_cast<GearID>(2) && mGearChanged > 0 &&
        mLastShiftStatus >= static_cast<ShiftStatus>(1) && !mIsEngineBlown)
    {
        unsigned int languageHash = 0;
        const char* script = 0;
        switch (mLastShiftStatus)
        {
        case static_cast<ShiftStatus>(1): languageHash = 0x2202B5B9u; script = "EARLY"; break;
        case static_cast<ShiftStatus>(2): languageHash = 0x27D2DD45u; script = "GOOD"; break;
        case static_cast<ShiftStatus>(3): languageHash = 0x0598B065u; script = "PERFECT"; break;
        case static_cast<ShiftStatus>(4): languageHash = 0xDF61B3E5u; script = "OVERREV"; break;
        default: break;
        }
        if (script)
        {
            FEngSetLanguageHash(pShiftMsg, languageHash);
            FEngSetLanguageHash(pShiftMsgShadow, languageHash);
            FEngSetScript(pShiftMsgGroup, FEHashUpper(script), true);
        }
        FEngSetInvisible(pShiftIndicator);
        mGearChanged = 0;
    }
}
