#pragma once
#include "../../libs/support/utility/UMath.h"

float VU0_Atan2(float,float);
namespace AI { namespace Math {
bool SegmentSphereIntersect(const UMath::Vector3& p0,const UMath::Vector3& p1,const UMath::Vector3& cen,float radius,UMath::Vector3& IntersectPoint);
void PredictPosition(float predictTime,const UMath::Vector3& position,const UMath::Vector3& vfwd,float yaw,const UMath::Vector3& linearVelocity,float angularVelocity,UMath::Vector3& result);
void PredictPosition(float dT,const UMath::Vector3& position,const UMath::Matrix4& mat,const UMath::Vector3& linearVelocity,const UMath::Vector3& angularVelocity,UMath::Vector3& result);
class FloatSpring
{
public:
    FloatSpring(float omega, float zeta);
    float Integrate(float newvalue, float dT);
    float GetPosition() const;
    void SetPosition(float position);
private:
    float mX;
    float mV;
    float mC;
    float mD;
};
}}


inline AI::Math::FloatSpring::FloatSpring(float spring_k,float damper_k) : mX(0.0f),mV(0.0f),mC(spring_k),mD(damper_k) {}


inline float AI::Math::FloatSpring::GetPosition() const { return mX; }


inline void AI::Math::FloatSpring::SetPosition(float position) { mV=0.0f; mX=position; }

// PC 00410C50. Original own AIMath.h definition scope, lines86/88.
inline void AI::Math::PredictPosition(float dT,const UMath::Vector3& position,const UMath::Matrix4& mat,const UMath::Vector3& linearVelocity,const UMath::Vector3& angularVelocity,UMath::Vector3& result)
{
    PredictPosition(dT,position,reinterpret_cast<const UMath::Vector3&>(mat.v2),
        static_cast<float>(static_cast<long double>(VU0_Atan2(mat.v2.x,mat.v2.z))*6.283185482025146484375f),
        linearVelocity,angularVelocity.y,result);
}

namespace AI { namespace Math {
void PcRotateDirectionTurnsY(float turns,const UMath::Vector3& source,UMath::Vector3& destination);
UMath::Vector3* PcConvertXYZToZNegXY(const UMath::Vector3& source,UMath::Vector3& destination);
UMath::Vector3* PcConvertXYZToNegYZX(const UMath::Vector3& source,UMath::Vector3& destination);
float PcPursuitDirectionPhase(float first,float second);
float* PcSubtractVectorComponents(float* destination,const float* first,const float* second);
}}
