#pragma once
#include "../../../libs/support/utility/UVector.h"
namespace Dynamics { namespace Aero {
// Original raw24:01442708. No own storage beyond UVector3.
struct Drag : public UVector3
{
    Drag(const UVector3& velocity,const UVector3& coefficient,const UVector3& area,float density);
};
} }


inline Dynamics::Aero::Drag::Drag(const UVector3& velocity, const UVector3& coefficient, const UVector3& area, float density)
    : UVector3()
{
    const long double vx=velocity.x,vy=velocity.y,vz=velocity.z;
    const float squared=static_cast<float>((vx*vx+vy*vy)+vz*vz);
    const long double magnitude=rsqrt(squared);
    x=static_cast<float>(static_cast<long double>(velocity.x)*area.x);
    y=static_cast<float>(static_cast<long double>(area.y)*velocity.y);
    z=static_cast<float>(static_cast<long double>(area.z)*velocity.z);
    x=static_cast<float>(static_cast<long double>(coefficient.x)*x);
    y=static_cast<float>(static_cast<long double>(coefficient.y)*y);
    z=static_cast<float>(static_cast<long double>(coefficient.z)*z);
    const long double scale=(magnitude*density)*-0.5f;
    x=static_cast<float>(scale*x);y=static_cast<float>(scale*y);z=static_cast<float>(scale*z);
}
