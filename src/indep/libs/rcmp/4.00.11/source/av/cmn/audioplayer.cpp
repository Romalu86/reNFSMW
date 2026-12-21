#include "../../../include/rcmp/rcmp.h"
#include "../../../include/rcmp/av/avplayer.h"
#include "../../../../../../../pc/src/Audio/SndRuntime.hpp"
#include <windows.h>

RCMP::AUDIO_PLAYER::~AUDIO_PLAYER()
{
    if(m_audiobuff)
    {
        SNDSTRM_destroy(m_sndstreamhandle);
        rcmp_sys.FreeMemFunc(m_audiobuff);
        m_audiobuff=0;
    }
}

RCMP::AUDIO_PLAYER::AUDIO_PLAYER(int streamTap,int streamRequest)
{
    if(SndRuntime::Installed()!=1)
    {
        DebugBreak();
        return;
    }
    m_sndrequesthandle=-1;
    m_audiobuff=0;
    m_sndstreamhandle=-1;
    SNDPLAYOPTS options;
    SNDplaysetdef(&options);
    const int bytes=SNDSTRM_overhead(1,30);
    m_audiobuff=static_cast<unsigned char*>(rcmp_sys.AllocMemFunc("AV::audiobuff",bytes,0,0,rcmp_sys.m_DefaultMemDir));
    m_sndstreamhandle=SNDSTRM_createtap(streamTap,&options,1,30,m_audiobuff,bytes);
    m_sndrequesthandle=SNDSTRM_queuetap(m_sndstreamhandle,-1,streamRequest);
    m_speed=1.0f;
}

void RCMP::AUDIO_PLAYER::operator delete(void* memory)
{
    rcmp_sys.FreeMemFunc(memory);
}

int RCMP::AUDIO_PLAYER::SetSpeed(unsigned int speed)
{
    if(m_sndstreamhandle==-1) return 0;
    SNDSYS_entercritical();
    const int result=SNDSTRM_pitchmult(m_sndstreamhandle,static_cast<int>(speed));
    SNDSYS_leavecritical();
    return result;
}

int RCMP::AUDIO_PLAYER::StartSound()
{
    if(m_sndrequesthandle==-1) return 0;
    SNDSYS_entercritical();
    const int result=SNDSTRM_modifyhold(m_sndrequesthandle,0);
    SNDSYS_leavecritical();
    return result;
}

int RCMP::AUDIO_PLAYER::SetVol(unsigned int level)
{
    if(m_sndstreamhandle==-1) return 0;
    SNDSYS_entercritical();
    const float volume=static_cast<float>(static_cast<double>(level)*0.007874015718698502f);
    const int result=SNDSTRM_setvol(m_sndstreamhandle,Snd::CHANNEL_ALL,volume);
    SNDSYS_leavecritical();
    return result;
}

bool RCMP::AUDIO_PLAYER::IsAudioFinished()
{
    SNDSYS_entercritical();
    SNDSTREAMSTATUS stream;
    if(SNDSTRM_status(m_sndstreamhandle,&stream)<0)
    {
        SNDSYS_leavecritical();
        return false;
    }
    SNDREQUESTSTATUS request;
    if(SNDSTRM_requeststatus(stream.currentrequest,&request)<0)
    {
        SNDSYS_leavecritical();
        return false;
    }
    SNDSYS_leavecritical();
    return request.timetoend==0;
}
