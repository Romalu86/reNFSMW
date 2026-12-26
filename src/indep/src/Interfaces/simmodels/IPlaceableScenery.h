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
    virtual bool Place(const UMath::Matrix4& transform,bool snap_to_ground)=0;
    virtual void Destroy()=0;
    static IPlaceableScenery* CreateInstance(const char* name,unsigned int attributes);
protected:
    IPlaceableScenery(UTL::COM::Object* object);
    virtual ~IPlaceableScenery();
private:
    IPlaceableScenery(const IPlaceableScenery& placeableScenery);
    IPlaceableScenery& operator=(const IPlaceableScenery& other);
};

inline void* IPlaceableScenery::_IHandle() { return reinterpret_cast<void*>(&IPlaceableScenery::_IHandle); }

inline IPlaceableScenery::IPlaceableScenery(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}

inline IPlaceableScenery::~IPlaceableScenery() {}
