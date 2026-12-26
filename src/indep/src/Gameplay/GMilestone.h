#pragma once

struct MilestoneTypeInfo
{
    unsigned int mTypeKey;
    float mLastKnownValue;
    float mBestValue;
    unsigned int mFlags;
};

class GManager;
class GMilestone
{
    friend class GManager;
public:
    GMilestone();
    bool GetIsLocked() const;
    bool GetIsAvailable() const { return mState == 2; }
    bool GetIsDonePendingEscape() const { return mState == 3; }
    bool GetIsAwarded() const;
    unsigned int GetTypeKey() const { return mTypeKey; }
    unsigned int GetChallengeKey() const;
    unsigned int GetBinNumber() const { return mBinNumber; }
    float GetRequiredValue() const;
    float GetRecordedPassValue() const;
    float GetCurrentValue() const;
    float GetBounty() const;
    int GetLocalizationTag() const;
    unsigned int GetJumpMarkerKey() const;
    void DebugForceComplete();
    bool operator<(const GMilestone& other) const;
private:
    void Init(unsigned int challengeKey);
    void Reset();
    void Unlock();
    void SetGoal(float required);
    bool ValueMeetsGoal(float value);
    void NotifyProgress(float value);
    void NotifyPursuitOver(bool escaped);
    unsigned int mTypeKey;
    unsigned int mChallengeKey;
    unsigned char mState;
    unsigned char mFlags;
    unsigned short mBinNumber;
    float mRequiredValue;
    float mRecordedValue;
};

inline bool GMilestone::GetIsLocked() const
{
    return mState==1;
}

inline bool GMilestone::GetIsAwarded() const
{
    return mState==4;
}

inline float GMilestone::GetRequiredValue() const
{
    return mRequiredValue;
}
