#include "ginsu.h"
#include "ginsuhelper.h"
struct GinsuDataLayout {
    char id[4]; char ver[2]; short flags;
    float minFrequency, maxFrequency;
    int segCount, cycleCount, sampleCount, sampleRate;
    unsigned char data[1];
};
static float xafilterf[2][4] = {
    {0.0f, 0.9375f, 1.796875f, 1.53125f},
    {0.0f, 0.0f, -0.8125f, -0.859375f},
};
static float xatablef[16][16] = {
    {0.0f, 4096.0f, 8192.0f, 12288.0f, 16384.0f, 20480.0f, 24576.0f, 28672.0f, -32768.0f, -28672.0f, -24576.0f, -20480.0f, -16384.0f, -12288.0f, -8192.0f, -4096.0f},
    {0.0f, 2048.0f, 4096.0f, 6144.0f, 8192.0f, 10240.0f, 12288.0f, 14336.0f, -16384.0f, -14336.0f, -12288.0f, -10240.0f, -8192.0f, -6144.0f, -4096.0f, -2048.0f},
    {0.0f, 1024.0f, 2048.0f, 3072.0f, 4096.0f, 5120.0f, 6144.0f, 7168.0f, -8192.0f, -7168.0f, -6144.0f, -5120.0f, -4096.0f, -3072.0f, -2048.0f, -1024.0f},
    {0.0f, 512.0f, 1024.0f, 1536.0f, 2048.0f, 2560.0f, 3072.0f, 3584.0f, -4096.0f, -3584.0f, -3072.0f, -2560.0f, -2048.0f, -1536.0f, -1024.0f, -512.0f},
    {0.0f, 256.0f, 512.0f, 768.0f, 1024.0f, 1280.0f, 1536.0f, 1792.0f, -2048.0f, -1792.0f, -1536.0f, -1280.0f, -1024.0f, -768.0f, -512.0f, -256.0f},
    {0.0f, 128.0f, 256.0f, 384.0f, 512.0f, 640.0f, 768.0f, 896.0f, -1024.0f, -896.0f, -768.0f, -640.0f, -512.0f, -384.0f, -256.0f, -128.0f},
    {0.0f, 64.0f, 128.0f, 192.0f, 256.0f, 320.0f, 384.0f, 448.0f, -512.0f, -448.0f, -384.0f, -320.0f, -256.0f, -192.0f, -128.0f, -64.0f},
    {0.0f, 32.0f, 64.0f, 96.0f, 128.0f, 160.0f, 192.0f, 224.0f, -256.0f, -224.0f, -192.0f, -160.0f, -128.0f, -96.0f, -64.0f, -32.0f},
    {0.0f, 16.0f, 32.0f, 48.0f, 64.0f, 80.0f, 96.0f, 112.0f, -128.0f, -112.0f, -96.0f, -80.0f, -64.0f, -48.0f, -32.0f, -16.0f},
    {0.0f, 8.0f, 16.0f, 24.0f, 32.0f, 40.0f, 48.0f, 56.0f, -64.0f, -56.0f, -48.0f, -40.0f, -32.0f, -24.0f, -16.0f, -8.0f},
    {0.0f, 4.0f, 8.0f, 12.0f, 16.0f, 20.0f, 24.0f, 28.0f, -32.0f, -28.0f, -24.0f, -20.0f, -16.0f, -12.0f, -8.0f, -4.0f},
    {0.0f, 2.0f, 4.0f, 6.0f, 8.0f, 10.0f, 12.0f, 14.0f, -16.0f, -14.0f, -12.0f, -10.0f, -8.0f, -6.0f, -4.0f, -2.0f},
    {0.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, -8.0f, -7.0f, -6.0f, -5.0f, -4.0f, -3.0f, -2.0f, -1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};


GinsuSynthData::GinsuSynthData()
    : mMinFrequency(0.0f), mMaxFrequency(0.0f), mSegCount(0), mCycleCount(0), mSampleCount(0), mSampleRate(0)
{

}


bool GinsuSynthData::BindToData(void* ptr)
{
    GinsuDataLayout* memdata = static_cast<GinsuDataLayout*>(ptr);
    mMinFrequency=0.0f; mMaxFrequency=0.0f;
    mSegCount=0; mCycleCount=0; mSampleCount=0; mSampleRate=0;
    if (memdata->id[0]!='G' || memdata->id[1]!='n' || memdata->id[2]!='s' || memdata->id[3]!='u' || memdata->ver[0]!='2') return false;
    mMinFrequency=memdata->minFrequency; mMaxFrequency=memdata->maxFrequency;
    mSegCount=memdata->segCount; mCycleCount=memdata->cycleCount;
    mSampleCount=memdata->sampleCount; mSampleRate=memdata->sampleRate;
    mFreqPos=reinterpret_cast<int*>(memdata->data);
    mCyclePos=mFreqPos+mSegCount+1;
    mSampleData=reinterpret_cast<unsigned char*>(mCyclePos+mCycleCount+1);
    mCurrentBlock=-1;
    int minperiod=mSampleCount;
    for (int i=0; i<mCycleCount; ++i) {
        int period=mCyclePos[i+1]-mCyclePos[i];
        if (period<minperiod) minperiod=period;
    }
    mMinPeriod=static_cast<float>(minperiod);
    return true;
}


int GinsuSynthData::FrequencyToSample(float freq) const
{
    if (mSegCount<1) return 0;
    if (freq<=mMinFrequency) return mFreqPos[0];
    if (freq>=mMaxFrequency) return mFreqPos[mSegCount];
    float seg=static_cast<float>(((freq)-mMinFrequency)*mSegCount/(static_cast<float>(mMaxFrequency)-mMinFrequency));
    int i = FloorGinsuSamplePosition(seg);
    float interpolated=static_cast<float>(((seg)-i)*(mFreqPos[i+1]-mFreqPos[i])+mFreqPos[i]);
    int samp = RoundGinsuSamplePosition(interpolated);
    return samp;
}


int GinsuSynthData::CycleToSample(float cycle) const
{
    if (mCycleCount<1) return 0;
    if (cycle<=0.0f) return mCyclePos[0];
    if (static_cast<float>(mCycleCount)<=cycle) return mCyclePos[mCycleCount];
    int i = FloorGinsuSamplePosition(cycle);
    float interpolated=static_cast<float>(((cycle)-i)*(mCyclePos[i+1]-mCyclePos[i])+mCyclePos[i]);
    int samp = RoundGinsuSamplePosition(interpolated);
    return samp;
}


float GinsuSynthData::CyclePeriod(float cycle) const
{
    if (mCycleCount<1) return 0.0f;
    int i = FloorGinsuSamplePosition(cycle);
    float startPeriod, endPeriod;
    if (i<1) {
        if (i<0) { cycle=0.0f; i=0; }
        startPeriod=mCyclePos[1]-mCyclePos[0];
        endPeriod=static_cast<float>(mCyclePos[2]-mCyclePos[0])*0.5f;
    } else if (i>=mCycleCount-1) {
        if (i>=mCycleCount) { i=mCycleCount-1; cycle=static_cast<float>(mCycleCount); }
        startPeriod=static_cast<float>(mCyclePos[mCycleCount]-mCyclePos[mCycleCount-2])*0.5f;
        endPeriod=mCyclePos[mCycleCount]-mCyclePos[mCycleCount-1];
    } else {
        startPeriod=static_cast<float>(mCyclePos[i+1]-mCyclePos[i-1])*0.5f;
        endPeriod=static_cast<float>(mCyclePos[i+2]-mCyclePos[i])*0.5f;
    }
    return static_cast<float>(((cycle)-i)*(endPeriod-startPeriod)+startPeriod);
}


float GinsuSynthData::SampleToCycle(int sample) const
{
    if (mCycleCount<1 || sample<=mCyclePos[0]) return 0.0f;
    if (sample>=mCyclePos[mCycleCount]) return static_cast<float>(mCycleCount);
    int low=0, high=mCycleCount, guess;
    for (;;) {
        float estimate=static_cast<float>(static_cast<float>(sample-mCyclePos[low])/(mCyclePos[high]-mCyclePos[low])*(high-low));
        int relative = FloorGinsuSamplePosition(estimate);
        guess=low+relative;
        if (sample<mCyclePos[guess]) {
            float distance=static_cast<float>(static_cast<float>(mCyclePos[guess]-sample)/mMinPeriod);
            int skip = CeilGinsuSamplePosition(distance);
            int newlow=guess-skip;
            if (newlow>low) low=newlow;
            high=guess;
        } else if (sample>=mCyclePos[guess+1]) {
            float distance=static_cast<float>(static_cast<float>(sample-mCyclePos[guess])/mMinPeriod);
            int skip = CeilGinsuSamplePosition(distance);
            int newhigh=guess+skip+1;
            low=guess+1;
            if (newhigh<high) high=newhigh;
        } else break;
    }
    float s1=mCyclePos[guess];
    float s2=mCyclePos[guess+1];
    return static_cast<float>((static_cast<float>(sample)-s1)/(s2-s1)+guess);
}


void GinsuSynthData::DecodeBlock(int block)
{
    mCurrentBlock=block;
    unsigned char* src=mSampleData+block*19;
    mSample[0]=static_cast<float>((src[0]&240)+static_cast<signed char>(src[1])*256);
    float* out=mSample+2;
    out[-1]=static_cast<float>((src[2]&240)+static_cast<signed char>(src[3])*256);
    int filt=src[0]&15;
    float f0=xafilterf[0][filt];
    float f1=xafilterf[1][filt];
    int shift=src[2]&15;
    src+=4;
    for (int i=3;i>0;--i) {
        int s0=src[0]>>4;
        int s1=src[0]&15;
        out[0]=(f1*out[-2]+xatablef[shift][s0])+f0*out[-1];
        out[1]=(f1*out[-1]+xatablef[shift][s1])+f0*out[0];
        s0=src[1]>>4;
        s1=src[1]&15;
        out[2]=(f0*out[1]+xatablef[shift][s0])+f1*out[0];
        out[3]=(f1*out[1]+xatablef[shift][s1])+f0*out[2];
        s0=src[2]>>4;
        s1=src[2]&15;
        out[4]=(f1*out[2]+xatablef[shift][s0])+f0*out[3];
        out[5]=(f0*out[4]+xatablef[shift][s1])+f1*out[3];
        s0=src[3]>>4;
        s1=src[3]&15;
        out[6]=(f1*out[4]+xatablef[shift][s0])+f0*out[5];
        out[7]=(f0*out[6]+xatablef[shift][s1])+f1*out[5];
        s0=src[4]>>4;
        s1=src[4]&15;
        out[8]=(f1*out[6]+xatablef[shift][s0])+f0*out[7];
        out[9]=(f0*out[8]+xatablef[shift][s1])+f1*out[7];
        src+=5;
        out+=10;
    }
}


bool GinsuSynthData::GetSamples(int startSample, int numSamples, short* dest)
{
if (startSample<0 || static_cast<int>(static_cast<unsigned int>(startSample)+
        static_cast<unsigned int>(numSamples)-1u)>=mSampleCount) return false;
    int block=startSample>>5;
    if (block!=mCurrentBlock) DecodeBlock(block);
    int index=startSample&31;
    for (int i=0; i<numSamples; ++i) {
        dest[i]=QuantizeGinsuPcmSample(mSample[index]);
        if (++index==32) { DecodeBlock(mCurrentBlock+1); index=0; }
    }
    return true;
}
