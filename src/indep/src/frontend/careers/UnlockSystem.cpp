#include "../../Identifiers/FrontEndFlags.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../../Identifiers/Attributes.hpp"
#include "../../Identifiers/FrontEnd.hpp"
#include "../../Identifiers/MenuObjects.hpp"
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

void UnlockUnlockableThing(eUnlockableEntity entity,unsigned int filter,int level,const char* part_name)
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

__declspec(noinline) bool QuickRaceUnlocker::IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,int player,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    bool result = level <= TheUnlockData[ent].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

__declspec(noinline) bool OnlineUnlocker::IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    bool result = level <= TheUnlockData[ent].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

bool CareerUnlocker::IsUnlockableUnlocked(eUnlockFilters filter,eUnlockableEntity ent,int level,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    signed char unlocked=TheUnlockData[ent].CareerUnlockLevel;
    bool result=(level<=unlocked) | ((profile->GetCareer()->SpecialFlags&CAREER_SPECIAL_FLAG_END_GAME_TRANSITION)!=0) |
        profile->CareerModeHasBeenCompletedAtLeastOnce | UnlockAllThings;
    if(backroom) {
        result|=level<=unlocked+1;
        if(unlocked==gMaxPartLevels[ent]) result|=level<=7;
    }
    return result;
}

__declspec(noinline) bool QuickRaceUnlocker::IsTrackUnlocked(eUnlockFilters filter,int event_hash,int player)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(event_hash,static_cast<GRaceDatabase::ScoreFlags>(4));
    if(static_cast<unsigned int>(event_hash)==Attrib::StringHash32("19.8.31")) return true;
    return result;
}

__declspec(noinline) bool OnlineUnlocker::IsTrackUnlocked(eUnlockFilters filter,int event_hash)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(event_hash,static_cast<GRaceDatabase::ScoreFlags>(4));
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(event_hash,static_cast<GRaceDatabase::ScoreFlags>(16));
    return result;
}

bool CareerUnlocker::IsTrackUnlocked(eUnlockFilters filter,int event_hash)
{
    bool result=UnlockAllThings;
    result|=GRaceDatabase::Get().CheckRaceScoreFlags(event_hash,static_cast<GRaceDatabase::ScoreFlags>(8));
    return result;
}

bool QuickRaceUnlocker::IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level,int player)
{
    return false;
}

bool OnlineUnlocker::IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    return false;
}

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

bool UnlockSystem::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,int player,bool backroom)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsCarPartUnlocked(filter,carslot,part,player,backroom);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsCarPartUnlocked(filter,carslot,part,backroom);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsCarPartUnlocked(filter,carslot,part,backroom);
    return result;
}

bool UnlockSystem::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player,bool backroom)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,player,backroom);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,backroom);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsPerfPackageUnlocked(filter,pkg_type,level,backroom);
    return result;
}

bool UnlockSystem::IsTrackUnlocked(eUnlockFilters filter,int event_hash,int player)
{
    if(UnlockAllThings) return true;
    bool result=false;
    if(filter&UNLOCK_QUICK_RACE) result|=QuickRaceUnlocker::IsTrackUnlocked(filter,event_hash,player);
    if(filter&UNLOCK_CAREER_MODE) result|=CareerUnlocker::IsTrackUnlocked(filter,event_hash);
    if(filter&UNLOCK_ONLINE) result|=OnlineUnlocker::IsTrackUnlocked(filter,event_hash);
    return result;
}

bool UnlockSystem::IsUnlockableNew(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    if(level==UNLOCK_LEVEL_ANY) {
        if(filter&UNLOCK_QUICK_RACE) return TheUnlockData[ent].QuickRaceIsNewPart!=-1;
        if(filter&UNLOCK_CAREER_MODE) return TheUnlockData[ent].CareerIsNewPart!=-1;
    } else if(filter&UNLOCK_CAREER_MODE) return TheUnlockData[ent].CareerIsNewPart==level;
    if (TheUnlockData[ent].QuickRaceIsNewPart==level) return true;
    return false;
}

void UnlockSystem::ClearNewUnlock(eUnlockableEntity ent,unsigned int filter)
{
    if(filter&UNLOCK_QUICK_RACE) TheUnlockData[ent].QuickRaceIsNewPart=-1;
    if(filter&UNLOCK_CAREER_MODE) TheUnlockData[ent].CareerIsNewPart=-1;
}

#pragma optimize("s", on)
#pragma inline_depth(1)
eUnlockableEntity MapCarPartToUnlockable(int carslot,CarPart* part)
{
    switch(carslot) {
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

bool UnlockSystem::IsBonusCarCEOnly(unsigned int name_hash)
{
    switch(name_hash) {
    case FE_CAR_COLLECTOR_SPECIALTY_A: case FE_CAR_COLLECTOR_SPECIALTY_B: case FE_CAR_COLLECTOR_SPECIALTY_C: case FE_CAR_COLLECTOR_SPECIALTY_D:
    case FE_CAR_COLLECTOR_SPECIALTY_E: case FE_CAR_COLLECTOR_SPECIALTY_F: case FE_CAR_COLLECTOR_SPECIALTY_G: case FE_CAR_COLLECTOR_SPECIALTY_H:
    case FE_CAR_COLLECTOR_SPECIALTY_I: case FE_CAR_COLLECTOR_SPECIALTY_J: return true;
    default: return false;
    }
}

bool UnlockSystem::IsUnlockableAvailable(unsigned int part_name_hash)
{
    if (part_name_hash >= FE_CAR_FIRST_COLLECTOR_PART && part_name_hash <= FE_CAR_LAST_COLLECTOR_PART)
        return IsCollectorsEdition ? true : false;
    return true;
}

bool QuickRaceUnlocker::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,int player,bool backroom)
{
    signed char level=part->GetUpgradeLevel();
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= level == 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

bool OnlineUnlocker::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,bool backroom)
{
    signed char level=part->GetUpgradeLevel();
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= level == 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

bool QuickRaceUnlocker::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

bool OnlineUnlocker::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,bool backroom)
{
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    bool result = level <= TheUnlockData[entity].QuickRaceUnlockLevel;
    result |= (profile->GetCareer()->SpecialFlags & CAREER_SPECIAL_FLAG_END_GAME_TRANSITION) != 0;
    result |= profile->CareerModeHasBeenCompletedAtLeastOnce;
    result |= UnlockAllThings;
    return result;
}

bool OnlineUnlocker::IsCarUnlocked(eUnlockFilters filter,unsigned int car)
{
    return QuickRaceUnlocker::IsCarUnlocked(filter,car,0);
}

bool CareerUnlocker::IsCarPartUnlocked(eUnlockFilters filter,int carslot,CarPart* part,bool backroom)
{
    signed char level=part->GetUpgradeLevel();
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    bool result=IsUnlockableUnlocked(filter,entity,level,backroom);
    result |= level == 0;
    result |= UnlockAllThings;
    return result;
}

__declspec(noinline) bool CareerUnlocker::IsPerfPackageUnlocked(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,bool backroom)
{
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    bool result=IsUnlockableUnlocked(filter,entity,level,backroom);
    result |= UnlockAllThings;
    return result;
}

bool CareerUnlocker::IsCarUnlocked(eUnlockFilters filter,unsigned int handle)
{
    bool result=UnlockAllThings;
    FECarRecord* car=FEDatabase->CurrentUserProfiles[0]->PlayersCarStable.GetCarRecordByHandle(handle);
    Attrib::Gen::frontend frontend(car->FEKey,0,0);
    result|=frontend.UnlockedAt()>=FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin;
    return result;
}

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

bool UnlockSystem::IsBackroomAvailable(eUnlockFilters filter,eUnlockableEntity ent,int level)
{
    bool available=false;
    if(filter&UNLOCK_CAREER_MODE) available=CareerUnlocker::IsBackroomAvailable(filter,ent,level);
    return available;
}

const FECarPartInfo* LookupFEPartInfo(eUnlockableEntity unlockable,int upgrade_level)
{
    const Attrib::Class* feclass=Attrib::Database::Get()->GetClass(ATTR_CLASS_FRONTEND);
    unsigned int key=feclass->GetFirstCollection();
    Attrib::Gen::frontend carparts(Attrib::StringToKey("carparts"),0,0);
    while(key) {
        Attrib::Gen::frontend part(key,0,0);
        unsigned int parentKey=Attrib::StringToKey("carparts");
        if(part.GetParent()==parentKey) {
            eUnlockableEntity* entity=static_cast<eUnlockableEntity*>(part.GetAttributePointer(ATTR_KEY_FE_CAR_PART_NAME,0));
            if(!entity) entity=static_cast<eUnlockableEntity*>(Attrib::DefaultDataArea(4));
            if(*entity==unlockable) {
                for(unsigned int i=0;i<part.Get(ATTR_KEY_FE_CAR_PART_INFO).GetLength();++i) {
                    FECarPartInfo* info=static_cast<FECarPartInfo*>(part.GetAttributePointer(ATTR_KEY_FE_CAR_PART_INFO,i));
                    if(!info) info=static_cast<FECarPartInfo*>(Attrib::DefaultDataArea(12));
                    if(info->Level==upgrade_level) {
                        info=static_cast<FECarPartInfo*>(part.GetAttributePointer(ATTR_KEY_FE_CAR_PART_INFO,i));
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

int UnlockSystem::GetPerfPackageCost(eUnlockFilters filter,Physics::Upgrades::Type pkg_type,int level,int player)
{
    eUnlockableEntity entity=MapPerfPkgToUnlockable(pkg_type);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,level);
        if(info) value=info->Cost;
    }
    return static_cast<int>(value);
}

int UnlockSystem::GetCarPartCost(eUnlockFilters filter,int carslot,CarPart* part,int player)
{
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,part->GetUpgradeLevel());
        if(info) value=info->Cost;
    }
    return static_cast<int>(value);
}

int UnlockSystem::GetCarPartRep(eUnlockFilters filter,int carslot,CarPart* part,int player)
{
    eUnlockableEntity entity=MapCarPartToUnlockable(carslot,part);
    float value=0.0f;
    if(entity!=UNLOCKABLE_THING_UNKNOWN) {
        const FECarPartInfo* info=LookupFEPartInfo(entity,part->GetUpgradeLevel());
        if(info) value=info->Rep;
    }
    return static_cast<int>(value);
}

bool UnlockSystem::IsBonusCarAvailable(unsigned int name_hash)
{
    if (IsBonusCarCEOnly(name_hash))
        return IsCollectorsEdition ? true : false;
    return true;
}

void FEMarkerManager::GetMarkerForLaterSelection(int index,ePossibleMarker& marker,int& param)
{
    marker=TempSelectionMarkers[index].Marker;
    param=TempSelectionMarkers[index].Param;
}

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

void FEMarkerManager::ClearMarkersForLaterSelection()
{
    for(int i=0;i<6;++i) {
        TempSelectionMarkers[i].Marker=MARKER_NONE;
        TempSelectionMarkers[i].Param=0;
        TempSelectionMarkers[i].State=MARKER_STATE_NOT_OWNED;
    }
    iNumTempMarkers=0;
}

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

bool FEMarkerManager::IsMarkerAvailable(ePossibleMarker marker,int param)
{
    for(int i=0;i<63;++i) if(OwnedMarkers[i].Marker==marker && (OwnedMarkers[i].Param==param || (param==0 && marker==MARKER_VINYL)) && OwnedMarkers[i].State==MARKER_STATE_OWNED) return true;
    return false;
}

int FEMarkerManager::GetNumMarkers(ePossibleMarker marker,int param)
{
    int count=0;
    for(int i=0;i<63;++i) if(OwnedMarkers[i].Marker==marker && (OwnedMarkers[i].Param==param || (param==0 && marker==MARKER_VINYL)) && OwnedMarkers[i].State==MARKER_STATE_OWNED) ++count;
    return count;
}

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

void FEMarkerManager::Default()
{
    for(int i=0;i<63;++i) {
        OwnedMarkers[i].Marker=MARKER_NONE;
        OwnedMarkers[i].Param=0;
        OwnedMarkers[i].State=MARKER_STATE_NOT_OWNED;
    }
    ClearMarkersForLaterSelection();
}

void FEMarkerManager::CheatToGetMarkers()
{
    for(int marker=MARKER_FIRST;marker<=MARKER_LAST;++marker) {
        if(marker!=MARKER_CASH && marker!=MARKER_PINK_SLIP) AddMarkerToInventory(static_cast<ePossibleMarker>(marker),0);
    }
}

int FEMarkerManager::GetNumCustomizeMarkers()
{
    int count=0;
    for(int marker=MARKER_CUSTOMIZE_FIRST;marker<MARKER_CUSTOMIZE_LAST;++marker) count+=GetNumMarkers(static_cast<ePossibleMarker>(marker),0);
    return count;
}

eUnlockableEntity ConvertBigBangUpgradeAward(const char* partname)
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
    for(int i=0;i<18;++i) if(bStrCmp(partname,unlockType[i].mPartName)==0) return unlockType[i].mUnlockable;
    return UNLOCKABLE_THING_UNKNOWN;
}

void AwardUnlockUpgrade(Attrib::Gen::gameplay& inst)
{
    void* partNameAttribute=inst.GetAttributePointer(ATTR_KEY_UPGRADE_PART_NAME,0);
    if(!partNameAttribute) partNameAttribute=Attrib::DefaultDataArea(4);
    const char** partIdAttribute=static_cast<const char**>(inst.GetAttributePointer(ATTR_KEY_UPGRADE_PART_ID,0));
    if(!partIdAttribute) partIdAttribute=static_cast<const char**>(Attrib::DefaultDataArea(4));
    const char* upgradePartID=*partIdAttribute;
    int* levelAttribute=static_cast<int*>(inst.GetAttributePointer(ATTR_KEY_UPGRADE_LEVEL,0));
    if(!levelAttribute) levelAttribute=static_cast<int*>(Attrib::DefaultDataArea(4));
    int upgradeLevel=*levelAttribute;
    eUnlockableEntity entity=ConvertBigBangUpgradeAward(upgradePartID);
    if(entity==UNLOCKABLE_THING_UNKNOWN) return;
    if(entity==UNLOCKABLE_DECAL_HOOD) {
        if(upgradeLevel==1) entity=UNLOCKABLE_DECAL_WINDSHIELD;
        else if(upgradeLevel==2) entity=UNLOCKABLE_DECAL_LEFT_DOOR;
        else if(upgradeLevel==3) entity=UNLOCKABLE_DECAL_LEFT_QP;
    }
    if(upgradeLevel<0) upgradeLevel=0;
    TheUnlockData[entity].CareerUnlockLevel=static_cast<signed char>(upgradeLevel);
    TheUnlockData[entity].CareerIsNewPart=static_cast<signed char>(upgradeLevel);
    TheUnlockData[entity].QuickRaceUnlockLevel=static_cast<signed char>(upgradeLevel);
    TheUnlockData[entity].QuickRaceIsNewPart=static_cast<signed char>(upgradeLevel);
}

bool QuickRaceUnlocker::IsCarUnlocked(eUnlockFilters filter,unsigned int handle,int player)
{
    bool result=UnlockAllThings;
    FEPlayerCarDB* stable=0;
    if(player>=0 && player<2) stable=&FEDatabase->CurrentUserProfiles[player]->PlayersCarStable;
    FECarRecord* car=stable->GetCarRecordByHandle(handle);
    Attrib::Gen::frontend frontend(car->FEKey,0,0);
    UserProfile* profile=FEDatabase->CurrentUserProfiles[0];
    unsigned char bin=profile->GetCareer()->CurrentBin;
    result|=frontend.UnlockedAt()>=bin;
    if((car->FilterBits&FE_CAR_FILTER_REGION_ALL)!=0 && (car->FilterBits&7u)!=0) {
        switch (static_cast<int>(car->GetType())) {
        case 5: case 6: case 8: case 23: case 24: case 47: case 62: case 67: case 68: case 74: result=true; break;
        default: break;
        }
        return result;
    }
    if ((car->FilterBits&FE_CAR_FILTER_REGION_ALL)==0) return result;
    if ((car->FilterBits&8u)==0) return result;
    switch(car->Handle) {
    case FE_CAR_BLACKLIST2: return bin<=1;
    case FE_CAR_BLACKLIST3: return bin<=2;
    case FE_CAR_BLACKLIST4: return bin<=3;
    case FE_CAR_BLACKLIST5: return bin<=4;
    case FE_CAR_BLACKLIST6: return bin<=5;
    case FE_CAR_BLACKLIST7: return bin<=6;
    case FE_CAR_BLACKLIST8: return bin<=7;
    case FE_CAR_BLACKLIST9: return bin<=8;
    case FE_CAR_BLACKLIST10: return bin<=9;
    case FE_CAR_BLACKLIST11: return bin<=10;
    case FE_CAR_BLACKLIST12: return bin<=11;
    case FE_CAR_BLACKLIST13: return bin<=12;
    case FE_CAR_BLACKLIST14: return bin<=13;
    case FE_CAR_BLACKLIST15: return bin<=14;
    case FE_KEY_E3_DEMO_BMW: case FE_CAR_BMW_BONUS: return (profile->GetCareer()->SpecialFlags&CAREER_SPECIAL_FLAG_END_GAME_TRANSITION)!=0;
    case FE_CAR_BONUS_CHALLENGE: return (profile->GetCareer()->SpecialFlags&CAREER_FLAG_CHALLENGE_SERIES_COMPLETE)!=0;
    case FE_KEY_CASTROLGT: return (profile->GetCareer()->SpecialFlags&CAREER_FLAG_HAS_CASTROL_CAR)!=0;
    case FE_CAR_BONUS_REWARD: return (profile->GetCareer()->SpecialFlags&CAREER_FLAG_FINAL_PURSUIT_COMPLETE)!=0;
    case FE_CAR_COLLECTOR_SPECIALTY_A: case FE_CAR_COLLECTOR_SPECIALTY_B: case FE_CAR_COLLECTOR_SPECIALTY_C: case FE_CAR_COLLECTOR_SPECIALTY_D:
    case FE_CAR_COLLECTOR_SPECIALTY_E: case FE_CAR_COLLECTOR_SPECIALTY_F: case FE_CAR_COLLECTOR_SPECIALTY_G: case FE_CAR_COLLECTOR_SPECIALTY_H:
    case FE_CAR_COLLECTOR_SPECIALTY_I: case FE_CAR_COLLECTOR_SPECIALTY_J: return IsCollectorsEdition;
    default: return false;
    }
}

void FEMarkerManager::AwardMarker(Attrib::Gen::gameplay& inst,bool immediate_reward)
{
    const char** part=static_cast<const char**>(inst.GetAttributePointer(ATTR_KEY_UPGRADE_PART_ID,0));
    if(!part) part=static_cast<const char**>(Attrib::DefaultDataArea(4));
    const char** name=static_cast<const char**>(inst.GetAttributePointer(ATTR_KEY_REWARD_MARKER_TYPE,0));
    if(!name) name=static_cast<const char**>(Attrib::DefaultDataArea(4));
    ePossibleMarker marker=ConvertBigBangMarkerAward(*name,*part);
    if(marker==MARKER_NONE) return;
    if(immediate_reward) {
        if(marker==MARKER_PINK_SLIP) {
            unsigned int handle=FEngHashString("BL%d",static_cast<unsigned int>(FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin));
            FEDatabase->CurrentUserProfiles[0]->PlayersCarStable.AwardRivalCar(handle);
        } else if(marker==MARKER_CASH) {
            float* cash=static_cast<float*>(inst.GetAttributePointer(ATTR_KEY_CASH_REWARD,0));
            if(!cash) cash=static_cast<float*>(Attrib::DefaultDataArea(4));
            FEDatabase->CurrentUserProfiles[0]->GetCareer()->AwardCash(static_cast<int>(*cash));
        } else AddMarkerToInventory(marker,0);
    } else {
        int param=0;
        if(marker==MARKER_PINK_SLIP) {
            param=static_cast<int>(FEngHashString("BL%d",static_cast<unsigned int>(FEDatabase->CurrentUserProfiles[0]->GetCareer()->CurrentBin)));
        } else if(marker==MARKER_CASH) {
            float* cash=static_cast<float*>(inst.GetAttributePointer(ATTR_KEY_CASH_REWARD,0));
            if(!cash) cash=static_cast<float*>(Attrib::DefaultDataArea(4));
            param=static_cast<int>(*cash);
        }
        AddMarkerForLaterSelection(marker,param);
    }
}

FEMarkerManager::FEMarkerManager()
{

    for(int i=0;i<63;++i){OwnedMarkers[i].Marker=MARKER_NONE;OwnedMarkers[i].Param=0;OwnedMarkers[i].State=MARKER_STATE_NOT_OWNED;}
    ClearMarkersForLaterSelection();
}

#include <cstddef>
#pragma bss_seg(push, ".bss$734")
UnlockDatum TheUnlockData[57];
#pragma bss_seg(pop)

FEMarkerManager TheFEMarkerManager;
