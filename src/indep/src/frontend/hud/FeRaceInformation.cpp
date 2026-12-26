#include "../../Identifiers/Menus.hpp"
#include "../../misc/Timer.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeRaceInformation.hpp"

RaceInformation::RaceInformation(UTL::COM::Object* owner, const char* pkg_name, int player_number )
: HudElement(pkg_name,HUD_FEATURE_RACE_INFORMATION), IRaceInformation(owner), mNumRacers(-1), mNumLaps(-1), mPlayerPosition(-1), mPlayerLapNumber(-1), mPlayerLapTime(0.0f), mSuddenDeath(false), mPlayerPercentComplete(0.0f), mPlayerTollboothNumber(0), mNumTollbooths(0) {
    RegisterGroup(FEHashUpper("RaceInformationGroup"));
    mDataCurrentLapTime=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("CurrentLapTime")));
    mDataCompleteText=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper("Complete_Text")));
    mDataPositionGroup=static_cast<FEGroup*>(FEngFindObject(pkg_name,FEHashUpper("POSITION_GROUP")));
    mDataIconTollbooth=static_cast<FEImage*>(FEngFindObject(pkg_name,FEHashUpper("Milestone_TollBooth")));
    mpDataTollboothNumTop=FEngFindObject(pkg_name,FE_KEY_TOLLBOOTH_NUMBER_TOP);
    mpDataTollboothNumBot=FEngFindObject(pkg_name,FE_KEY_TOLLBOOTH_NUMBER_BOTTOM);
    mpDataRacePosNum=FEngFindObject(pkg_name,FE_KEY_RACE_POSITION_NUMBER);
    mpDataRacerCount=FEngFindObject(pkg_name,FE_KEY_RACER_COUNT);
    mpDataPercentComplete=FEngFindObject(pkg_name,FE_KEY_PERCENTAGE);
}

void RaceInformation::Update(IPlayer* player )
{
    if (!(GRaceStatus::Exists() && GRaceStatus::Get().GetRaceParameters() && GRaceStatus::Get().GetRaceParameters()->GetRaceType()==4)) {
        if (!FEngIsScriptSet(mDataPositionGroup,FE_KEY_INIT)) FEngSetScript(mDataPositionGroup,FE_KEY_INIT,true);
        if (!FEngIsScriptSet(mDataIconTollbooth,FE_KEY_HIDE)) FEngSetScript(mDataIconTollbooth,FE_KEY_HIDE,true);
        FEPrintf(GetPackageName(),mpDataRacePosNum,"%d",mPlayerPosition);
        FEPrintf(GetPackageName(),mpDataRacerCount,"%d",mNumRacers);
    } else {
        if (!FEngIsScriptSet(mDataPositionGroup,FE_KEY_HIDE)) FEngSetScript(mDataPositionGroup,FE_KEY_HIDE,true);
        if (!FEngIsScriptSet(mDataIconTollbooth,FE_KEY_APPEAR)) FEngSetScript(mDataIconTollbooth,FE_KEY_APPEAR,true);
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
        FEngSetLanguageHash(mDataCompleteText,FE_TEXT_LAP);
        FEPrintf(GetPackageName(),mpDataPercentComplete,"%d/%d",mPlayerLapNumber,mNumLaps);
    } else {
        FEngSetLanguageHash(mDataCompleteText,FE_KEY_HUD_COMPLETE);
        FEPrintf(GetPackageName(),mpDataPercentComplete,"%d %%",static_cast<int>(mPlayerPercentComplete));
    }
    if (mSuddenDeath) FEngSetLanguageHash(mDataCurrentLapTime,FE_KEY_HUD_SUDDEN_DEATH);
    else {
        Timer lapTime(mPlayerLapTime);
        char text[16];
        lapTime.PrintToString(text,4);
        FEPrintf(mDataCurrentLapTime,"%s",text);
    }
}
