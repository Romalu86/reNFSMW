#pragma once

class GTimer
{
    // The PC race-status update reads the original running flag directly.
    // Required access is reconstructed; original friend spelling is unproved.
    friend class GRaceStatus;
    friend class GRacerInfo;
public:
    GTimer();
    // Native containing-object destruction has no timer cleanup operations.
    // Defaulted lifetime support is recorded separately with zero body credit.
    void Start();
    void Stop();
    void Reset(float time);
    float GetTime() const;
    void SetTime(float time);
private:
    inline float ReadElapsedTime() const;
    inline void ResetElapsedTime(float time);
    inline void ResumeElapsedTime();
    inline void FreezeElapsedTime();
    float mStartTime;
    float mTotalTime;
    bool mRunning;
};

struct SavedTimerInfo
{
    float mInterval;
    bool mRunning;
    float mElapsed;
    char mName[20];
};

class GEventTimer
{
    friend class GManager;
public:
    GEventTimer();
    ~GEventTimer();
    void Start();
    void Stop();
    void Reset();
    bool IsRunning() const { return mRunning; }
    float GetInterval() const;
    unsigned int GetNameHash() const { return mNameHash; }
    const char* GetName() const;
    float GetElapsed() const;
    void SetInterval(float interval);
    void SetName(const char* name);
    void Update(float deltaTime);
protected:
    void Serialize(SavedTimerInfo* info);
    void Deserialize(SavedTimerInfo* info);
private:
    float mInterval;
    bool mRunning;
    float mElapsed;
    unsigned int mNameHash;
    char mName[20];
};

static_assert(sizeof(GTimer) == 12, "PC timer layout");
static_assert(sizeof(GEventTimer) == 36, "PC event timer layout");
static_assert(sizeof(SavedTimerInfo) == 32, "PC saved timer layout");
