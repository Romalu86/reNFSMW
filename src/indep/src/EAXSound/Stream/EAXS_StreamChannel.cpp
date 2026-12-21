#include "SpeechModule.hpp"
#include "../stream/EAXS_StreamChannel.h"
#include "bware.hpp"



EAXS_StreamChannel::~EAXS_StreamChannel()
{
    DestroyStream();
}


void EAXS_StreamChannel::InitParams(EAXS_StreamManager* pstrmmgr)
{
    m_pStrmMgr = pstrmmgr;
    m_SChP.StrmState = STRM_UNINIT;
    m_SChP.StrmType = STYPE_NONE;
    for (int n = 0; n < 16; ++n) {
        m_SChP.StrmOffsets[n] = -1;
        m_SChP.StrmStartTicks[n] = 0;
    }
    m_SChP.StrmRequests = 0;
    m_SChP.DataRate = 0;
    bStrCat(m_SChP.StrmFileName, "", "");
    m_SChP.StrmFile = m_SChP.StrmFileName;
    bStrCat(m_StreamFileName, "", "");
    m_pStrmFileName = m_StreamFileName;
    m_nBigFileOffset = 0;
    m_nStreamOffset = 0;
    m_bPlayPosted = false;
}


void EAXS_StreamChannel::SetupBigFileStuff(const char* filename, long offset)
{
    m_nBigFileOffset = 0;
    bStrCpy(m_StreamFileName, filename);
    m_nStreamOffset = offset;
}


void EAXS_StreamChannel::PostStreamRequest()
{
    if (m_SChP.StrmRequests >= m_SChP.NumStrmParts) m_SChP.StrmRequests = 0;
    m_SChP.StrmOffsets[m_SChP.StrmRequests] = m_nStreamOffset;
    ++m_SChP.StrmRequests;
    m_SChP.StrmState = STRM_QUEUING;
}


void EAXS_StreamChannel::UnwrapStreamRequest()
{
    while (m_SChP.StrmRequests > 0) {
        m_SChP.StrmOffsets[m_SChP.StrmRequests] = -1;
        --m_SChP.StrmRequests;
    }
}


int EAXS_StreamChannel::AddToStrmReq(const char* filename, long offset, int holdtime)
{
    SetupBigFileStuff(filename, offset);
    return AddToStream(m_pStrmFileName, m_nStreamOffset, holdtime);
}



void EAXS_StreamChannel::SetMinStarveTime(int minstarvetime)
{
    m_SChP.MinStarveTime = minstarvetime;
}


void EAXS_StreamChannel::ProcessTrackStreamerOn()
{
    m_bIsTrackStreamerOn = true;
}


void EAXS_StreamChannel::ProcessTrackStreamerOff()
{
    m_bIsTrackStreamerOn = false;
}


eSTRMTYPE EAXS_StreamChannel::GetStreamType()
{
    return m_SChP.StrmType;
}


eSTRMSTATE EAXS_StreamChannel::GetStreamState()
{
    return m_SChP.StrmState;
}


#pragma optimize("y", off)
int EAXS_StreamChannel::GetStrmStatus(SNDSTREAMSTATUS* sss)
{
    return GetStatus(sss);
}
#pragma optimize("", on)

// PC 004C45B0..004C460F; native ignores the queued-request result.
#pragma optimize("y", off)
int EAXS_StreamChannel::PlayStrmReq(const char* filename, long offset)
{
    SetupBigFileStuff(filename, offset);
    Play(filename, offset);
    return 0;
}
#pragma optimize("", on)
