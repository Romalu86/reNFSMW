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

class SkidMaker
{
public:
    SkidMaker() { pSkidSet=0; }
    ~SkidMaker() { MakeNoSkid(); }
    void MakeSkid(Car* pCar,bVector3* position,bVector3* delta_position,int terrain_type,float intensity);
    void MakeNoSkid();
    friend class SkidSet;
private:
    SkidSet* pSkidSet;
};

class SkidSet : public bTNode<SkidSet>
{
    friend struct WorldMemberBindings;
public:
    friend class SkidMaker;
    static void* operator new(size_t size) { return bMalloc(SkidSetSlotPool); }
    static void operator delete(void* pointer) { bFree(SkidSetSlotPool,pointer); }
    SkidSet(SkidMaker* skid_maker,bVector3* position,bVector3* delta_position,int terrain_type,float intensity);
    ~SkidSet();
    void FinishedAddingSkids();
    void Render(eView* view,unsigned char intensityReduction);
    bVector3* GetPosition();
    bVector3* GetBBoxMin();
    bVector3* GetBBoxMax();
    bVector3* GetBBoxCentre() { return &BBoxCentre; }
private:
    int AddSegment(bVector3* position,bVector3* delta_position,bool skid_is_flaming,float intensity);
    int GetTerrainType() { return TheTerrainType; }
    void GetLastPoints(bVector3* position,bVector3* delta_position)
    {
        SkidSegments[NumSkidSegments-1].GetPoints(position,delta_position);
    }
    float GetLastIntensity()
    {
        return static_cast<float>(SkidSegments[NumSkidSegments-1].GetIntensity())*(1.0f/255.0f);
    }
    __declspec(align(16)) bVector3 LastNormal;
    float LastSegmentLength;
    Clan* pClan;
    bPNode* pClanNode;
    SkidMaker* pSkidMaker;
    int TheTerrainType;
    __declspec(align(16)) bVector3 Position;
    __declspec(align(16)) bVector3 BBoxMax;
    __declspec(align(16)) bVector3 BBoxMin;
    SkidSegment SkidSegments[8];
    int NumSkidSegments;
    __declspec(align(16)) bVector3 BBoxCentre;
};

extern bTList<SkidSet> SkidSetList;
extern int PlotSkidsInCaffeine;
extern int PlotSkidPointsInCaffeine;
extern TextureInfo* SkidTextureInfo[29];
SkidSet* CreateNewSkidSet(SkidMaker* skid_maker,bVector3* position,bVector3* delta_position,int terrain_type,float intensity);
void InitSkids(int max_skids);
void CloseSkids();
void DeleteThisSkid(SkidSet* skid_set);
void DeleteAllSkids();
void RenderSkids(eView* view,Clan* clan);
