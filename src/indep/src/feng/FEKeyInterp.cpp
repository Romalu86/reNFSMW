#include "../Identifiers/MenuFlags.hpp"
#include "FEKeyTrack.h"
#include "FEScript.h"
#include "FEObject.h"

void FEInterpNone(FEScript* pScript,unsigned char TrackNum,int tTime,void* pOutData);
void FEInterpNone(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr);
void FEInterpLinear(FEScript* pScript,unsigned char TrackNum,int tTime,void* pOutData);
void FEInterpLinear(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr);

void FEKeyInterp(FEScript* pScript,unsigned char TrackNum,int tTime,FEObject* pOutObj)
{
    FEKeyTrack* track=pScript->pTracks+TrackNum;
    switch (pScript->pTracks[TrackNum].InterpType)
    {
        case 0: track=pScript->pTracks+TrackNum; FEInterpNone(track,tTime,reinterpret_cast<unsigned char*>(pOutObj->pData)+track->LongOffset*4); break;
        case 1:
        case 3: FEInterpLinear(track,tTime,reinterpret_cast<unsigned char*>(pOutObj->pData)+track->LongOffset*4); break;
    }
}
void FEKeyInterp(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr)
{
    switch (pTrack->InterpType)
    {
        case 0: FEInterpNone(pTrack,tTime,pOutDataPtr); break;
        case 1:
        case 3: FEInterpLinear(pTrack,tTime,pOutDataPtr); break;
    }
}
void FEKeyInterpFast(FEKeyTrack* pTrack,int tTime,void* pOutDataPtr)
{
    if (pTrack->InterpAction&FE_TRACK_INTERPOLATION_DONE) return;
    switch (pTrack->InterpType)
    {
        case 0: FEInterpNone(pTrack,tTime,pOutDataPtr); break;
        case 1:
        case 3: FEInterpLinear(pTrack,tTime,pOutDataPtr); break;
    }
    if (pTrack->DeltaKeys.GetNumElements()==0) pTrack->InterpAction|=FE_TRACK_INTERPOLATION_DONE;
}
