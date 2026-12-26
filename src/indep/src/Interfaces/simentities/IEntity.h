#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../IAttachable.h"
#include "../simables/ISimable.h"
enum eEntityList { ENTITY_ALL=0, ENTITY_PLAYERS=1, ENTITY_AI=2, ENTITY_COPS=3, ENTITY_MAX=4 };
namespace Sim {
class Param;
class IEntity : public UTL::COM::IUnknown,
    public UTL::Collections::ListableSet<IEntity,8,eEntityList,ENTITY_MAX>,
    public UTL::COM::Factory<Param,IEntity,UCrc32> {
public:
    static void* _IHandle();
    virtual void AttachPhysics(ISimable* object)=0;
    virtual void DetachPhysics()=0;
    virtual ISimable* GetSimable() const=0;
    virtual const UMath::Vector3& GetPosition() const=0;
    virtual bool SetPosition(const UMath::Vector3& position)=0;
    virtual void Kill()=0;
    virtual bool Attach(UTL::COM::IUnknown* object)=0;
    virtual bool Detach(UTL::COM::IUnknown* object)=0;
    virtual const IAttachable::List* GetAttachments() const=0;
protected:
    IEntity(UTL::COM::Object* object);
    virtual ~IEntity();
private:
    IEntity(const IEntity& entity);
    IEntity& operator=(const IEntity& other);
};
}

inline void* Sim::IEntity::_IHandle() { return reinterpret_cast<void*>(&Sim::IEntity::_IHandle); }

inline Sim::IEntity::IEntity(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline Sim::IEntity::~IEntity() {}
