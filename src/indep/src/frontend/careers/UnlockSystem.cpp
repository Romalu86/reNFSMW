#include <cstddef>
#include "UnlockSystem.hpp"
#include "../database/FEDatabase.hpp"
#include "../../world/CarInfo.hpp"
#include "../../generated/attribsys/classes/frontend.h"
#include "../../Generated/attribsys/classes/gameplay.h"
#include "../../misc/EasterEggs.hpp"
#include "../../../bware/inc/bware.hpp"
#include <cstring>

#pragma bss_seg(push, ".bss$733")
char gMaxPartLevels[57];
#pragma bss_seg(pop)

extern bool UnlockAllThings;
extern bool IsCollectorsEdition;

// PC 00576340.
void DefaultUnlockData()
{
    std::memset(TheUnlockData,0,sizeof(TheUnlockData));
    std::memset(gMaxPartLevels,0,sizeof(gMaxPartLevels));
    gMaxPartLevels[4]=3;
    gMaxPartLevels[5]=4;
    gMaxPartLevels[6]=3;
    gMaxPartLevels[7]=4;
    gMaxPartLevels[8]=4;
    gMaxPartLevels[9]=3;
    gMaxPartLevels[10]=3;
    gMaxPartLevels[11]=4;
    gMaxPartLevels[12]=5;
    gMaxPartLevels[13]=6;
    gMaxPartLevels[14]=6;
    gMaxPartLevels[15]=6;
    gMaxPartLevels[17]=4;
    gMaxPartLevels[18]=4;
    gMaxPartLevels[23]=3;
    gMaxPartLevels[40]=6;
}

// PC 005763C0.
void UnlockUnlockableThing(eUnlockableEntity entity,unsigned int filter,int level,const char*)
{
    if(level<0) level=0;
    if(filter&UNLOCK_QUICK_RACE) {
        TheUnlockData[entity].QuickRaceUnlockLevel=static_cast<signed char>(level);
        TheUnlockData[entity].QuickRaceIsNewPart=static_cast<signed char>(level);
    } else if(filter&UNLOCK_CAREER_MODE) {
        TheUnlockData[entity].CareerUnlockLevel=static_cast<signed char>(level);
        TheUnlockData[entity].CareerIsNewPart=static_cast<signed char>(level);
        TheUnlockData[entity].QuickRaceUnlockLevel=static_cast<signed char>(level);
        TheUnlockData[entity].QuickRaceIsNewPart=static_cast<signed char>(level);
    }
}

// PC 00576410.
void MarkUnlockableThingSeen(eUnlockableEntity entity,unsigned int filter)
{
    if(filter&UNLOCK_QUICK_RACE) {
        if(++TheUnlockData[entity].QuickRaceTimesSeen>3) {
            TheUnlockData[entity].QuickRaceTimesSeen=0;
            TheUnlockData[entity].QuickRaceIsNewPart=-1;
        }
    } else if(filter&UNLOCK_CAREER_MODE) {
        if(++TheUnlockData[entity].CareerTimesSeen>3) {
            TheUnlockData[entity].CareerTimesSeen=0;
            TheUnlockData[entity].CareerIsNewPart=-1;
        }
    }
}

// PC 00576470.
bool DoesCategoryHaveNewUnlock(eUnlockableEntity entity)
{
    bool answer = false;
    switch (entity) {
    case 1:
        answer |= TheUnlockData[15].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[14].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[13].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[12].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[11].CareerIsNewPart != UNLOCK_IS_OLD;
        break;
    case 2:
        answer |= TheUnlockData[10].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[9].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[8].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[7].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[6].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[5].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[4].CareerIsNewPart != UNLOCK_IS_OLD;
        break;
    case 3:
        answer |= TheUnlockData[40].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[18].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[23].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[43].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[17].CareerIsNewPart != UNLOCK_IS_OLD;
        answer |= TheUnlockData[50].CareerIsNewPart != UNLOCK_IS_OLD;
        break;
    default:
        break;
    }
    return answer;
}

// PC 00576560.
__declspec(noinline) bool QuickRaceUnlocker::IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity ent,int level,int,bool)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    bool result = level <= TheUnlockData[ent].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 005765F0.
__declspec(noinline) bool OnlineUnlocker::IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity entity,int level,bool)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 00576670.
bool CareerUnlocker::IsUnlockableUnlocked(eUnlockFilters,eUnlockableEntity entity,int level,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    signed char unlocked=TheUnlockData[entity].CareerUnlockLevel;
    bool result=(level<=unlocked) | ((profile->GetCareer()->SpecialFlags&0x4000u)!=0) |
        profile->CareerModeHasBeenCompletedAtLeastOnce | UnlockAllThings;
    if(backroom) {
        result|=level<=unlocked+1;
        if(unlocked==gMaxPartLevels[entity]) result|=level<=7;
    }
    return result;
}

// PC 005765A0.
__declspec(noinline) bool QuickRaceUnlocker::IsTrackUnlocked(eUnlockFilters,int event_hash,int)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(event_hash,static_cast<GRaceDatabase::ScoreFlags>(4));
    if(static_cast<unsigned int>(event_hash)==Attrib::StringHash32("19.8.31")) return true;
    return result;
}

// PC 00576630.
__declspec(noinline) bool OnlineUnlocker::IsTrackUnlocked(eUnlockFilters,int hash)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(hash,static_cast<GRaceDatabase::ScoreFlags>(4));
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(hash,static_cast<GRaceDatabase::ScoreFlags>(16));
    return result;
}

// PC 005766E0.
bool CareerUnlocker::IsTrackUnlocked(eUnlockFilters,int hash)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(hash,static_cast<GRaceDatabase::ScoreFlags>(8));
    return result;
}

// PC 005765E0.
bool QuickRaceUnlocker::IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int,int)
{
    return false;
}

// PC 00576660.
bool OnlineUnlocker::IsBackroomAvailable(eUnlockFilters,eUnlockableEntity,int)
{
    return false;
}

// PC 00576700.
bool UnlockSystem::IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity thing,int level,int player,bool backroom)
{
    if(!UnlockAllThings) {
        bool result=false;
        if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsUnlockableUnlocked(filter,thing,level,player,backroom);
        if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsUnlockableUnlocked(filter,thing,level,backroom);
        if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsUnlockableUnlocked(filter,thing,level,backroom);
        return result;
    }
    return true;
}

// PC 0058A8D0.
bool UnlockSystem::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,int player,bool backroom)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsCarPartUnlocked(filter,carslot,part,player,backroom);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsCarPartUnlocked(filter,carslot,part,backroom);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsCarPartUnlocked(filter,carslot,part,backroom);
    return result;
}

// PC 0058A960.
bool UnlockSystem::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player,bool backroom)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,player,backroom);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,backroom);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,backroom);
    return result;
}

// PC 00576790.
bool UnlockSystem::IsTrackUnlocked(eUnlockFilters filter,int event_hash,int player)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsTrackUnlocked(filter,event_hash,player);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsTrackUnlocked(filter,event_hash);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsTrackUnlocked(filter,event_hash);
    return result;
}

// PC 00576800.
bool UnlockSystem::IsUnlockableNew(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    if(level==UNLOCK_LEVEL_ANY) {
        if(filter&UNLOCK_QUICK_RACE) return TheUnlockData[ent].QuickRaceIsNewPart!=-1;
        if(filter&UNLOCK_CAREER_MODE) return TheUnlockData[ent].CareerIsNewPart!=-1;
    } else if(filter&UNLOCK_CAREER_MODE) return TheUnlockData[ent].CareerIsNewPart==level;
    if (TheUnlockData[ent].QuickRaceIsNewPart==level) return true;
    return false;
}

// PC 00576870.
void UnlockSystem::ClearNewUnlock(eUnlockableEntity ent,unsigned int filter)
{
    if(filter&UNLOCK_QUICK_RACE) TheUnlockData[ent].QuickRaceIsNewPart=-1;
    if(filter&UNLOCK_CAREER_MODE) TheUnlockData[ent].CareerIsNewPart=-1;
}

// PC 005768A0.
#pragma optimize("s", on)
#pragma inline_depth(1)
eUnlockableEntity MapCarPartToUnlockable(int slot,CarPart*)
{
    switch(slot) {
    case 23: return static_cast<eUnlockableEntity>(11);
    case 44: return static_cast<eUnlockableEntity>(12);
    case 62: return static_cast<eUnlockableEntity>(15);
    case 63: return static_cast<eUnlockableEntity>(14);
    case 66: case 67: return static_cast<eUnlockableEntity>(13);
    case 69: return static_cast<eUnlockableEntity>(16);
    case 76: case 78: return static_cast<eUnlockableEntity>(23);
    case 77: case 79: case 80: case 81: case 82: return static_cast<eUnlockableEntity>(40);
    case 83: case 91: return static_cast<eUnlockableEntity>(44);
    case 99: case 100: case 101: case 102: case 103: case 104: case 107: case 108: case 109: case 110: case 111: case 112: return static_cast<eUnlockableEntity>(46);
    case 105: case 106: case 113: case 114: return static_cast<eUnlockableEntity>(43);
    case 115: case 123: return static_cast<eUnlockableEntity>(48);
    case 131: return static_cast<eUnlockableEntity>(18);
    case 132: return static_cast<eUnlockableEntity>(17);
    default: return UNLOCKABLE_THING_UNKNOWN;
    }
}
#pragma inline_depth()
#pragma optimize("", on)

// PC 005769C0.
eUnlockableEntity MapPerfPkgToUnlockable(Physics::Upgrades::Type pkg_type)
{
    switch(pkg_type) {
    case Physics::Upgrades::PUT_TIRES: return UNLOCKABLE_THING_PUT_TIRES;
    case Physics::Upgrades::PUT_BRAKES: return UNLOCKABLE_THING_PUT_BRAKES;
    case Physics::Upgrades::PUT_CHASSIS: return UNLOCKABLE_THING_PUT_CHASSIS;
    case Physics::Upgrades::PUT_TRANSMISSION: return UNLOCKABLE_THING_PUT_TRANSMISSION;
    case Physics::Upgrades::PUT_ENGINE: return UNLOCKABLE_THING_PUT_ENGINE;
    case Physics::Upgrades::PUT_INDUCTION: return UNLOCKABLE_THING_PUT_INDUCTION;
    case Physics::Upgrades::PUT_NOS: return UNLOCKABLE_THING_PUT_NOS;
    default: return UNLOCKABLE_THING_UNKNOWN;
    }
}

// PC 00576A20.
bool UnlockSystem::IsEventAvailable(unsigned int event_hash)
{
    if (event_hash == Attrib::StringHash32("99.1.1"))
        return false;
    else if (event_hash == Attrib::StringHash32("21.1.1") || event_hash == Attrib::StringHash32("21.2.1") ||
             event_hash == Attrib::StringHash32("21.2.2") || event_hash == Attrib::StringHash32("19.9.70"))
        return IsCollectorsEdition ? true : false;
    else {
        if (event_hash == Attrib::StringHash32("19.8.31")) {
            if (!gEasterEggs.IsEasterEggUnlocked(EASTER_EGG_BURGER_KING)) return false;
            if (FEDatabase->GetCareerSettings()->HasBeenAwardedBKReward()) return false;
        }
        return true;
    }
}

// PC 00576AD0.
bool UnlockSystem::IsBonusCarCEOnly(unsigned int hash)
{
    switch(hash) {
    case 0x02D642B8u: case 0x03D3401Au: case 0x03D8A6D1u: case 0x363A1FEAu:
    case 0x54653C71u: case 0x54655133u: case 0x582F21D9u: case 0x634D1BD2u:
    case 0xE1075862u: case 0xE115EAD0u: return true;
    default: return false;
    }
}

// PC 00576B30.
bool UnlockSystem::IsUnlockableAvailable(unsigned int part_name_hash)
{
    if (part_name_hash >= 0x13D0C8u && part_name_hash <= 0x13D0CAu)
        return IsCollectorsEdition ? true : false;
    return true;
}

// PC 0058A020.
bool QuickRaceUnlocker::IsCarPartUnlocked(eUnlockFilters,int carslot,CarPart* part,int,bool)
{
    signed char level=part->GetUpgradeLevel();
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= level == 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 0058A4A0.
bool OnlineUnlocker::IsCarPartUnlocked(eUnlockFilters,int slot,CarPart* part,bool)
{
    signed char level=part->GetUpgradeLevel();
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapCarPartToUnlockable(slot,part);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= level == 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 0058A080.
bool QuickRaceUnlocker::IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type pkg_type,int level,int,bool)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 0058A500.
bool OnlineUnlocker::IsPerfPackageUnlocked(eUnlockFilters,Physics::Upgrades::Type type,int level,bool)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapPerfPkgToUnlockable(type);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & 0x4000u) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

// PC 0058A550.
bool OnlineUnlocker::IsCarUnlocked(eUnlockFilters filter,unsigned int car)
{
    return QuickRaceUnlocker::IsCarUnlocked(filter,car,0);
}

// PC 0058A570.
bool CareerUnlocker::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,bool backroom)
{
    signed char level=part->GetUpgradeLevel();
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    bool result=IsUnlockableUnlocked(filter,entity,level,backroom);
    result |= level == 0;
    result |= UnlockAllThings;
    return result;
}

// PC 0058A5C0.
__declspec(noinline) bool CareerUnlocker::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,bool backroom)
{
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    bool result=IsUnlockableUnlocked(filter,entity,level,backroom);
    result |= UnlockAllThings;
    return result;
}

// PC 0058A5F0.
bool CareerUnlocker::IsCarUnlocked(eUnlockFilters,unsigned int handle)
{
    bool result=UnlockAllThings;
    FECarRecord* car=FEDatabase->CurrentUserProfiles[0]->PlayersCarStable.GetCarRecordByHandle(handle);
    Attrib::Gen::frontend frontend(car->FEKey,0,0);
    result|=frontend.UnlockedAt()>=FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin;
    return result;
}

// PC 0058A680.
bool CareerUnlocker::IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    bool result=false;
    FEMarkerManager::ePossibleMarker marker=FEMarkerManager::MARKER_NONE;
    switch(ent) {
    case 1:
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(11),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(12),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(13),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(14),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(15),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(17),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(25),level);
        break;
    case 2:
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(4),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(5),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(6),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(7),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(8),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(9),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(10),level);
        break;
    case 3:
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(19),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(35),level);
        result|=IsBackroomAvailable(filter,static_cast<eUnlockableEntity>(44),level);
        break;
    case 4: marker=static_cast<FEMarkerManager::ePossibleMarker>(6); break;
    case 5: marker=static_cast<FEMarkerManager::ePossibleMarker>(1); break;
    case 6: marker=static_cast<FEMarkerManager::ePossibleMarker>(5); break;
    case 7: marker=static_cast<FEMarkerManager::ePossibleMarker>(7); break;
    case 8: marker=static_cast<FEMarkerManager::ePossibleMarker>(2); break;
    case 9: marker=static_cast<FEMarkerManager::ePossibleMarker>(4); break;
    case 10: marker=static_cast<FEMarkerManager::ePossibleMarker>(3); break;
    case 11: marker=static_cast<FEMarkerManager::ePossibleMarker>(8); break;
    case 12: marker=static_cast<FEMarkerManager::ePossibleMarker>(10); break;
    case 13: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34: marker=static_cast<FEMarkerManager::ePossibleMarker>(11); break;
    case 14: marker=static_cast<FEMarkerManager::ePossibleMarker>(9); break;
    case 15: marker=static_cast<FEMarkerManager::ePossibleMarker>(12); break;
    case 17: marker=static_cast<FEMarkerManager::ePossibleMarker>(13); break;
    case 19: case 20: case 21: case 22: case 23: marker=static_cast<FEMarkerManager::ePossibleMarker>(16); break;
    case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: marker=static_cast<FEMarkerManager::ePossibleMarker>(14); break;
    case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: case 56: marker=static_cast<FEMarkerManager::ePossibleMarker>(15); break;
    default: return false;
    }
    return result | TheFEMarkerManager.IsMarkerAvailable(marker,0);
}

// PC 0058A9F0.
bool UnlockSystem::IsCarUnlocked(eUnlockFilters filter,unsigned int handle,int player)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsCarUnlocked(filter,handle,player);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsCarUnlocked(filter,handle);
    if(filter&UNLOCK_ONLINE) result|=QuickRaceUnlocker::IsCarUnlocked(filter,handle,0);
    result |= IsCollectorsEdition && IsBonusCarCEOnly(handle);
    return result;
}

// PC 0058AA90.
bool UnlockSystem::IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    bool available=false;
    if(filter&UNLOCK_CAREER_MODE) available=CareerUnlocker::IsBackroomAvailable(filter,ent,level);
    return available;
}

// PC 0058AAB0.
const FECarPartInfo* LookupFEPartInfo(eUnlockableEntity unlockable,int upgrade_level)
{
    const Attrib::Class* feclass=Attrib::Database::Get()->GetClass(0x85885722u);
    unsigned int key=feclass->GetFirstCollection();
    Attrib::Gen::frontend carparts(Attrib::StringToKey("carparts"),0,0);
    while(key) {
        Attrib::Gen::frontend part(key,0,0);
        unsigned int parentKey=Attrib::StringToKey("carparts");
        if(part.GetParent()==parentKey) {
            eUnlockableEntity* entity=static_cast<eUnlockableEntity*>(part.GetAttributePointer(0x3B874697u,0));
            if(!entity) entity=static_cast<eUnlockableEntity*>(Attrib::DefaultDataArea(4));
            if(*entity==unlockable) {
                for(unsigned int i=0;i<part.Get(0x1002EA65u).GetLength();++i) {
                    FECarPartInfo* info=static_cast<FECarPartInfo*>(part.GetAttributePointer(0x1002EA65u,i));
                    if(!info) info=static_cast<FECarPartInfo*>(Attrib::DefaultDataArea(12));
                    if(info->Level==upgrade_level) {
                        info=static_cast<FECarPartInfo*>(part.GetAttributePointer(0x1002EA65u,i));
                        if(!info) info=static_cast<FECarPartInfo*>(Attrib::DefaultDataArea(12));
                        return info;
                    }
                }
            }
        }
        key=feclass->GetNextCollection(key);
    }
    return 0;
}

// PC 0058ACD0.
int UnlockSystem::GetPerfPackageCost(eUnlockFilters,Physics::Upgrades::Type type,int level,int)
{
    eUnlockableEntity entity=MapPerfPkgToUnlockable(type);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,level);
        if(info) value=info->Cost;
    }
    return static_cast<int>(value);
}

// PC 0058AD10.
int UnlockSystem::GetCarPartCost(eUnlockFilters,int slot,CarPart* part,int)
{
    eUnlockableEntity entity=MapCarPartToUnlockable(slot,part);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,part->GetUpgradeLevel());
        if(info) value=info->Cost;
    }
    return static_cast<int>(value);
}

// PC 0058AD60.
int UnlockSystem::GetCarPartRep(eUnlockFilters,int slot,CarPart* part,int)
{
    eUnlockableEntity entity=MapCarPartToUnlockable(slot,part);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,part->GetUpgradeLevel());
        if(info) value=info->Rep;
    }
    return static_cast<int>(value);
}

// PC 0058ADB0.
bool UnlockSystem::IsBonusCarAvailable(unsigned int name_hash)
{
    if (IsBonusCarCEOnly(name_hash))
        return IsCollectorsEdition ? true : false;
    return true;
}

// PC 00576B50.
void FEMarkerManager::GetMarkerForLaterSelection(int index,ePossibleMarker& marker,int& param)
{
    marker=TempSelectionMarkers[index].Marker;
    param=TempSelectionMarkers[index].Param;
}

// PC 00576B80.
void FEMarkerManager::AddMarkerForLaterSelection(ePossibleMarker marker,int param)
{
    for(int i=0;i<6;++i) {
        if(TempSelectionMarkers[i].Marker==MARKER_NONE) {
            TempSelectionMarkers[i].Marker=marker;
            TempSelectionMarkers[i].Param=param;
            ++iNumTempMarkers;
            return;
        }
    }
}

// PC 00576BD0.
void FEMarkerManager::ClearMarkersForLaterSelection()
{
    for(int i=0;i<6;++i) {
        TempSelectionMarkers[i].Marker=MARKER_NONE;
        TempSelectionMarkers[i].Param=0;
        TempSelectionMarkers[i].State=MARKER_STATE_NOT_OWNED;
    }
    iNumTempMarkers=0;
}

// PC 00576C50.
void FEMarkerManager::AddMarkerToInventory(ePossibleMarker marker,int param)
{
    for(int i=0;i<63;++i) {
        if(OwnedMarkers[i].Marker==MARKER_NONE) {
            OwnedMarkers[i].Marker=marker;
            OwnedMarkers[i].Param=param;
            OwnedMarkers[i].State=MARKER_STATE_OWNED;
            return;
        }
    }
}

// PC 00576C90.
void FEMarkerManager::UtilizeMarker(ePossibleMarker marker,int param)
{
    for(int i=0;i<63;++i) {
        if(OwnedMarkers[i].Marker==marker && OwnedMarkers[i].Param==param && OwnedMarkers[i].State==MARKER_STATE_OWNED) {
            OwnedMarkers[i].Marker=MARKER_NONE;
            OwnedMarkers[i].State=MARKER_STATE_NOT_OWNED;
            return;
        }
    }
}

// PC 00576CE0.
#pragma optimize("s", on)
void FEMarkerManager::UtilizeMarker(unsigned int slot_id)
{
    switch(slot_id) {
    case 23: UtilizeMarker(static_cast<ePossibleMarker>(8),0); return;
    case 63: UtilizeMarker(static_cast<ePossibleMarker>(9),0); return;
    case 44: UtilizeMarker(static_cast<ePossibleMarker>(10),0); return;
    case 66: UtilizeMarker(static_cast<ePossibleMarker>(11),0); return;
    case 62: UtilizeMarker(static_cast<ePossibleMarker>(12),0); return;
    case 132: UtilizeMarker(static_cast<ePossibleMarker>(13),0); return;
    case 83: case 91: case 99: case 100: case 101: case 102: case 103: case 104: case 107: case 108: case 109: case 110: case 111: case 112: case 115: case 123: UtilizeMarker(static_cast<ePossibleMarker>(15),0); return;
    case 77: UtilizeMarker(static_cast<ePossibleMarker>(14),0); return;
    case 76: UtilizeMarker(static_cast<ePossibleMarker>(16),0); return;
    default: UtilizeMarker(MARKER_NONE,0); return;
    }
}
#pragma optimize("", on)

// PC 00576E30.
void FEMarkerManager::UtilizeMarker(Physics::Upgrades::Type type)
{
    switch(type) {
    case 0: UtilizeMarker(static_cast<ePossibleMarker>(6),0); return;
    case 1: UtilizeMarker(static_cast<ePossibleMarker>(1),0); return;
    case 2: UtilizeMarker(static_cast<ePossibleMarker>(5),0); return;
    case 3: UtilizeMarker(static_cast<ePossibleMarker>(7),0); return;
    case 4: UtilizeMarker(static_cast<ePossibleMarker>(2),0); return;
    case 5: UtilizeMarker(static_cast<ePossibleMarker>(4),0); return;
    case 6: UtilizeMarker(static_cast<ePossibleMarker>(3),0); return;
    default: UtilizeMarker(MARKER_NONE,0); return;
    }
}

// PC 005772F0.
int FEMarkerManager::GetNumMarkers(Physics::Upgrades::Type pkg_type)
{
    switch(pkg_type) {
    case 0:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(6) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 1:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(1) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 2:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(5) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 3:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(7) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 4:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(2) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 5:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(4) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 6:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(3) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    default: return 0;
    }
}

// PC 00576ED0.
bool FEMarkerManager::IsMarkerAvailable(ePossibleMarker marker,int param)
{
    for(int i=0;i<63;++i) if(OwnedMarkers[i].Marker==marker && (OwnedMarkers[i].Param==param || (param==0 && marker==MARKER_VINYL)) && OwnedMarkers[i].State==MARKER_STATE_OWNED) return true;
    return false;
}

// PC 00576F10.
int FEMarkerManager::GetNumMarkers(ePossibleMarker marker,int param)
{
    int count=0;
    for(int i=0;i<63;++i) if(OwnedMarkers[i].Marker==marker && (OwnedMarkers[i].Param==param || (param==0 && marker==MARKER_VINYL)) && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
    return count;
}

// PC 00576F90.
int FEMarkerManager::GetNumMarkers(CarPart* part)
{
    switch(part->GetPartID()) {
    case 23:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(8) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 63:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(9) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 44:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(10) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 66:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(11) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 67:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(11) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 62:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(12) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 77:
    {
        int count=0;
        const unsigned int param=part->GetPartNameHash();
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(14) && (OwnedMarkers[i].Param==param || param==0) && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    case 76:
    {
        int count=0;
        for(int i=0;i<63;++i)
            if(OwnedMarkers[i].Marker==static_cast<ePossibleMarker>(16) && OwnedMarkers[i].Param==0 && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
        return count;
    }
    default: return 0;
    }
}

// PC 00577590.
FEMarkerManager::ePossibleMarker FEMarkerManager::ConvertBigBangMarkerAward(const char* marker_name,const char* partid)
{
    static struct { const char* MarkerName; const char* PartName; ePossibleMarker Marker; } unlockType[21] = {
        {"backroom","brakes",static_cast<ePossibleMarker>(1)},
        {"backroom","chassis",static_cast<ePossibleMarker>(5)},
        {"backroom","engine",static_cast<ePossibleMarker>(2)},
        {"backroom","induction",static_cast<ePossibleMarker>(4)},
        {"backroom","nos",static_cast<ePossibleMarker>(3)},
        {"backroom","tires",static_cast<ePossibleMarker>(6)},
        {"backroom","transmission",static_cast<ePossibleMarker>(7)},
        {"backroom","bodykit",static_cast<ePossibleMarker>(8)},
        {"backroom","decals",static_cast<ePossibleMarker>(15)},
        {"backroom","hood",static_cast<ePossibleMarker>(9)},
        {"backroom","hud",static_cast<ePossibleMarker>(13)},
        {"backroom","paint",static_cast<ePossibleMarker>(16)},
        {"backroom","rims",static_cast<ePossibleMarker>(11)},
        {"backroom","roofscoop",static_cast<ePossibleMarker>(12)},
        {"backroom","spoiler",static_cast<ePossibleMarker>(10)},
        {"backroom","vinyls",static_cast<ePossibleMarker>(14)},
        {"add_impound_box",0,static_cast<ePossibleMarker>(20)},
        {"cash_bonus",0,static_cast<ePossibleMarker>(19)},
        {"out_of_jail_free",0,static_cast<ePossibleMarker>(17)},
        {"pink_slip",0,static_cast<ePossibleMarker>(18)},
        {"release_car_from_impound",0,static_cast<ePossibleMarker>(21)},
    };
    for(int i=0;i<21;++i) {
        if(bStrICmp(marker_name,unlockType[i].MarkerName)==0 &&
           (!unlockType[i].PartName || bStrICmp(partid,unlockType[i].PartName)==0)) return unlockType[i].Marker;
    }
    return MARKER_NONE;
}



// PC 0058ADD0.
void FEMarkerManager::Default()
{
    for(int i=0;i<63;++i) {
        OwnedMarkers[i].Marker=MARKER_NONE;
        OwnedMarkers[i].Param=0;
        OwnedMarkers[i].State=MARKER_STATE_NOT_OWNED;
    }
    ClearMarkersForLaterSelection();
}

// PC 0058AE00.
void FEMarkerManager::CheatToGetMarkers()
{
    for(int marker=MARKER_FIRST;marker<=MARKER_LAST;++marker) {
        if(marker!=MARKER_CASH && marker!=MARKER_PINK_SLIP) AddMarkerToInventory(static_cast<ePossibleMarker>(marker),0);
    }
}

// PC 0058AE50.
int FEMarkerManager::GetNumCustomizeMarkers()
{
    int count=0;
    for(int marker=MARKER_CUSTOMIZE_FIRST;marker<MARKER_CUSTOMIZE_LAST;++marker) count+=GetNumMarkers(static_cast<ePossibleMarker>(marker),0);
    return count;
}

// PC 00577640.
eUnlockableEntity ConvertBigBangUpgradeAward(const char* name)
{
    static struct { const char* mPartName; eUnlockableEntity mUnlockable; } unlockType[18] = {
        {"brakes",static_cast<eUnlockableEntity>(5)},
        {"chassis",static_cast<eUnlockableEntity>(6)},
        {"engine",static_cast<eUnlockableEntity>(8)},
        {"induction",static_cast<eUnlockableEntity>(9)},
        {"nos",static_cast<eUnlockableEntity>(10)},
        {"tires",static_cast<eUnlockableEntity>(4)},
        {"transmission",static_cast<eUnlockableEntity>(7)},
        {"bodykit",static_cast<eUnlockableEntity>(11)},
        {"decals",static_cast<eUnlockableEntity>(50)},
        {"hood",static_cast<eUnlockableEntity>(14)},
        {"hud",static_cast<eUnlockableEntity>(17)},
        {"numbers",static_cast<eUnlockableEntity>(43)},
        {"paint",static_cast<eUnlockableEntity>(23)},
        {"rims",static_cast<eUnlockableEntity>(13)},
        {"roofscoop",static_cast<eUnlockableEntity>(15)},
        {"spoiler",static_cast<eUnlockableEntity>(12)},
        {"tint",static_cast<eUnlockableEntity>(18)},
        {"vinyls",static_cast<eUnlockableEntity>(40)},
    };
    for(int i=0;i<18;++i) if(bStrCmp(name,unlockType[i].mPartName)==0) return unlockType[i].mUnlockable;
    return UNLOCKABLE_THING_UNKNOWN;
}

// PC 00577680.
void AwardUnlockUpgrade(Attrib::Gen::gameplay& inst)
{
    void* type=inst.GetAttributePointer(0xC385F75Du,0);
    if(!type) type=Attrib::DefaultDataArea(4);
    const char** id=static_cast<const char**>(inst.GetAttributePointer(0x3C2FDAABu,0));
    if(!id) id=static_cast<const char**>(Attrib::DefaultDataArea(4));
    const char* partID=*id;
    int* value=static_cast<int*>(inst.GetAttributePointer(0xD267FACCu,0));
    if(!value) value=static_cast<int*>(Attrib::DefaultDataArea(4));
    int level=*value;
    eUnlockableEntity entity=ConvertBigBangUpgradeAward(partID);
    if(entity==UNLOCKABLE_THING_UNKNOWN) return;
    if(entity==UNLOCKABLE_DECAL_HOOD) {
        if(level==1) entity=UNLOCKABLE_DECAL_WINDSHIELD;
        else if(level==2) entity=UNLOCKABLE_DECAL_LEFT_DOOR;
        else if(level==3) entity=UNLOCKABLE_DECAL_LEFT_QP;
    }
    if(level<0) level=0;
    TheUnlockData[entity].CareerUnlockLevel=static_cast<signed char>(level);
    TheUnlockData[entity].CareerIsNewPart=static_cast<signed char>(level);
    TheUnlockData[entity].QuickRaceUnlockLevel=static_cast<signed char>(level);
    TheUnlockData[entity].QuickRaceIsNewPart=static_cast<signed char>(level);
}

// PC 0058A0D0.
bool QuickRaceUnlocker::IsCarUnlocked(eUnlockFilters,unsigned int handle,int player)
{
    bool result=UnlockAllThings;
    FEPlayerCarDB* stable=0;
    if(player>=0 && player<2) stable=&FEDatabase->CurrentUserProfiles[player]->PlayersCarStable;
    FECarRecord* car=stable->GetCarRecordByHandle(handle);
    Attrib::Gen::frontend frontend(car->FEKey,0,0);
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    unsigned char bin=profile->GetCareer()->CurrentBin;
    result|=frontend.UnlockedAt()>=bin;
    if((car->FilterBits&0xF0000u)!=0 && (car->FilterBits&7u)!=0) {
        switch (static_cast<int>(car->GetType())) {
        case 5: case 6: case 8: case 23: case 24: case 47: case 62: case 67: case 68: case 74: result=true; break;
        default: break;
        }
        return result;
    }
    if ((car->FilterBits&0xF0000u)==0) return result;
    if ((car->FilterBits&8u)==0) return result;
    switch(car->Handle) {
    case 0x0000965Fu: return bin<=1;
    case 0x00009660u: return bin<=2;
    case 0x00009661u: return bin<=3;
    case 0x00009662u: return bin<=4;
    case 0x00009663u: return bin<=5;
    case 0x00009664u: return bin<=6;
    case 0x00009665u: return bin<=7;
    case 0x00009666u: return bin<=8;
    case 0x0013624Eu: return bin<=9;
    case 0x0013624Fu: return bin<=10;
    case 0x00136250u: return bin<=11;
    case 0x00136251u: return bin<=12;
    case 0x00136252u: return bin<=13;
    case 0x00136253u: return bin<=14;
    case 0x03A94520u: case 0x2CF370F0u: return (profile->GetCareer()->SpecialFlags&0x4000u)!=0;
    case 0x2CF385B2u: return (profile->GetCareer()->SpecialFlags&0x10000u)!=0;
    case 0x34498EB2u: return (profile->GetCareer()->SpecialFlags&0x40000u)!=0;
    case 0xCB6AAF2Fu: return (profile->GetCareer()->SpecialFlags&0x8000u)!=0;
    case 0x02D642B8u: case 0x03D3401Au: case 0x03D8A6D1u: case 0x363A1FEAu:
    case 0x54653C71u: case 0x54655133u: case 0x582F21D9u: case 0x634D1BD2u:
    case 0xE1075862u: case 0xE115EAD0u: return IsCollectorsEdition;
    default: return false;
    }
}

// PC 005A62D0.
void FEMarkerManager::AwardMarker(Attrib::Gen::gameplay& inst,bool immediate_reward)
{
    const char** part=static_cast<const char**>(inst.GetAttributePointer(0x3C2FDAABu,0));
    if(!part) part=static_cast<const char**>(Attrib::DefaultDataArea(4));
    const char** name=static_cast<const char**>(inst.GetAttributePointer(0x06A077D5u,0));
    if(!name) name=static_cast<const char**>(Attrib::DefaultDataArea(4));
    ePossibleMarker marker=ConvertBigBangMarkerAward(*name,*part);
    if(marker==MARKER_NONE) return;
    if(immediate_reward) {
        if(marker==MARKER_PINK_SLIP) {
            unsigned int handle=FEngHashString("BL%d",static_cast<unsigned int>(FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin));
            FEDatabase->CurrentUserProfiles[0]->PlayersCarStable.AwardRivalCar(handle);
        } else if(marker==MARKER_CASH) {
            float* cash=static_cast<float*>(inst.GetAttributePointer(0xAB0179F4u,0));
            if(!cash) cash=static_cast<float*>(Attrib::DefaultDataArea(4));
            FEDatabase->CurrentUserProfiles[0]->GetCareer()->AwardCash(static_cast<int>(*cash));
        } else AddMarkerToInventory(marker,0);
    } else {
        int param=0;
        if(marker==MARKER_PINK_SLIP) {
            param=static_cast<int>(FEngHashString("BL%d",static_cast<unsigned int>(FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin)));
        } else if(marker==MARKER_CASH) {
            float* cash=static_cast<float*>(inst.GetAttributePointer(0xAB0179F4u,0));
            if(!cash) cash=static_cast<float*>(Attrib::DefaultDataArea(4));
            param=static_cast<int>(*cash);
        }
        AddMarkerForLaterSelection(marker,param);
    }
}



FEMarkerManager::FEMarkerManager()
{
    static_assert(sizeof(FEMarkerManager)==832,"Native complete marker inventory owner");
    static_assert(offsetof(FEMarkerManager,OwnedMarkers)==0 && offsetof(FEMarkerManager,TempSelectionMarkers)==756 && offsetof(FEMarkerManager,iNumTempMarkers)==828,"Native marker inventory fields");
    for(int i=0;i<63;++i){OwnedMarkers[i].Marker=MARKER_NONE;OwnedMarkers[i].Param=0;OwnedMarkers[i].State=MARKER_STATE_NOT_OWNED;}
    ClearMarkersForLaterSelection();
}

// Original TheUnlockData:G31064=ar1;0;56;24465, type record13:00EE310C.
// Both pad1/pad2 are original named fields, not host-added geometry.
#include <cstddef>
#pragma bss_seg(push, ".bss$734")
UnlockDatum TheUnlockData[57];
#pragma bss_seg(pop)
static_assert(sizeof(UnlockDatum)==8 && sizeof(TheUnlockData)==456,"Original full unlock array");
static_assert(offsetof(UnlockDatum,CareerIsNewPart)==1 && offsetof(UnlockDatum,QuickRaceIsNewPart)==5,"Native per-mode new-part bytes");

// Native CRT008866B0..0088673C initializes the complete832-byte owner.
// Only the existing real constructor runs; no guessed storage or padding.
FEMarkerManager TheFEMarkerManager;
