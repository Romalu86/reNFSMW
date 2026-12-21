#include "ginsu.h"
#include "ginsuhelper.h"
#include "../Stream/SpeechModule.hpp"
#include "../../../bware/inc/bware.hpp"
// SND public records and calls share the real SDK declaration owner.


GinsuSynthesis::GinsuSynthesis(void* memblock, int size)
{
    mPacketHandle=-1; mSampleRate=0; mSynthData=0;
    int overhead=SNDPKTPLAY_overhead(8);
    mMaxPacketSize=static_cast<unsigned int>(size-overhead)>>3;
    mMaxPacketSize*=2;
    if (mMaxPacketSize>=80) {
        mPacketData[0]=static_cast<short*>(memblock);
        mPacketData[1]=mPacketData[0]+mMaxPacketSize;
        void* overheadMem=static_cast<char*>(memblock)+mMaxPacketSize*4;
        mPacketHandle=SNDPKTPLAY_create(PacketReleaseCallback,0,this,overheadMem,overhead);
    }
}


GinsuSynthesis::~GinsuSynthesis()
{
    StopSynthesis();
    SNDPKTPLAY_destroy(mPacketHandle);
}


void GinsuSynthesis::PacketReleaseCallback(void* samples, void* clientdata)
{
    static_cast<GinsuSynthesis*>(clientdata)->HandlePacketRelease(static_cast<short*>(samples));
}

// PC 004E17F0..004E1BC2; complete packet release, including its real epilogue.
#pragma inline_depth(0)
void GinsuSynthesis::HandlePacketRelease(short* samples)
{
    if (mSynthData) mCurrentCycle=mSynthData->SampleToCycle(mCurrentPos);
    float change=static_cast<float>(static_cast<float>(static_cast<int>(
        static_cast<unsigned int>(mTargetPos)-static_cast<unsigned int>(mCurrentPos)))/mPacketCountdown);
    float jumpTime=1.0f;
    int jumpDist=0;
    if (mNoJumpRemaining<mPacketSize && mSynthData) {
        float playbackCycle=mSynthData->SampleToCycle(mPlaybackPos);
        float playbackRate=static_cast<float>(static_cast<float>(static_cast<float>(mPacketSize))/
                                             mSynthData->CyclePeriod(playbackCycle));
        float currentRate=static_cast<float>(change)/mSynthData->CyclePeriod(mCurrentCycle);
        float posDiff=static_cast<float>(static_cast<float>(mCurrentCycle)-playbackCycle);
        float rateDiff=static_cast<float>(currentRate-playbackRate);
        float nojumpTimeWide=static_cast<float>(mNoJumpRemaining)/mPacketSize;
        float nojumpTime=static_cast<float>(nojumpTimeWide);
        float nojumpDist=static_cast<float>(nojumpTimeWide*rateDiff+posDiff);
        float packetDist=static_cast<float>(static_cast<float>(rateDiff)+posDiff);
        int nojumpCycle=FloorGinsuSamplePosition(nojumpDist);
        int packetCycle=FloorGinsuSamplePosition(packetDist);
        if (nojumpCycle!=packetCycle) {
            if (nojumpDist<packetDist) jumpDist=CeilGinsuSamplePosition(nojumpDist);
            else jumpDist=FloorGinsuSamplePosition(nojumpDist);
            jumpTime=(static_cast<float>(jumpDist)-posDiff)/rateDiff;
        } else {
            int maxDist=CeilGinsuSamplePosition(std::fabs(rateDiff));
            if (static_cast<float>(maxDist)<std::fabs(static_cast<float>(nojumpDist))) {
                if (nojumpDist<0.0f) jumpDist=CeilGinsuSamplePosition(nojumpDist);
                else jumpDist=FloorGinsuSamplePosition(nojumpDist);
                jumpTime=nojumpTime;
            }
        }
        if (!jumpDist) jumpTime=1.0f;
    }

    float packetCount=static_cast<float>(static_cast<float>(mPacketSize)*jumpTime);
    int sampleCount = RoundGinsuSamplePosition(packetCount);
    const int prefixSamples=sampleCount;
    if (mSynthData) mSynthData->GetSamples(mPlaybackPos,sampleCount,samples);
    mPlaybackPos=static_cast<int>(static_cast<unsigned int>(mPlaybackPos)+static_cast<unsigned int>(sampleCount));
    mNoJumpRemaining=static_cast<int>(static_cast<unsigned int>(mNoJumpRemaining)-static_cast<unsigned int>(sampleCount));
    if (mNoJumpRemaining<0) mNoJumpRemaining=0;

    if (jumpDist) {
        short* dest=samples+prefixSamples;
        short buff[256];
        if (mSynthData) {
            mSynthData->GetSamples(mPlaybackPos,mOverlapSize,dest);
            float playbackCycle=mSynthData->SampleToCycle(mPlaybackPos);
            mPlaybackPos=mSynthData->CycleToSample(static_cast<float>(static_cast<float>(jumpDist)+playbackCycle));
            mSynthData->GetSamples(mPlaybackPos,mOverlapSize,buff);
        }
        float blend=0.0f;
        float blendstep=static_cast<float>(1.0f/mOverlapSize);
        for (int i=0; i<mOverlapSize; ++i) {
            float val=static_cast<float>(static_cast<float>(static_cast<int>(buff[i])-dest[i])*blend+dest[i]);
            int roundedValue = RoundGinsuSamplePosition(val);
            dest[i]=static_cast<short>(static_cast<unsigned short>(roundedValue));
            blend=static_cast<float>(static_cast<float>(blendstep)+blend);
        }
        sampleCount=static_cast<int>(static_cast<unsigned int>(mOverlapSize)+static_cast<unsigned int>(prefixSamples));
        mPlaybackPos=static_cast<int>(static_cast<unsigned int>(mPlaybackPos)+static_cast<unsigned int>(mOverlapSize));
        mNoJumpRemaining=static_cast<int>(static_cast<unsigned int>(mNoJumpSize)-static_cast<unsigned int>(mOverlapSize));
        int count=static_cast<int>(static_cast<unsigned int>(mPacketSize)-static_cast<unsigned int>(sampleCount));
        if (count>0) {
            if (mSynthData) mSynthData->GetSamples(mPlaybackPos,count,samples+sampleCount);
            mPlaybackPos=static_cast<int>(static_cast<unsigned int>(mPlaybackPos)+static_cast<unsigned int>(count));
            mNoJumpRemaining=static_cast<int>(static_cast<unsigned int>(mNoJumpRemaining)-static_cast<unsigned int>(count));
            sampleCount=mPacketSize;
        }
    }

    float nextPosition=static_cast<float>(static_cast<float>(mCurrentPos)+change);
    mCurrentPos = RoundGinsuSamplePosition(nextPosition);
    if (mPacketCountdown>1) --mPacketCountdown;
    SNDPACKET sp;
    sp.numframes=static_cast<unsigned int>(sampleCount);
    sp.psamples[0]=samples;
    SNDSYS_entercritical();
    SNDPKTPLAY_submit(mPacketHandle,&sp);
    SNDSYS_leavecritical();
}
#pragma inline_depth()


int GinsuSynthesis::GetMemblockSize()
{
int overhead=SNDPKTPLAY_overhead(8);
    int packetsize=CeilGinsuSamplePosition(552.0f);
    return static_cast<int>(static_cast<unsigned int>(overhead)+
                            static_cast<unsigned int>(packetsize)*4u+4u);
}


bool GinsuSynthesis::SetSynthData(GinsuSynthData& data)
{
int samprate=data.GetSampleRate();
    if (!samprate || (mSampleRate>0 && samprate!=mSampleRate)) return false;
    float sampleRate=static_cast<float>(samprate);
    float duration=static_cast<float>(static_cast<float>(samprate)*0.011f);
    // Each product is within signed32 for every possible original int rate.
    int nojumpsize=RoundGinsuSamplePosition(duration);
    int packetsize=RoundGinsuSamplePosition(duration);
    duration=static_cast<float>((sampleRate)*0.0005f);
    int overlapsize=RoundGinsuSamplePosition(duration);
    if (static_cast<int>(static_cast<unsigned int>(packetsize)+
                        static_cast<unsigned int>(overlapsize))>mMaxPacketSize) return false;
    SNDSYS_entercritical();
    mNoJumpSize=nojumpsize; mPacketSize=packetsize; mOverlapSize=overlapsize; mSynthData=&data;
    SNDSYS_leavecritical();
    return true;
}


bool GinsuSynthesis::UpdateFrequency(float targetFreq, float latency)
{
int sample=0;
    if (mSynthData) sample=mSynthData->FrequencyToSample(targetFreq);
    SNDSYS_entercritical();
    mTargetPos=sample;
    float elapsed=static_cast<float>((latency)*0.09090909361839294f);
    int frames=FloorGinsuSamplePosition(elapsed);
    mPacketCountdown=static_cast<int>(static_cast<unsigned int>(frames)+1u);
    SNDSYS_leavecritical();
    return true;
}


float GinsuSynthesis::GetCurrentPitch()
{
    if (!mSampleRate || !mSynthData) return 0.0f;
    float rate=static_cast<float>(mSampleRate);
    return rate/mSynthData->CyclePeriod(mCurrentCycle+0.5f);
}


void GinsuSynthesis::StopSynthesis()
{
    if (mSampleRate) {
        SNDSYS_entercritical();
        SNDPKTPLAY_stop(mPacketHandle);
        SNDSYS_leavecritical();
        mSampleRate=0;
    }
}


int GinsuSynthesis::StartSynthesis(float startFreq)
{
    if (mPacketHandle<0 || !mSynthData) return -1;
    StopSynthesis();
    mPlaybackPos=mSynthData->FrequencyToSample(startFreq);
    mCurrentPos=mPlaybackPos; mTargetPos=mPlaybackPos;
    mPacketCountdown=1; mNoJumpRemaining=mNoJumpSize;
    mCurrentCycle=mSynthData->SampleToCycle(mPlaybackPos);
    SNDSAMPLEFORMAT ssf;
    ssf.samplerate=static_cast<unsigned short>(mSynthData->GetSampleRate());
    ssf.channels=1; ssf.samplerep=8;
    SNDSAMPLEATTR ssa;
    SND_attrsetdef(&ssa); ssa.rendermode=4;
    SNDPLAYOPTS spo;
    SNDplaysetdef(&spo); spo.vol=0;
    SNDSYS_entercritical();
    mSndHandle=SNDPKTPLAY_start(mPacketHandle,&ssf,&ssa,&spo);
    if (mSndHandle>=0) {
        memset(mPacketData[0],0,mPacketSize*2);
        memset(mPacketData[1],0,mPacketSize*2);
        mSampleRate=mSynthData->GetSampleRate();
        SNDPACKET sp;
        sp.numframes=mPacketSize;
        sp.psamples[0]=mPacketData[0];
        SNDPKTPLAY_submit(mPacketHandle,&sp);
        sp.psamples[0]=mPacketData[1];
        SNDPKTPLAY_submit(mPacketHandle,&sp);
    }
    SNDSYS_leavecritical();
    return mSndHandle;
}
