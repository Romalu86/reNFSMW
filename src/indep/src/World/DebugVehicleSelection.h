#pragma once
#include "../interfaces/simactivities/IVehicleCache.h"
#include "../../libs/support/utility/UStandard.h"

class DebugVehicleSelection : public UTL::COM::Object, public IVehicleCache
{
public:
    const char* PcGetVehicleCacheName() const ;
    DebugVehicleSelection();
    virtual ~DebugVehicleSelection();
    static void Init();
    static void DeInit();
    static bool IsEnabled();
    static DebugVehicleSelection& Get();
    void Service();
    void DebugDisplay();
    void ReportCollision(const char* objectname, const char* surfacename);
    eVehicleCacheResult OnQueryVehicleCache(const IVehicle* removethis,
                                           const IVehicleCache* whosasking) const ;
    void OnRemovedVehicleCache(IVehicle* ivehicle) ;

private:
    void InitSelectionList();
    bool SwitchPlayerVehicle(const char* attribname);
    unsigned int mSelectionIndex;
    UTL::Std::vector<const char*, _type_vector> mSelectionList;
    static DebugVehicleSelection* mThis;
    static bool mOnOff;
    const char* mCollisionObject;
    const char* mCollisionSurface;
};

inline eVehicleCacheResult DebugVehicleSelection::OnQueryVehicleCache(
    const IVehicle* removethis , const IVehicleCache* whosasking ) const
{
    return VCR_DONTCARE;
}

inline void DebugVehicleSelection::OnRemovedVehicleCache(IVehicle* ivehicle )
{
}

inline DebugVehicleSelection& DebugVehicleSelection::Get()
{
    return *mThis;
}

inline const char* DebugVehicleSelection::PcGetVehicleCacheName() const
{
    return "DebugVehicleSelection";
}
