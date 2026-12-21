#include "../EAXSound/SndCamera.hpp"
#include "EAXSndUtil.h"
#include "EAXCarState.hpp"
#include "States/Managers/STATEMGR_Base.hpp"
#include "../../bware/inc/bMath.hpp"
#include <cmath>


cPathLine::cPathLine()
{
    ClearStages();
    bComplete=true;
}


void cPathLine::Initialize(float start, float finish, int length)
{
    ClearStages();
    AddStage(start,finish,length,LINEAR);
    CurValue=start;
}


void cPathLine::ClearStages()
{
    CurValue=0.0f;
    ElapsedTime=0.0f;
    cur_stage=0;
    num_stages=0;
    for (int n=0; n<6; ++n)
    {
        Start[n]=0.0f;
        Finish[n]=0.0f;
        Length[n]=0.0f;
        IsLinked[n]=false;
        CurveTypes[n]=LINEAR;
    }
    bComplete=false;
}


int cPathLine::AddStage(float start, float finish, int length, eCURVETYPE curve)
{
    if (num_stages==5) return -1;
    Length[num_stages]=static_cast<float>(length)*0.001f;
    if (Length[num_stages]<=0.0f) Length[num_stages]=0.01f;
    Finish[num_stages]=finish;
    Start[num_stages]=start;
    CurveTypes[num_stages]=curve;
    IsLinked[num_stages]=false;
    bComplete=false;
    if (!num_stages) CurValue=Start[0];
    return ++num_stages;
}


int cPathLine::AddLinkedStage(float finish, int length, eCURVETYPE curve)
{
    if (!num_stages) return -1;
    AddStage(0.0f,finish,length,curve);
    IsLinked[num_stages-1]=true;
    return num_stages;
}


void cPathLine::Reset()
{
    cur_stage=0;
    ElapsedTime=0.0f;
    bComplete=false;
    CurValue=Start[0];
}


void cPathLine::Update(float delta_time, float finish)
{
    Finish[cur_stage]=finish;
    Update(delta_time);
    if (bComplete) CurValue=finish;
}


void cPathLine::Update(float delta_time)
{
    if (bComplete || !num_stages) return;
    ElapsedTime+=delta_time;
    if (ElapsedTime>Length[cur_stage])
    {
        CurValue=Finish[cur_stage];
        if (cur_stage<num_stages-1)
        {
            ElapsedTime-=Length[cur_stage];
            ++cur_stage;
            if (IsLinked[cur_stage]) Start[cur_stage]=Finish[cur_stage-1];
        }
        else bComplete=true;
        return;
    }
    switch (CurveTypes[cur_stage])
    {
    case PARABOLIC:
    {
        const volatile float t=Length[cur_stage];
        float ratio=ElapsedTime/t;
        CurValue=((Finish[cur_stage]-Start[cur_stage])*ratio)*ratio+Start[cur_stage];
        break;
    }
    case INV_PARABOLIC:
    {
        float t;
        static_cast<volatile float&>(t)=Length[cur_stage];
        float ratio=ElapsedTime*(1.0f/t)-1.0f;
        CurValue=(1.0f-ratio*ratio)*(Finish[cur_stage]-Start[cur_stage])+Start[cur_stage];
        break;
    }
    case EQ_PWR_SQ:
    {
        float difference=Finish[cur_stage]-Start[cur_stage];
        int ratio=static_cast<int>((ElapsedTime/Length[cur_stage])*32767.0f);
        if (ratio<=0) ratio=0;
        else if (ratio>32767) ratio=32767;
        float result=static_cast<float>(NFSMixShape::GetCurveOutput(SHAPE_UP_EQPWR_SQ,ratio,false))*0.000030518509447574615478515625f;
        CurValue=result*difference+Start[cur_stage];
        break;
    }
    default:
        CurValue=(ElapsedTime/Length[cur_stage])*(Finish[cur_stage]-Start[cur_stage])+Start[cur_stage];
        break;
    }
}



void cInterpLine::Initialize(float start, float finish, int length, eCURVETYPE curve)
{
    Length=static_cast<float>(length)*0.001f;
    if (Length<=0.0f) Length=0.01f;
    Finish=finish;
    Start=start;
    CurveTypes=curve;
    bComplete=false;
    CurValue=start;
    ElapsedTime=0.0f;
}


void cInterpLine::Reset()
{
    ElapsedTime=0.0f;
    bComplete=false;
    CurValue=Start;
}


void cInterpLine::Update(float delta_time, float finish)
{
    Finish=finish;
    Update(delta_time);
    if (bComplete) CurValue=finish;
}


void cInterpLine::Update(float delta_time)
{
    if (bComplete) return;
    ElapsedTime+=delta_time;
    if (ElapsedTime>Length)
    {
        CurValue=Finish;
        bComplete=true;
        return;
    }
    switch (CurveTypes)
    {
    case PARABOLIC:
    {
        const volatile float t=Length;
        float ratio=ElapsedTime/t;
        CurValue=((Finish-Start)*ratio)*ratio+Start;
        break;
    }
    case INV_PARABOLIC:
    {
        float t;
        static_cast<volatile float&>(t)=Length;
        float ratio=ElapsedTime*(1.0f/t)-1.0f;
        CurValue=(1.0f-ratio*ratio)*(Finish-Start)+Start;
        break;
    }
    case EQ_PWR_SQ:
    {
        float difference=Finish-Start;
        int ratio=static_cast<int>((ElapsedTime/Length)*32767.0f);
        if (ratio<=0) ratio=0;
        else if (ratio>32767) ratio=32767;
        float result=static_cast<float>(NFSMixShape::GetCurveOutput(SHAPE_UP_EQPWR_SQ,ratio,false))*0.000030518509447574615478515625f;
        CurValue=result*difference+Start;
        break;
    }
    default:
        CurValue=(ElapsedTime/Length)*(Finish-Start)+Start;
        break;
    }
}


Oscillator::Oscillator()
{
    Rolloff=0.0f;
    RotSpeed=0.0f;
    Seperation=0;
}


Oscillator::Oscillator(float, float rolloff)
{
    RotSpeed=rolloff;
}


void Oscillator::Update(float t)
{
    for (int i=0; i<3; ++i)
        Circle[i].Theta += t * RotSpeed;
}


PanEffect::PanEffect()
{
    IsInitialized=false;
    tCurOscillation=0.0f;
}


void PanEffect::Initialize(sCreatePanEffect parameters)
{
    IsInitialized=true;
    MaxSeperation=parameters.MaxSeperation;
    MinSeperation=parameters.MinSeperation;
    Vel_VolBegin=parameters.Vel_VolBegin;
    Vel_VolEnd=parameters.Vel_VolEnd;
    Vel_SepBegin=parameters.Vel_SepBegin;
    Vel_SepEnd=parameters.Vel_SepEnd;
    tOscillation=parameters.tOscillation;
    MaxPitch=parameters.MaxPitch;
    MinPitch=parameters.MinPitch;
    SndObject[0].IsPanRight=false;
    SndObject[1].IsPanRight=true;
    SndObject[1].FADE_TYPE=FADE_DOWN;
    SndObject[2].IsPanRight=true;
    SndObject[2].FADE_TYPE=FADE_UP;
}


void PanEffect::ReInit(sCreatePanEffect parameters)
{
    MaxSeperation=parameters.MaxSeperation;
    MinSeperation=parameters.MinSeperation;
    Vel_VolBegin=parameters.Vel_VolBegin;
    Vel_VolEnd=parameters.Vel_VolEnd;
    Vel_SepBegin=parameters.Vel_SepBegin;
    Vel_SepEnd=parameters.Vel_SepEnd;
    tOscillation=parameters.tOscillation;
    MaxPitch=parameters.MaxPitch;
    MinPitch=parameters.MinPitch;
}


void PanEffect::FlipSamples()
{
    PanSoundObj* none=0;
    PanSoundObj* up=0;
    PanSoundObj* down=0;
    for (int n=0; n<3; ++n)
    {
        switch (SndObject[n].FADE_TYPE)
        {
        case FADE_NONE: none=&SndObject[n]; break;
        case FADE_UP: up=&SndObject[n]; break;
        case FADE_DOWN: down=&SndObject[n]; break;
        }
    }
    none->FADE_TYPE=FADE_DOWN;
    up->FADE_TYPE=FADE_NONE;
    down->FADE_TYPE=FADE_UP;
    down->IsPanRight=!down->IsPanRight;
}


Slope::Slope()
{
    Min=0.0f;
    Max=0.0f;
    Start=0.0f;
    Finish=0.0f;
    LastInput=0.0f;
}


Slope::Slope(float minimum, float maximum, float start, float finish)
{
    Initialize(minimum,maximum,start,finish);
}


void Slope::Initialize(float minimum, float maximum, float start, float finish)
{
    Min=minimum;
    Max=maximum;
    Start=start;
    Finish=finish;
    // PC 00896ABC: 0x358637BD, the original 1e-6 threshold.
    if (std::fabs(finish-start)<0.000001f) Finish=finish+0.000001f;
    LastInput=0.0f;
    LastOutput=minimum;
}


float Slope::GetValue()
{
    if (bNeedsRegenerate) Regenerate();
    return LastOutput;
}


float Slope::GetValue(float input)
{
    LastInput=input;
    Regenerate();
    return LastOutput;
}


float Slope::GetInputScale(float)
{
    float scale=(LastInput-Start)/(Finish-Start);
    return bMath::Clamp(scale,0.0f,1.0f);
}


void Slope::Update(float input)
{
    LastInput=input;
    Regenerate();
}


void Slope::Regenerate()
{
    const float f = (LastInput - Start) / (Finish - Start);
    float Scale = (f > 0.0f) ? f : 0.0f;
    Scale = 1.0f < Scale ? 1.0f : Scale;
    bNeedsRegenerate = false;
    LastOutput = (Max-Min)*Scale+Min;
}


int CrossFadeVol(int volume, int fade)
{
    if (fade<=0) fade=0;
    else if (fade>1024) fade=1024;
    return (g_nArrayCosTable[fade/2]*volume)>>15;
}


EAX_CarState* GetClosestPlayerCar(const bVector3* vPosition)
{
    int CarID;
    return GetClosestPlayerCar(vPosition,false,CarID);
}

// PC 004B08D0; R24 independent native audit in evidence.
#pragma optimize("s", on)
EAXCar* GetPlayerCarInRadius(bVector3& objectpos, float distance)
{
    for (int n=0; n<SndCamera::NumPlayers; ++n) {
        bVector3 m_pPlayerPosition=*SndCamera::GetWorldCarPos3(n);
        volatile bVector3 vPlayerDirection;
        vPlayerDirection.x=m_pPlayerPosition.x-objectpos.x;
        const long double nativeDirectionY=(m_pPlayerPosition.y)-objectpos.y;
        const long double nativeDirectionZ=(m_pPlayerPosition.z)-objectpos.z;
        if (std::sqrt((nativeDirectionZ*nativeDirectionZ+nativeDirectionY*nativeDirectionY)
                      +(vPlayerDirection.x)*vPlayerDirection.x)<distance)
            return SndCamera::GetPlayerCar(n);
    }
    return 0;
}
#pragma optimize("", on)

// R25 complete PC reconstruction; see lane/evidence audit.
EAX_CarState* GetClosestPlayerCar(const bVector3* vPosition, bool CameraRelative, int& CarID)
{
    float Dist[2] = {-1.0f, -1.0f};
    if (SndCamera::NumPlayers == 0) return 0;
    if (SndCamera::NumPlayers > 0) {
        for (int n = 0; n < SndCamera::NumPlayers; ++n) {
            Dist[n] = PcDistanceVector3(CameraRelative ? SndCamera::GetCamPos3(n)
                                                       : SndCamera::GetWorldCarPos3(n), vPosition);
        }
        if (!(Dist[0] < Dist[1]) && !(Dist[1] < 0.0f) && Dist[1] < Dist[0]) {
            CarID = 1;
            return SndCamera::GetPlayerCar(1)->GetPhysCar();
        }
    }
    CarID = 0;
    return SndCamera::GetPlayerCar(0)->GetPhysCar();
}

// R25 complete PC reconstruction; see lane/evidence audit.
EAX_CarState* GetClosestCopCarToCamera()
{
    CSTATEMGR_Base* cops = EAXSound::m_pStateMgr[eMM_COPCAR];
    EAX_CarState* closest = 0;
    for (int n = 0; n < cops->GetStateObjCount(); ++n) {
        CSTATE_Base* cop = cops->GetStateObj(n);
        if (cop->IsAttached()) {
            EAX_CarState* nativeCar = cop->GetPhysCar();
            if (PcDistanceVector3(SndCamera::GetWorldCarPos3(0), nativeCar->GetPosition()) < 32767.0f)
                closest = nativeCar;
        }
    }
    return closest;
}

// R25 complete PC reconstruction; see lane/evidence audit.
bool IsCarInRadius(EAX_CarState* pCar, const bVector3* vPos, float fRadius)
{
    if (!pCar) return false;
    return PcDistanceVector3(vPos, pCar->GetPosition()) < fRadius;
}

// The fully observed local Slope lifetime in both engine mixers has no
// destructor operations. The separate original destructor name is proven;
// defaulting its body is a zero-credit declaration/lifetime reconstruction.
Slope::~Slope() {}


cInterpLine::cInterpLine()
{
    CurValue=0.0f;
    ElapsedTime=0.0f;
    Start=0.0f;
    Finish=0.0f;
    Length=0.0f;
    CurveTypes=LINEAR;
    bComplete=true;
}


