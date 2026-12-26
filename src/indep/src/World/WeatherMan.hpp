#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

class eView;

enum RegionType
{
    REGION_RAIN=0,REGION_FOG=1,REGION_SNOW=2,REGION_WIND=3,REGION_CLEAR=4,
    REGION_TUNNEL=5,REGION_HORIZON_COLOUR=6,REGION_FOG_VOLUME=7,REGION_BLOOM=8,
    NUM_REGION_TYPES=9,ALL_REGIONS=10,NULL_REGION=-1
};
class GenericRegion : public bTNode<GenericRegion>
{
public:
    RegionType GetType() { return static_cast<RegionType>(Type); }
    void SetType(int type) { Type=type; }
    char Name[32],GroupName[32];
    int Type;
    unsigned int FogColour;
    float FogStart,Parameter1,PositionX,PositionY,PositionZ,Radius,Intensity;
    float FarFalloffStart,FogFalloff,FogFalloffX,FogFalloffY,ScreenPosX,ScreenPosY;
    unsigned int NameHash,GroupNameHash;
    int Shape,Blend;
    float modifier;
    unsigned int inFlags;
    float effect;
    int dynamic;
};

class WeatherRegionPack : public bTNode<WeatherRegionPack>
{
public:
    int Version,NumRegions;
};

class RegionQuery
{
public:
    float FogFalloff,FogFalloffX,FogFalloffY,DistFogStart,DistFogPower;
    unsigned int DistFogColour;
    GenericRegion* region;
    int CalculateRegionInfo(eView* view,RegionType regionKind,int InFE);
};

extern bTList<GenericRegion> RegionLists[NUM_REGION_TYPES];
extern int RegionCount[NUM_REGION_TYPES];
extern bVector3 cPos;
extern float BaseFogFalloff,BaseFogFalloffX,BaseFogFalloffY,BaseWeatherFog,BaseWeatherFogStart;
extern int BaseWeatherFogColourR,BaseWeatherFogColourG,BaseWeatherFogColourB;
extern int FogControlOverRide;
int LoaderWeatherMan(bChunk* bchunk);
int UnloaderWeatherMan(bChunk* bchunk);
void AddRegion(GenericRegion* region);
void RemoveRegion(GenericRegion* region);
void ChangeRegion(GenericRegion* region,bVector3* position,float intensity,unsigned int colour,float radius,float falloffstart,float fog_falloff,float fog_falloff_x,float fog_falloff_y,float fogstart,float modifier);
GenericRegion* GenericRegionQuery(bVector3* position,RegionType Rtype);
unsigned int InRegion(bVector3* position,GenericRegion* region);
int DepthRegion(GenericRegion* before,GenericRegion* after);
void GetHorizonScreenPoint(eView* view,float* screenX,float* y);
