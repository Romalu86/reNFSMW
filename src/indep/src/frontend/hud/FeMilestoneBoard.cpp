#include "../../Identifiers/InterfaceValues.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
#include "../database/FEDatabase.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeMilestoneBoard.hpp"

int MilestoneBoard::GetNumIncompleteMilestones() const
{ int count=0; for (int i=0;i<mNumMilestones;++i) if (!mMilestones[i].mComplete) ++count; return count; }

int MilestoneBoard::GetNumCompleteMilestones() const
{ int count=0; for (int i=0;i<mNumMilestones;++i) if (mMilestones[i].mComplete) ++count; return count; }

int MilestoneBoard::GetNextVisibleMilestone() const
{
    int index = mMilestoneSetVisible;
    if (GetNumIncompleteMilestones() > 1)
    {
        if (++index >= mNumMilestones)
            index = 0;
        while (mMilestones[index].mComplete)
        {
            if (++index >= mNumMilestones)
                index = 0;
        }
    }
    return index;
}

int MilestoneBoard::GetFirstIncompleteMilestone() const
{ for (int i=0;i<mNumMilestones;++i) if (!mMilestones[i].mComplete) return i; return 0; }

bool MilestoneBoard::GetIsMilestoneComplete(int index) const
{ return index<mNumMilestones ? mMilestones[index].mComplete : true; }

void MilestoneBoard::SetMilestoneComplete(int milestoneNum, bool complete)
{ mMilestones[milestoneNum].mComplete=complete; }

void MilestoneBoard::SetMilestoneCurrValue(int milestoneNum, float currVal)
{
    if (currVal<0.0f) currVal=0.0f;
    if (currVal!=mMilestones[milestoneNum].mCurrVal) {
        mMilestones[milestoneNum].mCurrVal=currVal;
        if (!mMilestones[milestoneNum].mComplete && mMilestones[milestoneNum].mType!=FE_MILESTONE_PURSUIT_TIME && mMilestones[milestoneNum].mType!=FE_MILESTONE_EVADE_TIME) {
            mMilestoneSetVisible=milestoneNum;
            FEngSetScript(mpDataIconBackings[milestoneNum],FE_KEY_PULSE,true);
            FEngSetScript(mpDataDetailsBacking,FE_KEY_PULSE,true);
            FEngSetScript(mpDataDetailsGroup,FE_KEY_MILESTONE_DETAILS_OPEN,true);
            mScrollTimer=WorldTimer;
        }
    }
}

MilestoneBoard::MilestoneBoard(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,HUD_FEATURE_MILESTONE_BOARD),IMilestoneBoard(pOutter),mInPursuit(false),mChallengeSeries(false),
      mPlayerBinNumber(FEDatabase->GetCareerSettings()->CurrentBin),mNumMilestones(0),mMilestoneSetVisible(0),mScrollTimer()
{
    mpDataMilestoneInfoGroup=RegisterGroup(FEHashUpper("MILESTONE_INFO_GROUP"));
    mpDataMilestoneIconGroup=RegisterGroup(FEHashUpper("MILESTONE_ICON_GROUP"));
    mpDataMilestonesTotal=FEngFindString(GetPackageName(),static_cast<int>(FE_KEY_MILESTONES_TOTAL));
    char sztemp[32];
    for (int i=0;i<4;++i) {
        bSPrintf(sztemp,"MILSTONE_ICON_%d",i+1);
        mpDataIcons[i]=FEngFindObject(GetPackageName(),FEHashUpper(sztemp));
        bSPrintf(sztemp,"MILESTONE_ICON_BACKING_%d",i+1);
        mpDataIconBackings[i]=FEngFindObject(GetPackageName(),FEHashUpper(sztemp));
    }
    mpDataDetailsBacking=FEngFindObject(GetPackageName(),FE_KEY_MILESTONE_DETAILS_BACKING);
    mpDataDetailsGroup=FEngFindObject(GetPackageName(),FE_KEY_MILESTONE_DETAILS_GROUP);
    mpDataMilestoneGoal=FEngFindString(GetPackageName(),static_cast<int>(FE_KEY_MILESTONE_GOAL));
}

void MilestoneBoard::Update(IPlayer* player)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    if (!mInPursuit || mNumMilestones <= 0)
    {
        mScrollTimer.UnSet();
        if (FEngIsScriptSet(mpDataMilestoneInfoGroup, FE_KEY_APPEAR))
            FEngSetScript(mpDataMilestoneInfoGroup, FE_KEY_LEAVE, true);
        if (FEngIsScriptSet(mpDataMilestoneIconGroup, FE_KEY_APPEAR))
            FEngSetScript(mpDataMilestoneIconGroup, FE_KEY_LEAVE, true);
        return;
    }
    int incomplete = GetNumIncompleteMilestones();
    if (incomplete > 0)
    {
        if (FEngIsScriptSet(mpDataDetailsBacking, FE_KEY_HIDE))
            FEngSetScript(mpDataDetailsBacking, FE_KEY_SHOW, true);
        if (FEngIsScriptSet(mpDataDetailsGroup, FE_KEY_HIDE))
            FEngSetScript(mpDataDetailsGroup, FE_KEY_SHOW, true);
    }
    else
    {
        ScriptUpdate::Apply(mpDataDetailsBacking, FE_KEY_HIDE);
        ScriptUpdate::Apply(mpDataDetailsGroup, FE_KEY_HIDE);
    }
    ScriptUpdate::Apply(mpDataMilestoneInfoGroup, FE_KEY_APPEAR);
    ScriptUpdate::Apply(mpDataMilestoneIconGroup, FE_KEY_APPEAR);
    FEPrintf(mpDataMilestonesTotal, "%d", GetNumCompleteMilestones());
    if (incomplete > 1)
    {
        if (!mScrollTimer.IsSet())
        {
            mScrollTimer = WorldTimer;
            mMilestoneSetVisible = GetFirstIncompleteMilestone();
        }
        else if ((WorldTimer - mScrollTimer).GetSeconds() >= 3.0f)
        {
            if (FEngIsScriptSet(mpDataDetailsGroup, FE_KEY_SHOW))
                FEngSetScript(mpDataDetailsGroup, FE_KEY_MILESTONE_DETAILS_SCROLL, true);
            else if (FEngIsScriptSet(mpDataDetailsGroup, FE_KEY_MILESTONE_DETAILS_SCROLL) &&
                     !FEngIsScriptRunning(mpDataDetailsGroup, FE_KEY_MILESTONE_DETAILS_SCROLL))
            {
                FEngSetScript(mpDataDetailsGroup, FE_KEY_MILESTONE_DETAILS_OPEN, true);
                mScrollTimer = WorldTimer;
                mMilestoneSetVisible = GetNextVisibleMilestone();
            }
        }
    }
    else if (incomplete == 1)
        mMilestoneSetVisible = GetFirstIncompleteMilestone();
    else
        mMilestoneSetVisible = -1;
    for (int milestone = 0; milestone < 4; ++milestone)
    {
        if (milestone < mNumMilestones && milestone == mMilestoneSetVisible)
        {
            if (!FEngIsScriptSet(mpDataIconBackings[milestone], FE_KEY_HIGHLIGHT) &&
                !FEngIsScriptRunning(mpDataIconBackings[milestone], FE_KEY_PULSE))
                FEngSetScript(mpDataIconBackings[milestone], FE_KEY_HIGHLIGHT, true);
        }
        else ScriptUpdate::Apply(mpDataIconBackings[milestone], FE_KEY_INIT);
    }
    for (int milestone = 0; milestone < 4; ++milestone)
    {
        if (milestone < mNumMilestones)
        {
            ScriptUpdate::Apply(mpDataIcons[milestone], FE_KEY_SHOW);
            FEngSetTextureHash(static_cast<FEImage*>(mpDataIcons[milestone]), mMilestones[milestone].mMilestoneIconHash);
            float alpha = milestone < mNumMilestones && !mMilestones[milestone].mComplete ? 1.0f : 0.25f;
            unsigned int color = static_cast<unsigned int>(FEngGetObjectColor(mpDataIcons[milestone])) & FE_COLOR_RGB_MASK;
            unsigned int opacity = static_cast<unsigned char>(static_cast<int>(alpha * 255.0f));
            FEngSetColor(mpDataIcons[milestone], color | (opacity << 24));
        }
        else ScriptUpdate::Apply(mpDataIcons[milestone], FE_KEY_HIDE);
    }
    if (mMilestoneSetVisible >= 0)
    {
        const MilestoneBoard_Milestone& milestone = mMilestones[mMilestoneSetVisible];
        char description[32];
        FEDatabase->SetMilestoneDescriptionString(description, static_cast<int>(milestone.mType),
            milestone.mCurrVal, milestone.mGoal, true);
        FEPrintf(mpDataMilestoneGoal, "%s", description);
    }
}
