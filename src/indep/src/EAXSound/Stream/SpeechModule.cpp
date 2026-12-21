#include "SpeechModule.hpp"



int Speech::Module::GetDatID()
{
    return m_datID;
}


int Speech::Module::GetProjID()
{
    return m_projID;
}


unsigned int Speech::Module::GetBankOffset(int bnum)
{
    for (int n = 0; n < m_numBanks; ++n)
        if (m_speechBanks[n].bank == bnum) return static_cast<unsigned int>(m_speechBanks[n].offset);
    return static_cast<unsigned int>(-1);
}


void Speech::Module::AttachSFXOBJ(SFX_Base* psfx, eSFXOBJ_MAIN_TYPES sfxtype)
{
    m_enable = true;
    if (psfx) {
        if (psfx->GetGroupID()) return;
        if (sfxtype == SFXOBJ_SPEECH) m_pSFXOBJ_Speech = psfx;
        if (sfxtype == SFXOBJ_NISPROJ_STRMS) m_pSFXOBJ_NISStream = psfx;
        if (sfxtype == SFXOBJ_MOMENT_STRMS) m_pSFXOBJ_Moment = psfx;
    } else {
        switch (sfxtype) {
        case SFXOBJ_SPEECH: m_pSFXOBJ_Speech = 0; break;
        case SFXOBJ_NISPROJ_STRMS: m_pSFXOBJ_NISStream = 0; break;
        case SFXOBJ_MOMENT_STRMS: m_pSFXOBJ_Moment = 0; break;
        default: break;
        }
    }
}


bool Speech::Module::DonePlaying()
{
    return m_strm->AlmostDone();
}


void Speech::Module::PurgeSpeech()
{
    m_strm->PurgeStream();
}


bool Speech::Module::PlayStream(int stream_id )
{
    return true;
}


void Speech::Module::Pause()
{
    m_strm->Pause();
}


void Speech::Module::UnPause()
{
    m_strm->Resume();
}


void Speech::Module::ReleaseResource()
{
    m_strm->PurgeStream();
}
