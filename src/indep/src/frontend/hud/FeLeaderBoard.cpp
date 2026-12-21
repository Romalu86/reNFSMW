#include "../../../bware/inc/bware.hpp"
#include "../../Gameplay/GRaceStatus.h"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeLeaderBoard.hpp"

// PC 00568950 | PS2 SetRacerName__11LeaderBoardiPCc
void LeaderBoard::SetRacerName(int position, const char* name)
{ if (position<4) bStrCpy(mTopRacers[position].mRacerName,name); }

// PC 00568980 | PS2 SetRacerNum__11LeaderBoardii
void LeaderBoard::SetRacerNum(int position, int value)
{ if (position<4) mTopRacers[position].mRacerNum=value; }

// PC 005689A0 | PS2 SetRacerTotalPoints__11LeaderBoardif
void LeaderBoard::SetRacerTotalPoints(int position, float value)
{ if (position<4) mTopRacers[position].mTotalPoints=value; }

// PC 00568AB0 | PS2 SetRacerHasHeadset__11LeaderBoardib
void LeaderBoard::SetRacerHasHeadset(int position, bool value)
{ if (position<4) mTopRacers[position].mHasHeadset=value; }

// PC 005689C0 | PS2 SetRacerPercentComplete__11LeaderBoardiffP7IPlayer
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

// PC 0058C590 | PS2 SetRacerNumLapsCompleted__11LeaderBoardiifP7IPlayer
void LeaderBoard::SetRacerNumLapsCompleted(int position, int laps, float time, IPlayer* player)
{
    if (position<4) {
        if (laps>0 && laps<mNumLaps && laps>mTopRacers[position].mNumLapsCompleted && position==mPlayerIndex) ShowLapTime(player);
        mTopRacers[position].mNumLapsCompleted=laps;
        mTopRacers[position].mRaceTimeOfLastLap=time;
    }
}


LeaderBoard::LeaderBoard(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,0x18ULL),ILeaderBoard(pOutter),mNumRacers(-1),mPlayerIndex(-1),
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
char* GetTranslatedString(int);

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
    bSNPrintf(displayText, 32, "%s\n%s", GetTranslatedString(0x7A6F9F0A), timeText);
    message->RequestGenericMessage(displayText, false, 0x8AB83EDBu,
        bStringHash("TIMER_ICON"), 0x609F6B15u, GenericMessage_Priority_3);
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
        bSNPrintf(displayText, 32, "%s\n+%s", GetTranslatedString(0x7771A159), timeText);
        script = 0xA19BB14Cu;
    }
    else
    {
        bSNPrintf(displayText, 32, "%s\n-%s", GetTranslatedString(0x7771A159), timeText);
        script = 0x5230FAF6u;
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
        ScriptUpdate::Apply(mDataLeaderboardGroup, 0x001744B3u);
        --mNumFramesBeforeTogglingPlayerTimes;
        if (mNumFramesBeforeTogglingPlayerTimes <= 0)
        {
            bool toggled = false;
            for (int racer = 0; racer < mNumRacers && racer < 4; ++racer)
            {
                if (mNumFramesBeforeTogglingPlayerTimes == 0)
                    FEngSetScript(mDataRacerText[racer], 0x033113ACu, true);
                else if (FEngIsScriptSet(mDataRacerText[racer], 0x033113ACu) &&
                         !FEngIsScriptRunning(mDataRacerText[racer], 0x033113ACu) &&
                         !FEngIsScriptSet(mDataRacerText[racer], 0x5079C8F8u))
                {
                    FEngSetScript(mDataRacerText[racer], 0x5079C8F8u, true);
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
                        FEPrintf(mDataRacerText[racer], "%s", GetTranslatedString(0x532B5186));
                    else if (data.mIsKoed)
                        FEPrintf(mDataRacerText[racer], "%s", GetTranslatedString(0x5D82DBA2));
                    else
                    {
                        GRaceParameters* parameters = GRaceStatus::Get().GetRaceParameters();
                        if (parameters && static_cast<int>(parameters->GetRaceType()) == 5)
                        {
                            double points = data.mTotalPoints;
                            unsigned int unitHash = 0x8569A25Fu;
                            if (!FEDatabase->GetGameplaySettings()->SpeedoUnits)
                            {
                                points *= 0.2777799963951111f;
                                unitHash = 0x8569AB44u;
                                points *= 2.236989974975586f;
                            }
                            FEPrintf(mDataRacerText[racer], "%$0.0f %s", points, GetTranslatedString(unitHash));
                        }
                        else if (racer == mPlayerIndex)
                            FEPrintf(mDataRacerText[racer], "-----");
                        else
                        {
                            double length = GRaceStatus::Get().GetRaceLength();
                            unsigned int unitHash = 0xE2078322u;
                            if (!FEDatabase->GetGameplaySettings()->SpeedoUnits)
                            {
                                length *= 3.2808001041412354f;
                                unitHash = 0x2E8496B1u;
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
                ScriptUpdate::Apply(mDataRacerTextBackings[racer], 0x249DB7B7u);
            else
                ScriptUpdate::Apply(mDataRacerTextBackings[racer], 0x001744B3u);
    }
    else
        ScriptUpdate::Apply(mDataLeaderboardGroup, 0x0016A259u);
    if (mSplitTimeQueued && ShowSplitTime(player)) mSplitTimeQueued = false;
}
#pragma optimize("", on)
