#include "../../misc/Timer.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRaceInformation.hpp"

// PC 0059EE10 | PS2 __15RaceInformationPQ33UTL3COM6ObjectPCci
RaceInformation::RaceInformation(UTL::COM::Object* owner, const char* package, int localPlayerIndex )
: HudElement(package,0x04000000ULL), IRaceInformation(owner), mNumRacers(-1), mNumLaps(-1), mPlayerPosition(-1), mPlayerLapNumber(-1), mPlayerLapTime(0.0f), mSuddenDeath(false), mPlayerPercentComplete(0.0f), mPlayerTollboothNumber(0), mNumTollbooths(0) {
    RegisterGroup(FEHashUpper("RaceInformationGroup"));
    mDataCurrentLapTime=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("CurrentLapTime")));
    mDataCompleteText=static_cast<FEString*>(FEngFindObject(package,FEHashUpper("Complete_Text")));
    mDataPositionGroup=static_cast<FEGroup*>(FEngFindObject(package,FEHashUpper("POSITION_GROUP")));
    mDataIconTollbooth=static_cast<FEImage*>(FEngFindObject(package,FEHashUpper("Milestone_TollBooth")));
    mpDataTollboothNumTop=FEngFindObject(package,0x1CDDD8D0u);
    mpDataTollboothNumBot=FEngFindObject(package,0x18A7ACD2u);
    mpDataRacePosNum=FEngFindObject(package,0x9C183BF8u);
    mpDataRacerCount=FEngFindObject(package,0x3BBD6268u);
    mpDataPercentComplete=FEngFindObject(package,0x9CB5C95Du);
}

// PC 0057A900 | PS2 Update__15RaceInformationP7IPlayer
void RaceInformation::Update(IPlayer* player )
{
    if (!(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetRaceType()==4)) {
        if (!FEngIsScriptSet(mDataPositionGroup,0x001744B3u)) FEngSetScript(mDataPositionGroup,0x001744B3u,true);
        if (!FEngIsScriptSet(mDataIconTollbooth,0x0016A259u)) FEngSetScript(mDataIconTollbooth,0x0016A259u,true);
        FEPrintf(GetPackageName(),mpDataRacePosNum,"%d",mPlayerPosition);
        FEPrintf(GetPackageName(),mpDataRacerCount,"%d",mNumRacers);
    } else {
        if (!FEngIsScriptSet(mDataPositionGroup,0x0016A259u)) FEngSetScript(mDataPositionGroup,0x0016A259u,true);
        if (!FEngIsScriptSet(mDataIconTollbooth,0x5079C8F8u)) FEngSetScript(mDataIconTollbooth,0x5079C8F8u,true);
        FEPrintf(GetPackageName(),mpDataTollboothNumTop,"%d",mPlayerTollboothNumber);
        FEPrintf(GetPackageName(),mpDataTollboothNumBot,"%d",mNumTollbooths);
    }
    GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
    bool showPercent=false;
    if (parameters) {
        int type=parameters->GetRaceType();
        showPercent=type==0 || (type>3 && type<=5);
    }
    if (!(showPercent)) {
        FEngSetLanguageHash(mDataCompleteText,0x0000BF9Cu);
        FEPrintf(GetPackageName(),mpDataPercentComplete,"%d/%d",mPlayerLapNumber,mNumLaps);
    } else {
        FEngSetLanguageHash(mDataCompleteText,0x59BB1918u);
        FEPrintf(GetPackageName(),mpDataPercentComplete,"%d %%",static_cast<int>(mPlayerPercentComplete));
    }
    if (mSuddenDeath) FEngSetLanguageHash(mDataCurrentLapTime,0x733C8147u);
    else {
        Timer lapTime(mPlayerLapTime);
        char text[16];
        lapTime.PrintToString(text,4);
        FEPrintf(mDataCurrentLapTime,"%s",text);
    }
}
