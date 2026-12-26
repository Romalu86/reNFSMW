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

    typedef void (AISpawnManager::*ReadVector)(UMath::Vector3&);
    typedef bool (AISpawnManager::*LaneFunction)(short&,char&,float&);
    typedef int (SimRandom::*RandomFunction)();
    static ReadVector const ReadBasePosition;
    static ReadVector const ReadBaseForward;
    static LaneFunction const SelectLane;
    static RandomFunction const GenerateRandom;

    static bool __fastcall RespawnAvailable(AISpawnManager* aiSpawnManager,void* unusedContext,const UMath::Vector3& vector,float elapsedTime);
    static bool __fastcall CheckSpawnPosition(AISpawnManager* aiSpawnManager,void* unusedContext,const UMath::Vector3& vector,bool checkTraffic,int lane,int node,bool checkDistance);
    static void __fastcall RefreshSpawnData(AISpawnManager* aiSpawnManager,void* unusedContext);
    static bool __fastcall GetSpawnLocation(AISpawnManager* aiSpawnManager,void* unusedContext,short& segmentIndex,char& laneIndex,float& timeStep);
};
__declspec(selectany) SpawnManagerBindings::ReadVector const SpawnManagerBindings::ReadBasePosition=&AISpawnManager::GetBasePosition;
__declspec(selectany) SpawnManagerBindings::ReadVector const SpawnManagerBindings::ReadBaseForward=&AISpawnManager::GetBaseForwardVector;
__declspec(selectany) SpawnManagerBindings::LaneFunction const SpawnManagerBindings::SelectLane=&AISpawnManager::GetSpawnPointOnSegment;
__declspec(selectany) SpawnManagerBindings::RandomFunction const SpawnManagerBindings::GenerateRandom=&SimRandom::SimRandom_Generate;
#endif
