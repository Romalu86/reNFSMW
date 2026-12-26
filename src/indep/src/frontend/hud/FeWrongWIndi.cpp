#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../database/FEDatabase.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeWrongWIndi.hpp"

WrongWIndi::WrongWIndi(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_WRONG_WAY), IWrongWay(owner), mIsWrongWay(false) {
    mpWrongWayImage=RegisterImage("WRONGWAYIMAGE");
}

void WrongWIndi::SetWrongWay(bool isWrongWay)
{
    if (mIsWrongWay!=isWrongWay) {
        if (isWrongWay) { mTimeBeforeDisplaying=WorldTimer; mTimeBeforeClosing.ResetLow(); }
        else { mTimeBeforeClosing=WorldTimer; mTimeBeforeDisplaying.ResetLow(); }
        mIsWrongWay=isWrongWay;
    }
}

void WrongWIndi::Update(IPlayer* player )
{
    if (mIsWrongWay)
    {
        if (mTimeBeforeDisplaying.IsSet() && (WorldTimer - mTimeBeforeDisplaying).GetSeconds() >= 2.0f)
        {
            mTimeBeforeDisplaying.ResetLow();
            if (FEDatabase->GetVideoSettings()->WideScreen)
            {
                if (!FEngIsScriptSet(mpWrongWayImage, FE_KEY_WRONG_WAY_VISIBLE))
                    FEngSetScript(mpWrongWayImage, FE_KEY_WRONG_WAY_VISIBLE, true);
            }
            else if (!FEngIsScriptSet(mpWrongWayImage, FE_KEY_WRONG_WAY_HIDDEN))
                FEngSetScript(mpWrongWayImage, FE_KEY_WRONG_WAY_HIDDEN, true);
        }
    }
    else if (mTimeBeforeClosing.IsSet() && (WorldTimer - mTimeBeforeClosing).GetSeconds() >= 2.0f)
    {
        mTimeBeforeClosing.ResetLow();
        if (!FEngIsScriptSet(mpWrongWayImage, FE_KEY_HIDE_INT))
            FEngSetScript(mpWrongWayImage, FE_KEY_HIDE_INT, true);
    }
}
