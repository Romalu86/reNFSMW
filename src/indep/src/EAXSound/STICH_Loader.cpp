#include "../Identifiers/Sound.hpp"
#include "../../bware/inc/bChunk.hpp"
#include "STICH_Playback.h"
#include "EAXSound.hpp"

extern int IsSoundEnabled;
int GlobalStichSizes = 0;

#pragma optimize("y", off)
int LoaderSoundStichs(bChunk* chunk)
{
    if (chunk->GetID() != AUDIO_CHUNK_STITCH_CONTAINER) return 0;
    bChunk* end = chunk->GetLastChunk();
    for (bChunk* item=chunk->GetFirstChunk(); item<end; item=item->GetNext()) {
        if (item->GetID() != AUDIO_CHUNK_STITCH_ENTRY) break;
        SND_Stich* data = reinterpret_cast<SND_Stich*>(item->GetData());
        if (g_pEAXSound && g_pEAXSound->GetStichPlayer())
            g_pEAXSound->GetStichPlayer()->AddStich(static_cast<STICH_TYPE>(data->eStichType), *data);
        item = item->GetNext();
        data->pSampleRefList = reinterpret_cast<SND_SampleRef*>(item->GetData());
        for (int i=0; i<data->Num_SampleRefs; ++i) GlobalStichSizes += 16;
    }
    return 1;
}
#pragma optimize("", on)

int UnloaderSoundStichs(bChunk* chunk)
{
    if (chunk->GetID() == AUDIO_CHUNK_STITCH_CONTAINER) {
        if (IsSoundEnabled) g_pEAXSound->GetStichPlayer()->DestroyAllStichs();
        return 1;
    }
    return 0;
}
