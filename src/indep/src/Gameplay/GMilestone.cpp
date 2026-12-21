#include "GMilestone.h"
#include "GManager.h"
#include "GRaceDatabase.h"
#include "GRuntimeInstance.h"
#include "../Generated/attribsys/classes/milestonetypes.h"
#include "../Generated/Messages/MNotifyMilestoneReached.h"
#include "../Main/Event.h"

void Game_AwardPlayerBounty(int bounty);
void Game_ChallengeCompleted();

// Original event declaration, identical to its generated translation unit.
class EReportMilestoneAtStake : public Event
{
public:
    // Original nested type record 0x01224AAC.
    struct StaticData : public Event::StaticData
    {
        GMilestone* fMilestonePtr;
    };
    EReportMilestoneAtStake(GMilestone* pMilestonePtr);
    virtual ~EReportMilestoneAtStake();
    virtual const char* GetEventName() const;
private:
    GMilestone* fMilestonePtr;
};


GMilestone::GMilestone()
    : mTypeKey(0), mChallengeKey(0), mState(0), mFlags(0), mBinNumber(0),
      mRequiredValue(0.0f), mRecordedValue(0.0f)
{
}

float GMilestone::GetCurrentValue() const
{
    MilestoneInfoMap::iterator it = GManager::Get().mMilestoneTypeInfo.find(GetTypeKey());
    return it->second.mLastKnownValue;
}

float GMilestone::GetBounty() const
{
    Attrib::Gen::gameplay attributes(mChallengeKey, 0, 0);
    if (attributes.mCollection) return static_cast<float>(attributes.Bounty());
    return 0.0f;
}

int GMilestone::GetLocalizationTag() const
{
    Attrib::Gen::milestonetypes attributes(mTypeKey, 0, 0);
    if (attributes.mCollection) return attributes.LocalizationTag();
    return 0;
}

unsigned int GMilestone::GetJumpMarkerKey() const
{
    Attrib::Gen::gameplay attributes(mChallengeKey, 0, 0);
    return attributes.SpawnPoint();
}

void GMilestone::Init(unsigned int challengeKey)
{
    mChallengeKey = challengeKey;
    Reset();
}

void GMilestone::Reset()
{
    Attrib::Gen::gameplay attributes(mChallengeKey, 0, 0);
    mTypeKey = Attrib::StringToKey(attributes.MilestoneName());
    mState = 1;
    mBinNumber = static_cast<unsigned short>(attributes.BinIndex());
    mRequiredValue = attributes.GoalEasy();
    mRecordedValue = 0.0f;
    if (GManager::Get().GetIsBiggerValueBetter(mTypeKey))
        mFlags |= 1;
}

void GMilestone::Unlock()
{
    if (mState == 1)
        mState = 2;
}

void GMilestone::SetGoal(float required)
{
    mRequiredValue = required;
}

bool GMilestone::ValueMeetsGoal(float value)
{
    float difference = mRequiredValue - value;
    if (!(mFlags & 1))
        difference *= -1.0f;
    return difference <= 0.0f;
}

void GMilestone::NotifyProgress(float value)
{
    if (mState == 2 && ValueMeetsGoal(value))
    {
        new EReportMilestoneAtStake(this);
        mState = 3;
    }
}

void GMilestone::NotifyPursuitOver(bool escaped)
{
    if (mState != 3)
        return;
    if (escaped)
    {
        const unsigned int typeKey = GetTypeKey();
        float value = GetCurrentValue();
        if (mFlags & 2)
            value = mRequiredValue;
        mRecordedValue = value;
        mState = 4;
        Attrib::Gen::milestonetypes type(typeKey, 0, 0);
        MNotifyMilestoneReached(type.CollectionName(), value).Post(UCrc32(0x20D60DBFu));
        Attrib::Gen::gameplay attributes(mChallengeKey, 0, 0);
        GRaceBin* bin = GRaceDatabase::Get().GetBinNumber(mBinNumber);
        if (bin)
            bin->RefreshProgress();
        Game_AwardPlayerBounty(attributes.Bounty());
        Game_ChallengeCompleted();
    }
    else
        mState = 2;
}

void GMilestone::DebugForceComplete()
{
    Unlock();
    if (mState == 2 || mState == 3)
    {
        mFlags |= 2;
        NotifyProgress(mRequiredValue);
        NotifyPursuitOver(true);
    }
}
