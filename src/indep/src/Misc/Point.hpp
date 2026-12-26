#pragma once
#include <cstdlib>
#include "../../bware/inc/bMath.hpp"

struct tCubic1D
{
    float Val,dVal,ValDesired,dValDesired,Coeff[4],time,duration;
    short state,flags;
    tCubic1D(short type,float dur);
    void Update(float seconds,float dClamp,float ddClamp);
    void Snap();
    void SetVal(float v); void SetdVal(float v);
    void SetValDesired(float v); void SetdValDesired(float v);
    void SetDuration(float t); void SetState(short s); void SetFlags(short f);
    float GetVal(float t); float GetdVal(float t); float GetddVal(float t);
    float GetVal(); float GetdVal(); float GetddVal();
    float GetValDesired(); float GetdValDesired();
    float GetDerivative(float t); float GetSecondDerivative(float t);
    void ClampDerivative(float magnitude); void ClampSecondDerivative(float magnitude);
    void MakeCoeffs(); int HasArrived(); void PathdValDesired(float v);
};

struct tCubic2D
{
    tCubic1D x,y;
    tCubic2D(short type,float dur);
    tCubic2D(short type,bVector2* duration);
    void Update(float seconds,float dClamp,float ddClamp);
    int HasArrived(); void Snap();
    void SetVal(float vx,float vy);
    void SetVal(const bVector2* pV);
    void SetdVal(float vx,float vy);
    void SetdVal(bVector2* pV);
    void SetValDesired(float vx,float vy);
    void SetValDesired(bVector2* pV);
    void SetdValDesired(float vx,float vy);
    void SetdValDesired(bVector2* pV);
    void GetVal(bVector2* v); void GetVal(bVector2* v,float t);
    void GetdVal(bVector2* v); void GetdVal(bVector2* v,float t);
    void GetddVal(bVector2* v); void GetddVal(bVector2* v,float t);
    void GetValDesired(bVector2* v); void GetdValDesired(bVector2* v);
    void SetDuration(const bVector2* v); void SetDuration(float t);
    void SetDuration(float tx,float ty);
    void SetState(short s); void SetFlags(short f) { x.flags=f;y.flags=f; }
    void PathdValDesired(float vx,float vy); void PathdValDesired(bVector2* v);
    void MakeCoeffs();
};

struct tCubic3D
{
    tCubic1D x,y,z;
    tCubic3D(short type,float dur);
    tCubic3D(short type,bVector3* duration);
    void Update(float seconds,float dClamp,float ddClamp);
    int HasArrived(); void Snap();
    void SetVal(float vx,float vy,float vz);
    void SetVal(const bVector3* pV);
    void SetdVal(float vx,float vy,float vz);
    void SetdVal(bVector3* pV);
    void SetValDesired(float vx,float vy,float vz);
    void SetValDesired(bVector3* pV);
    void SetdValDesired(float vx,float vy,float vz);
    void SetdValDesired(bVector3* pV);
    void GetVal(bVector3* v); void GetVal(bVector3* v,float t);
    void GetdVal(bVector3* v); void GetdVal(bVector3* v,float t);
    void GetddVal(bVector3* v); void GetddVal(bVector3* v,float t);
    void GetValDesired(bVector3* v); void GetdValDesired(bVector3* v);
    void SetDuration(const bVector3* v); void SetDuration(float t);
    void SetDuration(float tx,float ty,float tz);
    void SetState(short s); void SetFlags(short f);
    void PathdValDesired(float vx,float vy,float vz); void PathdValDesired(bVector3* v);
    void MakeCoeffs();
};

class cPoint
{
public:
    tCubic3D mPos,mRot;
    tCubic1D mScale,mYScale;
    float mZBias;
    void (*mCallBackFunc)(int,int);
    void (*mUpdateFunc)(cPoint*,float);
    int mCBParam1,mCBParam2;
    cPoint(); virtual ~cPoint(); virtual void Update(float seconds);
    static void operator delete(void* pointer) { std::free(pointer); }
    int HasArrived();
    void SetCallBack(void (*function)(int,int),int first,int second);
    void ClearCallBack(); void CallBack();
    static void SplineSeek(tCubic1D* p,float seconds,float fDClamp,float fDDClamp);
    static void SplineSeek(tCubic2D* p,float seconds);
    static void SplineSeek(tCubic3D* p,float seconds);
    static void SpringDamper(tCubic1D* p,float seconds);
    static void SpringDamper(tCubic2D* p,float seconds);
    static void SpringDamper(tCubic3D* p,float seconds);
    void BuildMatrix(bMatrix4* pMatrix);
    static void PointSpline(cPoint* p,float seconds);
    static void PointVelocity(cPoint* p,float seconds);
    static void PointVelocityWrap(cPoint* p,float seconds);
    static void PointSpringDamper(cPoint* p,float seconds);
    void SetPos(bVector3* v); void SetPos(float x,float y,float z);
    void SetPosX(float x);
    void SetPosY(float y,bool ratio);
    void SetPosZ(float z);
    void SetPosDesired(bVector3* v); void SetPosDesired(float x,float y,float z);
    void SetPosDesiredX(float x);
    void SetPosDesiredY(float y,bool ratio);
    void SetPosDesiredZ(float z);
    void SetdPos(bVector3* v); void SetdPos(float x,float y,float z);
    void SetdPosX(float x);
    void SetdPosY(float y);
    void SetdPosZ(float z);
    void SetdPosDesired(bVector3* v); void SetdPosDesired(float x,float y,float z);
    void SetdPosDesiredX(float x);
    void SetdPosDesiredY(float y);
    void SetdPosDesiredZ(float z);
    void SetRot(bVector3* v); void SetRot(float x,float y,float z);
    void SetRotX(float x);
    void SetRotY(float y);
    void SetRotZ(float z);
    void SetRotDesired(bVector3* v); void SetRotDesired(float x,float y,float z);
    void SetRotDesiredX(float x);
    void SetRotDesiredY(float y);
    void SetRotDesiredZ(float z);
    void SetdRot(bVector3* v); void SetdRot(float x,float y,float z);
    void SetdRotX(float x);
    void SetdRotY(float y);
    void SetdRotZ(float z);
    void SetdRotDesired(bVector3* v); void SetdRotDesired(float x,float y,float z);
    void SetdRotDesiredX(float x);
    void SetdRotDesiredY(float y);
    void SetdRotDesiredZ(float z);
    void SetScale(float value);
    void SetdScale(float value);
    void SetYScale(float value);
    void SetdYScale(float value);
    void SetScaleDesired(float value);
    void SetdScaleDesired(float value);
    void SetYScaleDesired(float value);
    void SetdYScaleDesired(float value);
    void SetDuration(float seconds);
    void SetBiasZ(float ratio);
    void Snap();
};
extern float dValFudge;

inline tCubic1D::tCubic1D(short type,float dur)
{
    Val=0.0f; dVal=0.0f; ValDesired=0.0f; dValDesired=0.0f;
    time=0.0f; duration=dur; state=0; flags=type;
    Coeff[0]=0.0f; Coeff[1]=0.0f; Coeff[2]=0.0f; Coeff[3]=0.0f;
}

inline void tCubic1D::Snap()
{
    Val=ValDesired; dVal=dValDesired; state=0;
}

inline void tCubic1D::SetVal(float v)
{
    Val=v;
    if(v!=ValDesired)state=2;
}

inline void tCubic1D::SetdVal(float v)
{
    dVal=v;
    if(v!=dValDesired)state=2;
}

inline void tCubic1D::SetValDesired(float v)
{
    ValDesired=v;
    if(v!=Val)state=2;
}

inline void tCubic1D::SetdValDesired(float v)
{
    dValDesired=v;
}

inline void tCubic1D::SetDuration(float t)
{
    duration=t;
}

inline void tCubic1D::SetFlags(short f)
{
    flags=f;
}

inline int tCubic1D::HasArrived()
{
    return state==0;
}

inline float tCubic1D::GetddVal()
{
    return GetddVal(time/duration);
}

inline tCubic2D::tCubic2D(short type,float dur)
    : x(type,dur),y(type,dur)
{
}

inline tCubic3D::tCubic3D(short type,float dur)
    : x(type,dur),y(type,dur),z(type,dur)
{
}

inline int tCubic2D::HasArrived()
{
    return x.HasArrived()&&y.HasArrived();
}

inline int tCubic3D::HasArrived()
{
    return x.HasArrived()&&y.HasArrived()&&z.HasArrived();
}

inline void tCubic2D::Snap()
{
    x.Snap(); y.Snap();
}

inline void tCubic3D::Snap()
{
    x.Snap(); y.Snap(); z.Snap();
}

inline void tCubic2D::SetVal(float vx,float vy)
{
    x.SetVal(vx); y.SetVal(vy);
}

inline void tCubic2D::SetdVal(float vx,float vy)
{
    x.SetdVal(vx); y.SetdVal(vy);
}

inline void tCubic2D::SetValDesired(float vx,float vy)
{
    x.SetValDesired(vx); y.SetValDesired(vy);
}

inline void tCubic2D::SetdValDesired(float vx,float vy)
{
    x.SetdValDesired(vx); y.SetdValDesired(vy);
}

inline void tCubic3D::SetVal(float vx,float vy,float vz)
{
    x.SetVal(vx); y.SetVal(vy); z.SetVal(vz);
}

inline void tCubic3D::SetdVal(float vx,float vy,float vz)
{
    x.SetdVal(vx); y.SetdVal(vy); z.SetdVal(vz);
}

inline void tCubic3D::SetValDesired(float vx,float vy,float vz)
{
    x.SetValDesired(vx); y.SetValDesired(vy); z.SetValDesired(vz);
}

inline void tCubic3D::SetdValDesired(float vx,float vy,float vz)
{
    x.SetdValDesired(vx); y.SetdValDesired(vy); z.SetdValDesired(vz);
}

inline void tCubic2D::SetDuration(float t)
{
    x.SetDuration(t); y.SetDuration(t);
}

inline void tCubic3D::SetDuration(float t)
{
    x.SetDuration(t); y.SetDuration(t); z.SetDuration(t);
}

inline void tCubic2D::SetDuration(float tx,float ty)
{
    x.SetDuration(tx); y.SetDuration(ty);
}

inline void tCubic3D::SetDuration(float tx,float ty,float tz)
{
    x.SetDuration(tx); y.SetDuration(ty); z.SetDuration(tz);
}

inline int cPoint::HasArrived()
{
    return mPos.HasArrived()&&mRot.HasArrived()&&mScale.HasArrived()&&mYScale.HasArrived();
}

inline void cPoint::CallBack()
{
    if(mCallBackFunc)mCallBackFunc(mCBParam1,mCBParam2);
}

inline tCubic3D::tCubic3D(short type,bVector3* duration)
: x(type,duration->x),y(type,duration->y),z(type,duration->z)
{ }

inline void tCubic3D::MakeCoeffs()
{ x.MakeCoeffs();y.MakeCoeffs();z.MakeCoeffs(); }
