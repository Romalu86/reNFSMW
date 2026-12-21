#pragma once
#include "../interfaces/simactivities/IVehicleCache.h"
#include "../../libs/support/utility/UStandard.h"

// Original declaration, FDR30 017BB884. Native IVehicleCache starts at0,
// Object at8, mSelectionIndex at24, vector at28, and collision strings at44/48.
// The native slot at vtable+4 is represented by the proved PC name method.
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

// PC 00758FF0..00758FF8; original own header procedure 018D06B8.
inline eVehicleCacheResult DebugVehicleSelection::OnQueryVehicleCache(
    const IVehicle* removethis , const IVehicleCache* whosasking ) const
{
    return VCR_DONTCARE;
}

// PC 00759010..00759013; original own header procedure 018D0640.
inline void DebugVehicleSelection::OnRemovedVehicleCache(IVehicle* ivehicle )
{
}

// PC inline 0075AB19..0075AB1E; original own header line 25 in World_Service.
inline DebugVehicleSelection& DebugVehicleSelection::Get()
{
    return *mThis;
}


// Native00759000..00759006; installed IVehicleCache table008B50D8, entry+4.
inline const char* DebugVehicleSelection::PcGetVehicleCacheName() const
{
    return "DebugVehicleSelection";
}
