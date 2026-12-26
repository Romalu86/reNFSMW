#pragma once
#include "../ecstasy/Ecstasy.hpp"

enum CurtainStatus { CT_INACTIVE=0,CT_ACTIVE=1,CT_TURNON=2,CT_OVERIDE=3 };
enum RainType { RAIN=0,INACTIVE=1,NUMTYPES=2 };
enum RainSubType { LIGHT=0,HEAVY=1,NUMSUBTYPES=2 };
enum RainWindType { POINT_WIND=0,VECTOR_WIND=1,NUMWINDTYPES=2 };
enum ChangingStatus { STEADY=0,CHANGE=1,CHANGING=2 };
struct RainPointsDef { bVector3 NormalizedPoint[2]; };
struct RainPointsDef2 { unsigned char status,type,subType,InHeadlights; };
struct OnScreenRainPointsDef
{
    float x,y,timer,Maxtimer,Size,DripSpeed;
    int DripShape;
};
class OnScreenRain
{
public:
    friend class Rain;
    OnScreenRain();
    int GetNumOnScreen() { return NumOnScreen; }
    void Update(eView* view);
    void GetData(int index,float* x,float* y,float* decay,float* size,int* dripShape);
private:
    int NumOnScreen;
    OnScreenRainPointsDef Points[20];
};

class Rain
{
public:
    Rain(eView* view,RainType StartType);
    ~Rain();
    void Init(RainType type,float percent);
    void Update();
    void Render();
    void UpdateAndRender();
    void Wind(float elapsed);
    void Debug();
    void AttachRainCurtain(float x0,float y0,float z0,float x1,float y1,float z1,float x2,float y2,float z2,float x3,float y3,float z3);
    void FindCurtains();
    void FindCurtain();
    void Reset();
    void SetRainIntensity(float percent);
    void Change(RainType type,float percent);
    float GetRainIntensity() { return intensity; }
    float GetCloudIntensity() { return CloudIntensity; }
    float GetRoadDampness() { return RoadDampness; }
    bVector3* GetWind() { return &PrevailingWindSpeed; }
    void SetRoadDampness(float damp) { RoadDampness=damp; }
    void SetPrecipFogColour(unsigned int r,unsigned int g,unsigned int b)
    {
        fogR=r; fogG=g; fogB=b;
    }
    void GetPrecipFogColour(unsigned int* r,unsigned int* g,unsigned int* b)
    { *r = fogR; *g = fogG; *b = fogB; }
    OnScreenRain OSrain;
    int NoRain,NoRainAhead,inTunnel,inOverpass;
    void* the_zone;
    __declspec(align(16)) bVector3 outvex;
    bVector2 twoDpos;
    __declspec(align(16)) bVector3 CamVelLOCAL;
    CurtainStatus IsValidRainCurtainPos;
    int renderCount;
private:

    friend struct RainNativeBindings;
    void SeedCurtainXZ(RainPointsDef* rainpoints);
    void SeedCurtainX(RainPointsDef* rainpoints);
    void UpdateAndRenderCurtain();
    void Seed(RainPointsDef* rainpoints,bVector3* CameraPosition,bVector3* CameraDirection);
    eView* MyView;
    float intensity,CloudIntensity;
    unsigned int DesiredActive,NewSwapBuffer,OldSwapBuffer;
    RainPointsDef RainPoints[350];
    RainPointsDef2 RainPointsInf[350];
    int NumRainPoints;
    unsigned int NumOfType[2],DesiredNumOfType[2];
    float Percentages[2],precipWindEffect[2][2];
    TextureInfo* texture_info[2];
    __declspec(align(16)) bVector3 OldCarDirection;
    bVector3 precipRadius[2],precipSpeedRange[2];
    float precipZconstant[2];
    RainWindType windType[2];
    float CameraSpeed;
    __declspec(align(16)) bVector3 windSpeed;
    bVector3 DesiredwindSpeed;
    float DesiredWindTime,windTime;
    unsigned int fogR,fogG,fogB;
    bVector2 aabbMax,aabbMin;
    ePoly PRECIPpoly[2];
    bMatrix4 local2world,world2localrot;
    float LenModifier,DesiredIntensity,DesiredCloudyness,DesiredRoadDampness,RoadDampness;
    float percentPrecip[2];
    __declspec(align(16)) bVector3 PrevailingWindSpeed;
    float WeatherTime,DesiredWeatherTime;
    bVector3 Velocities[2][10];
    bVector2 ent0,ent1,ext0,ext1;
    unsigned char entFLAG,extFLAG;
    __declspec(align(16)) bVector3 RainCurtainPos[4];
    float CurtainLength;
    __declspec(align(16)) RainPointsDef CurtainRainPoints[200];
};
void SetRainBase();
void SetOverRideRainIntensity(float intensity);
int AmIinATunnel(eView* view,int CheckOverPass);
int AmIinATunnelSlow(eView* view,int checkOverPass);
float GetDesiredCloudyness(float x,float y);
float GetDesiredRainIntensity(float x,float y);

struct RainQuad
{
    __declspec(align(16)) bVector3 position;
    unsigned int colour;
    float u0,v0,u1,v1;
    __declspec(align(16)) bVector3 across,down;
    RainQuad();
};
bool BeginRainBatch(eView* view,TextureInfo* texture,bMatrix4* matrix,unsigned int quads);
void AppendRainQuad(const RainQuad& quad);
void EndRainBatch();
extern unsigned int precipDEBUG;
extern float precipPERCENT,rainOverrideIntensity,twkCloudsMinAmount;
extern int FogControlOverRide;

struct FogQuery
{
    float FogFalloff,FogFalloffX,FogFalloffY,DistFogStart,DistFogPower;
    unsigned int DistFogColour;
    int CalculateFogInfo(eView* view,int InFE);
};

extern FogQuery sceneFogQuery;

void CreateWindRotMatrix(eView* view,bMatrix4* windrot,int offset,bMatrix4* pcSource);
