#include "../../../libs/support/utility/UMath.h"
#include "../../interfaces/IBody.h"
#include <cmath>

extern "C" float rsqrt(float x);

void LineSegSeperation(UMath::Vector3& result, const UMath::Vector3& h1,
                      const UMath::Vector3& t1, const UMath::Vector3& h2,
                      const UMath::Vector3& t2);

namespace AISteer {

void Pursuit(UMath::Vector3& result, const UMath::Vector3& myPos,
             const UMath::Vector3& myVel , const UMath::Vector3& targetPos,
             const UMath::Vector3& targetVel)
{
    UMath::Vector3 future;
    const double x=targetVel.x;
    future.x = x + targetPos.x;
    const double y=targetVel.y;
    future.y = y + targetPos.y;
    const double z=targetVel.z;
    future.z = z + targetPos.z;
    result.x = future.x - myPos.x;
    result.y = future.y - myPos.y;
    result.z = future.z - myPos.z;
}

void Separation(UMath::Vector3& result, const UMath::Vector3& myHead,
                const UMath::Vector3& myTail, float myRadius,
                const UMath::Vector3& otherHead, const UMath::Vector3& otherTail,
                float otherRadius)
{
    UMath::Vector3 seperation;
    LineSegSeperation(seperation, myHead, myTail, otherHead, otherTail);
    const float distance2 =
        (static_cast<float>(seperation.z) * seperation.z +
         static_cast<float>(seperation.x) * seperation.x) +
         static_cast<float>(seperation.y) * seperation.y;
    const float combinedRadius = static_cast<float>(myRadius) + otherRadius;
    const float r2 = static_cast<float>(combinedRadius * combinedRadius);
    float weight = distance2 * std::sqrt(distance2);
    if (!(weight > 0.100000001490116119384765625f)) weight = 0.100000001490116119384765625f;
    weight = r2 / weight;
    result.x = static_cast<float>(static_cast<float>(seperation.x) * weight + result.x);
    result.y = static_cast<float>(static_cast<float>(seperation.y) * weight + result.y);
    result.z = static_cast<float>(static_cast<float>(seperation.z) * weight + result.z);
}

void SetupCapsule(const IBody* body, UMath::Vector3& head, UMath::Vector3& tail, float& radius)
{
    UMath::Vector3 dimension;
    UMath::Matrix4 matrix;
    body->GetDimension(dimension);
    body->GetTransform(matrix);
    UMath::Vector3 position;
    position.x = matrix.v3.x;
    position.y = matrix.v3.y;
    position.z = matrix.v3.z;
    const float width = dimension.x;
    const float length = dimension.z;
    UMath::Vector3 axis;
    if (length > width) {
        axis.x = matrix.v2.x;
        axis.y = matrix.v2.y;
        axis.z = matrix.v2.z;
    } else {
        axis.x = matrix.v0.x;
        axis.y = matrix.v0.y;
        axis.z = matrix.v0.z;
    }
    const float a = length < width ? length : width;
    const float b = length > width ? length : width;
    const float width2 = static_cast<float>(a) * a;
    const float c = width2 / b;
    const float d = b - c;
    head.x = static_cast<float>(static_cast<float>(axis.x) * d + position.x);
    head.y = static_cast<float>(static_cast<float>(axis.y) * d + position.y);
    head.z = static_cast<float>(static_cast<float>(axis.z) * d + position.z);
    tail.x = static_cast<float>(static_cast<float>(axis.x) * -d + position.x);
    tail.y = static_cast<float>(static_cast<float>(axis.y) * -d + position.y);
    tail.z = static_cast<float>(static_cast<float>(axis.z) * -d + position.z);
    radius = rsqrt(static_cast<float>(c * c + width2));
}

float GetDesiredSpeedToTarget(float distToTarget, float targetSpeed)
{
    float result = static_cast<float>(distToTarget) * 0.5f + targetSpeed;
    if (distToTarget < 0.0f) {
        if (4.470300197601318359375f > result) result = 4.470300197601318359375f;
        return static_cast<float>(result);
    }
    const float desiredSpeed = static_cast<float>(result);
    result = static_cast<float>(targetSpeed) * 1.2000000476837158203125f;
    if (11.17574977874755859375f > result) result = 11.17574977874755859375f;
    return static_cast<float>(result < desiredSpeed ? result : desiredSpeed);
}
}

#include "../../world/WRoadNetwork.h"
#include "../../world/WCollisionMgr.h"
#include "../../world/WWorldMath.h"
#include "../../interfaces/IBody.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../Generated/attribsys/classes/pursuitlevels.h"
#include "../AIAction.h"
#include "../../Main/Event.h"
#include <new>
#include "../../interfaces/simentities/IPlayer.h"
#include "../AIAvoidable.h"
#include "../../Misc/Table.hpp"
#include "../../../bware/inc/bMath.hpp"
extern "C" float rsqrt(float x);
void PcNormalizeUMathVector3Threshold(const UMath::Vector3& source,UMath::Vector3& destination);
float PcNormalizeUMathVector3InPlace(UMath::Vector3& vector);
float PcDistanceUMathVector3(const UMath::Vector3& first,const UMath::Vector3& second);
float PcMagnitudeUMathVector3(const UMath::Vector3& vector);
unsigned int stringhash32(const char* k);
UMath::Matrix4 Util_GenerateMatrix(const UMath::Vector3& vec,const UMath::Vector3* InUp);
namespace AISteer {
void Seperation(UMath::Vector3& separation,IBody* my_body,IBody* target_body,float absolute,float relative);
void VehicleSeperation(UMath::Vector3& separation,IVehicle* myvehicle,const AIAvoidable::Neighbors& avoidList,float absolute,float relative);
void Ram(UMath::Vector3& result,const UMath::Vector3& myPos,float mySpeed,const UMath::Vector3& targetPos,const UMath::Vector3& targetVelocity);
void Separation(UMath::Vector3& result,const UMath::Vector3& myHead,const UMath::Vector3& myTail,float myRadius,const UMath::Vector3& otherHead,const UMath::Vector3& otherTail,float otherRadius);
void SetupCapsule(const IBody* body,UMath::Vector3& head,UMath::Vector3& tail,float& radius);
}

#pragma inline_depth(0)
void AISteer::Ram(UMath::Vector3& result,const UMath::Vector3& position,float mySpeed,
                  const UMath::Vector3& targetPos,const UMath::Vector3& targetVelocity)
{
    const float horizontal_speed=std::sqrt((targetVelocity.z)*targetVelocity.z+
        (targetVelocity.x)*targetVelocity.x);
    float time=0.0f;
    if (horizontal_speed>0.00001f) {
        const UMath::Vector3 forward={static_cast<float>(targetVelocity.x/horizontal_speed),0.0f,
            static_cast<float>(targetVelocity.z/horizontal_speed)};
        const UMath::Vector3 right={static_cast<float>(targetVelocity.z/horizontal_speed),0.0f,
            static_cast<float>(-(targetVelocity.x)/horizontal_speed)};
        const UMath::Vector3 separation={targetPos.x-position.x,targetPos.y-position.y,targetPos.z-position.z};
        const float along=((separation.z)*forward.z+
            (separation.y)*forward.y)+(separation.x)*forward.x;
        const float across=((separation.z)*right.z+
            (separation.y)*right.y)+(separation.x)*right.x;
        const float quadratic=static_cast<float>(horizontal_speed*horizontal_speed-(mySpeed)*mySpeed);
        const float linear=static_cast<float>(along*horizontal_speed);
        const float square=across*across+along*along;
        if (std::fabs(quadratic)>0.00001f) {
            const float discriminant=static_cast<float>((linear)*linear-square*quadratic);
            if (discriminant>=0.0f) {
                const float root=std::sqrt((discriminant));
                const float first=static_cast<float>((-(linear)-root)/quadratic);
                const float second=static_cast<float>((root-linear)/quadratic);
                if (first>=0.0f) time=second>=0.0f?(first<second?first:second):first;
                else if (second>=0.0f) time=second;
            }
        } else if (std::fabs(linear)>0.00001f) {
            const float linear_time=-square/((linear)*2.0f);
            if (linear_time>0.0f) time=static_cast<float>(linear_time);
        }
    }
    const UMath::Vector3 future={
        static_cast<float>((time)*targetVelocity.x+targetPos.x),
        static_cast<float>((time)*targetVelocity.y+targetPos.y),
        static_cast<float>((time)*targetVelocity.z+targetPos.z)};
    const UMath::Vector3 direction={future.x-position.x,future.y-position.y,future.z-position.z};
    const float magnitude_squared=static_cast<float>(((direction.z)*direction.z+
        (direction.z)*direction.z)+(direction.y)*direction.y);
    const float magnitude=std::sqrt((magnitude_squared));
    if (magnitude>0.00001f) {
        const float scale=mySpeed/magnitude;
        { const UMath::Vector3 value = {static_cast<float>(direction.x*scale),static_cast<float>(direction.y*scale),static_cast<float>(direction.z*scale)}; result = value; }
    } else result=UMath::Vector3::kZero;
}
#pragma inline_depth()

void LineSegSeperation(UMath::Vector3& result,const UMath::Vector3& h1,
                      const UMath::Vector3& t1,const UMath::Vector3& h2,const UMath::Vector3& t2)
{
    const UMath::Vector3 first={t1.x-h1.x,t1.y-h1.y,t1.z-h1.z};
    const UMath::Vector3 second={t2.x-h2.x,t2.y-h2.y,t2.z-h2.z};
    const UMath::Vector3 separation={h1.x-h2.x,h1.y-h2.y,h1.z-h2.z};
    const float first_length=static_cast<float>((static_cast<float>(first.z)*first.z+
        static_cast<float>(first.y)*first.y)+static_cast<float>(first.x)*first.x);
    const float common=static_cast<float>((static_cast<float>(first.z)*second.z+
        static_cast<float>(first.y)*second.y)+static_cast<float>(first.x)*second.x);
    const float second_length=static_cast<float>((static_cast<float>(second.z)*second.z+
        static_cast<float>(second.y)*second.y)+static_cast<float>(second.x)*second.x);
    const float first_distance=static_cast<float>((static_cast<float>(first.z)*separation.z+
        static_cast<float>(first.y)*separation.y)+static_cast<float>(first.x)*separation.x);
    const float second_distance=static_cast<float>((static_cast<float>(second.z)*separation.z+
        static_cast<float>(second.y)*separation.y)+static_cast<float>(second.x)*separation.x);
    const float determinant=static_cast<float>(static_cast<float>(first_length)*second_length-
        static_cast<float>(common)*common);
    long double first_numerator;
    float first_denominator=determinant;
    float second_numerator;
    float second_denominator=determinant;
    if (determinant<1.0e-20f) {
        first_numerator=0.0f;
        first_denominator=1.0f;
        second_numerator=second_distance;
        second_denominator=second_length;
    } else {
        first_numerator=static_cast<float>(common)*second_distance-
            static_cast<float>(second_length)*first_distance;
        second_numerator=static_cast<float>(static_cast<float>(first_length)*second_distance-
            static_cast<float>(common)*first_distance);
        if (first_numerator<0.0f) {
            first_numerator=0.0f;
            second_numerator=second_distance;
            second_denominator=second_length;
        } else if (first_numerator>determinant) {
            first_numerator=determinant;
            second_numerator=second_distance+common;
            second_denominator=second_length;
        }
    }
    if (second_numerator<0.0f) {
        second_numerator=0.0f;
        if (-first_distance<0.0f) first_numerator=0.0f;
        else if (-first_distance>first_length) first_numerator=first_denominator;
        else { first_numerator=-first_distance;first_denominator=first_length; }
    } else if (second_numerator>second_denominator) {
        second_numerator=second_denominator;
        const long double end_distance=static_cast<float>(common)-first_distance;
        if (end_distance<0.0f) first_numerator=0.0f;
        else if (end_distance>first_length) first_numerator=first_denominator;
        else { first_numerator=end_distance;first_denominator=first_length; }
    }
    const long double first_parameter=std::fabs(first_numerator)<1.0e-20f?0.0f:first_numerator/first_denominator;
    const long double second_parameter=std::fabs(second_numerator)<1.0e-20f?0.0f:
        static_cast<float>(second_numerator)/second_denominator;
    const UMath::Vector3 second_offset={static_cast<float>(second.x*second_parameter),
        static_cast<float>(second.y*second_parameter),static_cast<float>(second.z*second_parameter)};
    const float first_y=static_cast<float>(first.y*first_parameter);
    const float first_z=static_cast<float>(first.z*first_parameter);
    const float point_y=first_y+separation.y;
    const float point_z=first_z+separation.z;
    { const UMath::Vector3 value = {static_cast<float>(first.x*first_parameter+separation.x-second_offset.x),
        point_y-second_offset.y,point_z-second_offset.z}; result = value; }
}

#pragma inline_depth(0)
void AISteer::Seperation(UMath::Vector3& separation, IBody* my_body, IBody* target_body, float absolute, float prediction)
{
    UMath::Vector3 head,tail,otherHead,otherTail;
    float radius,otherRadius;
    SetupCapsule(my_body,head,tail,radius);
    SetupCapsule(target_body,otherHead,otherTail,otherRadius);
    Separation(separation,head,tail,radius,otherHead,otherTail,otherRadius);
    UMath::Vector3 v,w;
    target_body->GetLinearVelocity(w);
    my_body->GetLinearVelocity(v);
    const UMath::Vector3 a={(head.x+tail.x)*0.5f,(head.y+tail.y)*0.5f,(head.z+tail.z)*0.5f};
    const UMath::Vector3 b={(otherHead.x+otherTail.x)*0.5f,(otherHead.y+otherTail.y)*0.5f,
                            (otherHead.z+otherTail.z)*0.5f};
    const UMath::Vector3 relative={v.x-w.x,v.y-w.y,v.z-w.z};
    const float speed2=relative.z*relative.z+relative.y*relative.y+relative.x*relative.x;
    if (std::fabs(speed2)>0.00001f) {
        const float time=-((a.z-b.z)*relative.z+(a.y-b.y)*relative.y+(a.x-b.x)*relative.x)/speed2;
        if (time>0.05f) {
            const float dx=(a.x+v.x*time)-(b.x+w.x*time);
            const float dy=(a.y+v.y*time)-(b.y+w.y*time);
            const float dz=(a.z+v.z*time)-(b.z+w.z*time);
            const float divisor=time+(dz*dz+dy*dy+dx*dx)*0.5f;
            absolute+=prediction/(divisor*divisor);
        }
    }
    const float length=rsqrt(separation.x*separation.x+separation.y*separation.y+separation.z*separation.z);
    if (length>0.00001f) {
        const float limit=44.44444656f/length;
        const float factor=absolute<limit ? absolute : limit;
        separation.x*=factor;
        separation.y*=factor;
        separation.z*=factor;
    }
}
#pragma inline_depth()

void AISteer::VehicleSeperation(UMath::Vector3& separation, IVehicle* myvehicle,
                               const AIAvoidable::Neighbors& avoidList, float absolute, float relative)
{
    IBody* self=myvehicle->PcQueryInterface<IBody>();
    if (!self) return;
    for (AIAvoidable::Neighbors::const_iterator it=avoidList.begin(); it!=avoidList.end(); ++it) {
        AIAvoidable* item=*it;
        if (!item->mUnk) continue;
        IBody* body;
        IVehicle* other;
        const bool& hasBody=item->mUnk->PcQueryInterface(&body);
        if (!hasBody) continue;
        if (!item->mUnk) continue;
        const bool& hasVehicle=item->mUnk->PcQueryInterface(&other);
        if (!hasVehicle) continue;
        UMath::Vector3 avoid=UMath::Vector3::kZero;
        Seperation(avoid,self,body,absolute,relative);
        separation.x+=avoid.x;
        separation.y+=avoid.y;
        separation.z+=avoid.z;
    }
}
