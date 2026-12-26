#pragma once
#include "../../indep/src/Identifiers/SoundFlags.hpp"
#include "../../indep/src/eaxsound/SndBase.hpp"
#include "../../indep/src/eaxsound/EAXSound.hpp"
#include "../../indep/src/frontend/database/FEDatabase.hpp"

inline int SndBase::GetDMixLevelOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    return (output>>((index&1)<<4))&MIXER_LEVEL_MASK;
}

inline int SndBase::GetDMixPitchOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    return NFSMixShape::GetIntPitchMultFromCents((output>>((index&1)<<4))&MIXER_PITCH_CENTS_MASK);
}

inline int SndBase::GetDMixAzimuthOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    if (g_pEAXSound->GetCurAudioSettings()->AudioMode)
        return (output>>((index&1)<<4))&MIXER_AZIMUTH_MASK;
    return 0;
}
