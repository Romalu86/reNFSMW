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
void UnlockUnlockableThing(eUnlockableEntity entity,unsigned int filter,int level,const char* part_name);
void MarkUnlockableThingSeen(eUnlockableEntity entity,unsigned int filter);
bool DoesCategoryHaveNewUnlock(eUnlockableEntity entity);
eUnlockableEntity MapCarPartToUnlockable(int carslot,CarPart* part);
eUnlockableEntity MapPerfPkgToUnlockable(Physics::Upgrades::Type pkg_type);
const FECarPartInfo* LookupFEPartInfo(eUnlockableEntity unlockable,int upgrade_level);
eUnlockableEntity ConvertBigBangUpgradeAward(const char* partname);
void AwardUnlockUpgrade(Attrib::Gen::gameplay& inst);
class UnlockSystem
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity thing,int level,int player,bool backroom);
    static bool IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,int player,bool backroom);
    static bool IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player,bool backroom);
    static bool IsTrackUnlocked(eUnlockFilters filter,int event_hash,int player);
    static bool IsCarUnlocked(eUnlockFilters filter,unsigned int handle,int player);
    static bool IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level);
    static bool IsUnlockableNew(eUnlockFilters filter,eUnlockableEntity ent,int level);
    static void ClearNewUnlock(eUnlockableEntity ent,unsigned int filter);
    static int GetPerfPackageCost(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player);
    static int GetCarPartCost(eUnlockFilters filter,int carslot,CarPart* part,int player);
    static int GetCarPartRep(eUnlockFilters filter,int carslot,CarPart* part,int player);
    static bool IsEventAvailable(unsigned int event_hash);
    static bool IsUnlockableAvailable(unsigned int part_name_hash);
    static bool IsBonusCarAvailable(unsigned int name_hash);
    static bool IsBonusCarCEOnly(unsigned int name_hash);
};
class QuickRaceUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,int player,bool backroom);
    static bool IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,int player,bool backroom);
    static bool IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player,bool backroom);
    static bool IsTrackUnlocked(eUnlockFilters filter,int event_hash,int player);
    static bool IsCarUnlocked(eUnlockFilters filter,unsigned int car,int player);
    static bool IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level,int player);
};
class OnlineUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,bool backroom);
    static bool IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,bool backroom);
    static bool IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,bool backroom);
    static bool IsTrackUnlocked(eUnlockFilters filter,int event_hash);
    static bool IsCarUnlocked(eUnlockFilters filter,unsigned int car);
    static bool IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level);
};
class CareerUnlocker
{
public:
    static bool IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,bool backroom);
    static bool IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,bool backroom);
    static bool IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,bool backroom);
    static bool IsTrackUnlocked(eUnlockFilters filter,int event_hash);
    static bool IsCarUnlocked(eUnlockFilters filter,unsigned int car);
    static bool IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level);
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
    void GetMarkerForLaterSelection(int index,ePossibleMarker& marker,int& param);
    void AddMarkerForLaterSelection(ePossibleMarker marker,int param);
    void ClearMarkersForLaterSelection();
    void AddMarkerToInventory(ePossibleMarker marker,int param);
    void UtilizeMarker(ePossibleMarker marker,int param);
    void UtilizeMarker(unsigned int slot_id);
    void UtilizeMarker(Physics::Upgrades::Type type);
    bool IsMarkerAvailable(ePossibleMarker marker,int param);
    bool IsMarkerAvailable(CarPart* carPart);
    bool IsMarkerAvailable(Physics::Upgrades::Type type);
    int GetNumCustomizeMarkers();
    int GetNumMarkers(ePossibleMarker marker,int param);
    int GetNumMarkers(CarPart* part);
    int GetNumMarkers(Physics::Upgrades::Type pkg_type);
    bool HasMarker(ePossibleMarker possibleMarker,int markerIndex);
    ePossibleMarker ConvertBigBangMarkerAward(const char* marker_name,const char* partid);
    void AwardMarker(Attrib::Gen::gameplay& inst,bool immediate_reward);
    char* SaveToBuffer(char* buffer);
    char* LoadFromBuffer(char* buffer);
    unsigned int GetSaveBufferSize();
private:
    OwnedMarker OwnedMarkers[63];
    OwnedMarker TempSelectionMarkers[6];
    int iNumTempMarkers;
};
extern FEMarkerManager TheFEMarkerManager;

inline char* FEMarkerManager::LoadFromBuffer(char* buffer)
{
    std::memcpy(OwnedMarkers,buffer,sizeof(OwnedMarkers));
    return buffer+sizeof(OwnedMarkers);
}

inline char* FEMarkerManager::SaveToBuffer(char* buffer)
{
    std::memcpy(buffer,OwnedMarkers,sizeof(OwnedMarkers));
    return buffer+sizeof(OwnedMarkers);
}
