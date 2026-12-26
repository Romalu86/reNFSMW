#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UMath.h"
namespace Attrib { class Instance; }
class IBody : public UTL::COM::IUnknown {
public:
    static void* _IHandle();
    virtual void GetTransform(UMath::Matrix4& matrix) const=0;
    virtual void GetLinearVelocity(UMath::Vector3& vector) const=0;
    virtual void GetAngularVelocity(UMath::Vector3& velocity) const=0;
    virtual void GetDimension(UMath::Vector3& dim) const=0;
    virtual const Attrib::Instance& GetAttributes() const=0;
    virtual unsigned int GetWorldID() const=0;
protected:
    IBody(UTL::COM::Object* object);
    virtual ~IBody();
private:
    IBody(const IBody& body);
    IBody& operator=(const IBody& other);
};

inline void* IBody::_IHandle() { return reinterpret_cast<void*>(&IBody::_IHandle); }

inline IBody::IBody(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IBody::~IBody() {}
