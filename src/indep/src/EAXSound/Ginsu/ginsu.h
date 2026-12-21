#pragma once
#include "../AudioMemBase.hpp"
// The two named native classes have complete independently traced PC layouts.
class GinsuSynthData : public AudioMemBase {
public:
    GinsuSynthData();
    ~GinsuSynthData() ;
    bool BindToData(void* ptr);
    float GetMinFrequency() const;
    float GetMaxFrequency() const;
    int GetSampleRate() const;
    int FrequencyToSample(float freq) const;
    int CycleToSample(float cycle) const;
    float CyclePeriod(float cycle) const;
    float SampleToCycle(int sample) const;
    bool GetSamples(int startSample, int numSamples, short* dest);
private:
    void DecodeBlock(int block);
    float mMinFrequency, mMaxFrequency;
    int mSegCount, mCycleCount, mSampleCount, mSampleRate;
    int* mFreqPos;
    int* mCyclePos;
    unsigned char* mSampleData;
    float mMinPeriod;
    float mSample[32];
    int mCurrentBlock;
};
class GinsuSynthesis : public AudioMemBase {
public:
    GinsuSynthesis(void* memblock, int size);
    ~GinsuSynthesis() ;
    static int GetMemblockSize();
    bool SetSynthData(GinsuSynthData& data);
    int StartSynthesis(float startFreq);
    bool UpdateFrequency(float targetFreq, float latency);
    float GetCurrentPitch();
    void StopSynthesis();
private:
    static void PacketReleaseCallback(void* samples, void* clientdata);
    void HandlePacketRelease(short* samples);
    short* mPacketData[2];
    int mMaxPacketSize, mNoJumpSize, mPacketSize, mOverlapSize;
    int mPacketHandle, mSndHandle, mSampleRate;
    GinsuSynthData* mSynthData;
    int mPlaybackPos, mCurrentPos, mTargetPos, mPacketCountdown, mNoJumpRemaining;
    float mCurrentCycle;
};
#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GinsuSynthData)==176 && sizeof(GinsuSynthesis)==68, "Native Ginsu layouts");
#endif


inline GinsuSynthData::~GinsuSynthData()
{

}


inline float GinsuSynthData::GetMinFrequency() const
{
    return mMinFrequency;
}


inline float GinsuSynthData::GetMaxFrequency() const
{
    return mMaxFrequency;
}


inline int GinsuSynthData::GetSampleRate() const
{
    return mSampleRate;
}
