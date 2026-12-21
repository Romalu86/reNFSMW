#pragma once
#include "../ecstasy/Ecstasy.hpp"

// Original complete names, PS2 FDR11 C317FC/C31808, FDR30 1826BDC..1826C60.
// This PC uses350 rain points and20 on-screen drops. The native epInitViews
// allocation is0x5180; required member alignment is represented by alignas,
// including actual curtain positions3830 and curtain point array3880.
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
    void Update(eView*);
    void GetData(int,float*,float*,float*,float*,int*);
private:
    int NumOnScreen;
    OnScreenRainPointsDef Points[20];
};
static_assert(sizeof(OnScreenRain)==564,"PC OnScreenRain layout");
class Rain
{
public:
    Rain(eView*,RainType);
    ~Rain();
    void Init(RainType,float);
    void Update();
    void Render();
    void UpdateAndRender();
    void Wind(float);
    void Debug();
    void AttachRainCurtain(float,float,float,float,float,float,float,float,float,float,float,float);
    void FindCurtains();
    void FindCurtain();
    void Reset();
    void SetRainIntensity(float);
    void Change(RainType,float);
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
    // Original own rain.cpp scopes0188330C/01883F30/01884A94.
    friend struct RainNativeBindings;
    void SeedCurtainXZ(RainPointsDef*);
    void SeedCurtainX(RainPointsDef*);
    void UpdateAndRenderCurtain();
    void Seed(RainPointsDef*,bVector3*,bVector3*);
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
void SetOverRideRainIntensity(float);
int AmIinATunnel(eView*,int);
int AmIinATunnelSlow(eView*,int);
float GetDesiredCloudyness(float,float);
float GetDesiredRainIntensity(float,float);

struct RainQuad
{
    __declspec(align(16)) bVector3 position;
    unsigned int colour;
    float u0,v0,u1,v1;
    __declspec(align(16)) bVector3 across,down;
    RainQuad();
};
bool BeginRainBatch(eView*,TextureInfo*,bMatrix4*,unsigned int);
void AppendRainQuad(const RainQuad&);
void EndRainBatch();
extern unsigned int precipDEBUG;
extern float precipPERCENT,rainOverrideIntensity,twkCloudsMinAmount;
extern int FogControlOverRide;

// Original FDR30 type01826C84; all six fields are used by the PC query.
struct FogQuery
{
    float FogFalloff,FogFalloffX,FogFalloffY,DistFogStart,DistFogPower;
    unsigned int DistFogColour;
    int CalculateFogInfo(eView*,int);
};
static_assert(sizeof(FogQuery)==24,"Native FogQuery value geometry");
extern FogQuery sceneFogQuery; // PC009AE364, original global name unproved

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(Rain)==0x5180,"native rain allocation in epInitViews");
#endif

// Original own rain.cpp procedure0188C888; current native0073CAD0.
void CreateWindRotMatrix(eView*,bMatrix4*,int,bMatrix4*);
