#pragma once
#include "Car.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../misc/Timer.hpp"
namespace UMath { struct Vector3; }

class TrafficTeleporter;
class ReplaySnapshot;

// Private world state is shared through typed member operations.
class World
{
public:
    bTList<Car> CarList;
private:
    int TotalNumCars,AICarPos,CopCarPos,TrafficCarPos,ParkedCarPos;
    // Storage up to PlayerPositions, including possible alignment space.
    // This span does not establish how many cars can be active.
    enum { CarTableStorageSlots = 21 };
    Car* CarTable[CarTableStorageSlots];
    bVector3 PlayerPositions[6];
    float PlayerDATs[6];
    unsigned int WorldRandomSeed;
    float fTimeToRemainPaused;
    int OnlinePauseWorld;
    float PreviousTimeToWaste,fTimeScale,fTimeScaleTimer;
    void (*TimeScaleCallback)(int);
    int TimeScaleCallbackParam;
    TrafficTeleporter* Teleporter;
    unsigned int CollisionPredictionID,PotentialDriveTargetID;
public:
    World();
    ~World();
    void SetTimeScale(float scale,float duration,void (*callback)(int),int parameter);
    void ResetTimeScale();
    void SetWorldPaused(float duration,void (*callback)(int),int parameter);
    void UpdateWorldPaused();
    void BeginOnlinePause();
    void EndOnlinePause();
    int IsWorldPaused();
    float GetTimestep();
    unsigned int Random(int range);
    float Random(float range);
    unsigned int ConstantRandom(int range,unsigned int seed);
    float ConstantRandom(float range,unsigned int seed);
    void IncrementCollisionPredictionID();
    void ResetCollisionPredictionID();
    void ResetPotentialDriveTargetID();
    Car* GetCarByNumber(int number);
    float GetDistanceToClosestPlayer(const bVector2* point);
    float GetDistanceToClosestPlayer(const bVector3* point);
    // Player cars precede the first AI car.
    int GetNumPlayerCars() { return AICarPos; }
};
extern World* pCurrentWorld;
extern int TweakerPauseWorld;
Car* GetCarByDriverNumber(int number);
void World_DEBUGStartLocation(UMath::Vector3& startLoc,UMath::Vector3& initialVec);

inline void World::ResetCollisionPredictionID() { CollisionPredictionID=1; }
inline void World::ResetPotentialDriveTargetID() { PotentialDriveTargetID=1; }
