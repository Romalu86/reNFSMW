#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UMath.h"
class ISceneryModel : public UTL::COM::IUnknown
{
public:
    static void* _IHandle();
    virtual bool GetSceneryTransform(UMath::Matrix4&) const=0;
    virtual void RestoreScene()=0;
    virtual unsigned int GetSpawnerID() const=0;
    virtual void WakeUp()=0;
    virtual bool IsExcluded(unsigned int) const=0;
protected:
    ISceneryModel(UTL::COM::Object*);
    virtual ~ISceneryModel();
private:
    ISceneryModel(const ISceneryModel&);
    ISceneryModel& operator=(const ISceneryModel&);
};


inline void* ISceneryModel::_IHandle() { return reinterpret_cast<void*>(&ISceneryModel::_IHandle); }


inline ISceneryModel::ISceneryModel(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline ISceneryModel::~ISceneryModel() {}
