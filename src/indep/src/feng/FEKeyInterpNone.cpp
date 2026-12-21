#include "FEKeyTrack.h"
#include "FEScript.h"
#include "FEngStandard.h"

void FEInterpNone(FEKeyTrack*,int,void*);

void FEInterpNone(FEScript* script,unsigned char trackNumber,int time,void* output)
{
    FEKeyTrack* track=script->pTracks+trackNumber;
    FEInterpNone(track,time,static_cast<unsigned char*>(output)+track->LongOffset*4);
}
void FEInterpNone(FEKeyTrack* track,int time,void* output)
{
    unsigned int keySize=track->ParamSize+4;
    FEKeyNode* key;
    FEKeyNode* neighbor;
    if (time<=track->Length)
    {
        key=track->GetKeyAt(time);
        neighbor=key->GetPrev();
        if (neighbor && key->tTime>time)
            FEngMemCpy(output,&neighbor->GetKeyData()->Val,keySize-4);
        else
            FEngMemCpy(output,&key->Val,keySize-4);
        return;
    }
    key=track->GetKeyAt(track->Length-time);
    neighbor=key->GetNext();
    if (neighbor && key->tTime<time)
        FEngMemCpy(output,&neighbor->GetKeyData()->Val,keySize-4);
    else
        FEngMemCpy(output,&key->Val,keySize-4);
}
