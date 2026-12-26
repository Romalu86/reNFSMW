#include "FEKeyTrack.h"
#include "FEScript.h"
#include "FEngStandard.h"

void FEInterpNone(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr);

void FEInterpNone(FEScript* pScript,unsigned char TrackNum,int tTime,void* pOutData)
{
    FEKeyTrack* track=pScript->pTracks+TrackNum;
    FEInterpNone(track,tTime,static_cast<unsigned char*>(pOutData)+track->LongOffset*4);
}
void FEInterpNone(FEKeyTrack* pTrack,int time,void* pOutDataPtr)
{
    unsigned int keySize=pTrack->ParamSize+4;
    FEKeyNode* key;
    FEKeyNode* neighbor;
    if (time<=pTrack->Length)
    {
        key=pTrack->GetKeyAt(time);
        neighbor=key->GetPrev();
        if (neighbor && key->tTime>time)
            FEngMemCpy(pOutDataPtr,&neighbor->GetKeyData()->Val,keySize-4);
        else
            FEngMemCpy(pOutDataPtr,&key->Val,keySize-4);
        return;
    }
    key=pTrack->GetKeyAt(pTrack->Length-time);
    neighbor=key->GetNext();
    if (neighbor && key->tTime<time)
        FEngMemCpy(pOutDataPtr,&neighbor->GetKeyData()->Val,keySize-4);
    else
        FEngMemCpy(pOutDataPtr,&key->Val,keySize-4);
}
