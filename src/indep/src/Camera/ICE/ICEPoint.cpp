#include "ICEPoint.hpp"

// Each body is recovered from the distinct PC ICE implementation.
// Similar misc/Point code is used only where instruction operands, constants
// and original callee identities were independently matched.


float ICE::Cubic1D::GetDerivative(float t) const
{
    float reciprocal=1.0f/duration;
    return GetdVal(t*reciprocal)*reciprocal;
}


float ICE::Cubic1D::GetSecondDerivative(float t) const
{
    const float reciprocal=1.0f/duration;
    const float scaled = t*reciprocal;
    return (GetddVal(scaled)*reciprocal)*reciprocal;
}


float ICE::Cubic1D::GetVal(float t) const
{
    return ((t*Coeff[0]+Coeff[1])*t+Coeff[2])*t+Coeff[3];
}


float ICE::Cubic1D::GetValDesired() const
{
    return ValDesired;
}



float ICE::Cubic1D::GetdValDesired() const
{
    return dValDesired;
}


float ICE::Cubic1D::GetddVal(float t) const
{
    return (t*Coeff[0])*6.0f+(Coeff[1]+Coeff[1]);
}


void ICE::Point::BuildMatrix(ICE::Matrix4* pMatrix)
{
    pMatrix->v0.x=1.0f; pMatrix->v0.y=0.0f; pMatrix->v0.z=0.0f; pMatrix->v0.w=0.0f;
    pMatrix->v1.x=0.0f; pMatrix->v1.y=1.0f; pMatrix->v1.z=0.0f; pMatrix->v1.w=0.0f;
    pMatrix->v2.x=0.0f; pMatrix->v2.y=0.0f; pMatrix->v2.z=1.0f; pMatrix->v2.w=0.0f;
    pMatrix->v3.x=0.0f; pMatrix->v3.y=0.0f; pMatrix->v3.z=0.0f; pMatrix->v3.w=1.0f;
    pMatrix->v0.x=mScale.Val; pMatrix->v1.y=mScale.Val; pMatrix->v2.z=mScale.Val;
    ICE::RotateZ(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.z.Val*65536.0f)));
    ICE::RotateY(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.y.Val*65536.0f)));
    ICE::RotateX(pMatrix,pMatrix,static_cast<unsigned short>(static_cast<int>(mRot.x.Val*65536.0f)));
    pMatrix->v3.x=mPos.x.Val; pMatrix->v3.y=mPos.y.Val; pMatrix->v3.z=mPos.z.Val;
}


void ICE::Point::PointSpline(ICE::Point* p,float time)
{
    SplineSeek(&p->mPos,time); SplineSeek(&p->mRot,time);
    SplineSeek(&p->mScale,time,0.0f,0.0f); SplineSeek(&p->mYScale,time,0.0f,0.0f);
    if(p->HasArrived())p->CallBack();
}


void ICE::Point::PointSpringDamper(ICE::Point* p,float time)
{
    SpringDamper(&p->mPos,time); SpringDamper(&p->mRot,time);
    SpringDamper(&p->mScale,time); SpringDamper(&p->mYScale,time);
}


void ICE::Point::PointVelocity(ICE::Point* p,float time)
{
    p->mPos.x.Val+=time*p->mPos.x.dVal;
    p->mPos.y.Val+=time*p->mPos.y.dVal;
    p->mPos.z.Val+=time*p->mPos.z.dVal;
    p->mRot.x.Val+=time*p->mRot.x.dVal;
    p->mRot.y.Val+=time*p->mRot.y.dVal;
    p->mRot.z.Val+=time*p->mRot.z.dVal;
}


void ICE::Point::PointVelocityWrap(ICE::Point* p,float seconds)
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


void ICE::Point::SetBiasZ(float ratio)
{
    mZBias=ratio;
}


void ICE::Point::SetDuration(float seconds)
{
    mPos.x.duration=seconds; mPos.y.duration=seconds; mPos.z.duration=seconds; mRot.x.duration=seconds; mRot.y.duration=seconds; mRot.z.duration=seconds; mScale.duration=seconds; mYScale.duration=seconds;
}


void ICE::Point::SetPos(const ICE::Vector3* p)
{
    SetPosX(p->x);
    SetPosY(p->y,true);
    SetPosZ(p->z);
}


void ICE::Point::SetPos(float x,float y,float z)
{
    SetPosX(x);
    SetPosY(y,true);
    SetPosZ(z);
}


void ICE::Point::SetPosDesired(const ICE::Vector3* p)
{
    SetPosDesiredX(p->x);
    SetPosDesiredY(p->y,true);
    SetPosDesiredZ(p->z);
}


void ICE::Point::SetPosDesired(float x,float y,float z)
{
    SetPosDesiredX(x);
    SetPosDesiredY(y,true);
    SetPosDesiredZ(z);
}


void ICE::Point::SetPosDesiredX(float value)
{
    mPos.x.SetValDesired(value);
}


void ICE::Point::SetPosDesiredY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetValDesired(value);
}


void ICE::Point::SetPosDesiredZ(float value)
{
    mPos.z.SetValDesired(value);
}


void ICE::Point::SetPosX(float value)
{
    mPos.x.SetVal(value);
}


void ICE::Point::SetPosY(float value,bool ratio)
{
    if(ratio)value*=0.9333333373069763f;
    mPos.y.SetVal(value);
}


void ICE::Point::SetPosZ(float value)
{
    mPos.z.SetVal(value);
}


void ICE::Point::SetRot(const ICE::Vector3* p)
{
    SetRotX(p->x);
    SetRotY(p->y);
    SetRotZ(p->z);
}


void ICE::Point::SetRot(float x,float y,float z)
{
    SetRotX(x);
    SetRotY(y);
    SetRotZ(z);
}


void ICE::Point::SetRotDesired(const ICE::Vector3* p)
{
    SetRotDesiredX(p->x);
    SetRotDesiredY(p->y);
    SetRotDesiredZ(p->z);
}


void ICE::Point::SetRotDesired(float x,float y,float z)
{
    SetRotDesiredX(x);
    SetRotDesiredY(y);
    SetRotDesiredZ(z);
}


void ICE::Point::SetRotDesiredX(float value)
{
    mRot.x.SetValDesired(value);
}


void ICE::Point::SetRotDesiredY(float value)
{
    mRot.y.SetValDesired(value);
}


void ICE::Point::SetRotDesiredZ(float value)
{
    mRot.z.SetValDesired(value);
}


void ICE::Point::SetRotX(float value)
{
    mRot.x.SetVal(value);
}


void ICE::Point::SetRotY(float value)
{
    mRot.y.SetVal(value);
}


void ICE::Point::SetRotZ(float value)
{
    mRot.z.SetVal(value);
}


void ICE::Point::SetScale(float s)
{
    mScale.SetVal(s);
}


void ICE::Point::SetScaleDesired(float s)
{
    mScale.SetValDesired(s);
}


void ICE::Point::SetYScale(float s)
{
    mYScale.SetVal(s);
}


void ICE::Point::SetYScaleDesired(float s)
{
    mYScale.SetValDesired(s);
}


void ICE::Point::SetdPos(const ICE::Vector3* p)
{
    SetdPosX(p->x);
    SetdPosY(p->y);
    SetdPosZ(p->z);
}


void ICE::Point::SetdPos(float x,float y,float z)
{
    SetdPosX(x);
    SetdPosY(y);
    SetdPosZ(z);
}


void ICE::Point::SetdPosDesired(const ICE::Vector3* p)
{
    SetdPosDesiredX(p->x);
    SetdPosDesiredY(p->y);
    SetdPosDesiredZ(p->z);
}


void ICE::Point::SetdPosDesired(float x,float y,float z)
{
    SetdPosDesiredX(x);
    SetdPosDesiredY(y);
    SetdPosDesiredZ(z);
}


void ICE::Point::SetdPosDesiredX(float value)
{
    mPos.x.SetdValDesired(value);
}


void ICE::Point::SetdPosDesiredY(float value)
{
    mPos.y.SetdValDesired(value);
}


void ICE::Point::SetdPosDesiredZ(float value)
{
    mPos.z.SetdValDesired(value);
}


void ICE::Point::SetdPosX(float value)
{
    mPos.x.SetdVal(value);
}


void ICE::Point::SetdPosY(float value)
{
    mPos.y.SetdVal(value);
}


void ICE::Point::SetdPosZ(float value)
{
    mPos.z.SetdVal(value);
}


void ICE::Point::SetdRot(const ICE::Vector3* p)
{
    SetdRotX(p->x);
    SetdRotY(p->y);
    SetdRotZ(p->z);
}


void ICE::Point::SetdRot(float x,float y,float z)
{
    SetdRotX(x);
    SetdRotY(y);
    SetdRotZ(z);
}


void ICE::Point::SetdRotDesired(const ICE::Vector3* p)
{
    SetdRotDesiredX(p->x);
    SetdRotDesiredY(p->y);
    SetdRotDesiredZ(p->z);
}


void ICE::Point::SetdRotDesired(float x,float y,float z)
{
    SetdRotDesiredX(x);
    SetdRotDesiredY(y);
    SetdRotDesiredZ(z);
}


void ICE::Point::SetdRotDesiredX(float value)
{
    mRot.x.SetdValDesired(value);
}


void ICE::Point::SetdRotDesiredY(float value)
{
    mRot.y.SetdValDesired(value);
}


void ICE::Point::SetdRotDesiredZ(float value)
{
    mRot.z.SetdValDesired(value);
}


void ICE::Point::SetdRotX(float value)
{
    mRot.x.SetdVal(value);
}


void ICE::Point::SetdRotY(float value)
{
    mRot.y.SetdVal(value);
}


void ICE::Point::SetdRotZ(float value)
{
    mRot.z.SetdVal(value);
}


void ICE::Point::SetdScale(float s)
{
    mScale.SetdVal(s);
}


void ICE::Point::SetdScaleDesired(float s)
{
    mScale.SetdValDesired(s);
}


void ICE::Point::SetdYScale(float s)
{
    mYScale.SetdVal(s);
}


void ICE::Point::SetdYScaleDesired(float s)
{
    mYScale.SetdValDesired(s);
}


void ICE::Point::Snap()
{
    mPos.x.Snap(); mPos.y.Snap(); mPos.z.Snap(); mRot.x.Snap(); mRot.y.Snap(); mRot.z.Snap(); mScale.Snap(); mYScale.Snap();
}


void ICE::Point::SplineSeek(ICE::Cubic1D* p,float seconds,float dClamp,float ddClamp)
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
        p->Val=p->GetVal(p->time); p->dVal=p->GetdVal(p->time);
        break;
    }
}


void ICE::Point::SplineSeek(ICE::Cubic2D* p,float time)
{
    SplineSeek(&p->x,time,0.0f,0.0f); SplineSeek(&p->y,time,0.0f,0.0f);
}


void ICE::Point::SplineSeek(ICE::Cubic3D* p,float time)
{
    SplineSeek(&p->x,time,0.0f,0.0f); SplineSeek(&p->y,time,0.0f,0.0f); SplineSeek(&p->z,time,0.0f,0.0f);
}


void ICE::Point::SpringDamper(ICE::Cubic2D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time);
}


void ICE::Point::SpringDamper(ICE::Cubic3D* p,float time)
{
    SpringDamper(&p->x,time); SpringDamper(&p->y,time); SpringDamper(&p->z,time);
}


void ICE::Point::Update(float time)
{
    if(mUpdateFunc)mUpdateFunc(this,time);
}


void ICE::Cubic1D::MakeCoeffs()
{
    Coeff[0]=(dVal+dValDesired)-((ValDesired-Val)+(ValDesired-Val));
    Coeff[1]=((ValDesired-Val)*3.0f-dValDesired)-(dVal+dVal);
    Coeff[2]=dVal; Coeff[3]=Val;
}


void ICE::Cubic2D::GetVal(ICE::Vector2* pV) const
{
    pV->x=x.Val;
    pV->y=y.Val;
}


void ICE::Cubic2D::GetVal(ICE::Vector2* pV,float t) const
{
    pV->x=x.GetVal(t);
    pV->y=y.GetVal(t);
}


void ICE::Cubic2D::GetValDesired(ICE::Vector2* pV) const
{
    pV->x=x.ValDesired;
    pV->y=y.ValDesired;
}


void ICE::Cubic2D::GetdVal(ICE::Vector2* pV) const
{
    pV->x=x.dVal;
    pV->y=y.dVal;
}


void ICE::Cubic2D::GetdVal(ICE::Vector2* pV,float t) const
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
}


void ICE::Cubic2D::GetdValDesired(ICE::Vector2* pV) const
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
}


void ICE::Cubic2D::GetddVal(ICE::Vector2* pV) const
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
}


void ICE::Cubic2D::GetddVal(ICE::Vector2* pV,float t) const
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
}


void ICE::Cubic2D::SetDuration(const ICE::Vector2* pV)
{
    SetDuration(pV->x,pV->y);
}


void ICE::Cubic2D::SetVal(const ICE::Vector2* v)
{
    SetVal(v->x,v->y);
}


void ICE::Cubic2D::SetValDesired(const ICE::Vector2* pV)
{
    SetValDesired(pV->x,pV->y);
}


void ICE::Cubic2D::SetdVal(const ICE::Vector2* pV)
{
    SetdVal(pV->x,pV->y);
}


void ICE::Cubic2D::SetdValDesired(const ICE::Vector2* pV)
{
    SetdValDesired(pV->x,pV->y);
}


void ICE::Cubic2D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp);
}


void ICE::Cubic3D::GetVal(ICE::Vector3* pV) const
{
    pV->x=x.Val;
    pV->y=y.Val;
    pV->z=z.Val;
}


void ICE::Cubic3D::GetVal(ICE::Vector3* v,float t) const
{
    v->x=x.GetVal(t);
    v->y=y.GetVal(t);
    v->z=z.GetVal(t);
}


void ICE::Cubic3D::GetValDesired(ICE::Vector3* pV) const
{
    pV->x=x.ValDesired;
    pV->y=y.ValDesired;
    pV->z=z.ValDesired;
}


void ICE::Cubic3D::GetdVal(ICE::Vector3* pV) const
{
    pV->x=x.dVal;
    pV->y=y.dVal;
    pV->z=z.dVal;
}


void ICE::Cubic3D::GetdVal(ICE::Vector3* pV,float t) const
{
    pV->x=x.GetdVal(t);
    pV->y=y.GetdVal(t);
    pV->z=z.GetdVal(t);
}


void ICE::Cubic3D::GetdValDesired(ICE::Vector3* pV) const
{
    pV->x=x.dValDesired;
    pV->y=y.dValDesired;
    pV->z=z.dValDesired;
}


void ICE::Cubic3D::GetddVal(ICE::Vector3* pV) const
{
    pV->x=x.GetddVal();
    pV->y=y.GetddVal();
    pV->z=z.GetddVal();
}


void ICE::Cubic3D::GetddVal(ICE::Vector3* pV,float t) const
{
    pV->x=x.GetddVal(t);
    pV->y=y.GetddVal(t);
    pV->z=z.GetddVal(t);
}


void ICE::Cubic3D::SetDuration(const ICE::Vector3* pV)
{
    SetDuration(pV->x,pV->y,pV->z);
}






void ICE::Cubic3D::Update(float fSeconds,float fDClamp,float fDDClamp)
{
    x.Update(fSeconds,fDClamp,fDDClamp); y.Update(fSeconds,fDClamp,fDDClamp); z.Update(fSeconds,fDClamp,fDDClamp);
}


void ICE::Cubic1D::ClampDerivative(float fMag)
{
    float derivative=GetDerivative(duration);
    float absolute=(derivative<0.0f?-derivative:derivative);
    if(absolute>fMag)dValDesired=((absolute/derivative)*fMag)*duration;
}


void ICE::Cubic1D::ClampSecondDerivative(float fMag)
{
    float first=GetSecondDerivative(0.0f);
    float firstAbsolute=(first<0.0f?-first:first);
    float last=GetSecondDerivative(duration);
    float lastAbsolute=(last<0.0f?-last:last);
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


#pragma optimize("s", on)
void ICE::Cubic1D::Update(float fSeconds,float fDClamp,float fDDClamp)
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
        if(duration>0.000001f)time+=fSeconds/duration;
        else time=1.0f;
        if(time>1.0f){time=1.0f;Snap();}
        Val=GetVal(time); dVal=GetdVal(time);
        break;
    }
}
#pragma optimize("", on)


void ICE::Point::SpringDamper(ICE::Cubic1D* p,float)
{
    switch(p->state)
    {
    case 0: return;
    case 2:
        p->time=0.0f; p->dVal=0.0f; p->state=1;
        
    case 1:
        p->dVal=((p->ValDesired-p->Val)*p->duration-p->dVal*0.5f)+p->dVal;
        p->Val+=p->dVal;
        float difference=p->ValDesired-p->Val;
        if((difference<0.0f?-difference:difference)<0.000001f)p->state=0;
        break;
    }
}

// PC 00477CD0; callback parameters are deliberately not initialized.
ICE::Point::Point()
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


ICE::Point::~Point()
{

}
