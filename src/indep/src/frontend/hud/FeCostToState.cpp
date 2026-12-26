#include "../../Identifiers/Menus.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeCostToState.hpp"

CostToState::CostToState(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_COST_AND_REPUTATION), ICostToState(owner), mCostToStateOn(false), mCostToState(0), mInPursuit(false), mNumFramesLeftToShow(0) {
    RegisterGroup(FEHashUpper("CTS_GROUP"));
    FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("HIDE"),true);
    mDataCostToState=FEngFindString(GetPackageName(),FE_KEY_COSTTOSTATE);
    mDataTitle=FEngFindString(GetPackageName(),FE_KEY_COST_TO_STATE_TITLE);
}

void CostToState::Update(IPlayer* player )
{
    if (!mDataCostToState) return;
    if (mNumFramesLeftToShow>0) {
        --mNumFramesLeftToShow;
        FEngSetLanguageHash(mDataTitle,FE_TEXT_PURSUIT_CTS);
        FEPrintf(mDataCostToState,"%$d",mCostToState);
        if (mCostToStateOn) return;
        mCostToStateOn=true;
        FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("APPEAR"),true);
    } else if (mCostToStateOn) {
        mCostToStateOn=false;
        FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("LEAVE"),true);
    }
}

void CostToState::SetCostToState(int cts)
{
    if (mInPursuit) {
        if (cts>mCostToState) { mCostToState=cts; mNumFramesLeftToShow=120; }
        else if (cts==0) mCostToState=0;
    }
}
