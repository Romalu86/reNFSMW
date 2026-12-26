#include "../../Identifiers/Menus.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeReputation.hpp"

Reputation::Reputation(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_COST_AND_REPUTATION), IReputation(owner), mReputationCareer(0), mNumFramesLeftToShow(0) {
    mDataReputationGrp=RegisterGroup(FE_KEY_REPUTATION_GROUP);
    FEngSetScript(mDataReputationGrp,FE_KEY_HIDE,true);
    mDataReputationCareer=FEngFindString(GetPackageName(),FE_KEY_REPUTATION_CAREER);
    mDataTitle=FEngFindString(GetPackageName(),FE_KEY_TOTALREPTEXT);
}

void Reputation::Update(IPlayer* player )
{
    if (!mDataReputationCareer) return;
    if (mNumFramesLeftToShow>0) {
        --mNumFramesLeftToShow;
        FEngSetLanguageHash(mDataTitle,FE_TEXT_TOTAL_BOUNTY_UPPER);
        FEPrintf(mDataReputationCareer,"%$d",mReputationCareer);
        if (!FEngIsScriptSet(mDataReputationGrp,FE_KEY_APPEAR)) FEngSetScript(mDataReputationGrp,FE_KEY_APPEAR,true);
    } else if (FEngIsScriptSet(mDataReputationGrp,FE_KEY_APPEAR)) FEngSetScript(mDataReputationGrp,FE_KEY_LEAVE,true);
}

void Reputation::SetReputationCareer(int reputation)
{ if (mReputationCareer!=reputation) { mReputationCareer=reputation; mNumFramesLeftToShow=120; } }

void Reputation::SetReputationPursuit(int reputation )
{}
