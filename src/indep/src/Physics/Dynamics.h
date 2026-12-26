#pragma once
#include "../../libs/support/utility/UMath.h"
namespace Dynamics {
class IEntity {
public:

    virtual const UMath::Vector3& GetPosition() const=0;
    virtual void SetPosition(const UMath::Vector3& position)=0;
    virtual const UMath::Vector3& GetAngularVelocity() const=0;
    virtual void SetAngularVelocity(const UMath::Vector3& value)=0;
    virtual const UMath::Vector3& GetLinearVelocity() const=0;
    virtual void SetLinearVelocity(const UMath::Vector3& value)=0;
    virtual const UMath::Matrix4& GetRotation() const=0;
    virtual void SetRotation(const UMath::Matrix4& mat)=0;
    virtual const UMath::Vector4& GetOrientation() const=0;
    virtual void SetOrientation(const UMath::Vector4& vector)=0;
    virtual const UMath::Vector3& GetPrincipalInertia() const=0;
    virtual float GetMass() const=0;
    virtual const UMath::Vector3& GetCenterOfGravity() const=0;
    virtual bool IsImmobile() const=0;
};
}
