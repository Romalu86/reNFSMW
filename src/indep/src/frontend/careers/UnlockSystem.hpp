#pragma once
#include <cstring>
#include "../../misc/mwattribusertypes.h"
#include "../../physics/PhysicsUpgrades.hpp"
class CarPart;
namespace Attrib { namespace Gen { class gameplay; } }
enum eUnlockFilters { UNLOCK_QUICK_RACE = 1, UNLOCK_CAREER_MODE = 2, UNLOCK_ONLINE = 4, UNLOCK_BACKROOM = 10 };
enum eUnlockNewStatus { UNLOCK_IS_OLD = -1, UNLOCK_LEVEL_ANY = -2 };

struct UnlockDatum
{
    signed char CareerUnlockLevel, CareerIsNewPart, CareerTimesSeen, pad1;
    signed char QuickRaceUnlockLevel, QuickRaceIsNewPart, QuickRaceTimesSeen, pad2;
};
extern UnlockDatum TheUnlockData[57];
extern char gMaxPartLevels[57];
void DefaultUnlockData();
void UnlockUnlockableThing(eUnlockableEntity,unsigned int,int,const char*);
void MarkUnlockableThingSeen(eUnlockableEntity,unsigned int);
bool DoesCategoryHaveNewUnlock(eUnlockableEntity);
eUnlockableEntity MapCarPartToUnlockable(int,CarPart*);
eUnlockableEntity MapPerfPkgToUnlockable(Physics::Upgrades::Type);
const FECarPartInfo* LookupFEPartInfo(eUnlockableEntity,int);
eUnlockableEntity ConvertBigBangUpgradeAward(const char*);
void AwardUnlockUpgrade(Attrib::Gen::gameplay&);
class UnlockSystem
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity,int,int,bool);
    static bool IsCarPartUnlocked(eUnlockFilters,int,CarPart*,int,bool);
    static bool IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type,int,int,bool);
    static bool IsTrackUnlocked(eUnlockFilters,int,int);
    static bool IsCarUnlocked(eUnlockFilters,unsigned int,int);
    static bool IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int);
    static bool IsUnlockableNew(eUnlockFilters,eUnlockableEntity,int);
    static void ClearNewUnlock(eUnlockableEntity,unsigned int);
    static int GetPerfPackageCost(eUnlockFilters,Physics::Upgrades::Type,int,int);
    static int GetCarPartCost(eUnlockFilters,int,CarPart*,int);
    static int GetCarPartRep(eUnlockFilters,int,CarPart*,int);
    static bool IsEventAvailable(unsigned int);
    static bool IsUnlockableAvailable(unsigned int);
    static bool IsBonusCarAvailable(unsigned int);
    static bool IsBonusCarCEOnly(unsigned int);
};
class QuickRaceUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity,int,int,bool);
    static bool IsCarPartUnlocked(eUnlockFilters,int,CarPart*,int,bool);
    static bool IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type,int,int,bool);
    static bool IsTrackUnlocked(eUnlockFilters,int,int);
    static bool IsCarUnlocked(eUnlockFilters,unsigned int,int);
    static bool IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int,int);
};
class OnlineUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity,int,bool);
    static bool IsCarPartUnlocked(eUnlockFilters,int,CarPart*,bool);
    static bool IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type,int,bool);
    static bool IsTrackUnlocked(eUnlockFilters,int);
    static bool IsCarUnlocked(eUnlockFilters,unsigned int);
    static bool IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int);
};
class CareerUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity,int,bool);
    static bool IsCarPartUnlocked(eUnlockFilters,int,CarPart*,bool);
    static bool IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type,int,bool);
    static bool IsTrackUnlocked(eUnlockFilters,int);
    static bool IsCarUnlocked(eUnlockFilters,unsigned int);
    static bool IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int);
};
class FEMarkerManager
{
public:
    enum ePossibleMarker { MARKER_NONE = 0, MARKER_BRAKES = 1, MARKER_ENGINE = 2, MARKER_NOS = 3, MARKER_INDUCTION = 4, MARKER_CHASSIS = 5, MARKER_TIRES = 6, MARKER_TRANSMISSION = 7, MARKER_BODY = 8, MARKER_HOOD = 9, MARKER_SPOILER = 10, MARKER_RIMS = 11, MARKER_ROOF_SCOOP = 12, MARKER_CUSTOM_HUD = 13, MARKER_VINYL = 14, MARKER_DECAL = 15, MARKER_PAINT = 16, MARKER_CUSTOMIZE_FIRST = 1, MARKER_CUSTOMIZE_LAST = 16, MARKER_GET_OUT_OF_JAIL = 17, MARKER_PINK_SLIP = 18, MARKER_CASH = 19, MARKER_ADD_IMPOUND_BOX = 20, MARKER_IMPOUND_RELEASE = 21, MARKER_FIRST = 1, MARKER_LAST = 21 };
    enum eMarkerStates { MARKER_STATE_NOT_OWNED = 0, MARKER_STATE_OWNED = 1, MARKER_STATE_USED = 2 };

    struct OwnedMarker { ePossibleMarker Marker; int Param; eMarkerStates State; };
    FEMarkerManager();
    void Default();
    void CheatToGetMarkers();
    int GetNumTempMarkers();
    void GetMarkerForLaterSelection(int,ePossibleMarker&,int&);
    void AddMarkerForLaterSelection(ePossibleMarker,int);
    void ClearMarkersForLaterSelection();
    void AddMarkerToInventory(ePossibleMarker,int);
    void UtilizeMarker(ePossibleMarker,int);
    void UtilizeMarker(unsigned int);
    void UtilizeMarker(Physics::Upgrades::Type);
    bool IsMarkerAvailable(ePossibleMarker,int);
    bool IsMarkerAvailable(CarPart*);
    bool IsMarkerAvailable(Physics::Upgrades::Type);
    int GetNumCustomizeMarkers();
    int GetNumMarkers(ePossibleMarker,int);
    int GetNumMarkers(CarPart*);
    int GetNumMarkers(Physics::Upgrades::Type);
    bool HasMarker(ePossibleMarker,int);
    ePossibleMarker ConvertBigBangMarkerAward(const char*,const char*);
    void AwardMarker(Attrib::Gen::gameplay&,bool);
    char* SaveToBuffer(char*);
    char* LoadFromBuffer(char*);
    unsigned int GetSaveBufferSize();
private:
    OwnedMarker OwnedMarkers[63];
    OwnedMarker TempSelectionMarkers[6];
    int iNumTempMarkers;
};
extern FEMarkerManager TheFEMarkerManager;

// PC 00577620.
inline char* FEMarkerManager::LoadFromBuffer(char* buffer)
{
    std::memcpy(OwnedMarkers,buffer,sizeof(OwnedMarkers));
    return buffer+sizeof(OwnedMarkers);
}

// PC 00577600.
inline char* FEMarkerManager::SaveToBuffer(char* buffer)
{
    std::memcpy(buffer,OwnedMarkers,sizeof(OwnedMarkers));
    return buffer+sizeof(OwnedMarkers);
}
