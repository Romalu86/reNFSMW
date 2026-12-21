#pragma once
#include "ICEMath.hpp"

// Original FDR4 declarations 00935780..009357A4.
// PC Cubic sizes 44/88/132; Point 376, with the Win32 vptr first.
namespace ICE
{
struct Cubic1D
{
    float Val,dVal,ValDesired,dValDesired,Coeff[4],time,duration;
    short state,flags;
    Cubic1D(short type,float dur);
    void Update(float seconds,float dClamp,float ddClamp);
    void Snap();
    void SetVal(float v); void SetdVal(float v);
    void SetValDesired(float v); void SetdValDesired(float v);
    void SetDuration(float t); void SetState(short s); void SetFlags(short f);
    float GetVal(float t) const; float GetdVal(float t) const; float GetddVal(float t) const;
    float GetVal() const; float GetdVal() const; float GetddVal() const;
    float GetValDesired() const; float GetdValDesired() const;
    float GetDerivative(float t) const; float GetSecondDerivative(float t) const;
    void ClampDerivative(float magnitude); void ClampSecondDerivative(float magnitude);
    void MakeCoeffs(); int HasArrived() const;
};

struct Cubic2D
{
    Cubic1D x,y;
    Cubic2D(short type,float dur);
    Cubic2D(short type,const Vector2* duration);
    void Update(float seconds,float dClamp,float ddClamp);
    int HasArrived() const; void Snap();
    void SetVal(float vx,float vy);
    void SetVal(const Vector2* v);
    void SetdVal(float vx,float vy);
    void SetdVal(const Vector2* v);
    void SetValDesired(float vx,float vy);
    void SetValDesired(const Vector2* v);
    void SetdValDesired(float vx,float vy);
    void SetdValDesired(const Vector2* v);
    void GetVal(Vector2* v) const; void GetVal(Vector2* v,float t) const;
    void GetdVal(Vector2* v) const; void GetdVal(Vector2* v,float t) const;
    void GetddVal(Vector2* v) const; void GetddVal(Vector2* v,float t) const;
    void GetValDesired(Vector2* v) const; void GetdValDesired(Vector2* v) const;
    void SetDuration(const Vector2* v); void SetDuration(float t);
    void SetDuration(float tx,float ty);
    void SetState(short s); void SetFlags(short f);
    void MakeCoeffs();
};

struct Cubic3D
{
    Cubic1D x,y,z;
    Cubic3D(short type,float dur);
    Cubic3D(short type,const Vector3* duration);
    void Update(float seconds,float dClamp,float ddClamp);
    int HasArrived() const; void Snap();
    void SetVal(float vx,float vy,float vz);
    void SetVal(const Vector3* v);
    void SetdVal(float vx,float vy,float vz);
    void SetdVal(const Vector3* v);
    void SetValDesired(float vx,float vy,float vz);
    void SetValDesired(const Vector3* v);
    void SetdValDesired(float vx,float vy,float vz);
    void SetdValDesired(const Vector3* v);
    void GetVal(Vector3* v) const; void GetVal(Vector3* v,float t) const;
    void GetdVal(Vector3* v) const; void GetdVal(Vector3* v,float t) const;
    void GetddVal(Vector3* v) const; void GetddVal(Vector3* v,float t) const;
    void GetValDesired(Vector3* v) const; void GetdValDesired(Vector3* v) const;
    void SetDuration(const Vector3* v); void SetDuration(float t);
    void SetDuration(float tx,float ty,float tz);
    void SetState(short s); void SetFlags(short f);
    void MakeCoeffs();
};

class Point
{
public:
    Cubic3D mPos,mRot;
    Cubic1D mScale,mYScale;
    float mZBias;
    void (*mCallBackFunc)(int,int);
    void (*mUpdateFunc)(Point*,float);
    int mCBParam1,mCBParam2;
    Point(); virtual ~Point(); virtual void Update(float seconds);
    int HasArrived();
    void SetCallBack(void (*function)(int,int),int first,int second);
    void ClearCallBack(); void CallBack();
    static void SplineSeek(Cubic1D* p,float seconds,float dClamp,float ddClamp);
    static void SplineSeek(Cubic2D* p,float seconds);
    static void SplineSeek(Cubic3D* p,float seconds);
    static void SpringDamper(Cubic1D* p,float seconds);
    static void SpringDamper(Cubic2D* p,float seconds);
    static void SpringDamper(Cubic3D* p,float seconds);
    void BuildMatrix(Matrix4* matrix);
    static void PointSpline(Point* p,float seconds);
    static void PointVelocity(Point* p,float seconds);
    static void PointVelocityWrap(Point* p,float seconds);
    static void PointSpringDamper(Point* p,float seconds);
    void SetPos(const Vector3* v); void SetPos(float x,float y,float z);
    void SetPosX(float value);
    void SetPosY(float value,bool ratio);
    void SetPosZ(float value);
    void SetPosDesired(const Vector3* v); void SetPosDesired(float x,float y,float z);
    void SetPosDesiredX(float value);
    void SetPosDesiredY(float value,bool ratio);
    void SetPosDesiredZ(float value);
    void SetdPos(const Vector3* v); void SetdPos(float x,float y,float z);
    void SetdPosX(float value);
    void SetdPosY(float value);
    void SetdPosZ(float value);
    void SetdPosDesired(const Vector3* v); void SetdPosDesired(float x,float y,float z);
    void SetdPosDesiredX(float value);
    void SetdPosDesiredY(float value);
    void SetdPosDesiredZ(float value);
    void SetRot(const Vector3* v); void SetRot(float x,float y,float z);
    void SetRotX(float value);
    void SetRotY(float value);
    void SetRotZ(float value);
    void SetRotDesired(const Vector3* v); void SetRotDesired(float x,float y,float z);
    void SetRotDesiredX(float value);
    void SetRotDesiredY(float value);
    void SetRotDesiredZ(float value);
    void SetdRot(const Vector3* v); void SetdRot(float x,float y,float z);
    void SetdRotX(float value);
    void SetdRotY(float value);
    void SetdRotZ(float value);
    void SetdRotDesired(const Vector3* v); void SetdRotDesired(float x,float y,float z);
    void SetdRotDesiredX(float value);
    void SetdRotDesiredY(float value);
    void SetdRotDesiredZ(float value);
    void SetScale(float value);
    void SetdScale(float value);
    void SetYScale(float value);
    void SetdYScale(float value);
    void SetScaleDesired(float value);
    void SetdScaleDesired(float value);
    void SetYScaleDesired(float value);
    void SetdYScaleDesired(float value);
    void SetDuration(float value);
    void SetBiasZ(float value);
    void Snap();
};



}

// PC 0046A0F0
inline ICE::Cubic1D::Cubic1D(short type,float dur)
{
    Val=0.0f; dVal=0.0f; ValDesired=0.0f; dValDesired=0.0f;
    time=0.0f; duration=dur; state=0; flags=type;
    Coeff[0]=0.0f; Coeff[1]=0.0f; Coeff[2]=0.0f; Coeff[3]=0.0f;
}


inline void ICE::Cubic1D::Snap()
{
    Val=ValDesired; dVal=dValDesired; state=0;
}


inline void ICE::Cubic1D::SetVal(float v)
{
    Val=v;
    if(v!=ValDesired)state=2;
}


inline void ICE::Cubic1D::SetdVal(float v)
{
    dVal=v;
    if(v!=dValDesired)state=2;
}


inline void ICE::Cubic1D::SetValDesired(float v)
{
    ValDesired=v;
    if(v!=Val)state=2;
}


inline void ICE::Cubic1D::SetdValDesired(float v)
{
    dValDesired=v;
}


inline void ICE::Cubic1D::SetDuration(float t)
{
    duration=t;
}


inline int ICE::Cubic1D::HasArrived() const
{
    return state==0;
}


inline void ICE::Cubic2D::SetVal(float vx,float vy)
{
    x.SetVal(vx); y.SetVal(vy);
}


inline void ICE::Cubic2D::SetdVal(float vx,float vy)
{
    x.SetdVal(vx); y.SetdVal(vy);
}


inline void ICE::Cubic2D::SetValDesired(float vx,float vy)
{
    x.SetValDesired(vx); y.SetValDesired(vy);
}


inline void ICE::Cubic2D::SetdValDesired(float vx,float vy)
{
    x.SetdValDesired(vx); y.SetdValDesired(vy);
}


inline void ICE::Cubic2D::SetDuration(float tx,float ty)
{
    x.SetDuration(tx); y.SetDuration(ty);
}

// PC 0046A300
inline ICE::Cubic3D::Cubic3D(short type,float dur)
    : x(type,dur),y(type,dur),z(type,dur)
{
}


inline int ICE::Cubic3D::HasArrived() const
{
    return x.HasArrived()&&y.HasArrived()&&z.HasArrived();
}


inline void ICE::Cubic3D::SetVal(float vx,float vy,float vz)
{
    x.SetVal(vx); y.SetVal(vy); z.SetVal(vz);
}


inline void ICE::Cubic3D::SetdVal(float vx,float vy,float vz)
{
    x.SetdVal(vx); y.SetdVal(vy); z.SetdVal(vz);
}


inline void ICE::Cubic3D::SetValDesired(float vx,float vy,float vz)
{
    x.SetValDesired(vx); y.SetValDesired(vy); z.SetValDesired(vz);
}


inline void ICE::Cubic3D::SetdValDesired(float vx,float vy,float vz)
{
    x.SetdValDesired(vx); y.SetdValDesired(vy); z.SetdValDesired(vz);
}

inline void ICE::Cubic3D::MakeCoeffs()
{
    x.MakeCoeffs();y.MakeCoeffs();z.MakeCoeffs();
}


inline void ICE::Cubic3D::SetDuration(float tx,float ty,float tz)
{
    x.SetDuration(tx); y.SetDuration(ty); z.SetDuration(tz);
}


inline int ICE::Point::HasArrived()
{
    return mPos.HasArrived()&&mRot.HasArrived()&&mScale.HasArrived()&&mYScale.HasArrived();
}


inline void ICE::Point::CallBack()
{
    if(mCallBackFunc)mCallBackFunc(mCBParam1,mCBParam2);
}


inline float ICE::Cubic1D::GetVal() const
{
    return Val;
}


inline float ICE::Cubic1D::GetdVal() const
{
    return dVal;
}


inline float ICE::Cubic1D::GetddVal() const
{
    return GetddVal(time/duration);
}


inline void ICE::Cubic3D::SetVal(const ICE::Vector3* v)
{
    SetVal(v->x,v->y,v->z);
}


inline void ICE::Cubic3D::SetdVal(const ICE::Vector3* pV)
{
    SetdVal(pV->x,pV->y,pV->z);
}


inline void ICE::Cubic3D::SetValDesired(const ICE::Vector3* pV)
{
    SetValDesired(pV->x,pV->y,pV->z);
}


inline void ICE::Cubic3D::SetdValDesired(const ICE::Vector3* v)
{
    SetdValDesired(v->x,v->y,v->z);
}


inline float ICE::Cubic1D::GetdVal(float t) const
{
    return ((t*Coeff[0])*3.0f+(Coeff[1]+Coeff[1]))*t+Coeff[2];
}
