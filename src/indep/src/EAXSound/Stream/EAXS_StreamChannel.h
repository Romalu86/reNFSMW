#pragma once
#include "../Stream/SpeechModule.hpp"

// Original header definition owner independently present in NFS.ELF N_SOL.
// Historical original declarations remain in their current consuming header.

// PC 004C4520; R24 independent native audit in evidence.
inline int EAXS_StreamChannel::InitChannel(int maxChunks , int maxRequests , char* pmem , int buffersize , eSTRMTYPE strmtype )
{
    return 0;
}

// PC 004C4530; R24 independent native audit in evidence.
inline void EAXS_StreamChannel::SetQueueReqInitiated(bool binit )
{

}
