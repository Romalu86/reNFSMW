#include "../eagl4anim/eagl4runtimetransform.h"
#include <cmath>
#include "../../bware/inc/bMath.hpp"
#include <climits>

namespace EAGL4 {
void Transform::BuildSQT(float sx,float sy,float sz,float qx,float qy,float qz,float qw,float tx,float ty,float tz)
{
    const float xs=static_cast<float>(qx)+qx;
    m.v0.w=0.0f;
    const float ys=static_cast<float>(qy)+qy;
    m.v1.w=0.0f;
    const float zs=static_cast<float>(static_cast<float>(qz)+qz);
    const float wx=static_cast<float>(xs*qw);
    const float wy=static_cast<float>(static_cast<float>(qw)*ys);
    const float wz=static_cast<float>(static_cast<float>(zs)*qw);
    const float xx=static_cast<float>(xs*qx);
    const float xy=static_cast<float>(static_cast<float>(qx)*ys);
    const float xz=static_cast<float>(static_cast<float>(zs)*qx);
    const float yy=ys*qy;
    const float yz=static_cast<float>(zs)*qy;
    const float zz=static_cast<float>(zs)*qz;
    m.v0.x=static_cast<float>((1.0f-(zz+yy))*sx);
    m.v1.x=static_cast<float>((static_cast<float>(xy)-wz)*sy);
    m.v2.x=static_cast<float>((static_cast<float>(xz)+wy)*sz);
    m.v0.y=static_cast<float>((static_cast<float>(xy)+wz)*sx);
    m.v1.y=static_cast<float>((1.0f-(zz+xx))*sy);
    m.v2.y=static_cast<float>((yz-wx)*sz);
    m.v0.z=static_cast<float>((static_cast<float>(xz)-wy)*sx);
    m.v1.z=static_cast<float>((yz+wx)*sy);
    m.v2.z=static_cast<float>((1.0f-(yy+xx))*sz);
    m.v2.w=0.0f;
    m.v3.x=tx; m.v3.y=ty; m.v3.z=tz; m.v3.w=1.0f;
}

void Transform::BuildQT(float qx,float qy,float qz,float qw,float tx,float ty,float tz)
{
    const float xs=qx+qx;
    m.v0.w=0.0f;
    const float ys=qy+qy;
    m.v1.w=0.0f;
    m.v2.w=0.0f;
    const float zs=qz+qz;
    m.v3.x=tx; m.v3.y=ty; m.v3.z=tz; m.v3.w=1.0f;
    const float wx=xs*qw;
    const float wy=qw*ys;
    const float wz=zs*qw;
    const float xx=xs*qx;
    const float xy=qx*ys;
    const float xz=zs*qx;
    const float yy=ys*qy;
    const float yz=zs*qy;
    const float zz=zs*qz;
    m.v0.x=(1.0f-(zz+yy));
    m.v1.x=(xy-wz);
    m.v2.x=(xz+wy);
    m.v0.y=(xy+wz);
    m.v1.y=(1.0f-(zz+xx));
    m.v2.y=(yz-wx);
    m.v0.z=(xz-wy);
    m.v1.z=(yz+wx);
    m.v2.z=(1.0f-(yy+xx));
}

void Transform::BuildScale(float x,float y,float z,float w)
{
    m.v0.x=x;
    m.v0.y=0.0f;
    m.v0.z=0.0f;
    m.v0.w=0.0f;
    m.v1.x=0.0f;
    m.v1.y=y;
    m.v1.z=0.0f;
    m.v1.w=0.0f;
    m.v2.x=0.0f;
    m.v2.y=0.0f;
    m.v2.z=z;
    m.v2.w=0.0f;
    m.v3.x=0.0f;
    m.v3.y=0.0f;
    m.v3.z=0.0f;
    m.v3.w=w;
}

void Transform::BuildTranslate(float x,float y,float z)
{
    m.v0.x=1.0f;
    m.v1.y=1.0f;
    m.v2.z=1.0f;
    m.v0.y=0.0f;
    m.v0.z=0.0f;
    m.v0.w=0.0f;
    m.v1.x=0.0f;
    m.v1.z=0.0f;
    m.v1.w=0.0f;
    m.v2.x=0.0f;
    m.v2.y=0.0f;
    m.v2.w=0.0f;
    m.v3.x=x;
    m.v3.y=y;
    m.v3.z=z;
    m.v3.w=1.0f;
}

void Transform::BuildIdentity()
{
    m.v0.x=1.0f;
    m.v0.y=0.0f;
    m.v0.z=0.0f;
    m.v0.w=0.0f;
    m.v1.x=0.0f;
    m.v1.y=1.0f;
    m.v1.z=0.0f;
    m.v1.w=0.0f;
    m.v2.x=0.0f;
    m.v2.y=0.0f;
    m.v2.z=1.0f;
    m.v2.w=0.0f;
    m.v3.x=0.0f;
    m.v3.y=0.0f;
    m.v3.z=0.0f;
    m.v3.w=1.0f;
}

void Transform::BuildZero()
{
    m.v0.x=0.0f;
    m.v0.y=0.0f;
    m.v0.z=0.0f;
    m.v0.w=0.0f;
    m.v1.x=0.0f;
    m.v1.y=0.0f;
    m.v1.z=0.0f;
    m.v1.w=0.0f;
    m.v2.x=0.0f;
    m.v2.y=0.0f;
    m.v2.z=0.0f;
    m.v2.w=0.0f;
    m.v3.x=0.0f;
    m.v3.y=0.0f;
    m.v3.z=0.0f;
    m.v3.w=1.0f;
}

void Transform::BuildRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans)
{
    m.v0.x=pRot->v0.x;
    m.v0.y=pRot->v0.y;
    m.v0.z=pRot->v0.z;
    m.v0.w=0.0f;
    m.v1.x=pRot->v1.x;
    m.v1.y=pRot->v1.y;
    m.v1.z=pRot->v1.z;
    m.v1.w=0.0f;
    m.v2.x=pRot->v2.x;
    m.v2.y=pRot->v2.y;
    m.v2.z=pRot->v2.z;
    m.v2.w=0.0f;
    m.v3.x=pTrans->x;
    m.v3.y=pTrans->y;
    m.v3.z=pTrans->z;
    m.v3.w=pTrans->w;
}

void Transform::BuildRotTrans(const UMath::Matrix3* pRot,const UMath::Vector3* pTrans)
{
    m.v0.x=pRot->v0.x;
    m.v0.y=pRot->v0.y;
    m.v0.z=pRot->v0.z;
    m.v0.w=0.0f;
    m.v1.x=pRot->v1.x;
    m.v1.y=pRot->v1.y;
    m.v1.z=pRot->v1.z;
    m.v1.w=0.0f;
    m.v2.x=pRot->v2.x;
    m.v2.y=pRot->v2.y;
    m.v2.z=pRot->v2.z;
    m.v2.w=0.0f;
    m.v3.x=pTrans->x;
    m.v3.y=pTrans->y;
    m.v3.z=pTrans->z;
    m.v3.w=1.0f;
}

void Transform::ExtractRotTrans(UMath::Matrix3* pRot,UMath::Vector3* pTrans) const
{
    pRot->v0.x=m.v0.x;
    pRot->v0.y=m.v0.y;
    pRot->v0.z=m.v0.z;
    pRot->v1.x=m.v1.x;
    pRot->v1.y=m.v1.y;
    pRot->v1.z=m.v1.z;
    pRot->v2.x=m.v2.x;
    pRot->v2.y=m.v2.y;
    pRot->v2.z=m.v2.z;
    pTrans->x=m.v3.x;
    pTrans->y=m.v3.y;
    pTrans->z=m.v3.z;
}

void Transform::BuildMatrix(const UMath::Matrix4* pMat)
{
    m=*pMat;
}

void Transform::TransformVector(const UMath::Vector3& src,UMath::Vector3& dest) const
{
    if (&src!=&dest) {
        dest.x=(m.v2.x*src.z+m.v1.x*src.y)+src.x*m.v0.x;
        dest.y=(m.v0.y*src.x+m.v2.y*src.z)+m.v1.y*src.y;
        dest.z=(m.v0.z*src.x+m.v2.z*src.z)+m.v1.z*src.y;
    } else {
        UMath::Vector3 tmp;
        tmp.x = (m.v2.x*src.z+m.v1.x*src.y)+src.x*m.v0.x;
        tmp.y = (m.v0.y*src.x+m.v2.y*src.z)+m.v1.y*src.y;
        tmp.z = (m.v0.z*src.x+m.v2.z*src.z)+m.v1.z*src.y;
        dest = tmp;
    }
}

void Transform::TransformPoint(const UMath::Vector3& src,UMath::Vector3& dest) const
{
    if (&src!=&dest) {
        dest.x=((m.v2.x*src.z+m.v1.x*src.y)+src.x*m.v0.x)+m.v3.x;
        dest.y=((m.v0.y*src.x+m.v2.y*src.z)+m.v1.y*src.y)+m.v3.y;
        dest.z=((m.v0.z*src.x+m.v2.z*src.z)+m.v1.z*src.y)+m.v3.z;
    } else {
        UMath::Vector3 tmp;
        tmp.x = ((m.v2.x*src.z+m.v1.x*src.y)+src.x*m.v0.x)+m.v3.x;
        tmp.y = ((m.v0.y*src.x+m.v2.y*src.z)+m.v1.y*src.y)+m.v3.y;
        tmp.z = ((m.v0.z*src.x+m.v2.z*src.z)+m.v1.z*src.y)+m.v3.z;
        dest = tmp;
    }
}

void Transform::OrthoInverse(Transform* retOutput) const
{
    retOutput->m.v0.x=m.v0.x;
    retOutput->m.v0.y=m.v1.x;
    retOutput->m.v0.z=m.v2.x;
    retOutput->m.v1.x=m.v0.y;
    retOutput->m.v1.y=m.v1.y;
    retOutput->m.v1.z=m.v2.y;
    retOutput->m.v2.x=m.v0.z;
    retOutput->m.v2.y=m.v1.z;
    retOutput->m.v2.z=m.v2.z;
    const double x=m.v0.y;
    retOutput->m.v3.x=(-(m.v3.x*m.v0.x)-x*m.v3.y)-m.v3.z*m.v0.z;
    retOutput->m.v3.y=(-(m.v3.x*m.v1.x)-m.v1.y*m.v3.y)-m.v3.z*m.v1.z;
    const double z=m.v2.z;
    retOutput->m.v3.z=(-(m.v3.x*m.v2.x)-m.v2.y*m.v3.y)-z*m.v3.z;

}

void Transform::Transpose()
{
    float t = m.v0.y;
    m.v0.y = m.v1.x;
    m.v1.x = t;
    t = m.v0.z;
    m.v0.z = m.v2.x;
    m.v2.x = t;
    t = m.v0.w;
    m.v0.w = m.v3.x;
    m.v3.x = t;
    t = m.v1.z;
    m.v1.z = m.v2.y;
    m.v2.y = t;
    t = m.v1.w;
    m.v1.w = m.v3.y;
    m.v3.y = t;
    t = m.v2.w;
    m.v2.w = m.v3.z;
    m.v3.z = t;
}

void Transform::Transpose(const Transform& a,Transform& at)
{
    at.m.v0.x=a.m.v0.x;
    at.m.v0.y=a.m.v1.x;
    at.m.v0.z=a.m.v2.x;
    at.m.v0.w=a.m.v3.x;
    at.m.v1.x=a.m.v0.y;
    at.m.v1.y=a.m.v1.y;
    at.m.v1.z=a.m.v2.y;
    at.m.v1.w=a.m.v3.y;
    at.m.v2.x=a.m.v0.z;
    at.m.v2.y=a.m.v1.z;
    at.m.v2.z=a.m.v2.z;
    at.m.v2.w=a.m.v3.z;
    at.m.v3.x=a.m.v0.w;
    at.m.v3.y=a.m.v1.w;
    at.m.v3.z=a.m.v2.w;
    at.m.v3.w=a.m.v3.w;
}

void Transform::AddWeightedSRT(float weight,const Transform& srt)
{
    m.v0.x=weight*srt.m.v0.x+m.v0.x;
    m.v0.y=weight*srt.m.v0.y+m.v0.y;
    m.v0.z=weight*srt.m.v0.z+m.v0.z;
    m.v1.x=weight*srt.m.v1.x+m.v1.x;
    m.v1.y=weight*srt.m.v1.y+m.v1.y;
    m.v1.z=weight*srt.m.v1.z+m.v1.z;
    m.v2.x=weight*srt.m.v2.x+m.v2.x;
    m.v2.y=weight*srt.m.v2.y+m.v2.y;
    m.v2.z=weight*srt.m.v2.z+m.v2.z;
    m.v3.x=weight*srt.m.v3.x+m.v3.x;
    m.v3.y=weight*srt.m.v3.y+m.v3.y;
    m.v3.z=weight*srt.m.v3.z+m.v3.z;
}

void MultMatrix(const UMath::Matrix4* pm1,const UMath::Matrix4* pm2,UMath::Matrix4* presult)
{
    presult->v0.x=static_cast<float>(((((static_cast<float>(pm1->v0.x)*pm2->v0.x)+(static_cast<float>(pm2->v2.x)*pm1->v0.z))+(static_cast<float>(pm1->v0.y)*pm2->v1.x))+(static_cast<float>(pm1->v0.w)*pm2->v3.x)));
    presult->v0.y=static_cast<float>(((((static_cast<float>(pm2->v2.y)*pm1->v0.z)+(static_cast<float>(pm1->v0.x)*pm2->v0.y))+(static_cast<float>(pm1->v0.y)*pm2->v1.y))+(static_cast<float>(pm2->v3.y)*pm1->v0.w)));
    presult->v0.z=static_cast<float>(((((static_cast<float>(pm1->v0.x)*pm2->v0.z)+(static_cast<float>(pm2->v2.z)*pm1->v0.z))+(static_cast<float>(pm1->v0.y)*pm2->v1.z))+(static_cast<float>(pm2->v3.z)*pm1->v0.w)));
    presult->v0.w=static_cast<float>(((((static_cast<float>(pm1->v0.y)*pm2->v1.w)+(static_cast<float>(pm1->v0.w)*pm2->v3.w))+(static_cast<float>(pm2->v0.w)*pm1->v0.x))+(static_cast<float>(pm2->v2.w)*pm1->v0.z)));
    presult->v1.x=static_cast<float>(((((static_cast<float>(pm1->v1.y)*pm2->v1.x)+(static_cast<float>(pm2->v2.x)*pm1->v1.z))+(static_cast<float>(pm1->v1.w)*pm2->v3.x))+(static_cast<float>(pm1->v1.x)*pm2->v0.x)));
    presult->v1.y=static_cast<float>(((((static_cast<float>(pm1->v1.x)*pm2->v0.y)+(static_cast<float>(pm2->v1.y)*pm1->v1.y))+(static_cast<float>(pm2->v2.y)*pm1->v1.z))+(static_cast<float>(pm2->v3.y)*pm1->v1.w)));
    presult->v1.z=static_cast<float>(((((static_cast<float>(pm1->v1.y)*pm2->v1.z)+(static_cast<float>(pm2->v2.z)*pm1->v1.z))+(static_cast<float>(pm2->v3.z)*pm1->v1.w))+(static_cast<float>(pm1->v1.x)*pm2->v0.z)));
    presult->v1.w=static_cast<float>(((((static_cast<float>(pm1->v1.x)*pm2->v0.w)+(static_cast<float>(pm1->v1.w)*pm2->v3.w))+(static_cast<float>(pm1->v1.z)*pm2->v2.w))+(static_cast<float>(pm1->v1.y)*pm2->v1.w)));
    presult->v2.x=static_cast<float>(((((static_cast<float>(pm1->v2.y)*pm2->v1.x)+(static_cast<float>(pm2->v2.x)*pm1->v2.z))+(static_cast<float>(pm1->v2.w)*pm2->v3.x))+(static_cast<float>(pm1->v2.x)*pm2->v0.x)));
    presult->v2.y=static_cast<float>(((((static_cast<float>(pm1->v2.x)*pm2->v0.y)+(static_cast<float>(pm2->v1.y)*pm1->v2.y))+(static_cast<float>(pm2->v3.y)*pm1->v2.w))+(static_cast<float>(pm2->v2.y)*pm1->v2.z)));
    presult->v2.z=static_cast<float>(((((static_cast<float>(pm1->v2.y)*pm2->v1.z)+(static_cast<float>(pm2->v3.z)*pm1->v2.w))+(static_cast<float>(pm2->v2.z)*pm1->v2.z))+(static_cast<float>(pm1->v2.x)*pm2->v0.z)));
    presult->v2.w=static_cast<float>(((((static_cast<float>(pm1->v2.x)*pm2->v0.w)+(static_cast<float>(pm1->v2.w)*pm2->v3.w))+(static_cast<float>(pm1->v2.z)*pm2->v2.w))+(static_cast<float>(pm1->v2.y)*pm2->v1.w)));
    presult->v3.x=static_cast<float>(((((static_cast<float>(pm1->v3.y)*pm2->v1.x)+(static_cast<float>(pm1->v3.w)*pm2->v3.x))+(static_cast<float>(pm1->v3.z)*pm2->v2.x))+(static_cast<float>(pm1->v3.x)*pm2->v0.x)));
    presult->v3.y=static_cast<float>(((((static_cast<float>(pm1->v3.z)*pm2->v2.y)+(static_cast<float>(pm1->v3.x)*pm2->v0.y))+(static_cast<float>(pm2->v1.y)*pm1->v3.y))+(static_cast<float>(pm2->v3.y)*pm1->v3.w)));
    presult->v3.z=static_cast<float>(((((static_cast<float>(pm1->v3.y)*pm2->v1.z)+(static_cast<float>(pm2->v3.z)*pm1->v3.w))+(static_cast<float>(pm1->v3.z)*pm2->v2.z))+(static_cast<float>(pm1->v3.x)*pm2->v0.z)));
    presult->v3.w=static_cast<float>(((((static_cast<float>(pm1->v3.z)*pm2->v2.w)+(static_cast<float>(pm1->v3.x)*pm2->v0.w))+(static_cast<float>(pm1->v3.w)*pm2->v3.w))+(static_cast<float>(pm1->v3.y)*pm2->v1.w)));
}

void Transform::PostMult(const Transform& second,Transform* pOutput) const
{
    MultMatrix(&m,&second.m,&pOutput->m);
}

void Transform::PostMult(const Transform& second)
{
    __declspec(align(16)) UMath::Matrix4 t;
    MultMatrix(&m,&second.m,&t);
    m=t;
}

void Transform::PreMult(const Transform& first)
{
    __declspec(align(16)) UMath::Matrix4 t;
    MultMatrix(&first.m,&m,&t);
    m=t;
}

void Transform::Inverse(Transform* retOutput) const
{
    Invert(*this,*retOutput);
}

void Transform::Inverse()
{
    __declspec(align(16)) Transform t(*this);
    Invert(t,*this);
}



void Transform::ReplaceRotate(float angle360,float vectorx,float vectory,float vectorz)
{
    angle360=static_cast<float>(static_cast<float>(angle360)*0.01745329238474369f);
    if (angle360==0.0f) {
        m.v0.x=1.0f;
        m.v0.y=0.0f;
        m.v0.z=0.0f;
        m.v1.x=0.0f;
        m.v1.y=1.0f;
        m.v1.z=0.0f;
        m.v2.x=0.0f;
        m.v2.y=0.0f;
        m.v2.z=1.0f;
    } else {
        const float sine=std::sin(static_cast<float>(angle360));
        const float cosine=std::cos(static_cast<float>(angle360));
        const float inverseLength=1.0f/std::sqrt((static_cast<float>(vectorx)*vectorx+static_cast<float>(vectory)*vectory)+static_cast<float>(vectorz)*vectorz);
        const float x=static_cast<float>(vectorx)*inverseLength;
        const float y=static_cast<float>(inverseLength*vectory);
        const float z=static_cast<float>(inverseLength*vectorz);
        const float oneMinusCosine=1.0f-cosine;
        const float xs=oneMinusCosine*x;
        const float ys=static_cast<float>(oneMinusCosine*y);
        const float zs=static_cast<float>(oneMinusCosine*z);
        const float sx=static_cast<float>(sine*x);
        const float sy=static_cast<float>(sine*y);
        const float sz=static_cast<float>(sine*z);
        m.v0.x=static_cast<float>(x*xs+cosine);
        m.v0.y=static_cast<float>(static_cast<float>(y)*xs+sz);
        m.v0.z=static_cast<float>(xs*z-sy);
        m.v1.x=static_cast<float>(static_cast<float>(ys)*x-sz);
        m.v1.y=static_cast<float>(static_cast<float>(ys)*y+cosine);
        m.v1.z=static_cast<float>(static_cast<float>(ys)*z+sx);
        m.v2.x=static_cast<float>(static_cast<float>(zs)*x+sy);
        m.v2.y=static_cast<float>(static_cast<float>(zs)*y-sx);
        m.v2.z=static_cast<float>(static_cast<float>(zs)*z+cosine);
    }
}

void Transform::AppendScale(float x,float y,float z,float w)
{
    __declspec(align(16)) Transform scaleTransform;
    scaleTransform.BuildScale(x,y,z,w);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&scaleTransform.m,&result);
    m=result;
}

void Transform::AppendRotate(float angle360,float vectorx,float vectory,float vectorz)
{
    __declspec(align(16)) Transform rotationTransform;
    rotationTransform.BuildRotate(angle360,vectorx,vectory,vectorz);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&rotationTransform.m,&result);
    m=result;
}

static inline void SetTranslationMatrix(UMath::Matrix4& m, float x, float y, float z)
{
    m.v0.x=1.0f; m.v0.y=0.0f; m.v0.z=0.0f; m.v0.w=0.0f;
    m.v1.x=0.0f; m.v1.y=1.0f; m.v1.z=0.0f; m.v1.w=0.0f;
    m.v2.x=0.0f; m.v2.y=0.0f; m.v2.z=1.0f; m.v2.w=0.0f;
    m.v3.x=x; m.v3.y=y; m.v3.z=z; m.v3.w=1.0f;
}

void Transform::AppendTranslate(float x,float y,float z)
{
    __declspec(align(16)) Transform translationTransform;
    SetTranslationMatrix(translationTransform.m,x,y,z);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&translationTransform.m,&result);
    m=result;
}

void Transform::AppendRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans)
{
    __declspec(align(16)) Transform rotTranslateTransform;
    rotTranslateTransform.BuildRotTrans(pRot,pTrans);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&rotTranslateTransform.m,&result);
    m=result;
}

void Transform::AppendRotTrans(const UMath::Matrix3* pRot,const UMath::Vector3* pTrans)
{
    __declspec(align(16)) Transform rotTranslateTransform;
    rotTranslateTransform.BuildRotTrans(pRot,pTrans);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&rotTranslateTransform.m,&result);
    m=result;
}

void Transform::AppendMatrix(const UMath::Matrix4* pMat)
{
    __declspec(align(16)) Transform genericMatrix;
    genericMatrix.BuildMatrix(pMat);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&m,&genericMatrix.m,&result);
    m=result;
}

void Transform::PrependScale(float x,float y,float z,float w)
{
    __declspec(align(16)) Transform scaleTransform;
    scaleTransform.BuildScale(x,y,z,w);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&scaleTransform.m,&m,&result);
    m=result;
}

void Transform::PrependRotate(float angle360,float vectorx,float vectory,float vectorz)
{
    __declspec(align(16)) Transform rotTransform;
    rotTransform.BuildRotate(angle360,vectorx,vectory,vectorz);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&rotTransform.m,&m,&result);
    m=result;
}

void Transform::PrependTranslate(float x,float y,float z)
{
    __declspec(align(16)) Transform translationTransform;
    SetTranslationMatrix(translationTransform.m,x,y,z);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&translationTransform.m,&m,&result);
    m=result;
}

void Transform::PrependRotTrans(const UMath::Matrix3* pRot,const UMath::Vector4* pTrans)
{
    __declspec(align(16)) Transform rotTranslateTransform;
    rotTranslateTransform.BuildRotTrans(pRot,pTrans);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&rotTranslateTransform.m,&m,&result);
    m=result;
}

void Transform::PrependMatrix(const UMath::Matrix4* pMat)
{
    __declspec(align(16)) Transform genericMatrix;
    genericMatrix.BuildMatrix(pMat);
    __declspec(align(16)) UMath::Matrix4 result;
    MultMatrix(&genericMatrix.m,&m,&result);
    m=result;
}

}

namespace EAGL4 {
void Transform::TransformPoints(unsigned int num,const UMath::Vector3* source,unsigned int sourceStride,UMath::Vector3* dest,unsigned int destStride) const
{
    if (!num) return;
    if (!sourceStride) sourceStride = sizeof(*source);
    if (!destStride) destStride = sizeof(*dest);
    if (source==dest) {
        do {
            UMath::Vector3 tmp;
            tmp.x = ((((m.v2.x*source->z)+(source->y*m.v1.x))+(m.v0.x*source->x))+m.v3.x);
            tmp.y = ((((source->y*m.v1.y)+(m.v0.y*source->x))+(m.v2.y*source->z))+m.v3.y);
            tmp.z = ((((m.v2.z*source->z)+(m.v1.z*source->y))+(m.v0.z*source->x))+m.v3.z);
            *dest = tmp;
            source=reinterpret_cast<const UMath::Vector3*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
            dest=reinterpret_cast<UMath::Vector3*>(reinterpret_cast<unsigned char*>(dest)+destStride);
        } while (--num);
        return;
    }
    do {
        dest->x=((((source->z*m.v2.x)+(source->y*m.v1.x))+(source->x*m.v0.x))+m.v3.x);
        dest->y=((((source->z*m.v2.y)+(source->y*m.v1.y))+(m.v0.y*source->x))+m.v3.y);
        dest->z=((((m.v2.z*source->z)+(source->x*m.v0.z))+(source->y*m.v1.z))+m.v3.z);
        source=reinterpret_cast<const UMath::Vector3*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
        dest=reinterpret_cast<UMath::Vector3*>(reinterpret_cast<unsigned char*>(dest)+destStride);
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector3* source,UMath::Vector3* dest) const
{
    if (!num) return;
    if (source==dest) {
        do {
            UMath::Vector3 tmp;
            tmp.x = ((((source->y*m.v1.x)+(m.v2.x*source->z))+(m.v0.x*source->x))+m.v3.x);
            tmp.y = ((((m.v2.y*source->z)+(source->y*m.v1.y))+(m.v0.y*source->x))+m.v3.y);
            tmp.z = ((((m.v0.z*source->x)+(m.v2.z*source->z))+(source->y*m.v1.z))+m.v3.z);
            *dest = tmp;
            ++source;
            ++dest;
        } while (--num);
        return;
    }
    do {
        dest->x=((((source->x*m.v0.x)+(m.v2.x*source->z))+(source->y*m.v1.x))+m.v3.x);
        dest->y=((((m.v2.y*source->z)+(m.v1.y*source->y))+(source->x*m.v0.y))+m.v3.y);
        dest->z=((((m.v0.z*source->x)+(source->z*m.v2.z))+(source->y*m.v1.z))+m.v3.z);
        ++source;
        ++dest;
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector4* source,unsigned int sourceStride,UMath::Vector4* dest,unsigned int destStride) const
{
    if (!num) return;
    if (!sourceStride) sourceStride = sizeof(*source);
    if (!destStride) destStride = sizeof(*dest);
    if (source==dest) {
        do {
            UMath::Vector4 tmp;
            tmp.x = ((((source->z*m.v2.x)+(m.v3.x*source->w))+(m.v0.x*source->x))+(source->y*m.v1.x));
            tmp.y = ((((m.v0.y*source->x)+(m.v1.y*source->y))+(m.v3.y*source->w))+(source->z*m.v2.y));
            tmp.z = ((((source->z*m.v2.z)+(m.v0.z*source->x))+(m.v1.z*source->y))+(source->w*m.v3.z));
            tmp.w = ((((m.v3.w*source->w)+(source->z*m.v2.w))+(m.v0.w*source->x))+(source->y*m.v1.w));
            *dest = tmp;
            source=reinterpret_cast<const UMath::Vector4*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
            dest=reinterpret_cast<UMath::Vector4*>(reinterpret_cast<unsigned char*>(dest)+destStride);
        } while (--num);
        return;
    }
    do {
        dest->x=((((source->w*m.v3.x)+(source->x*m.v0.x))+(source->y*m.v1.x))+(source->z*m.v2.x));
        dest->y=((((source->w*m.v3.y)+(m.v2.y*source->z))+(m.v0.y*source->x))+(m.v1.y*source->y));
        dest->z=((((source->y*m.v1.z)+(source->w*m.v3.z))+(source->z*m.v2.z))+(m.v0.z*source->x));
        dest->w=((((m.v0.w*source->x)+(m.v2.w*source->z))+(m.v3.w*source->w))+(source->y*m.v1.w));
        source=reinterpret_cast<const UMath::Vector4*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
        dest=reinterpret_cast<UMath::Vector4*>(reinterpret_cast<unsigned char*>(dest)+destStride);
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector4* source,UMath::Vector4* dest) const
{
    if (!num) return;
    if (source==dest) {
        do {
            UMath::Vector4 tmp;
            tmp.x = ((((m.v3.x*source->w)+(m.v1.x*source->y))+(m.v0.x*source->x))+(m.v2.x*source->z));
            tmp.y = ((((m.v3.y*source->w)+(m.v2.y*source->z))+(m.v0.y*source->x))+(source->y*m.v1.y));
            tmp.z = ((((m.v1.z*source->y)+(m.v3.z*source->w))+(m.v2.z*source->z))+(m.v0.z*source->x));
            tmp.w = ((((source->z*m.v2.w)+(m.v0.w*source->x))+(m.v1.w*source->y))+(m.v3.w*source->w));
            *dest = tmp;
            ++source;
            ++dest;
        } while (--num);
        return;
    }
    do {
        dest->x=((((source->x*m.v0.x)+(m.v3.x*source->w))+(m.v2.x*source->z))+(m.v1.x*source->y));
        dest->y=((((m.v0.y*source->x)+(m.v3.y*source->w))+(m.v2.y*source->z))+(source->y*m.v1.y));
        dest->z=((((m.v1.z*source->y)+(source->x*m.v0.z))+(m.v3.z*source->w))+(m.v2.z*source->z));
        dest->w=((((source->w*m.v3.w)+(source->z*m.v2.w))+(m.v0.w*source->x))+(m.v1.w*source->y));
        ++source;
        ++dest;
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector3* source,unsigned int sourceStride,UMath::Vector4* dest,unsigned int destStride) const
{
    if (!num) return;
    if (!sourceStride) sourceStride = sizeof(*source);
    if (!destStride) destStride = sizeof(*dest);
    do {
        dest->x=((((m.v1.x*source->y)+(m.v0.x*source->x))+(source->z*m.v2.x))+m.v3.x);
        dest->y=((((m.v0.y*source->x)+(m.v2.y*source->z))+(source->y*m.v1.y))+m.v3.y);
        dest->z=((((m.v0.z*source->x)+(m.v2.z*source->z))+(source->y*m.v1.z))+m.v3.z);
        dest->w=((((m.v0.w*source->x)+(m.v2.w*source->z))+(source->y*m.v1.w))+m.v3.w);
        source=reinterpret_cast<const UMath::Vector3*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
        dest=reinterpret_cast<UMath::Vector4*>(reinterpret_cast<unsigned char*>(dest)+destStride);
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector3* source,UMath::Vector4* dest) const
{
    if (!num) return;
    do {
        dest->x=static_cast<float>(((((static_cast<long double>(m.v2.x)*source->z)+(static_cast<long double>(m.v0.x)*source->x))+(static_cast<long double>(source->y)*m.v1.x))+m.v3.x));
        dest->y=static_cast<float>(((((static_cast<long double>(m.v2.y)*source->z)+(static_cast<long double>(m.v1.y)*source->y))+(static_cast<long double>(m.v0.y)*source->x))+m.v3.y));
        dest->z=static_cast<float>(((((static_cast<long double>(m.v2.z)*source->z)+(static_cast<long double>(m.v1.z)*source->y))+(static_cast<long double>(m.v0.z)*source->x))+m.v3.z));
        dest->w=static_cast<float>(((((static_cast<long double>(m.v2.w)*source->z)+(static_cast<long double>(m.v1.w)*source->y))+(static_cast<long double>(m.v0.w)*source->x))+m.v3.w));
        ++source;
        ++dest;
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector4* source,unsigned int sourceStride,UMath::Vector3* dest,unsigned int destStride) const
{
    if (!num) return;
    if (!sourceStride) sourceStride = sizeof(*source);
    if (!destStride) destStride = sizeof(*dest);
    do {
        dest->x=((((m.v1.x*source->y)+(m.v2.x*source->z))+(m.v0.x*source->x))+(source->w*m.v3.x));
        dest->y=((((source->z*m.v2.y)+(m.v0.y*source->x))+(m.v1.y*source->y))+(m.v3.y*source->w));
        dest->z=((((m.v1.z*source->y)+(m.v3.z*source->w))+(m.v2.z*source->z))+(m.v0.z*source->x));
        source=reinterpret_cast<const UMath::Vector4*>(reinterpret_cast<const unsigned char*>(source)+sourceStride);
        dest=reinterpret_cast<UMath::Vector3*>(reinterpret_cast<unsigned char*>(dest)+destStride);
    } while (--num);
}

void Transform::TransformPoints(unsigned int num,const UMath::Vector4* source,UMath::Vector3* dest) const
{
    if (!num) return;
    do {
        dest->x=((((source->z*m.v2.x)+(m.v3.x*source->w))+(m.v1.x*source->y))+(m.v0.x*source->x));
        dest->y=((((m.v3.y*source->w)+(m.v2.y*source->z))+(m.v0.y*source->x))+(source->y*m.v1.y));
        dest->z=((((m.v0.z*source->x)+(m.v1.z*source->y))+(source->z*m.v2.z))+(source->w*m.v3.z));
        ++source;
        ++dest;
    } while (--num);
}


// Native shared float at008EE528; provisional source spelling recorded in the naming database.
// Original initialized bytes DB0FC940; six actual BuildSRT FLD operands use
// this one mutable cell. Existing temporary name R22_RENDER_T0169 is retained.
float TransformRadiansPerTurn=6.2831854820251465f;

void Transform::BuildSRT(float sx,float sy,float sz,float rx,float ry,float rz,float tx,float ty,float tz)
{
    rx=static_cast<float>(rx*0.0027777778450399637f);
    ry=static_cast<float>(ry*0.0027777778450399637f);
    rz=static_cast<float>(rz*0.0027777778450399637f);
    const float sinX=bSin(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*rx*10430.3779296875f)));
    const float cosX=bCos(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*rx*10430.3779296875f)));
    const float sinY=bSin(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*ry*10430.3779296875f)));
    const float cosY=bCos(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*ry*10430.3779296875f)));
    const float sinZ=bSin(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*rz*10430.3779296875f)));
    const float cosZ=bCos(static_cast<unsigned short>(static_cast<int>(TransformRadiansPerTurn*rz*10430.3779296875f)));
    const float firstProduct=static_cast<float>(cosY)*cosZ;
    m.v0.w=0.0f;
    m.v0.x=static_cast<float>(firstProduct*sx);
    m.v0.y=static_cast<float>((static_cast<float>(sinZ)*cosY)*sx);
    m.v0.z=static_cast<float>(-(static_cast<float>(sinY)*sx));
    const float yzProduct=static_cast<float>(sinY)*cosZ;
    m.v1.x=static_cast<float>((static_cast<float>(sinX)*yzProduct-static_cast<float>(sinZ)*cosX)*sy);
    const float zyProduct=sinZ*sinY;
    const float secondProduct=zyProduct*sinX+cosZ*cosX;
    m.v1.w=0.0f; m.v2.w=0.0f;
    m.v3.x=tx; m.v3.y=ty; m.v3.z=tz; m.v3.w=1.0f;
    m.v1.y=static_cast<float>(secondProduct*sy);
    m.v1.z=static_cast<float>((static_cast<float>(cosY)*sinX)*sy);
    m.v2.x=static_cast<float>((yzProduct*cosX+static_cast<float>(sinZ)*sinX)*sz);
    m.v2.y=static_cast<float>((zyProduct*cosX-cosZ*sinX)*sz);
    m.v2.z=static_cast<float>((static_cast<float>(cosY)*cosX)*sz);
}
}

namespace EAGL4 {
// Automatic SDK value operations. One named64-byte matrix, no extra state.
// The native default constructor leaves every matrix word untouched.
Transform::Transform() {}
Transform::Transform(const Transform& other) : m(other.m) {}
Transform& Transform::operator=(const Transform& other)
{ m=other.m;return *this; }
}

// Complete native animation evaluation providers
#include "AnimationEvaluation.hpp"
#include "MemoryPoolManager.h"
#include "ScratchBuffer.h"
using namespace EAGL4Anim;

namespace EAGL4 {
void Transform::BuildRotate(float angle,float axisx,float axisy,float axisz)
{
    const float radians=static_cast<float>(static_cast<float>(angle)*0.01745329238474369f);
    if (radians==0.0f) { BuildIdentity();return; }
    const float sine=std::sin(static_cast<double>(radians)),cosine=std::cos(static_cast<double>(radians));
    const float length=std::sqrt(static_cast<double>(axisx)*axisx+static_cast<float>(axisy)*axisy+static_cast<float>(axisz)*axisz);
    const float x=axisx/length;
    const float y=static_cast<float>(axisy/length),z=static_cast<float>(axisz/length);
    const float inverse=1.0f-cosine;
    const float iy=static_cast<float>(inverse*y),iz=static_cast<float>(inverse*z);
    const float sx=static_cast<float>(sine*x),sy=static_cast<float>(sine*y),sz=static_cast<float>(sine*z);
    m.v0.x=static_cast<float>(inverse*x*x+cosine);m.v0.y=static_cast<float>(inverse*x*y+sz);m.v0.z=static_cast<float>(inverse*x*z-sy);m.v0.w=0;
    m.v1.x=static_cast<float>(iy*x-sz);m.v1.y=static_cast<float>(static_cast<float>(iy)*y+cosine);m.v1.z=static_cast<float>(static_cast<float>(iy)*z+sx);m.v1.w=0;
    m.v2.x=static_cast<float>(iz*x+sy);m.v2.y=static_cast<float>(static_cast<float>(iz)*y-sx);m.v2.z=static_cast<float>(static_cast<float>(iz)*z+cosine);m.v2.w=0;
    m.v3.x=m.v3.y=m.v3.z=0;m.v3.w=1;
}
}

namespace EAGL4 {
float Transform::Invert(const Transform& input,Transform& output)
{
    const float matrix[4][4]={
        {input.m.v0.x,input.m.v0.y,input.m.v0.z,input.m.v0.w},
        {input.m.v1.x,input.m.v1.y,input.m.v1.z,input.m.v1.w},
        {input.m.v2.x,input.m.v2.y,input.m.v2.z,input.m.v2.w},
        {input.m.v3.x,input.m.v3.y,input.m.v3.z,input.m.v3.w}};
    double cofactors[4][4];
    for (int row=0;row<4;++row) for (int column=0;column<4;++column)
    {
        double minor[3][3];int r=0;
        for (int sourceRow=0;sourceRow<4;++sourceRow) if (sourceRow!=row)
        {
            int c=0;for (int sourceColumn=0;sourceColumn<4;++sourceColumn) if (sourceColumn!=column) minor[r][c++]=matrix[sourceRow][sourceColumn];++r;
        }
        const double determinant=minor[0][0]*(minor[1][1]*minor[2][2]-minor[1][2]*minor[2][1])
            +minor[0][1]*(minor[1][2]*minor[2][0]-minor[1][0]*minor[2][2])
            +minor[0][2]*(minor[1][0]*minor[2][1]-minor[1][1]*minor[2][0]);
        cofactors[row][column]=((row+column)&1) ? -determinant : determinant;
    }
    const double determinant=matrix[0][0]*cofactors[0][0]+matrix[0][1]*cofactors[0][1]+matrix[0][2]*cofactors[0][2]+matrix[0][3]*cofactors[0][3];
    if (determinant<9.999999747378752e-06f && determinant>-9.999999747378752e-06f) return static_cast<float>(determinant);
    const double reciprocal=1.0/determinant;
    output.m.v0.x=static_cast<float>(cofactors[0][0]*reciprocal);output.m.v0.y=static_cast<float>(cofactors[1][0]*reciprocal);output.m.v0.z=static_cast<float>(cofactors[2][0]*reciprocal);output.m.v0.w=static_cast<float>(cofactors[3][0]*reciprocal);
    output.m.v1.x=static_cast<float>(cofactors[0][1]*reciprocal);output.m.v1.y=static_cast<float>(cofactors[1][1]*reciprocal);output.m.v1.z=static_cast<float>(cofactors[2][1]*reciprocal);output.m.v1.w=static_cast<float>(cofactors[3][1]*reciprocal);
    output.m.v2.x=static_cast<float>(cofactors[0][2]*reciprocal);output.m.v2.y=static_cast<float>(cofactors[1][2]*reciprocal);output.m.v2.z=static_cast<float>(cofactors[2][2]*reciprocal);output.m.v2.w=static_cast<float>(cofactors[3][2]*reciprocal);
    output.m.v3.x=static_cast<float>(cofactors[0][3]*reciprocal);output.m.v3.y=static_cast<float>(cofactors[1][3]*reciprocal);output.m.v3.z=static_cast<float>(cofactors[2][3]*reciprocal);output.m.v3.w=static_cast<float>(cofactors[3][3]*reciprocal);
    return static_cast<float>(determinant);
}
}
