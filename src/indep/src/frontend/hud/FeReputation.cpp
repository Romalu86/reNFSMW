#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeReputation.hpp"

// PC 0059D2A0 | PS2 __10ReputationPQ33UTL3COM6ObjectPCci
Reputation::Reputation(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x1000ULL), IReputation(owner), mReputationCareer(0), mNumFramesLeftToShow(0) {
    mDataReputationGrp=RegisterGroup(0xEA903012u);
    FEngSetScript(mDataReputationGrp,0x0016A259u,true);
    mDataReputationCareer=FEngFindString(GetPackageName(),0x9B0AC8CAu);
    mDataTitle=FEngFindString(GetPackageName(),0x41A55ECFu);
}

// PC 005669B0 | PS2 Update__10ReputationP7IPlayer
void Reputation::Update(IPlayer* player )
{
    if (!mDataReputationCareer) return;
    if (mNumFramesLeftToShow>0) {
        --mNumFramesLeftToShow;
        FEngSetLanguageHash(mDataTitle,0x7D0171E4u);
        FEPrintf(mDataReputationCareer,"%$d",mReputationCareer);
        if (!FEngIsScriptSet(mDataReputationGrp,0x5079C8F8u)) FEngSetScript(mDataReputationGrp,0x5079C8F8u,true);
    } else if (FEngIsScriptSet(mDataReputationGrp,0x5079C8F8u)) FEngSetScript(mDataReputationGrp,0x033113ACu,true);
}

// PC 00566A40 | PS2 SetReputationCareer__10Reputationi
void Reputation::SetReputationCareer(int reputation)
{ if (mReputationCareer!=reputation) { mReputationCareer=reputation; mNumFramesLeftToShow=120; } }

// PC 00566A60 | PS2 SetReputationPursuit__10Reputationi
void Reputation::SetReputationPursuit(int reputation )
{}
