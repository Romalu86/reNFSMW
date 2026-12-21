#include "FEKeyTrack.h"
#include "FEScript.h"
#include "FEObject.h"

void FEInterpNone(FEScript*,unsigned char,int,void*);
void FEInterpNone(FEKeyTrack*,int,void*);
void FEInterpLinear(FEScript*,unsigned char,int,void*);
void FEInterpLinear(FEKeyTrack*,int,void*);

void FEKeyInterp(FEScript* script,unsigned char trackNumber,int time,FEObject* output)
{
    FEKeyTrack* track=script->pTracks+trackNumber;
    switch (script->pTracks[trackNumber].InterpType)
    {
        case 0: track=script->pTracks+trackNumber; FEInterpNone(track,time,reinterpret_cast<unsigned char*>(output->pData)+track->LongOffset*4); break;
        case 1:
        case 3: FEInterpLinear(track,time,reinterpret_cast<unsigned char*>(output->pData)+track->LongOffset*4); break;
    }
}
void FEKeyInterp(FEKeyTrack* track,int time,void* output)
{
    switch (track->InterpType)
    {
        case 0: FEInterpNone(track,time,output); break;
        case 1:
        case 3: FEInterpLinear(track,time,output); break;
    }
}
void FEKeyInterpFast(FEKeyTrack* track,int time,void* output)
{
    if (track->InterpAction&0x80) return;
    switch (track->InterpType)
    {
        case 0: FEInterpNone(track,time,output); break;
        case 1:
        case 3: FEInterpLinear(track,time,output); break;
    }
    if (track->DeltaKeys.GetNumElements()==0) track->InterpAction|=0x80;
}
