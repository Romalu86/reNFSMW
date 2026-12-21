#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bSlotPool.hpp"
#include <stddef.h>

class Clan;
class Car;
class eView;
class SkidSet;
struct TextureInfo;
extern SlotPool* SkidSetSlotPool;

// Original Skids.hpp declarations, PS2 FDR29. PC layout: 16 bytes.
class SkidSegment
{
public:
    bVector3* GetPosition() { return reinterpret_cast<bVector3*>(Position); }
    void SetIntensity(unsigned char intensity) { Intensity=intensity; }
    unsigned char GetIntensity() { return Intensity; }
    void SetPoints(bVector3* position,bVector3* delta_position);
    void GetPoints(bVector3* position,bVector3* delta_position);
    void GetEndPoints(bVector3* left_point,bVector3* right_point);
private:
    float Position[3];
    signed char DeltaPosition[3];
    unsigned char Intensity;
};
static_assert(sizeof(SkidSegment)==16,"PC SkidSegment layout");

class SkidMaker
{
public:
    SkidMaker() { pSkidSet=0; }
    ~SkidMaker() { MakeNoSkid(); }
    void MakeSkid(Car*,bVector3*,bVector3*,int,float);
    void MakeNoSkid();
    friend class SkidSet;
private:
    SkidSet* pSkidSet;
};
static_assert(sizeof(SkidMaker)==4,"PC SkidMaker layout");

// The PC constructor and renderer prove the member alignments and 0x110
// allocation. The four-byte vector padding is not assigned by xyz copies.
class SkidSet : public bTNode<SkidSet>
{
    friend struct VC71Stage18EmissionAccess;
public:
    friend class SkidMaker;
    static void* operator new(size_t) { return bMalloc(SkidSetSlotPool); }
    static void operator delete(void* pointer) { bFree(SkidSetSlotPool,pointer); }
    SkidSet(SkidMaker*,bVector3*,bVector3*,int,float);
    ~SkidSet();
    void FinishedAddingSkids();
    void Render(eView*,unsigned char);
    bVector3* GetPosition();
    bVector3* GetBBoxMin();
    bVector3* GetBBoxMax();
    bVector3* GetBBoxCentre() { return &BBoxCentre; }
private:
    int AddSegment(bVector3*,bVector3*,bool,float);
    int GetTerrainType() { return TheTerrainType; }
    void GetLastPoints(bVector3* position,bVector3* delta_position)
    {
        SkidSegments[NumSkidSegments-1].GetPoints(position,delta_position);
    }
    float GetLastIntensity()
    {
        return static_cast<float>(SkidSegments[NumSkidSegments-1].GetIntensity())*(1.0f/255.0f);
    }
    __declspec(align(16)) bVector3 LastNormal;       // PC +10
    float LastSegmentLength;             // PC +20
    Clan* pClan;                          // PC +24
    bPNode* pClanNode;                     // PC +28
    SkidMaker* pSkidMaker;                 // PC +2C
    int TheTerrainType;                   // PC +30
    __declspec(align(16)) bVector3 Position;         // PC +40
    __declspec(align(16)) bVector3 BBoxMax;          // PC +50
    __declspec(align(16)) bVector3 BBoxMin;          // PC +60
    SkidSegment SkidSegments[8];          // PC +70
    int NumSkidSegments;                  // PC +F0
    __declspec(align(16)) bVector3 BBoxCentre;       // PC +100
};
static_assert(sizeof(SkidSet)==272,"PC SkidSet layout");

extern bTList<SkidSet> SkidSetList;
extern int PlotSkidsInCaffeine;
extern int PlotSkidPointsInCaffeine;
extern TextureInfo* SkidTextureInfo[29];
SkidSet* CreateNewSkidSet(SkidMaker*,bVector3*,bVector3*,int,float);
void InitSkids(int);
void CloseSkids();
void DeleteThisSkid(SkidSet*);
void DeleteAllSkids();
void RenderSkids(eView*,Clan*);
