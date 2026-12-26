#pragma once
#include "../../libs/support/utility/UMath.h"

class AISpawnManager {
    friend struct SpawnManagerBindings;
    friend struct CopManagerBindings;
protected:
    AISpawnManager(float minSpawnDist,float maxSpawnDist);
    virtual ~AISpawnManager();
    void GetBasePosition(UMath::Vector3& basePos);
    void GetBaseForwardVector(UMath::Vector3& baseForwardVec);
    bool RespawnAvailable(const UMath::Vector3& position,float radius);
    bool GetSpawnLocation(short& segInd,char& laneInd,float& timeStep);
    bool CheckSpawnPosition(const UMath::Vector3& checkPos,bool checkLane,int laneInd,int nodeInd,bool bCheckDist);
private:
    bool GetSpawnPointOnSegment(short& segInd,char& laneInd,float& timeStep);
    void RefreshSpawnData();
    float mMinSpawnDist;
    float mMaxSpawnDist;
    static const int kMaxSpawnSegments=50;
    static float mMaxGatherDist;
    static int mSpawnSegment[kMaxSpawnSegments];
    static int mNumSpawnSegments;
};

extern unsigned int SpawnDistanceScale[1];
