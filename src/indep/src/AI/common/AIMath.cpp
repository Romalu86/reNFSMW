#include "../AIMath.h"
#include <cmath>

// PC 0040B1B0. The step, accumulated time and heading remain in x87
// registers; projected velocity and each destination coordinate store float.
void AI::Math::PredictPosition(float predictTime,const UMath::Vector3& position,const UMath::Vector3& vfwd,float yaw,const UMath::Vector3& linearVelocity,float angularVelocity,UMath::Vector3& result)
{
    float step=(predictTime)*0.1f;
    if(!(step>0.1f)) step=0.1f;
    result=position;
    float velZ=static_cast<float>(
        ((vfwd.z)*linearVelocity.z+(vfwd.y)*linearVelocity.y)+
        (vfwd.x)*linearVelocity.x);
    float theta=yaw;
    long double elapsed=step;
    if(elapsed<predictTime) {
        const long double turnStep=step*angularVelocity;
        do {
            theta+=turnStep;
            const long double angle=theta*1.0f;
            result.x=static_cast<float>((std::sin(angle)*velZ)*step+result.x);
            result.z=static_cast<float>((std::cos(angle)*velZ)*step+result.z);
            result.y=static_cast<float>(step*linearVelocity.y+result.y);
            elapsed+=step;
        } while(elapsed<predictTime);
    }
}

// Original external UEALibs boundary F01947; no dependency implementation here.
extern "C" float rsqrt(float);

bool AI::Math::SegmentSphereIntersect(const UMath::Vector3& p0,
    const UMath::Vector3& p1,const UMath::Vector3& cen,float radius,
    UMath::Vector3& IntersectPoint)
{
    UMath::Vector3 d;
    d.x=static_cast<float>((p1.x)-p0.x);
    d.y=static_cast<float>((p1.y)-p0.y);
    float d_z=(p1.z)-p0.z;
    d.z=static_cast<float>(d_z);
    float length_squared_extended=(d_z*d.z+
        (d.y)*d.y)+(d.x)*d.x;
    float length_squared=static_cast<float>(length_squared_extended);
    if(length_squared_extended<0.004999999888241291046142578125f)
        return false;
    float b=static_cast<float>(2.0L*(
        (((p0.y)-cen.y)*d.y+
         ((p0.x)-cen.x)*d.x)+
         ((p0.z)-cen.z)*d.z));
    float c=((((((cen.x)*cen.x+
        (cen.y)*cen.y)+
        (p0.y)*p0.y)+
        (cen.z)*cen.z)+
        (p0.z)*p0.z)+
        (p0.x)*p0.x)-
        2.0L*(((p0.y)*cen.y+
        (p0.x)*cen.x)+(p0.z)*cen.z)-
        (radius)*radius;
    float D=static_cast<float>((b)*b-
        (c*length_squared)*4.0f);
    if(D<0.0f)
        return false;
    float t_extended=(-(b)-rsqrt(D))/
        ((length_squared)+length_squared);
    float t=static_cast<float>(t_extended);
    if(t_extended<0.0f || t>1.0f)
        return false;
    IntersectPoint.x=static_cast<float>((t)*d.x+p0.x);
    IntersectPoint.y=static_cast<float>((t)*d.y+p0.y);
    IntersectPoint.z=static_cast<float>((t)*d.z+p0.z);
    return true;
}

float AI::Math::FloatSpring::Integrate(float newvalue,float dT)
{
    const long double velocity=((static_cast<float>(newvalue)-mX)*mC*dT+mV)-
                               static_cast<float>(mV)*mD*dT;
    mV=static_cast<float>(velocity);
    const long double position=velocity*dT+mX;
    mX=static_cast<float>(position);
    return static_cast<float>(position);
}

void AI::Math::PcRotateDirectionTurnsY(float turns,const UMath::Vector3& source,UMath::Vector3& destination)
{
    const float phase=static_cast<float>(turns)*6.2831854820251465f;
    const float cosine=static_cast<float>(std::cos(phase));
    const float sine=std::sin(phase);
    const float z=static_cast<float>(cosine)*source.z+sine*source.x;
    const float x=static_cast<float>(cosine)*source.x-sine*source.z;
    destination.x=static_cast<float>(x);
    destination.z=static_cast<float>(z);
    destination.y=source.y;
}

UMath::Vector3* AI::Math::PcConvertXYZToZNegXY(const UMath::Vector3& source,UMath::Vector3& destination)
{
    const float x=-source.x;
    const float z=source.z;
    const float y=source.y;
    destination.x=z;
    destination.y=x;
    destination.z=y;
    return &destination;
}

UMath::Vector3* AI::Math::PcConvertXYZToNegYZX(const UMath::Vector3& source,UMath::Vector3& destination)
{
    const float z=source.z;
    const float x=source.x;
    const float y=-source.y;
    destination.x=y;
    destination.y=z;
    destination.z=x;
    return &destination;
}

float AI::Math::PcPursuitDirectionPhase(float first,float second)
{
    if(first>0.0f) {
        if(second>0.0f) {
            if(first>second) return static_cast<float>(static_cast<float>(second)/first);
            return static_cast<float>(2.0f-static_cast<float>(first)/second);
        }
        if(-second<first) return static_cast<float>(static_cast<float>(second)/first);
        return static_cast<float>(-2.0f-static_cast<float>(first)/second);
    }
    if(second>0.0f) {
        if(-first>second) return static_cast<float>(static_cast<float>(second)/first+4.0f);
        return static_cast<float>(2.0f-static_cast<float>(first)/second);
    }
    if(-second<-first) return static_cast<float>(static_cast<float>(second)/first-4.0f);
    return static_cast<float>(-2.0f-static_cast<float>(first)/second);
}

float* AI::Math::PcSubtractVectorComponents(float* destination,const float* first,const float* second)
{
    __declspec(align(16)) UMath::Vector3 delta;
    delta.x=first[0]-second[0];
    delta.y=first[1]-second[1];
    delta.z=first[2]-second[2];
    destination[0]=delta.x;
    destination[1]=delta.y;
    destination[2]=delta.z;
    return destination;
}
