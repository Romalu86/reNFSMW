#pragma once
class GManager;
class GTrigger;
// PC flags/key order differs from PS2. Reset005E5890 proves the real attribute
// DWORD+8; the native ResetSpeedTraps loop proves the resulting20-byte stride.
class GSpeedTrap
{
    friend class GManager;
public:
    enum Flags { kFlag_Unlocked=1, kFlag_Active=2, kFlag_Completed=4, kFlag_KnockedOver=8 };
    GSpeedTrap();
    bool GetIsLocked() const;
    bool GetIsUnlocked() const;
    bool GetIsCompleted() const;
    bool GetIsKnockedOver() const;
    bool GetIsActive() const;
    unsigned int GetSpeedTrapKey() const;
    unsigned int GetBinNumber() const;
    float GetTriggerSpeed() const;
    float GetRecordedPassSpeed() const;
    float GetBounty() const;
    int GetLocalizationTag() const;
    GTrigger* GetTrapTrigger() const;
    unsigned int GetJumpMarkerKey() const;
    void NotifyTriggered(float value);
    void DebugForceComplete();
    bool operator<(const GSpeedTrap& other) const;
private:
    void SetFlag(unsigned int mask);
    void ClearFlag(unsigned int mask);
    bool IsFlagSet(unsigned int mask) const;
    bool IsFlagClear(unsigned int mask) const;
    void Init(unsigned int key);
    void Reset();
    void Unlock();
    void Activate();
    unsigned short mFlags;
    unsigned short mBinNumber;
    unsigned int mSpeedTrapKey;
    unsigned int mTrapConfigurationValue; // Real PC attribute value at+8; original spelling unproved.
    float mRequiredValue;
    float mRecordedValue;
};


inline bool GSpeedTrap::GetIsLocked() const
{
    return IsFlagClear(kFlag_Unlocked);
}


inline bool GSpeedTrap::GetIsCompleted() const
{
    return IsFlagSet(kFlag_Completed);
}


inline bool GSpeedTrap::GetIsActive() const
{
    return IsFlagSet(kFlag_Active);
}


inline unsigned int GSpeedTrap::GetSpeedTrapKey() const
{
    return mSpeedTrapKey;
}


inline unsigned int GSpeedTrap::GetBinNumber() const
{
    return mBinNumber;
}


inline float GSpeedTrap::GetTriggerSpeed() const
{
    return mRequiredValue;
}


inline void GSpeedTrap::SetFlag(unsigned int mask)
{
    mFlags |= static_cast<unsigned short>(mask);
}


inline void GSpeedTrap::ClearFlag(unsigned int mask)
{
    mFlags &= static_cast<unsigned short>(~mask);
}


inline bool GSpeedTrap::IsFlagSet(unsigned int mask) const
{
    return (mFlags & mask) != 0;
}


inline bool GSpeedTrap::IsFlagClear(unsigned int mask) const
{
    return (mFlags & mask) == 0;
}
