#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeCostToState.hpp"

// PC 0059D0C0 | PS2 __11CostToStatePQ33UTL3COM6ObjectPCci
CostToState::CostToState(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x1000ULL), ICostToState(owner), mCostToStateOn(false), mCostToState(0), mInPursuit(false), mNumFramesLeftToShow(0) {
    RegisterGroup(FEHashUpper("CTS_GROUP"));
    FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("HIDE"),true);
    mDataCostToState=FEngFindString(GetPackageName(),0x3FF5F33Cu);
    mDataTitle=FEngFindString(GetPackageName(),0x64247241u);
}

// PC 005668F0 | PS2 Update__11CostToStateP7IPlayer
void CostToState::Update(IPlayer* player )
{
    if (!mDataCostToState) return;
    if (mNumFramesLeftToShow>0) {
        --mNumFramesLeftToShow;
        FEngSetLanguageHash(mDataTitle,0x3DD874C5u);
        FEPrintf(mDataCostToState,"%$d",mCostToState);
        if (mCostToStateOn) return;
        mCostToStateOn=true;
        FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("APPEAR"),true);
    } else if (mCostToStateOn) {
        mCostToStateOn=false;
        FEngSetScript(GetPackageName(),FEHashUpper("CTS_GROUP"),FEHashUpper("LEAVE"),true);
    }
}

// PC 00566980 | PS2 SetCostToState__11CostToStatei
void CostToState::SetCostToState(int cost)
{
    if (mInPursuit) {
        if (cost>mCostToState) { mCostToState=cost; mNumFramesLeftToShow=120; }
        else if (cost==0) mCostToState=0;
    }
}
