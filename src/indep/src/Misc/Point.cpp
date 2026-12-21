#include "Point.hpp"
#include "../ecstasy/eMath.hpp"
#include <cmath>

// PC data 008F816C; original Point.cpp global spelling in PS2 debug.
float dValFudge=0.8f;

// PC 00651160 | PS2 PathdValDesired__8tCubic1Df
void tCubic1D::PathdValDesired(float v)
{
    dValDesired=((v-Val)/duration)*dValFudge;
}

// PC 00651180 | PS2 MakeCoeffs__8tCubic1D
void tCubic1D::MakeCoeffs()
{
    Coeff[0]=(dVal+dValDesired)-((ValDesired-Val)+(ValDesired-Val));
    Coeff[1]=((ValDesired-Val)*3.0f-dValDesired)-(dVal+dVal);
    Coeff[2]=dVal; Coeff[3]=Val;
}

// PC 006511C0 | PS2 GetVal__8tCubic1Df
float tCubic1D::GetVal(float t)
{
    return ((t*Coeff[0]+Coeff[1])*t+Coeff[2])*t+Coeff[3];
}

// PC 006511E0 | PS2 GetdVal__8tCubic1Df
float tCubic1D::GetdVal(float t)
{
    return ((t*Coeff[0])*3.0f+(Coeff[1]+Coeff[1]))*t+Coeff[2];
}

// PC 00651200 | PS2 GetddVal__8tCubic1Df
float tCubic1D::GetddVal(float t)
{
    return (t*Coeff[0])*6.0f+(Coeff[1]+Coeff[1]);
}

// PC 00651220 | PS2 GetValDesired__8tCubic1D
float tCubic1D::GetValDesired()
{
    return ValDesired;
}

// PC 00651230 | PS2 GetdValDesired__8tCubic1D
float tCubic1D::GetdValDesired()
{
    return dValDesired;
}

// PC 00651240 | PS2 GetDerivative__8tCubic1Df
float tCubic1D::GetDerivative(float t)
{
    float reciprocal=1.0f/duration;
    return GetdVal(t*reciprocal)*reciprocal;
}

// PC 00651270 | PS2 GetSecondDerivative__8tCubic1Df
float tCubic1D::GetSecondDerivative(float t)
{
    const float reciprocal=1.0f/duration;
    const float scaled = t*reciprocal;
    return (GetddVal(scaled)*reciprocal)*reciprocal;
}

// PC 006512A0 | PS2 ClampDerivative__8tCubic1Df
void tCubic1D::ClampDerivative(float fMag)
{
    float derivative=GetDerivative(duration);
    float absolute=std::fabs(derivative);
    if(absolute>fMag)dValDesired=((absolute/derivative)*fMag)*duration;
}

// PC 006512F0 | PS2 ClampSecondDerivative__8tCubic1Df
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

// PC 006513C0 | PS2 Update__8tCubic1Dfff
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

// PC 006514D0 | PS2 SetVal__8tCubic2DPC8bVector2
void tCubic2D::SetVal(const bVector2* pV)
{
    SetVal(pV->x,pV->y);
}

// PC 00651510 | PS2 SetdVal__8tCubic2DP8bVector2
void tCubic2D::SetdVal(bVector2* pV)
{
    SetdVal(pV->x,pV->y);
}

// PC 00651550 | PS2 SetValDesired__8tCubic2DP8bVector2
void tCubic2D::SetValDesired(bVector2* v)
{
    SetValDesired(v->x,v->y);
}

// PC 00651590 | PS2 SetdValDesired__8tCubic2DP8bVector2
void tCubic2D::SetdValDesired(bVector2* pV)
{
    SetdValDesired(pV->x,pV->y);
}

// PC 006515B0 | PS2 SetDuration__8tCubic2DPC8bVector2
void tCubic2D::SetDuration(const bVector2* pV)
{
    SetDuration(pV->x,pV->y);
}

// PC 006515D0 | PS2 GetVal__8tCubic2DP8bVector2
void tCubic2D::GetVal(bVector2* v)
{
    v->x=x.Val;
    v->y=y.Val;
}

// PC 006515F0 | PS2 GetdVal__8tCubic2DP8bVector2
void tCubic2D::GetdVal(bVector2* pV)
{
    pV->x=x.dVal;
    pV->y=y.dVal;
}

// PC 0065B7C0 | PS2 GetddVal__8tCubic2DP8bVector2
void tCubic2D::GetddVal(bVector2* pV)
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
}

// PC 00651610 | PS2 GetVal__8tCubic2DP8bVector2f
void tCubic2D::GetVal(bVector2* pV,float t)
{
    pV->x=x.GetVal(t);
    pV->y=y.GetVal(t);
}

// PC 00651650 | PS2 GetdVal__8tCubic2DP8bVector2f
void tCubic2D::GetdVal(bVector2* pV,float t)
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
}

// PC 006516A0 | PS2 GetddVal__8tCubic2DP8bVector2f
void tCubic2D::GetddVal(bVector2* pV,float t)
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
}

// PC 006516E0 | PS2 GetValDesired__8tCubic2DP8bVector2
void tCubic2D::GetValDesired(bVector2* pV)
{
    pV->x=x.ValDesired;
    pV->y=y.ValDesired;
}

// PC 00651700 | PS2 GetdValDesired__8tCubic2DP8bVector2
void tCubic2D::GetdValDesired(bVector2* pV)
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
}

// PC 00651720 | PS2 Update__8tCubic2Dfff
void tCubic2D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp);
}

// PC 00651750 | PS2 SetVal__8tCubic3DPC8bVector3
void tCubic3D::SetVal(const bVector3* pV)
{
    SetVal(pV->x,pV->y,pV->z);
}

// PC 00651770 | PS2 SetdVal__8tCubic3DP8bVector3
void tCubic3D::SetdVal(bVector3* pV)
{
    SetdVal(pV->x,pV->y,pV->z);
}

// PC 00651790 | PS2 SetValDesired__8tCubic3DP8bVector3
void tCubic3D::SetValDesired(bVector3* pV)
{
    SetValDesired(pV->x,pV->y,pV->z);
}

// PC 006517B0 | PS2 SetdValDesired__8tCubic3DP8bVector3
void tCubic3D::SetdValDesired(bVector3* pV)
{
    SetdValDesired(pV->x,pV->y,pV->z);
}

// PC 006517D0 | PS2 SetDuration__8tCubic3DPC8bVector3
void tCubic3D::SetDuration(const bVector3* pV)
{
    SetDuration(pV->x,pV->y,pV->z);
}

// PC 006517F0 | PS2 GetVal__8tCubic3DP8bVector3
void tCubic3D::GetVal(bVector3* v)
{
    v->x=x.Val;
    v->y=y.Val;
    v->z=z.Val;
}

// PC 00651810 | PS2 GetdVal__8tCubic3DP8bVector3
void tCubic3D::GetdVal(bVector3* pV)
{
    pV->x=x.dVal;
    pV->y=y.dVal;
    pV->z=z.dVal;
}

// PC 0065B800 | PS2 GetddVal__8tCubic3DP8bVector3
void tCubic3D::GetddVal(bVector3* pV)
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
    pV->z=z.GetddVal();
}

// PC 00651830 | PS2 GetVal__8tCubic3DP8bVector3f
void tCubic3D::GetVal(bVector3* pV,float t)
{
    pV->x=x.GetVal(t);
    pV->y=y.GetVal(t);
    pV->z=z.GetVal(t);
}

// PC 00651890 | PS2 GetdVal__8tCubic3DP8bVector3f
void tCubic3D::GetdVal(bVector3* pV,float t)
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
    pV->z=z.GetdVal(t);
}

// PC 006518F0 | PS2 GetddVal__8tCubic3DP8bVector3f
void tCubic3D::GetddVal(bVector3* pV,float t)
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
    pV->z=z.GetddVal(t);
}

// PC 00651940 | PS2 GetValDesired__8tCubic3DP8bVector3
void tCubic3D::GetValDesired(bVector3* v)
{
    v->x=x.ValDesired;
    v->y=y.ValDesired;
    v->z=z.ValDesired;
}

// PC 00651960 | PS2 GetdValDesired__8tCubic3DP8bVector3
void tCubic3D::GetdValDesired(bVector3* pV)
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
    pV->z=z.dValDesired;
}

// PC 00651980 | PS2 Update__8tCubic3Dfff
void tCubic3D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp); z.Update(fSeconds,fDClamp,fDDClamp);
}

// PC 006519C0 | PS2 Update__6cPointf
void cPoint::Update(float time)
{
    if(mUpdateFunc)mUpdateFunc(this,time);
}

// PC 006519E0 | PS2 SplineSeek__6cPointP8tCubic1Dfff
void cPoint::SplineSeek(tCubic1D* p,float seconds,float dClamp,float ddClamp)
{
    switch(p->state)
    {
    case 2:
        p->time=0.0f;
        if(p->flags==0)p->state=1;
        if(dClamp>0.0f)p->ClampDerivative(dClamp);
        p->MakeCoeffs();
        if(ddClamp>0.0f)p->ClampSecondDerivative(ddClamp);
        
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

// PC 00651AE0 | PS2 SplineSeek__6cPointP8tCubic2Df
void cPoint::SplineSeek(tCubic2D* p,float seconds)
{
    SplineSeek(&p->x,seconds,0.0f,0.0f); SplineSeek(&p->y,seconds,0.0f,0.0f);
}

// PC 00651B10 | PS2 SplineSeek__6cPointP8tCubic3Df
void cPoint::SplineSeek(tCubic3D* p,float time)
{
    SplineSeek(&p->x,time,0.0f,0.0f); SplineSeek(&p->y,time,0.0f,0.0f); SplineSeek(&p->z,time,0.0f,0.0f);
}

// PC 00651B50 | PS2 SpringDamper__6cPointP8tCubic1Df
void cPoint::SpringDamper(tCubic1D* p,float)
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

// PC 00651BB0 | PS2 SpringDamper__6cPointP8tCubic2Df
void cPoint::SpringDamper(tCubic2D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time);
}

// PC 00651BE0 | PS2 SpringDamper__6cPointP8tCubic3Df
void cPoint::SpringDamper(tCubic3D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time); SpringDamper(&p->z,time);
}

// PC 00651C10 | PS2 BuildMatrix__6cPointP8bMatrix4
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

// PC 00651CD0 | PS2 PointSpline__6cPointP6cPointf
void cPoint::PointSpline(cPoint* p,float time)
{
    SplineSeek(&p->mPos,time); SplineSeek(&p->mRot,time);
    SplineSeek(&p->mScale,time,0.0f,0.0f); SplineSeek(&p->mYScale,time,0.0f,0.0f);
    if(p->HasArrived())p->CallBack();
}

// PC 00651D90 | PS2 PointVelocity__6cPointP6cPointf
void cPoint::PointVelocity(cPoint* p,float time)
{
    p->mPos.x.Val+=time*p->mPos.x.dVal;
    p->mPos.y.Val+=time*p->mPos.y.dVal;
    p->mPos.z.Val+=time*p->mPos.z.dVal;
    p->mRot.x.Val+=time*p->mRot.x.dVal;
    p->mRot.y.Val+=time*p->mRot.y.dVal;
    p->mRot.z.Val+=time*p->mRot.z.dVal;
}

// PC 00651E00 | PS2 PointVelocityWrap__6cPointP6cPointf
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

// PC 00651FC0 | PS2 PointSpringDamper__6cPointP6cPointf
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

// PC 00652030 | PS2 SetPosX__6cPointf
void cPoint::SetPosX(float value)
{
    mPos.x.SetVal(value);
}

// PC 00652050 | PS2 SetPosY__6cPointfb
void cPoint::SetPosY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetVal(value);
}

// PC 00652080 | PS2 SetPosZ__6cPointf
void cPoint::SetPosZ(float value)
{
    mPos.z.SetVal(value);
}

// PC 0065B860 | PS2 SetPos__6cPointP8bVector3
void cPoint::SetPos(bVector3* p)
{
    SetPosX(p->x);
    SetPosY(p->y,true);
    SetPosZ(p->z);
}

// PC 0065B8C0 | PS2 SetPos__6cPointfff
void cPoint::SetPos(float x,float y,float z)
{
    SetPosX(x);
    SetPosY(y,true);
    SetPosZ(z);
}

// PC 006520B0 | PS2 SetPosDesiredX__6cPointf
void cPoint::SetPosDesiredX(float value)
{
    mPos.x.SetValDesired(value);
}

// PC 006520D0 | PS2 SetPosDesiredY__6cPointfb
void cPoint::SetPosDesiredY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetValDesired(value);
}

// PC 00652100 | PS2 SetPosDesiredZ__6cPointf
void cPoint::SetPosDesiredZ(float value)
{
    mPos.z.SetValDesired(value);
}

// PC 0065B920 | PS2 SetPosDesired__6cPointP8bVector3
void cPoint::SetPosDesired(bVector3* p)
{
    SetPosDesiredX(p->x);
    SetPosDesiredY(p->y,true);
    SetPosDesiredZ(p->z);
}

// PC 0065B980 | PS2 SetPosDesired__6cPointfff
void cPoint::SetPosDesired(float x,float y,float z)
{
    SetPosDesiredX(x);
    SetPosDesiredY(y,true);
    SetPosDesiredZ(z);
}

// PC 00652130 | PS2 SetdPosX__6cPointf
void cPoint::SetdPosX(float value)
{
    mPos.x.SetdVal(value);
}

// PC 00652150 | PS2 SetdPosY__6cPointf
void cPoint::SetdPosY(float value)
{
    mPos.y.SetdVal(value);
}

// PC 00652170 | PS2 SetdPosZ__6cPointf
void cPoint::SetdPosZ(float value)
{
    mPos.z.SetdVal(value);
}

// PC 0065B9E0 | PS2 SetdPos__6cPointP8bVector3
void cPoint::SetdPos(bVector3* p)
{
    SetdPosX(p->x);
    SetdPosY(p->y);
    SetdPosZ(p->z);
}

// PC 0065BA40 | PS2 SetdPos__6cPointfff
void cPoint::SetdPos(float x,float y,float z)
{
    SetdPosX(x);
    SetdPosY(y);
    SetdPosZ(z);
}

// PC 006521A0 | PS2 SetdPosDesiredX__6cPointf
void cPoint::SetdPosDesiredX(float value)
{
    mPos.x.SetdValDesired(value);
}

// PC 006521B0 | PS2 SetdPosDesiredY__6cPointf
void cPoint::SetdPosDesiredY(float value)
{
    mPos.y.SetdValDesired(value);
}

// PC 006521C0 | PS2 SetdPosDesiredZ__6cPointf
void cPoint::SetdPosDesiredZ(float value)
{
    mPos.z.SetdValDesired(value);
}

// PC 0065BAA0 | PS2 SetdPosDesired__6cPointP8bVector3
void cPoint::SetdPosDesired(bVector3* p)
{
    SetdPosDesiredX(p->x);
    SetdPosDesiredY(p->y);
    SetdPosDesiredZ(p->z);
}

// PC 0065BAC0 | PS2 SetdPosDesired__6cPointfff
void cPoint::SetdPosDesired(float x,float y,float z)
{
    SetdPosDesiredX(x);
    SetdPosDesiredY(y);
    SetdPosDesiredZ(z);
}

// PC 006521D0 | PS2 SetRotX__6cPointf
void cPoint::SetRotX(float value)
{
    mRot.x.SetVal(value);
}

// PC 00652200 | PS2 SetRotY__6cPointf
void cPoint::SetRotY(float value)
{
    mRot.y.SetVal(value);
}

// PC 00652230 | PS2 SetRotZ__6cPointf
void cPoint::SetRotZ(float value)
{
    mRot.z.SetVal(value);
}

// PC 0065BAE0 | PS2 SetRot__6cPointP8bVector3
void cPoint::SetRot(bVector3* p)
{
    SetRotX(p->x);
    SetRotY(p->y);
    SetRotZ(p->z);
}

// PC 0065BB50 | PS2 SetRot__6cPointfff
void cPoint::SetRot(float x,float y,float z)
{
    SetRotX(x);
    SetRotY(y);
    SetRotZ(z);
}

// PC 00652260 | PS2 SetRotDesiredX__6cPointf
void cPoint::SetRotDesiredX(float value)
{
    mRot.x.SetValDesired(value);
}

// PC 00652290 | PS2 SetRotDesiredY__6cPointf
void cPoint::SetRotDesiredY(float value)
{
    mRot.y.SetValDesired(value);
}

// PC 006522C0 | PS2 SetRotDesiredZ__6cPointf
void cPoint::SetRotDesiredZ(float value)
{
    mRot.z.SetValDesired(value);
}

// PC 0065BBD0 | PS2 SetRotDesired__6cPointP8bVector3
void cPoint::SetRotDesired(bVector3* p)
{
    SetRotDesiredX(p->x);
    SetRotDesiredY(p->y);
    SetRotDesiredZ(p->z);
}

// PC 0065BC40 | PS2 SetRotDesired__6cPointfff
void cPoint::SetRotDesired(float x,float y,float z)
{
    SetRotDesiredX(x);
    SetRotDesiredY(y);
    SetRotDesiredZ(z);
}

// PC 006522F0 | PS2 SetdRotX__6cPointf
void cPoint::SetdRotX(float value)
{
    mRot.x.SetdVal(value);
}

// PC 00652320 | PS2 SetdRotY__6cPointf
void cPoint::SetdRotY(float value)
{
    mRot.y.SetdVal(value);
}

// PC 00652350 | PS2 SetdRotZ__6cPointf
void cPoint::SetdRotZ(float value)
{
    mRot.z.SetdVal(value);
}

// PC 0065BCC0 | PS2 SetdRot__6cPointP8bVector3
void cPoint::SetdRot(bVector3* p)
{
    SetdRotX(p->x);
    SetdRotY(p->y);
    SetdRotZ(p->z);
}

// PC 0065BD30 | PS2 SetdRot__6cPointfff
void cPoint::SetdRot(float x,float y,float z)
{
    SetdRotX(x);
    SetdRotY(y);
    SetdRotZ(z);
}

// PC 00652380 | PS2 SetdRotDesiredX__6cPointf
void cPoint::SetdRotDesiredX(float value)
{
    mRot.x.SetdValDesired(value);
}

// PC 00652390 | PS2 SetdRotDesiredY__6cPointf
void cPoint::SetdRotDesiredY(float value)
{
    mRot.y.SetdValDesired(value);
}

// PC 006523A0 | PS2 SetdRotDesiredZ__6cPointf
void cPoint::SetdRotDesiredZ(float value)
{
    mRot.z.SetdValDesired(value);
}

// PC 0065BDB0 | PS2 SetdRotDesired__6cPointP8bVector3
void cPoint::SetdRotDesired(bVector3* p)
{
    SetdRotDesiredX(p->x);
    SetdRotDesiredY(p->y);
    SetdRotDesiredZ(p->z);
}

// PC 0065BDE0 | PS2 SetdRotDesired__6cPointfff
void cPoint::SetdRotDesired(float x,float y,float z)
{
    SetdRotDesiredX(x);
    SetdRotDesiredY(y);
    SetdRotDesiredZ(z);
}

// PC 006523B0 | PS2 SetScale__6cPointf
void cPoint::SetScale(float s)
{
    mScale.SetVal(s);
}

// PC 006523E0 | PS2 SetdScale__6cPointf
void cPoint::SetdScale(float s)
{
    mScale.SetdVal(s);
}

// PC 00652410 | PS2 SetYScale__6cPointf
void cPoint::SetYScale(float s)
{
    mYScale.SetVal(s);
}

// PC 00652440 | PS2 SetdYScale__6cPointf
void cPoint::SetdYScale(float s)
{
    mYScale.SetdVal(s);
}

// PC 00652470 | PS2 SetScaleDesired__6cPointf
void cPoint::SetScaleDesired(float s)
{
    mScale.SetValDesired(s);
}

// PC 006524A0 | PS2 SetdScaleDesired__6cPointf
void cPoint::SetdScaleDesired(float s)
{
    mScale.SetdValDesired(s);
}

// PC 006524B0 | PS2 SetYScaleDesired__6cPointf
void cPoint::SetYScaleDesired(float s)
{
    mYScale.SetValDesired(s);
}

// PC 006524E0 | PS2 SetdYScaleDesired__6cPointf
void cPoint::SetdYScaleDesired(float s)
{
    mYScale.SetdValDesired(s);
}

// PC 006524F0 | PS2 SetDuration__6cPointf
void cPoint::SetDuration(float seconds)
{
    mPos.SetDuration(seconds); mRot.SetDuration(seconds); mScale.SetDuration(seconds); mYScale.SetDuration(seconds);
}

// PC 00652530 | PS2 Snap__6cPoint
void cPoint::Snap()
{
    mPos.Snap(); mRot.Snap(); mScale.Snap(); mYScale.Snap();
}

// PC 00652610 | PS2 SetBiasZ__6cPointf
void cPoint::SetBiasZ(float ratio)
{
    mZBias=ratio;
}

// PC 00652620 | PS2 _$_6cPoint
cPoint::~cPoint()
{

}

// PC 0065BE10 | PS2 __6cPoint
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
