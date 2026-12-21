#pragma once
#include "../../libs/support/utility/UMath.h"

// Proven class declaration shared by its original CPP owners.
// The historical declaration include path is unconfirmed.
class AISpawnManager {
    friend struct SpawnManagerBindings;
    friend struct CopManagerBindings;
protected:
    AISpawnManager(float,float);
    virtual ~AISpawnManager();
    void GetBasePosition(UMath::Vector3&);
    void GetBaseForwardVector(UMath::Vector3&);
    bool RespawnAvailable(const UMath::Vector3&,float);
    bool GetSpawnLocation(short&,char&,float&);
    bool CheckSpawnPosition(const UMath::Vector3&,bool,int,int,bool);
private:
    bool GetSpawnPointOnSegment(short&,char&,float&);
    void RefreshSpawnData();
    float mMinSpawnDist;
    float mMaxSpawnDist;
    static const int kMaxSpawnSegments=50;
    static float mMaxGatherDist;
    static int mSpawnSegment[kMaxSpawnSegments];
    static int mNumSpawnSegments;
};

// Shared actual initialized word, native8EB34C. One owner is retained.
extern unsigned int SpawnDistanceScale[1];
