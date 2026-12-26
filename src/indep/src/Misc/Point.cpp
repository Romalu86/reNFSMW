#include "Point.hpp"
#include "../ecstasy/eMath.hpp"
#include <cmath>

float dValFudge=0.8f;

void tCubic1D::PathdValDesired(float v)
{
    dValDesired=((v-Val)/duration)*dValFudge;
}

void tCubic1D::MakeCoeffs()
{
    Coeff[0]=(dVal+dValDesired)-((ValDesired-Val)+(ValDesired-Val));
    Coeff[1]=((ValDesired-Val)*3.0f-dValDesired)-(dVal+dVal);
    Coeff[2]=dVal; Coeff[3]=Val;
}

float tCubic1D::GetVal(float t)
{
    return ((t*Coeff[0]+Coeff[1])*t+Coeff[2])*t+Coeff[3];
}

float tCubic1D::GetdVal(float t)
{
    return ((t*Coeff[0])*3.0f+(Coeff[1]+Coeff[1]))*t+Coeff[2];
}

float tCubic1D::GetddVal(float t)
{
    return (t*Coeff[0])*6.0f+(Coeff[1]+Coeff[1]);
}

float tCubic1D::GetValDesired()
{
    return ValDesired;
}

float tCubic1D::GetdValDesired()
{
    return dValDesired;
}

float tCubic1D::GetDerivative(float t)
{
    float reciprocal=1.0f/duration;
    return GetdVal(t*reciprocal)*reciprocal;
}

float tCubic1D::GetSecondDerivative(float t)
{
    const float reciprocal=1.0f/duration;
    const float scaled = t*reciprocal;
    return (GetddVal(scaled)*reciprocal)*reciprocal;
}

void tCubic1D::ClampDerivative(float fMag)
{
    float derivative=GetDerivative(duration);
    float absolute=std::fabs(derivative);
    if(absolute>fMag)dValDesired=((absolute/derivative)*fMag)*duration;
}

void tCubic1D::ClampSecondDerivative(float fMag)
{
    float first=GetSecondDerivative(0.0f);
    float firstAbsolute=std::fabs(first);
    float last=GetSecondDerivative(duration);
    float lastAbsolute=std::fabs(last);
    bool changed=false;
    if(firstAbsolute>fMag){first=(firstAbsolute/first)*fMag;changed=true;}
    if(lastAbsolute>fMag){last=(lastAbsolute/last)*fMag;changed=true;}
    if(changed)
    {
        float square=duration*duration;
        first*=square;
        Coeff[1]=first*0.5f;
        Coeff[0]=(last*square-first)*0.1666666716337204f;
    }
}

void tCubic1D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    switch(state)
    {
    case 2:
        time=0.0f;
        if(flags==0)state=1;
        if(fDClamp>0.0f)ClampDerivative(fDClamp);
        MakeCoeffs();
        if(fDDClamp>0.0f)ClampSecondDerivative(fDDClamp);

    case 1:
        if(duration>0.00001f)time+=fSeconds/duration;
        else time=1.0f;
        if(time>1.0f){time=1.0f;Snap();}
        const float t = time;
        const float leading = t * Coeff[0];
        Val = ((leading + Coeff[1]) * t + Coeff[2]) * t + Coeff[3];
        const float slope = leading * 3.0f;
        dVal = (2.0f * Coeff[1] + slope) * t + Coeff[2];
        break;
    }

}

void tCubic2D::SetVal(const bVector2* pV)
{
    SetVal(pV->x,pV->y);
}

void tCubic2D::SetdVal(bVector2* pV)
{
    SetdVal(pV->x,pV->y);
}

void tCubic2D::SetValDesired(bVector2* pV)
{
    SetValDesired(pV->x,pV->y);
}

void tCubic2D::SetdValDesired(bVector2* pV)
{
    SetdValDesired(pV->x,pV->y);
}

void tCubic2D::SetDuration(const bVector2* pV)
{
    SetDuration(pV->x,pV->y);
}

void tCubic2D::GetVal(bVector2* pV)
{
    pV->x=x.Val;
    pV->y=y.Val;
}

void tCubic2D::GetdVal(bVector2* pV)
{
    pV->x=x.dVal;
    pV->y=y.dVal;
}

void tCubic2D::GetddVal(bVector2* pV)
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
}

void tCubic2D::GetVal(bVector2* pV,float t)
{
    pV->x=x.GetVal(t);
    pV->y=y.GetVal(t);
}

void tCubic2D::GetdVal(bVector2* pV,float t)
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
}

void tCubic2D::GetddVal(bVector2* pV,float t)
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
}

void tCubic2D::GetValDesired(bVector2* pV)
{
    pV->x=x.ValDesired;
    pV->y=y.ValDesired;
}

void tCubic2D::GetdValDesired(bVector2* pV)
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
}

void tCubic2D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp);
}

void tCubic3D::SetVal(const bVector3* pV)
{
    SetVal(pV->x,pV->y,pV->z);
}

void tCubic3D::SetdVal(bVector3* pV)
{
    SetdVal(pV->x,pV->y,pV->z);
}

void tCubic3D::SetValDesired(bVector3* pV)
{
    SetValDesired(pV->x,pV->y,pV->z);
}

void tCubic3D::SetdValDesired(bVector3* pV)
{
    SetdValDesired(pV->x,pV->y,pV->z);
}

void tCubic3D::SetDuration(const bVector3* pV)
{
    SetDuration(pV->x,pV->y,pV->z);
}

void tCubic3D::GetVal(bVector3* pV)
{
    pV->x=x.Val;
    pV->y=y.Val;
    pV->z=z.Val;
}

void tCubic3D::GetdVal(bVector3* pV)
{
    pV->x=x.dVal;
    pV->y=y.dVal;
    pV->z=z.dVal;
}

void tCubic3D::GetddVal(bVector3* pV)
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
    pV->z=z.GetddVal();
}

void tCubic3D::GetVal(bVector3* pV,float t)
{
    pV->x=x.GetVal(t);
    pV->y=y.GetVal(t);
    pV->z=z.GetVal(t);
}

void tCubic3D::GetdVal(bVector3* pV,float t)
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
    pV->z=z.GetdVal(t);
}

void tCubic3D::GetddVal(bVector3* pV,float t)
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
    pV->z=z.GetddVal(t);
}

void tCubic3D::GetValDesired(bVector3* pV)
{
    pV->x=x.ValDesired;
    pV->y=y.ValDesired;
    pV->z=z.ValDesired;
}

void tCubic3D::GetdValDesired(bVector3* pV)
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
    pV->z=z.dValDesired;
}

void tCubic3D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp); z.Update(fSeconds,fDClamp,fDDClamp);
}

void cPoint::Update(float time)
{
    if(mUpdateFunc)mUpdateFunc(this,time);
}

void cPoint::SplineSeek(tCubic1D* p,float seconds,float fDClamp,float fDDClamp)
{
    switch(p->state)
    {
    case 2:
        p->time=0.0f;
        if(p->flags==0)p->state=1;
        if(fDClamp>0.0f)p->ClampDerivative(fDClamp);
        p->MakeCoeffs();
        if(fDDClamp>0.0f)p->ClampSecondDerivative(fDDClamp);

    case 1:
        p->time+=seconds/p->duration;
        if(p->time>1.0f){p->time=1.0f;p->Snap();}
        const float t = p->time;
        const float leading = t * p->Coeff[0];
        p->Val = ((leading + p->Coeff[1]) * t + p->Coeff[2]) * t + p->Coeff[3];
        const float slope = leading * 3.0f;
        p->dVal = (2.0f * p->Coeff[1] + slope) * t + p->Coeff[2];
        break;
    }

}

void cPoint::SplineSeek(tCubic2D* p,float seconds)
{
    SplineSeek(&p->x,seconds,0.0f,0.0f); SplineSeek(&p->y,seconds,0.0f,0.0f);
}

void cPoint::SplineSeek(tCubic3D* p,float time)
{
    SplineSeek(&p->x,time,0.0f,0.0f); SplineSeek(&p->y,time,0.0f,0.0f); SplineSeek(&p->z,time,0.0f,0.0f);
}

void cPoint::SpringDamper(tCubic1D* p,float timeValue)
{
    switch(p->state)
    {
    case 0: return;
    case 2:
        p->time=0.0f; p->dVal=0.0f; p->state=1;

    case 1:
        p->dVal=((p->ValDesired-p->Val)*p->duration-p->dVal*0.5f)+p->dVal;
        p->Val+=p->dVal;
        if(std::fabs(p->ValDesired-p->Val)<0.001f)p->state=0;
        break;
    }
}

void cPoint::SpringDamper(tCubic2D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time);
}

void cPoint::SpringDamper(tCubic3D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time); SpringDamper(&p->z,time);
}

void cPoint::BuildMatrix(bMatrix4* pMatrix)
{
    pMatrix->v0.x=1.0f; pMatrix->v1.y=1.0f; pMatrix->v2.z=1.0f;
    pMatrix->v0.y=0.0f; pMatrix->v0.z=0.0f; pMatrix->v0.w=0.0f;
    pMatrix->v1.x=0.0f; pMatrix->v1.z=0.0f; pMatrix->v1.w=0.0f;
    pMatrix->v2.x=0.0f; pMatrix->v2.y=0.0f; pMatrix->v2.w=0.0f;
    pMatrix->v3.x=0.0f; pMatrix->v3.y=0.0f; pMatrix->v3.z=0.0f;
    pMatrix->v3.w=1.0f;
    pMatrix->v0.x=mScale.Val; pMatrix->v1.y=mScale.Val; pMatrix->v2.z=mScale.Val;
    eRotateZ(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.z.Val*65536.0f)));
    eRotateY(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.y.Val*65536.0f)));
    eRotateX(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.x.Val*65536.0f)));
    pMatrix->v3.x=mPos.x.Val; pMatrix->v3.y=mPos.y.Val; pMatrix->v3.z=mPos.z.Val;
}

void cPoint::PointSpline(cPoint* p,float time)
{
    SplineSeek(&p->mPos,time); SplineSeek(&p->mRot,time);
    SplineSeek(&p->mScale,time,0.0f,0.0f); SplineSeek(&p->mYScale,time,0.0f,0.0f);
    if(p->HasArrived())p->CallBack();
}

void cPoint::PointVelocity(cPoint* p,float time)
{
    p->mPos.x.Val+=time*p->mPos.x.dVal;
    p->mPos.y.Val+=time*p->mPos.y.dVal;
    p->mPos.z.Val+=time*p->mPos.z.dVal;
    p->mRot.x.Val+=time*p->mRot.x.dVal;
    p->mRot.y.Val+=time*p->mRot.y.dVal;
    p->mRot.z.Val+=time*p->mRot.z.dVal;
}

void cPoint::PointVelocityWrap(cPoint* p,float seconds)
{
    PointVelocity(p,seconds);
    if(p->mPos.x.Val<-320.0f)p->mPos.x.Val+=p->mPos.x.dValDesired;
    if(p->mPos.x.Val>320.0f)p->mPos.x.Val-=p->mPos.x.dValDesired;
    if(p->mPos.y.Val<-240.0f)p->mPos.y.Val+=p->mPos.y.dValDesired;
    if(p->mPos.y.Val>240.0f)p->mPos.y.Val-=p->mPos.y.dValDesired;
    while(p->mRot.x.Val>1.0f)p->mRot.x.Val-=1.0f;
    while(p->mRot.x.Val<-1.0f)p->mRot.x.Val+=1.0f;
    while(p->mRot.y.Val>1.0f)p->mRot.y.Val-=1.0f;
    while(p->mRot.y.Val<-1.0f)p->mRot.y.Val+=1.0f;
    while(p->mRot.z.Val>1.0f)p->mRot.z.Val-=1.0f;
    while(p->mRot.z.Val<-1.0f)p->mRot.z.Val+=1.0f;

}

void cPoint::PointSpringDamper(cPoint* p,float time)
{
    SpringDamper(&p->mPos.x,time);
    SpringDamper(&p->mPos.y,time);
    SpringDamper(&p->mPos.z,time);
    SpringDamper(&p->mRot.x,time);
    SpringDamper(&p->mRot.y,time);
    SpringDamper(&p->mRot.z,time);
    SpringDamper(&p->mScale,time);
    SpringDamper(&p->mYScale,time);
}

void cPoint::SetPosX(float value)
{
    mPos.x.SetVal(value);
}

void cPoint::SetPosY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetVal(value);
}

void cPoint::SetPosZ(float value)
{
    mPos.z.SetVal(value);
}

void cPoint::SetPos(bVector3* p)
{
    SetPosX(p->x);
    SetPosY(p->y,true);
    SetPosZ(p->z);
}

void cPoint::SetPos(float x,float y,float z)
{
    SetPosX(x);
    SetPosY(y,true);
    SetPosZ(z);
}

void cPoint::SetPosDesiredX(float value)
{
    mPos.x.SetValDesired(value);
}

void cPoint::SetPosDesiredY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetValDesired(value);
}

void cPoint::SetPosDesiredZ(float value)
{
    mPos.z.SetValDesired(value);
}

void cPoint::SetPosDesired(bVector3* p)
{
    SetPosDesiredX(p->x);
    SetPosDesiredY(p->y,true);
    SetPosDesiredZ(p->z);
}

void cPoint::SetPosDesired(float x,float y,float z)
{
    SetPosDesiredX(x);
    SetPosDesiredY(y,true);
    SetPosDesiredZ(z);
}

void cPoint::SetdPosX(float value)
{
    mPos.x.SetdVal(value);
}

void cPoint::SetdPosY(float value)
{
    mPos.y.SetdVal(value);
}

void cPoint::SetdPosZ(float value)
{
    mPos.z.SetdVal(value);
}

void cPoint::SetdPos(bVector3* p)
{
    SetdPosX(p->x);
    SetdPosY(p->y);
    SetdPosZ(p->z);
}

void cPoint::SetdPos(float x,float y,float z)
{
    SetdPosX(x);
    SetdPosY(y);
    SetdPosZ(z);
}

void cPoint::SetdPosDesiredX(float value)
{
    mPos.x.SetdValDesired(value);
}

void cPoint::SetdPosDesiredY(float value)
{
    mPos.y.SetdValDesired(value);
}

void cPoint::SetdPosDesiredZ(float value)
{
    mPos.z.SetdValDesired(value);
}

void cPoint::SetdPosDesired(bVector3* p)
{
    SetdPosDesiredX(p->x);
    SetdPosDesiredY(p->y);
    SetdPosDesiredZ(p->z);
}

void cPoint::SetdPosDesired(float x,float y,float z)
{
    SetdPosDesiredX(x);
    SetdPosDesiredY(y);
    SetdPosDesiredZ(z);
}

void cPoint::SetRotX(float value)
{
    mRot.x.SetVal(value);
}

void cPoint::SetRotY(float value)
{
    mRot.y.SetVal(value);
}

void cPoint::SetRotZ(float value)
{
    mRot.z.SetVal(value);
}

void cPoint::SetRot(bVector3* p)
{
    SetRotX(p->x);
    SetRotY(p->y);
    SetRotZ(p->z);
}

void cPoint::SetRot(float x,float y,float z)
{
    SetRotX(x);
    SetRotY(y);
    SetRotZ(z);
}

void cPoint::SetRotDesiredX(float value)
{
    mRot.x.SetValDesired(value);
}

void cPoint::SetRotDesiredY(float value)
{
    mRot.y.SetValDesired(value);
}

void cPoint::SetRotDesiredZ(float value)
{
    mRot.z.SetValDesired(value);
}

void cPoint::SetRotDesired(bVector3* p)
{
    SetRotDesiredX(p->x);
    SetRotDesiredY(p->y);
    SetRotDesiredZ(p->z);
}

void cPoint::SetRotDesired(float x,float y,float z)
{
    SetRotDesiredX(x);
    SetRotDesiredY(y);
    SetRotDesiredZ(z);
}

void cPoint::SetdRotX(float value)
{
    mRot.x.SetdVal(value);
}

void cPoint::SetdRotY(float value)
{
    mRot.y.SetdVal(value);
}

void cPoint::SetdRotZ(float value)
{
    mRot.z.SetdVal(value);
}

void cPoint::SetdRot(bVector3* p)
{
    SetdRotX(p->x);
    SetdRotY(p->y);
    SetdRotZ(p->z);
}

void cPoint::SetdRot(float x,float y,float z)
{
    SetdRotX(x);
    SetdRotY(y);
    SetdRotZ(z);
}

void cPoint::SetdRotDesiredX(float value)
{
    mRot.x.SetdValDesired(value);
}

void cPoint::SetdRotDesiredY(float value)
{
    mRot.y.SetdValDesired(value);
}

void cPoint::SetdRotDesiredZ(float value)
{
    mRot.z.SetdValDesired(value);
}

void cPoint::SetdRotDesired(bVector3* p)
{
    SetdRotDesiredX(p->x);
    SetdRotDesiredY(p->y);
    SetdRotDesiredZ(p->z);
}

void cPoint::SetdRotDesired(float x,float y,float z)
{
    SetdRotDesiredX(x);
    SetdRotDesiredY(y);
    SetdRotDesiredZ(z);
}

void cPoint::SetScale(float s)
{
    mScale.SetVal(s);
}

void cPoint::SetdScale(float s)
{
    mScale.SetdVal(s);
}

void cPoint::SetYScale(float s)
{
    mYScale.SetVal(s);
}

void cPoint::SetdYScale(float s)
{
    mYScale.SetdVal(s);
}

void cPoint::SetScaleDesired(float s)
{
    mScale.SetValDesired(s);
}

void cPoint::SetdScaleDesired(float s)
{
    mScale.SetdValDesired(s);
}

void cPoint::SetYScaleDesired(float s)
{
    mYScale.SetValDesired(s);
}

void cPoint::SetdYScaleDesired(float s)
{
    mYScale.SetdValDesired(s);
}

void cPoint::SetDuration(float seconds)
{
    mPos.SetDuration(seconds); mRot.SetDuration(seconds); mScale.SetDuration(seconds); mYScale.SetDuration(seconds);
}

void cPoint::Snap()
{
    mPos.Snap(); mRot.Snap(); mScale.Snap(); mYScale.Snap();
}

void cPoint::SetBiasZ(float ratio)
{
    mZBias=ratio;
}

cPoint::~cPoint()
{

}

#pragma optimize("y", off)
#pragma inline_depth(1)
cPoint::cPoint()
    :mPos(1,1.0f),mRot(1,1.0f),mScale(1,1.0f),mYScale(1,1.0f),
     mZBias(1.0f),mCallBackFunc(0),mUpdateFunc(0)
{
    SetPos(0.0f,0.0f,0.0f); SetdPos(0.0f,0.0f,0.0f);
    SetRot(0.0f,0.0f,0.0f); SetdRot(0.0f,0.0f,0.0f);
    SetScale(1.0f); SetYScale(1.0f); SetdScale(0.0f); SetdYScale(0.0f);
    mZBias=1.0f;
    SetPosDesired(0.0f,0.0f,0.0f); SetdPosDesired(0.0f,0.0f,0.0f);
    SetRotDesired(0.0f,0.0f,0.0f); SetScaleDesired(1.0f); SetYScaleDesired(1.0f);
    SetDuration(1.0f);
}
#pragma inline_depth()
#pragma optimize("", on)
