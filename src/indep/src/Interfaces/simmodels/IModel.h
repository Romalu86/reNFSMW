#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UCollections.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UMath.h"
#include "../../../libs/support/utility/UCrc.h"
#include "../simables/ICause.h"
#include "../../Main/EventSequencer.h"
namespace CollisionGeometry { struct Bounds; }
namespace Attrib { class Instance; class Collection; }
class ISimable;
struct HMODEL__;
typedef HMODEL__* HMODEL;

typedef unsigned int WUID;
class IModel : public UTL::COM::IUnknown,
               public UTL::Collections::Instanceable<HMODEL,IModel,2296>,
               public UTL::Collections::Listable<IModel,2296> {
public:
    class Enumerator { public: virtual bool OnModel(IModel* model)=0; };
    static void* _IHandle();
    virtual void OnProcessFrame(float dT)=0;
    virtual UCrc32 GetPartName() const=0;
    virtual WUID GetWorldID() const=0;
    virtual void SetCausality(HCAUSE from,float timeValue)=0;
    virtual HCAUSE GetCausality() const=0;
    virtual float GetCausalityTime() const=0;
    virtual EventSequencer::IEngine* GetEventSequencer()=0;
    virtual ISimable* GetSimable() const=0;
    virtual bool IsHidden() const=0;
    virtual void HideModel()=0;
    virtual bool InView() const=0;
    virtual float DistanceToView() const=0;
    virtual void GetLinearVelocity(UMath::Vector3& vector) const=0;
    virtual void GetAngularVelocity(UMath::Vector3& velocity) const=0;
    virtual void GetTransform(UMath::Matrix4& matrix) const=0;
    virtual const CollisionGeometry::Bounds* GetCollisionGeometry() const=0;
    virtual const Attrib::Instance& GetAttributes() const=0;
    virtual Enumerator* EnumerateChildren(Enumerator* enumerator) const=0;
    virtual IModel* GetChildModel(UCrc32 name) const=0;
    virtual IModel* GetRootModel() const=0;
    virtual bool IsRootModel() const=0;
    virtual IModel* GetParentModel() const=0;
    virtual IModel* SpawnModel(UCrc32 modelKey,UCrc32 textureKey,UCrc32 attributes)=0;
    virtual void ReleaseModel()=0;
    virtual void ReleaseChildModels()=0;
    virtual void HidePart(const UCrc32& partKey)=0;
    virtual void ShowPart(const UCrc32& partKey)=0;
    virtual bool IsPartVisible(const UCrc32& partKey) const=0;
    virtual void PlayEffect(UCrc32 id,const Attrib::Collection* effect,const UMath::Vector3& position,const UMath::Vector3& magnitude,bool relative)=0;
    virtual void StopEffect(UCrc32 identifire)=0;
    virtual void StopEffects()=0;
protected:
    explicit IModel(UTL::COM::Object* object);
    virtual ~IModel();
private:
    IModel(const IModel& model);
    IModel& operator=(const IModel& other);
};

inline void* IModel::_IHandle() { return reinterpret_cast<void*>(&IModel::_IHandle); }

inline IModel::IModel(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IModel::~IModel() {}
