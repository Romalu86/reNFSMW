#pragma once
#include "FnDefaultAnimBank.h"
#include "AttributeId.h"
#include <cmath>
namespace EAGL4Anim {
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,float&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,unsigned short&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,short&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,int&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,unsigned int&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,char&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,unsigned char&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,char*&);
bool GetAttribute(FnDefaultAnimBank&,int,AttributeId,void*&);
}

namespace EAGL4Anim {
inline void FastQuatBlendF4(float w,const float* d0,const float* d1,float* out)
{
    const float dot=((d0[0]*d1[0]
                           +d0[2]*d1[2])
                           +d0[1]*d1[1])
                           +d1[3]*d0[3];
    if (dot>0.0f) {
        out[0]=static_cast<float>((d1[0]-d0[0])*w+d0[0]);
        out[1]=static_cast<float>((d1[1]-d0[1])*w+d0[1]);
        out[2]=static_cast<float>((d1[2]-d0[2])*w+d0[2]);
        out[3]=static_cast<float>((d1[3]-d0[3])*w+d0[3]);
    } else {
        out[0]=static_cast<float>(d0[0]-(d0[0]+d1[0])*w);
        out[1]=static_cast<float>(d0[1]-(d0[1]+d1[1])*w);
        out[2]=static_cast<float>(d0[2]-(d0[2]+d1[2])*w);
        out[3]=static_cast<float>(d0[3]-(d1[3]+d0[3])*w);
    }
    const float s=1.0f/std::sqrt(((out[1]*out[1]
                                     +out[3]*out[3])
                                     +out[0]*out[0])
                                     +out[2]*out[2]);
    out[0]=static_cast<float>(s*out[0]);
    out[1]=static_cast<float>(s*out[1]);
    out[2]=static_cast<float>(s*out[2]);
    out[3]=static_cast<float>(s*out[3]);
}
}
