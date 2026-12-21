#pragma once
#include "../../indep/src/eaxsound/SndBase.hpp"
#include "../../indep/src/eaxsound/EAXSound.hpp"
#include "../../indep/src/frontend/database/FEDatabase.hpp"

inline int SndBase::GetDMixLevelOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    return (output>>((index&1)<<4))&0x7fff;
}

inline int SndBase::GetDMixPitchOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    return NFSMixShape::GetIntPitchMultFromCents((output>>((index&1)<<4))&0xffff);
}

inline int SndBase::GetDMixAzimuthOutput(int index)
{
    if (!m_pInputBlock) return 0;
    int output=m_pInputBlock[index>>1];
    if (g_pEAXSound->GetCurAudioSettings()->AudioMode)
        return (output>>((index&1)<<4))&0xffff;
    return 0;
}
