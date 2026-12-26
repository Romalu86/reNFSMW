#include "../Identifiers/MenuFlags.hpp"
#include "FEKeyTrack.h"
#include "FEScript.h"
#include "../../bware/inc/bMath.hpp"
#include <cmath>

void FELerpInteger(int n1,int n2,float t,int* pOffset,int* pDest);
void FELerpFloat(float n1,float n2,float t,float* pOffset,float* pDest);
void FELerpVector2(FEVector2& first,FEVector2& second,float t,FEVector2* pOffset,FEVector2* pDest);
void FELerpVector3(FEVector3& first,FEVector3& second,float t,FEVector3* pOffset,FEVector3* pDest);
void FELerpQuaternion(FEQuaternion& q1,FEQuaternion& q2,float t,FEQuaternion* pOffset,FEQuaternion* pDest);
void FELerpColor(FEColor& c1,FEColor& c2,float t,FEColor* pOffset,FEColor* pDest);

void FELerpQuaternion(FEQuaternion& first, FEQuaternion& second, float fraction,
    FEQuaternion* pOffset, FEQuaternion* pDest)
{
    FEQuaternion adjusted = second;
    long double dotWide = ((static_cast<long double>(adjusted.x) * first.x +
        static_cast<long double>(adjusted.z) * first.z) +
        static_cast<long double>(adjusted.w) * first.w) +
        static_cast<long double>(adjusted.y) * first.y;
    float dot = static_cast<float>(dotWide);
    if (dotWide < 0.0L)
    {
        dotWide = -dotWide;
        dot = static_cast<float>(dotWide);
        adjusted.x = -adjusted.x;
        adjusted.y = -adjusted.y;
        adjusted.z = -adjusted.z;
        adjusted.w = -adjusted.w;
    }
    FEQuaternion interpolated;
    if (dotWide < 0.999000012874603271484375L)
    {
        unsigned short angle = static_cast<unsigned short>(FE_ANGLE_QUARTER_TURN - bASin(dot));
        float theta = static_cast<float>(static_cast<int>(angle) * 0.0000958738019107840955257415771484375f);
        float sine = bSin(theta);
        float secondWeight = bSin(fraction * theta);
        float firstWeight = bSin(static_cast<float>((1.0L - fraction) * theta));
        FEQuaternion scaledSecond;
        scaledSecond.x = secondWeight * adjusted.x;
        scaledSecond.y = secondWeight * adjusted.y;
        scaledSecond.z = secondWeight * adjusted.z;
        scaledSecond.w = secondWeight * adjusted.w;
        FEQuaternion scaledFirst;
        scaledFirst.x = firstWeight * first.x;
        scaledFirst.y = firstWeight * first.y;
        scaledFirst.z = firstWeight * first.z;
        scaledFirst.w = firstWeight * first.w;
        interpolated.x = scaledSecond.x + scaledFirst.x;
        interpolated.y = scaledSecond.y + scaledFirst.y;
        interpolated.z = scaledSecond.z + scaledFirst.z;
        interpolated.w = scaledSecond.w + scaledFirst.w;
        long double inverse = 1.0L / sine;
        interpolated.x = static_cast<float>(interpolated.x * inverse);
        interpolated.y = static_cast<float>(interpolated.y * inverse);
        interpolated.z = static_cast<float>(interpolated.z * inverse);
        interpolated.w = static_cast<float>(interpolated.w * inverse);
    }
    else
    {
        FEQuaternion difference;
        difference.x = second.x - first.x;
        difference.y = second.y - first.y;
        difference.z = second.z - first.z;
        difference.w = second.w - first.w;
        difference.x = difference.x * fraction;
        difference.y = difference.y * fraction;
        difference.z = difference.z * fraction;
        difference.w = difference.w * fraction;
        interpolated.x = difference.x + first.x;
        interpolated.y = difference.y + first.y;
        interpolated.z = difference.z + first.z;
        interpolated.w = difference.w + first.w;
        long double sum = ((static_cast<long double>(interpolated.x) * interpolated.x +
            static_cast<long double>(interpolated.y) * interpolated.y) +
            static_cast<long double>(interpolated.z) * interpolated.z) +
            static_cast<long double>(interpolated.w) * interpolated.w;
        long double inverse = 1.0L / std::sqrt(sum);
        if (inverse > 0.00000999999974737875163555145263671875L)
        {
            interpolated.x = static_cast<float>(inverse * interpolated.x);
            interpolated.y = static_cast<float>(inverse * interpolated.y);
            interpolated.z = static_cast<float>(inverse * interpolated.z);
            interpolated.w = static_cast<float>(inverse * interpolated.w);
        }
        else
        {
            interpolated.x = interpolated.y = interpolated.z = 0.0f;
            interpolated.w = 1.0f;
        }
    }
    *pDest = interpolated * *pOffset;
}

void FEInterpLinear(FEKeyTrack* pTrack,int time,void* pOutDataPtr)
{
    float t=0.0f;
    FEKeyNode* key=0;
    FEKeyNode* previous=0;
    FEGenericVal& base=pTrack->GetBaseKey()->GetKeyData()->Val;
    if (pTrack->DeltaKeys.GetNumElements()!=0)
    {
        switch (pTrack->InterpAction&FE_TRACK_INTERPOLATION_ACTION_MASK)
        {
            case 0:
                key=pTrack->GetDeltaKeyAt(time);
                if (key)
                {
                    previous=key->GetPrev();
                    if (previous && time<key->tTime)
                    {
                        float interval=static_cast<float>(key->tTime-previous->tTime);
                        if (interval>0.00001f) t=static_cast<float>(time-previous->tTime)/interval;
                    }
                    else t=1.0f;
                }
                break;
            case 1:
                key=pTrack->GetDeltaKeyAt(time);
                if (key)
                {
                    if (key->tTime<time)
                    {
                        previous=key;
                        key=pTrack->GetFirstDeltaKey();
                        float interval=static_cast<float>((pTrack->Length+key->tTime)-previous->tTime);
                        if (interval>0.00001f) t=static_cast<float>(time-previous->tTime)/interval;
                    }
                    else if (key->tTime==time) previous=key;
                    else
                    {
                        previous=key->GetPrev();
                        if (!previous)
                        {
                            previous=pTrack->GetKeyAt(pTrack->Length);
                            int remainder=pTrack->Length-previous->tTime;
                            float interval=static_cast<float>(remainder+key->tTime);
                            if (interval>0.00001f) t=static_cast<float>(remainder+time)/interval;
                        }
                        else
                        {
                            float interval=static_cast<float>(key->tTime-previous->tTime);
                            if (interval>0.00001f) t=static_cast<float>(time-previous->tTime)/interval;
                        }
                    }
                }
                break;
            case 2:
                if (time>pTrack->Length) time=pTrack->Length*2-time;
                key=pTrack->GetDeltaKeyAt(time);
                break;
        }
    }
    if (!key)
    {
        unsigned int* destination=static_cast<unsigned int*>(pOutDataPtr);
        switch (pTrack->ParamType)
        {
            case 1:
            case 2:
                destination[0]=base.Data[0];
                break;
            case 3:
            {
                unsigned int x=base.Data[0],y=base.Data[1];
                destination[0]=x;destination[1]=y;
                break;
            }
            case 4:
            {
                unsigned int x=base.Data[0],y=base.Data[1],z=base.Data[2];
                destination[0]=x;destination[1]=y;destination[2]=z;
                break;
            }
            case 5:
            case 6:
            {
                unsigned int x=base.Data[0],y=base.Data[1],z=base.Data[2],w=base.Data[3];
                destination[0]=x;destination[3]=w;destination[1]=y;destination[2]=z;
                break;
            }
        }
        return;
    }
    if (t==0.0f || t==1.0f)
    {
        FEGenericVal& value=(t==0.0f ? previous : key)->GetKeyData()->Val;
        switch (pTrack->ParamType)
        {
            case 1:
                *static_cast<unsigned int*>(pOutDataPtr)=base.Data[0]+value.Data[0];
                break;
            case 2:
                *static_cast<float*>(pOutDataPtr)=*reinterpret_cast<float*>(base.Data)+*reinterpret_cast<float*>(value.Data);
                break;
            case 3:
            {
                FEVector2& a=*reinterpret_cast<FEVector2*>(base.Data);
                FEVector2& b=*reinterpret_cast<FEVector2*>(value.Data);
                FEVector2* destination=static_cast<FEVector2*>(pOutDataPtr);
                destination->x=a.x+b.x;destination->y=b.y+a.y;
                break;
            }
            case 4:
            {
                FEVector3& a=*reinterpret_cast<FEVector3*>(base.Data);
                FEVector3& b=*reinterpret_cast<FEVector3*>(value.Data);
                FEVector3* destination=static_cast<FEVector3*>(pOutDataPtr);
                destination->x=a.x+b.x;destination->y=b.y+a.y;destination->z=b.z+a.z;
                break;
            }
            case 5:
                *static_cast<FEQuaternion*>(pOutDataPtr)=*reinterpret_cast<FEQuaternion*>(value.Data)* *reinterpret_cast<FEQuaternion*>(base.Data);
                break;
            case 6:
            {
                unsigned int* destination=static_cast<unsigned int*>(pOutDataPtr);
                destination[2]=value.Data[2]+base.Data[2];
                destination[1]=value.Data[1]+base.Data[1];
                destination[0]=base.Data[0]+value.Data[0];
                destination[3]=value.Data[3]+base.Data[3];
                break;
            }
        }
        return;
    }
    FEGenericVal& first=previous->GetKeyData()->Val;
    FEGenericVal& second=key->GetKeyData()->Val;
    switch (pTrack->ParamType)
    {
        case 1:
            FELerpInteger(*reinterpret_cast<int*>(first.Data),*reinterpret_cast<int*>(second.Data),t,
                          reinterpret_cast<int*>(base.Data),static_cast<int*>(pOutDataPtr));
            break;
        case 2:
        {
            float a=*reinterpret_cast<float*>(first.Data);
            *static_cast<float*>(pOutDataPtr)=((*reinterpret_cast<float*>(second.Data)-a)*t+a)+*reinterpret_cast<float*>(base.Data);
            break;
        }
        case 3:
            FELerpVector2(*reinterpret_cast<FEVector2*>(first.Data),*reinterpret_cast<FEVector2*>(second.Data),t,
                          reinterpret_cast<FEVector2*>(base.Data),static_cast<FEVector2*>(pOutDataPtr));
            break;
        case 4:
            FELerpVector3(*reinterpret_cast<FEVector3*>(first.Data),*reinterpret_cast<FEVector3*>(second.Data),t,
                          reinterpret_cast<FEVector3*>(base.Data),static_cast<FEVector3*>(pOutDataPtr));
            break;
        case 5:
            FELerpQuaternion(*reinterpret_cast<FEQuaternion*>(first.Data),*reinterpret_cast<FEQuaternion*>(second.Data),t,
                             reinterpret_cast<FEQuaternion*>(base.Data),static_cast<FEQuaternion*>(pOutDataPtr));
            break;
        case 6:
            FELerpColor(*reinterpret_cast<FEColor*>(first.Data),*reinterpret_cast<FEColor*>(second.Data),t,
                        reinterpret_cast<FEColor*>(base.Data),static_cast<FEColor*>(pOutDataPtr));
            break;
    }
}

void FEInterpLinear(FEScript* pScript,unsigned char TrackNum,int tTime,void* pOutData)
{
    FEKeyTrack* track=pScript->pTracks+TrackNum;
    FEInterpLinear(track,tTime,static_cast<unsigned char*>(pOutData)+track->LongOffset*4);
}
void FELerpInteger(int first,int second,float t,int* pOffset,int* destination)
{
    int difference=static_cast<int>(static_cast<unsigned int>(second)-static_cast<unsigned int>(first));
    unsigned int delta=static_cast<unsigned int>(static_cast<long long>(difference*t+0.5f));
    *destination=static_cast<int>((delta+static_cast<unsigned int>(*pOffset))+static_cast<unsigned int>(first));
}
void FELerpFloat(float first,float second,float t,float* pOffset,float* destination)
{
    *destination=((second-first)*t+*pOffset)+first;
}
void FELerpVector2(FEVector2& first,FEVector2& second,float t,FEVector2* pOffset,FEVector2* destination)
{
    destination->x=((second.x-first.x)*t+first.x)+pOffset->x;
    destination->y=((second.y-first.y)*t+pOffset->y)+first.y;
}
void FELerpVector3(FEVector3& first,FEVector3& second,float t,FEVector3* pOffset,FEVector3* destination)
{
    destination->x=((second.x-first.x)*t+first.x)+pOffset->x;
    destination->y=((second.y-first.y)*t+pOffset->y)+first.y;
    destination->z=((second.z-first.z)*t+pOffset->z)+first.z;
}
void FELerpColor(FEColor& first,FEColor& second,float t,FEColor* pOffset,FEColor* destination)
{
    int difference=static_cast<int>(static_cast<unsigned int>(second.b)-static_cast<unsigned int>(first.b));
    unsigned int delta=static_cast<unsigned int>(static_cast<long long>(difference*t+0.5f));
    destination->b=static_cast<int>((delta+static_cast<unsigned int>(pOffset->b))+static_cast<unsigned int>(first.b));
    difference=static_cast<int>(static_cast<unsigned int>(second.g)-static_cast<unsigned int>(first.g));
    delta=static_cast<unsigned int>(static_cast<long long>(difference*t+0.5f));
    destination->g=static_cast<int>((delta+static_cast<unsigned int>(pOffset->g))+static_cast<unsigned int>(first.g));
    difference=static_cast<int>(static_cast<unsigned int>(second.r)-static_cast<unsigned int>(first.r));
    delta=static_cast<unsigned int>(static_cast<long long>(difference*t+0.5f));
    destination->r=static_cast<int>((delta+static_cast<unsigned int>(pOffset->r))+static_cast<unsigned int>(first.r));
    difference=static_cast<int>(static_cast<unsigned int>(second.a)-static_cast<unsigned int>(first.a));
    delta=static_cast<unsigned int>(static_cast<long long>(difference*t+0.5f));
    destination->a=static_cast<int>((delta+static_cast<unsigned int>(pOffset->a))+static_cast<unsigned int>(first.a));
}
