#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"
#include "../../../libs/support/utility/UMath.h"
class IPlaceableScenery : public UTL::COM::IUnknown,
                         public UTL::Collections::Countable<IPlaceableScenery>
{
public:
    static void* _IHandle();
    virtual void PickUp()=0;
    virtual bool Place(const UMath::Matrix4&,bool)=0;
    virtual void Destroy()=0;
    static IPlaceableScenery* CreateInstance(const char*,unsigned int);
protected:
    IPlaceableScenery(UTL::COM::Object*);
    virtual ~IPlaceableScenery();
private:
    IPlaceableScenery(const IPlaceableScenery&);
    IPlaceableScenery& operator=(const IPlaceableScenery&);
};


inline void* IPlaceableScenery::_IHandle() { return reinterpret_cast<void*>(&IPlaceableScenery::_IHandle); }


inline IPlaceableScenery::IPlaceableScenery(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IPlaceableScenery::~IPlaceableScenery() {}
