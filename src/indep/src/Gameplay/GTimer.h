#pragma once

class GTimer
{

    friend class GRaceStatus;
    friend class GRacerInfo;
public:
    GTimer();

    void Start();
    void Stop();
    void Reset(float value);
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
    void Serialize(SavedTimerInfo* saveInfo);
    void Deserialize(SavedTimerInfo* saveInfo);
private:
    float mInterval;
    bool mRunning;
    float mElapsed;
    unsigned int mNameHash;
    char mName[20];
};
