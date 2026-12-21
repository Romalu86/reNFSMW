#include "GTimer.h"
#include "../Generated/Messages/MNotifyTimer.h"
#include "bware.hpp"

namespace Sim { float GetTime(); }

void GTimer::Reset(float time)
{
    mTotalTime = time;
    mStartTime = Sim::GetTime();
}

float GTimer::GetTime() const
{
    return mRunning ? Sim::GetTime() - mStartTime + mTotalTime : mTotalTime;
}

void GTimer::SetTime(float time)
{
    mRunning = false;
    mTotalTime = time;
}

void GEventTimer::Reset()
{
    mRunning = false;
    mElapsed = 0.0f;
    mInterval = 1.0f;
    mNameHash = 0;
    mName[0] = 0;
}

void GEventTimer::Start()
{
    mElapsed = 0.0f;
    mRunning = true;
}

void GEventTimer::Stop()
{
    mRunning = false;
    mElapsed = 0.0f;
}

void GEventTimer::SetInterval(float interval)
{
    mInterval = interval;
    mElapsed = 0.0f;
}

#pragma optimize("s", on)
void GEventTimer::Update(float deltaTime)
{
    if (mRunning)
    {
        mElapsed += deltaTime;
        if (mElapsed >= mInterval)
        {
            MNotifyTimer(mName).Post(UCrc32(0x20D60DBFu));
            mElapsed -= mInterval;
        }
    }
}
#pragma optimize("", on)

void GEventTimer::SetName(const char* name)
{
    bSafeStrCpy(mName, name, 19);
    mNameHash = bStringHash(mName);
}

void GEventTimer::Serialize(SavedTimerInfo* info)
{
    info->mElapsed = mElapsed;
    info->mInterval = mInterval;
    info->mRunning = mRunning;
    bSafeStrCpy(info->mName, mName, 19);
}

void GEventTimer::Deserialize(SavedTimerInfo* info)
{
    mElapsed = info->mElapsed;
    mInterval = info->mInterval;
    mRunning = info->mRunning;
    bSafeStrCpy(mName, info->mName, 19);
    mNameHash = bStringHash(mName);
}

GTimer::GTimer()
{
    mTotalTime = 0.0f;
    mStartTime = Sim::GetTime();
}

void GTimer::Start()
{
    mTotalTime = GetTime();
    mStartTime = Sim::GetTime();
    mRunning = true;
}

void GTimer::Stop()
{
    mTotalTime = GetTime();
    mRunning = false;
}

GEventTimer::GEventTimer()
{
    Reset();
}

GEventTimer::~GEventTimer()
{
}
