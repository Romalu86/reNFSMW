#include "SpeechModule.hpp"
#include "../AudioMemoryManager.hpp"
#include "../../misc/bFile.hpp"
#include "bware.hpp"
#include <climits>


SndStrmWrapper::SndStrmWrapper()
{
    m_handle = -1;
    m_StreamID = 0;
}


int SndStrmWrapper::Create(int maxChunks, int maxRequests, int buffersize)
{
    SNDPLAYOPTS options;
    SNDplaysetdef(&options);
    options.vol = 100;
    options.fxlevel0 = 0;
    int overhead = SNDSTRM_overhead(maxRequests, maxChunks);
    m_RealStreamBuffer = reinterpret_cast<int>(m_buffer) + overhead;
    overhead += buffersize;
    m_BufferSize = overhead;
    if (overhead <= bLargestMalloc(AudioMemoryPool))
        m_buffer = static_cast<char*>(bMalloc(overhead, (AudioMemoryPool & 15) + 0x1000));
    else {
        bMemoryPrintAllocationsByAddress(AudioMemoryPool, 0, INT_MAX);
        m_buffer = static_cast<char*>(bMalloc(overhead, 0x1000));
    }
    return CreateStream(maxChunks, maxRequests, m_buffer, buffersize, &options);
}


int SndStrmWrapper::CreateStream(int maxChunks, int maxRequests, char* pmem, int buffersize, void* pplayopts)
{
    m_buffer = pmem;
    m_handle = SNDSTRM_create(static_cast<SNDPLAYOPTS*>(pplayopts), maxRequests, maxChunks, pmem, buffersize);
    m_BufferSize = buffersize;
    if (m_handle < 0)
        gAudioMemoryManager.FreeMemory(m_buffer);
    else {
        m_vol = 0;
        SNDSYS_entercritical();
        SNDSTRM_autovol(m_handle, 0, 0);
        SNDSYS_leavecritical();
    }
    return m_handle;
}


bool SndStrmWrapper::IsPlaying()
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    SNDSYS_entercritical();
    SNDSTRM_status(m_handle, &status);
    int handle = status.currentrequest;
    if (handle < 0) {
        SNDSYS_leavecritical();
        return false;
    }
    SNDSTRM_requeststatus(handle, &request);
    SNDSYS_leavecritical();
    if (request.state != 3 || status.outstandingrequests > 0) return true;
    return false;
}


int SndStrmWrapper::IsStrmQueued()
{
    SNDSTREAMSTATUS status;
    GetStatus(&status);
    return status.outstandingrequests;
}


int SndStrmWrapper::GetCurrentTime()
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    GetStatus(&status);
    GetRequestStatus(status.currentrequest, &request);
    return request.currenttime;
}


int SndStrmWrapper::GetTimeRemaining()
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    GetStatus(&status);
    GetRequestStatus(status.currentrequest, &request);
    return request.timetoend;
}


bool SndStrmWrapper::AlmostDone()
{
    SNDSTREAMSTATUS status;
    SNDREQUESTSTATUS request;
    GetStatus(&status);
    if (status.outstandingrequests == 0) return true;
    if (status.outstandingrequests != 1) return false;
    SNDSYS_entercritical();
    SNDSTRM_requeststatus(status.currentrequest, &request);
    SNDSYS_leavecritical();
    if (request.state == 3) return true;
    if ((request.state == 0 || request.state == 1) || (!(request.timetoend < 100))) return false;
    return true;
}


int SndStrmWrapper::Play(const char* filename, long offset)
{
    if (IsPlaying()) Stop();
    return AddToStream(filename, offset, 0);
}


int SndStrmWrapper::AddToStream(const char* filename, long offset, int holdtime)
{
    return SNDSTRM_queuefile(m_handle, holdtime, const_cast<char*>(filename), offset);
}


int SndStrmWrapper::AddToStream(int holdtime, void* paddr, int length , int offset)
{
    return SNDSTRM_queuemem(m_handle, holdtime, paddr, offset << 7);
}


int SndStrmWrapper::ModifyHold(int sndrequesthandle, int holdtime)
{
    return SNDSTRM_modifyhold(sndrequesthandle, holdtime);
}


int SndStrmWrapper::SetVol(int vol, bool bramp)
{
    if (bramp==true) return RampVol(vol, 250);
    m_vol = vol;
    SNDSYS_entercritical();
    int result = SNDSTRM_setvol(m_handle, Snd::CHANNEL_ALL, static_cast<float>(m_vol) * 0.0078740157186985015869140625f);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::SetAz(int Azimuth)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_setazimuth(m_handle, Snd::CHANNEL_ALL, static_cast<float>(Azimuth) * 0.00549324788153171539306640625f);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::RampVol(int vol, int time)
{
    if (vol < 0) vol = 0;
    if (vol > 100) vol = 100;
    if (time < 0) return -5;
    m_vol = vol;
    SNDSYS_entercritical();
    int result = SNDSTRM_autovol(m_handle, time, m_vol * 127 / 100);
    SNDSYS_leavecritical();
    return result < 0 ? -3 : 0;
}


int SndStrmWrapper::GetVol()
{
    return m_vol;
}


int SndStrmWrapper::SetFXLevel(int bus, int level)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_fxlevel(m_handle, bus, level);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::SetDryLevel(int level)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_drylevel(m_handle, level);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::SetPitchMult(int pitchmult)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_pitchmult(m_handle, pitchmult);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::SetTimeMult(int timemult)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_timemult(m_handle, timemult);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::SetLowPass(int lowpass)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_lowpass(m_handle, lowpass);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::GetStatus(SNDSTREAMSTATUS* sss)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_status(m_handle, sss);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::GetRequestStatus(int sndrequesthandle, SNDREQUESTSTATUS* psrs)
{
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(sndrequesthandle, psrs);
    SNDSYS_leavecritical();
    return result;
}


int SndStrmWrapper::GetTimeBuffered()
{
    SNDSTREAMSTATUS status;
    if (GetStatus(&status) >= 0) return status.timebuffered;
    return 0;
}


void SndStrmWrapper::Pause()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(m_handle, 0);
    SNDSYS_leavecritical();
}


void SndStrmWrapper::Resume()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(m_handle, 4096);
    SNDSYS_leavecritical();
}


SndStrmWrapper::~SndStrmWrapper()
{
    if (m_handle >= 0) {
        DestroyStream();
        if (m_buffer) bFree(m_buffer);
    }
}


void SndStrmWrapper::DestroyStream()
{
    if (m_handle >= 0) {
        Stop();
        unsigned int time = bGetTicker() + 20;
        while (time > bGetTicker()) bSyncTaskRun();
        SNDSTRM_destroy(m_handle);
    }
}


SndStrmWrapper::SndStrmWrapper(int maxChunks, int maxRequests, int buffersize)
{
    Create(maxChunks, maxRequests, buffersize);
}


int SndStrmWrapper::PurgeStream()
{
    return SNDSTRM_purge(m_handle) < 0 ? -3 : 0;
}


int SndStrmWrapper::Stop()
{
    return SNDSTRM_purge(m_handle) < 0 ? -3 : 0;
}

// PC 004B2110..004B2124; preserve the real SND stream dependency.
void SndStrmWrapper::SetStreamGreedyLevel(int nbytes)
{
    SNDSTRM_setgreedylevel(m_handle, nbytes);
}
