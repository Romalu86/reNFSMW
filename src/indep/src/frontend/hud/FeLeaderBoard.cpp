#include "../../Identifiers/Menus.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeLeaderBoard.hpp"

void LeaderBoard::SetRacerName(int position, const char* name)
{ if (position<4) bStrCpy(mTopRacers[position].mRacerName,name); }

void LeaderBoard::SetRacerNum(int position, int value)
{ if (position<4) mTopRacers[position].mRacerNum=value; }

void LeaderBoard::SetRacerTotalPoints(int position, float points)
{ if (position<4) mTopRacers[position].mTotalPoints=points; }

void LeaderBoard::SetRacerHasHeadset(int position, bool racerHasHeadset)
{ if (position<4) mTopRacers[position].mHasHeadset=racerHasHeadset; }

void LeaderBoard::SetRacerPercentComplete(int position, float percent, float time, IPlayer* player )
{
    if (position>=4) return;
    if (percent>0.0f && percent<100.0f) {
        int next=static_cast<int>(percent*mNumLaps);
        int previous=static_cast<int>(mTopRacers[position].mPercentComplete*mNumLaps);
        if (next>previous) {
            GRaceParameters* parameters=GRaceStatus::Get().GetRaceParameters();
            if (parameters) {
                int step=0;
                switch (static_cast<int>(parameters->GetRaceType())) {
                    case 0: case 4: step=25; break;
                    case 1: case 3: step=50; break;
                    default: break;
                }
                if (step && next%step==0) {
                    int segment=next/step;
                    if (mTopRacers[position].mRaceTimeOfSegment[segment]==0.0f) {
                        mTopRacers[position].mRaceTimeOfSegment[segment]=time;
                        if (position==(mPlayerIndex==0 ? 1 : mPlayerIndex)) mSplitTimeQueued=true;
                    }
                }
            }
        }
    }
    mTopRacers[position].mPercentComplete=percent;
}

void LeaderBoard::SetRacerNumLapsCompleted(int position, int numLaps, float time, IPlayer* player)
{
    if (position<4) {
        if (numLaps>0 && numLaps<mNumLaps && numLaps>mTopRacers[position].mNumLapsCompleted && position==mPlayerIndex) ShowLapTime(player);
        mTopRacers[position].mNumLapsCompleted=numLaps;
        mTopRacers[position].mRaceTimeOfLastLap=time;
    }
}

LeaderBoard::LeaderBoard(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,HUD_FEATURE_LEADERBOARD_GROUP),ILeaderBoard(pOutter),mNumRacers(-1),mPlayerIndex(-1),
      mSplitTimeQueued(false),mNumFramesBeforeTogglingPlayerTimes(90),mShowingRacerTimes(false)
{
    mDataLeaderboardGroup=RegisterGroup(FEHashUpper("LeaderBoardGroup"));
    char sztemp[32];
    for (int i=0;i<4;++i) {
        FEngSNPrintf(sztemp,32,"LBData_%d",i+1);
        mDataRacerText[i]=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper(sztemp)));
        FEngSNPrintf(sztemp,32,"LeaderText_%d",i+1);
        mDataRacerNum[i]=static_cast<FEString*>(FEngFindObject(pkg_name,FEHashUpper(sztemp)));
        FEngSNPrintf(sztemp,32,"OL_ICON_%d",i+2);
        mDataRacerIcon[i]=static_cast<FEImage*>(FEngFindObject(pkg_name,FEHashUpper(sztemp)));
        FEngSNPrintf(sztemp,32,"LBBacking_%d",i+1);
        mDataRacerTextBackings[i]=static_cast<FEImage*>(FEngFindObject(pkg_name,FEHashUpper(sztemp)));
    }
    for (int i=0;i<4;++i) {
        mTopRacers[i].mHasHeadset=false; mTopRacers[i].mIsBusted=false; mTopRacers[i].mIsKoed=false;
        mTopRacers[i].mNumLapsCompleted=0; mTopRacers[i].mPercentComplete=0.0f;
        mTopRacers[i].mRacerNum=0; mTopRacers[i].mRaceTimeOfLastLap=0.0f; mTopRacers[i].mTotalPoints=0.0f;
        bStrCpy(mTopRacers[i].mRacerName,"");
        for (int segment=0;segment<20;++segment) mTopRacers[i].mRaceTimeOfSegment[segment]=0.0f;
    }
}

#include "../../interfaces/simentities/IPlayer.h"
#include "../database/FEDatabase.hpp"
#include "../../misc/Timer.hpp"
char* GetTranslatedString(int label_hash);

#pragma inline_depth(0)
bool LeaderBoard::ShowLapTime(IPlayer* player) const
{
    IHud* hud = player->GetHud();
    if (!hud) return false;
    IGenericMessage* message;
    hud->PcQueryInterface(&message);
    if (!message || message->IsGenericMessageShowing()) return false;
    Timer lapTime(static_cast<int>(static_cast<long long>(
        static_cast<float>(mTopRacers[mPlayerIndex].mRaceTimeOfLastLap) * 4000.0f + 0.5f)));
    char timeText[16], displayText[32];
    lapTime.PrintToString(timeText, 4);
    bSNPrintf(displayText, 32, "%s\n%s", GetTranslatedString(FE_KEY_HUD_LAP_TIME), timeText);
    message->RequestGenericMessage(displayText, false, FE_KEY_ZOOM_IN,
        bStringHash("TIMER_ICON"), FE_KEY_TIME_BONUS, GenericMessage_Priority_3);
    return true;
}
#pragma inline_depth()

bool LeaderBoard::ShowSplitTime(IPlayer* player)
{
    if (player->GetSettings()->SplitTimeType == 4)
    {
        mSplitTimeQueued = false;
        return false;
    }
    IHud* hud = player->GetHud();
    if (!hud) return false;
    IGenericMessage* message;
    hud->PcQueryInterface(&message);
    if (!message || message->IsGenericMessageShowing()) return false;
    int step = 50;
    GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
    if ((parameters && parameters->GetRaceType() == 0) || GRaceStatus::Get().GetRaceType() == 4) step = 25;
    const int racer = mPlayerIndex == 0 ? 1 : mPlayerIndex;
    const int segment = static_cast<int>(static_cast<long long>(
        static_cast<long double>(mNumLaps) * mTopRacers[racer].mPercentComplete)) / step;
    Timer split;
    split.SetTime(mTopRacers[racer].mRaceTimeOfSegment[segment] - mTopRacers[0].mRaceTimeOfSegment[segment]);
    char timeText[16], displayText[32];
    split.PrintToString(timeText, 4);
    unsigned int script;
    if (mPlayerIndex == 0)
    {
        bSNPrintf(displayText, 32, "%s\n+%s", GetTranslatedString(FE_KEY_HUD_SPLIT_TIME), timeText);
        script = FE_KEY_LEADERBOARD_AHEAD;
    }
    else
    {
        bSNPrintf(displayText, 32, "%s\n-%s", GetTranslatedString(FE_KEY_HUD_SPLIT_TIME), timeText);
        script = FE_KEY_LEADERBOARD_BEHIND;
    }
    message->RequestGenericMessage(displayText, false, script, 0, 0, GenericMessage_Priority_3);
    return true;
}

#pragma optimize("y", off)
void LeaderBoard::Update(IPlayer* player)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    if (player->GetSettings()->LeaderboardOn)
    {
        ScriptUpdate::Apply(mDataLeaderboardGroup, FE_KEY_INIT);
        --mNumFramesBeforeTogglingPlayerTimes;
        if (mNumFramesBeforeTogglingPlayerTimes <= 0)
        {
            bool toggled = false;
            for (int racer = 0; racer < mNumRacers && racer < 4; ++racer)
            {
                if (mNumFramesBeforeTogglingPlayerTimes == 0)
                    FEngSetScript(mDataRacerText[racer], FE_KEY_LEAVE, true);
                else if (FEngIsScriptSet(mDataRacerText[racer], FE_KEY_LEAVE) &&
                         !FEngIsScriptRunning(mDataRacerText[racer], FE_KEY_LEAVE) &&
                         !FEngIsScriptSet(mDataRacerText[racer], FE_KEY_APPEAR))
                {
                    FEngSetScript(mDataRacerText[racer], FE_KEY_APPEAR, true);
                    toggled = true;
                }
            }
            if (toggled)
            {
                mNumFramesBeforeTogglingPlayerTimes = 90;
                mShowingRacerTimes = !mShowingRacerTimes;
            }
        }
        if (mNumRacers > 1)
        {
            for (int racer = 0; racer < mNumRacers && racer < 4; ++racer)
            {
                LeaderBoardRacerData& data = mTopRacers[racer];
                if (mShowingRacerTimes)
                {
                    if (data.mIsBusted)
                        FEPrintf(mDataRacerText[racer], "%s", GetTranslatedString(FE_KEY_BUSTED));
                    else if (data.mIsKoed)
                        FEPrintf(mDataRacerText[racer], "%s", GetTranslatedString(FE_TEXT_KO_INT));
                    else
                    {
                        GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
                        if (parameters && static_cast<int>(parameters->GetRaceType()) == 5)
                        {
                            double points = data.mTotalPoints;
                            unsigned int unitHash = FE_KEY_HUD_KMH;
                            if (!FEDatabase->GetGameplaySettings()->SpeedoUnits)
                            {
                                points *= 0.2777799963951111f;
                                unitHash = FE_KEY_HUD_MPH;
                                points *= 2.236989974975586f;
                            }
                            FEPrintf(mDataRacerText[racer], "%$0.0f %s", points, GetTranslatedString(unitHash));
                        }
                        else if (racer == mPlayerIndex)
                            FEPrintf(mDataRacerText[racer], "-----");
                        else
                        {
                            double length = GRaceStatus::Get().GetRaceLength();
                            unsigned int unitHash = FE_TEXT_M_UPPER;
                            if (!FEDatabase->GetGameplaySettings()->SpeedoUnits)
                            {
                                length *= 3.2808001041412354f;
                                unitHash = FE_TEXT_FT;
                            }
                            const char* unit = GetTranslatedString(unitHash);
                            double percent = data.mPercentComplete;
                            double playerPercent = mTopRacers[mPlayerIndex].mPercentComplete;
                            if (data.mPercentComplete >= mTopRacers[mPlayerIndex].mPercentComplete)
                                FEPrintf(mDataRacerText[racer], "+%$0.0f %s",
                                    (percent - playerPercent) * 0.009999999776482582f * length, unit);
                            else
                                FEPrintf(mDataRacerText[racer], "-%$0.0f %s",
                                    (playerPercent - percent) * 0.009999999776482582f * length, unit);
                        }
                    }
                }
                else
                {
                    FEPrintf(mDataRacerText[racer], "%s", data.mRacerName);
                    FEPrintf(mDataRacerNum[racer], "%$d", data.mRacerNum);
                }
            }
        }
        int firstUnused = mNumRacers <= 1 ? 0 : mNumRacers;
        for (int racer = firstUnused; racer < 4; ++racer)
        {
            FEngSetInvisible(mDataRacerText[racer]);
            FEngSetInvisible(mDataRacerNum[racer]);
            FEngSetInvisible(mDataRacerIcon[racer]);
            FEngSetInvisible(mDataRacerTextBackings[racer]);
        }
        for (int racer = 0; racer < 4; ++racer)
            if (racer == mPlayerIndex)
                ScriptUpdate::Apply(mDataRacerTextBackings[racer], FE_KEY_HIGHLIGHT);
            else
                ScriptUpdate::Apply(mDataRacerTextBackings[racer], FE_KEY_INIT);
    }
    else
        ScriptUpdate::Apply(mDataLeaderboardGroup, FE_KEY_HIDE);
    if (mSplitTimeQueued && ShowSplitTime(player)) mSplitTimeQueued = false;
}
#pragma optimize("", on)
