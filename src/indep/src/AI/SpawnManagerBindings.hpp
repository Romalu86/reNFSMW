#pragma once
#include "AISpawnManager.hpp"
#include "../ecstasy/Ecstasy.hpp"
#include "../interfaces/simentities/IPlayer.h"
#include "../interfaces/simables/IVehicle.h"
#include "../world/WRoadNetwork.h"
#include "../Math/SimRandom.h"

class AICopManager;
class AITrafficManager;
#if defined(_MSC_VER) && defined(_M_IX86)
typedef UTL::Collections::ListableSet<IVehicle,20,eVehicleList,VEHICLE_MAX> SpawnVehicleLists;
typedef UTL::Collections::ListableSet<IPlayer,8,ePlayerList,PLAYER_MAX> SpawnPlayerLists;
struct SpawnManagerBindings
{
    static_assert(sizeof(AISpawnManager)==12,"Native spawn distance receiver");
    static_assert(sizeof(WRoadNav)==744,"Native automatic navigation extent");
    static_assert(sizeof(eView)==112 && offsetof(eView,Active)==8,"Native active-view geometry");
    static_assert(sizeof(SpawnVehicleLists::_mLists)==96*VEHICLE_MAX,"Native vehicle lists");
    static_assert(sizeof(SpawnPlayerLists::_mLists)==48*PLAYER_MAX,"Native player lists");
    typedef void (AISpawnManager::*ReadVector)(UMath::Vector3&);
    typedef bool (AISpawnManager::*LaneFunction)(short&,char&,float&);
    typedef int (SimRandom::*RandomFunction)();
    static ReadVector const ReadBasePosition;
    static ReadVector const ReadBaseForward;
    static LaneFunction const SelectLane;
    static RandomFunction const GenerateRandom;
    static_assert(sizeof(ReadBasePosition)==4 && sizeof(ReadBaseForward)==4 && sizeof(SelectLane)==4,
        "Native direct nonvirtual member-call representation");
    static bool __fastcall RespawnAvailable(AISpawnManager*,void*,const UMath::Vector3&,float);
    static bool __fastcall CheckSpawnPosition(AISpawnManager*,void*,const UMath::Vector3&,bool,int,int,bool);
    static void __fastcall RefreshSpawnData(AISpawnManager*,void*);
    static bool __fastcall GetSpawnLocation(AISpawnManager*,void*,short&,char&,float&);
};
__declspec(selectany) SpawnManagerBindings::ReadVector const SpawnManagerBindings::ReadBasePosition=&AISpawnManager::GetBasePosition;
__declspec(selectany) SpawnManagerBindings::ReadVector const SpawnManagerBindings::ReadBaseForward=&AISpawnManager::GetBaseForwardVector;
__declspec(selectany) SpawnManagerBindings::LaneFunction const SpawnManagerBindings::SelectLane=&AISpawnManager::GetSpawnPointOnSegment;
__declspec(selectany) SpawnManagerBindings::RandomFunction const SpawnManagerBindings::GenerateRandom=&SimRandom::SimRandom_Generate;
#endif
