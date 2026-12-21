#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeWrongWIndi.hpp"

// PC 0059EC70 | PS2 __10WrongWIndiPQ33UTL3COM6ObjectPCci
WrongWIndi::WrongWIndi(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x20ULL), IWrongWay(owner), mIsWrongWay(false) {
    mpWrongWayImage=RegisterImage("WRONGWAYIMAGE");
}

// PC 00568920 | PS2 SetWrongWay__10WrongWIndib
void WrongWIndi::SetWrongWay(bool wrongWay)
{
    if (mIsWrongWay!=wrongWay) {
        if (wrongWay) { mTimeBeforeDisplaying=WorldTimer; mTimeBeforeClosing.ResetLow(); }
        else { mTimeBeforeClosing=WorldTimer; mTimeBeforeDisplaying.ResetLow(); }
        mIsWrongWay=wrongWay;
    }
}

// PC 00568800; complete PC timing and script sequence.
void WrongWIndi::Update(IPlayer* player )
{
    if (mIsWrongWay)
    {
        if (mTimeBeforeDisplaying.IsSet() && (WorldTimer - mTimeBeforeDisplaying).GetSeconds() >= 2.0f)
        {
            mTimeBeforeDisplaying.ResetLow();
            if (FEDatabase->GetVideoSettings()->WideScreen)
            {
                if (!FEngIsScriptSet(mpWrongWayImage, 0x908E787E))
                    FEngSetScript(mpWrongWayImage, 0x908E787E, true);
            }
            else if (!FEngIsScriptSet(mpWrongWayImage, 0x47510B1E))
                FEngSetScript(mpWrongWayImage, 0x47510B1E, true);
        }
    }
    else if (mTimeBeforeClosing.IsSet() && (WorldTimer - mTimeBeforeClosing).GetSeconds() >= 2.0f)
    {
        mTimeBeforeClosing.ResetLow();
        if (!FEngIsScriptSet(mpWrongWayImage, 0x0016A259))
            FEngSetScript(mpWrongWayImage, 0x0016A259, true);
    }
}
