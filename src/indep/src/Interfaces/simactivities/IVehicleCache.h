#pragma once
#include "../../../libs/support/utility/UCOM.h"
#include "../../../libs/support/utility/UListable.h"

class IVehicle;
enum eVehicleCacheResult
{
    VCR_WANT = 0,
    VCR_DONTCARE = 1
};

// Original FDR17 declaration 0x010B65B4. No PS2 padding is imported.
class IVehicleCache : public UTL::COM::IUnknown,
                      public UTL::Collections::Listable<IVehicleCache, 28>
{
public:
    static void* _IHandle();
    // Actual PC virtual entry+4, pure in0089187C; concrete bodies return class names.
    virtual const char* PcGetVehicleCacheName() const = 0;
    virtual eVehicleCacheResult OnQueryVehicleCache(const IVehicle* vehicle,
                                                   const IVehicleCache* cache) const = 0;
    virtual void OnRemovedVehicleCache(IVehicle* vehicle) = 0;
protected:
    IVehicleCache(UTL::COM::Object* object);
    virtual ~IVehicleCache();
};


inline void* IVehicleCache::_IHandle() { return reinterpret_cast<void*>(&IVehicleCache::_IHandle); }


inline IVehicleCache::IVehicleCache(UTL::COM::Object* object)
    : UTL::COM::IUnknown(object, _IHandle()) {}


inline IVehicleCache::~IVehicleCache() {}
