#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bMath.hpp"
#include "../../bware/inc/bChunk.hpp"

class eView;
// Original RegionType and named structures, PS2 FDR11 C31700/C31718/C3173C/C31748.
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
static_assert(sizeof(GenericRegion)==164,"PC GenericRegion layout");
class WeatherRegionPack : public bTNode<WeatherRegionPack>
{
public:
    int Version,NumRegions;
};
static_assert(sizeof(WeatherRegionPack)==16,"PC WeatherRegionPack layout");
class RegionQuery
{
public:
    float FogFalloff,FogFalloffX,FogFalloffY,DistFogStart,DistFogPower;
    unsigned int DistFogColour;
    GenericRegion* region;
    int CalculateRegionInfo(eView*,RegionType,int);
};
static_assert(sizeof(RegionQuery)==28,"PC RegionQuery layout");
extern bTList<GenericRegion> RegionLists[NUM_REGION_TYPES];
extern int RegionCount[NUM_REGION_TYPES];
extern bVector3 cPos;
extern float BaseFogFalloff,BaseFogFalloffX,BaseFogFalloffY,BaseWeatherFog,BaseWeatherFogStart;
extern int BaseWeatherFogColourR,BaseWeatherFogColourG,BaseWeatherFogColourB;
extern int FogControlOverRide;
int LoaderWeatherMan(bChunk*);
int UnloaderWeatherMan(bChunk*);
void AddRegion(GenericRegion*);
void RemoveRegion(GenericRegion*);
void ChangeRegion(GenericRegion*,bVector3*,float,unsigned int,float,float,float,float,float,float,float);
GenericRegion* GenericRegionQuery(bVector3*,RegionType);
unsigned int InRegion(bVector3*,GenericRegion*);
int DepthRegion(GenericRegion*,GenericRegion*);
void GetHorizonScreenPoint(eView*,float*,float*);
