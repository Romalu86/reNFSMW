#include "../database/FEDatabase.hpp"
#include "../../../bware/inc/bware.hpp"
#include "../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../fenginterfaces/FEngInterface.hpp"
#include "FeMilestoneBoard.hpp"

// PC 00568B90 | PS2 GetNumIncompleteMilestones__C14MilestoneBoard
int MilestoneBoard::GetNumIncompleteMilestones() const
{ int count=0; for (int i=0;i<mNumMilestones;++i) if (!mMilestones[i].mComplete) ++count; return count; }

// PC 00568BB0 | PS2 GetNumCompleteMilestones__C14MilestoneBoard
int MilestoneBoard::GetNumCompleteMilestones() const
{ int count=0; for (int i=0;i<mNumMilestones;++i) if (mMilestones[i].mComplete) ++count; return count; }

// PC 00568BD0 | PS2 GetNextVisibleMilestone__C14MilestoneBoard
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

// PC 00568C20 | PS2 GetFirstIncompleteMilestone__C14MilestoneBoard
int MilestoneBoard::GetFirstIncompleteMilestone() const
{ for (int i=0;i<mNumMilestones;++i) if (!mMilestones[i].mComplete) return i; return 0; }

// PC 00568C60 | PS2 GetIsMilestoneComplete__C14MilestoneBoardi
bool MilestoneBoard::GetIsMilestoneComplete(int index) const
{ return index<mNumMilestones ? mMilestones[index].mComplete : true; }

// PC 00568C40 | PS2 SetMilestoneComplete__14MilestoneBoardib
void MilestoneBoard::SetMilestoneComplete(int index, bool value)
{ mMilestones[index].mComplete=value; }

// PC 0057AE30 | PS2 SetMilestoneCurrValue__14MilestoneBoardif
void MilestoneBoard::SetMilestoneCurrValue(int milestoneNum, float currVal)
{
    if (currVal<0.0f) currVal=0.0f;
    if (currVal!=mMilestones[milestoneNum].mCurrVal) {
        mMilestones[milestoneNum].mCurrVal=currVal;
        if (!mMilestones[milestoneNum].mComplete && mMilestones[milestoneNum].mType!=0x033FA23Au && mMilestones[milestoneNum].mType!=0x5392E4FDu) {
            mMilestoneSetVisible=milestoneNum;
            FEngSetScript(mpDataIconBackings[milestoneNum],0x03826A28u,true);
            FEngSetScript(mpDataDetailsBacking,0x03826A28u,true);
            FEngSetScript(mpDataDetailsGroup,0xD6C950A0u,true);
            mScrollTimer=WorldTimer;
        }
    }
}


MilestoneBoard::MilestoneBoard(UTL::COM::Object* pOutter,const char* pkg_name,int player_number )
    : HudElement(pkg_name,0x400000000ULL),IMilestoneBoard(pOutter),mInPursuit(false),mChallengeSeries(false),
      mPlayerBinNumber(FEDatabase->GetCareerSettings()->CurrentBin),mNumMilestones(0),mMilestoneSetVisible(0),mScrollTimer()
{
    mpDataMilestoneInfoGroup=RegisterGroup(FEHashUpper("MILESTONE_INFO_GROUP"));
    mpDataMilestoneIconGroup=RegisterGroup(FEHashUpper("MILESTONE_ICON_GROUP"));
    mpDataMilestonesTotal=FEngFindString(GetPackageName(),static_cast<int>(0x894662C5u));
    char sztemp[32];
    for (int i=0;i<4;++i) {
        bSPrintf(sztemp,"MILSTONE_ICON_%d",i+1);
        mpDataIcons[i]=FEngFindObject(GetPackageName(),FEHashUpper(sztemp));
        bSPrintf(sztemp,"MILESTONE_ICON_BACKING_%d",i+1);
        mpDataIconBackings[i]=FEngFindObject(GetPackageName(),FEHashUpper(sztemp));
    }
    mpDataDetailsBacking=FEngFindObject(GetPackageName(),0x5C697702u);
    mpDataDetailsGroup=FEngFindObject(GetPackageName(),0xF4405EC0u);
    mpDataMilestoneGoal=FEngFindString(GetPackageName(),static_cast<int>(0xC3E48FBFu));
}

void MilestoneBoard::Update(IPlayer*)
{
    struct ScriptUpdate { static void Apply(FEObject* object, unsigned int script) {
        if (!FEngIsScriptSet(object, script)) FEngSetScript(object, script, true);
    } };
    if (!mInPursuit || mNumMilestones <= 0)
    {
        mScrollTimer.UnSet();
        if (FEngIsScriptSet(mpDataMilestoneInfoGroup, 0x5079C8F8u))
            FEngSetScript(mpDataMilestoneInfoGroup, 0x033113ACu, true);
        if (FEngIsScriptSet(mpDataMilestoneIconGroup, 0x5079C8F8u))
            FEngSetScript(mpDataMilestoneIconGroup, 0x033113ACu, true);
        return;
    }
    int incomplete = GetNumIncompleteMilestones();
    if (incomplete > 0)
    {
        if (FEngIsScriptSet(mpDataDetailsBacking, 0x0016A259u))
            FEngSetScript(mpDataDetailsBacking, 0x001CA7C0u, true);
        if (FEngIsScriptSet(mpDataDetailsGroup, 0x0016A259u))
            FEngSetScript(mpDataDetailsGroup, 0x001CA7C0u, true);
    }
    else
    {
        ScriptUpdate::Apply(mpDataDetailsBacking, 0x0016A259u);
        ScriptUpdate::Apply(mpDataDetailsGroup, 0x0016A259u);
    }
    ScriptUpdate::Apply(mpDataMilestoneInfoGroup, 0x5079C8F8u);
    ScriptUpdate::Apply(mpDataMilestoneIconGroup, 0x5079C8F8u);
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
            if (FEngIsScriptSet(mpDataDetailsGroup, 0x001CA7C0u))
                FEngSetScript(mpDataDetailsGroup, 0xAFF37F61u, true);
            else if (FEngIsScriptSet(mpDataDetailsGroup, 0xAFF37F61u) &&
                     !FEngIsScriptRunning(mpDataDetailsGroup, 0xAFF37F61u))
            {
                FEngSetScript(mpDataDetailsGroup, 0xD6C950A0u, true);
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
            if (!FEngIsScriptSet(mpDataIconBackings[milestone], 0x249DB7B7u) &&
                !FEngIsScriptRunning(mpDataIconBackings[milestone], 0x03826A28u))
                FEngSetScript(mpDataIconBackings[milestone], 0x249DB7B7u, true);
        }
        else ScriptUpdate::Apply(mpDataIconBackings[milestone], 0x001744B3u);
    }
    for (int milestone = 0; milestone < 4; ++milestone)
    {
        if (milestone < mNumMilestones)
        {
            ScriptUpdate::Apply(mpDataIcons[milestone], 0x001CA7C0u);
            FEngSetTextureHash(static_cast<FEImage*>(mpDataIcons[milestone]), mMilestones[milestone].mMilestoneIconHash);
            float alpha = milestone < mNumMilestones && !mMilestones[milestone].mComplete ? 1.0f : 0.25f;
            unsigned int color = static_cast<unsigned int>(FEngGetObjectColor(mpDataIcons[milestone])) & 0x00FFFFFFu;
            unsigned int opacity = static_cast<unsigned char>(static_cast<int>(alpha * 255.0f));
            FEngSetColor(mpDataIcons[milestone], color | (opacity << 24));
        }
        else ScriptUpdate::Apply(mpDataIcons[milestone], 0x0016A259u);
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
