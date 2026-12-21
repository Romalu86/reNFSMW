#pragma once
// Original float[4] declaration FDR11 00C53BE8; native008F2404.
extern float WorldLightDirectionVector[4];
#include "bMath.hpp"
#include "bList.hpp"
#include "../../libs/support/utility/FastMem.h"
#include <cstddef>
class bChunk;
struct eLightMaterialPlatInfo;
struct eLightMaterialData
{
    float DiffuseMinScale,DiffuseMinR,DiffuseMinG,DiffuseMinB;
    float DiffuseMaxScale,DiffuseMaxR,DiffuseMaxG,DiffuseMaxB;
    float DiffuseMinA,DiffuseMaxA,SpecularPower,SpecularMinScale;
    float SpecularMinR,SpecularMinG,SpecularMinB,SpecularMaxScale;
    float SpecularMaxR,SpecularMaxG,SpecularMaxB,EnvmapPower;
    float EnvmapMinScale,EnvmapMinR,EnvmapMinG,EnvmapMinB;
    float EnvmapMaxScale,EnvmapMaxR,EnvmapMaxG,EnvmapMaxB;
    float MetallicScale,SpecularHotSpot;
};
struct eLightMaterialPlatInterface
{
    eLightMaterialPlatInfo* PlatInfo;
    void CreatePlatInfo();
    void UpdatePlatInfo();
};
struct eLightMaterial : public eLightMaterialPlatInterface, public bTNode<eLightMaterial>
{
    unsigned int NameHash,Version;
    char Name[28];
    eLightMaterialData feData;
    void EndianSwap();
    void BuildData();
};
struct eLightContext { int Type; };
struct eDynamicLightContext : public eLightContext
{
    __declspec(align(16)) bMatrix4 LocalColourMatrix;
    bMatrix4 LocalDirectionMatrix,LocalLightPositions;
    bVector4 LocalEyePosition;
    int NumLights;
    float SunlightIntensity;
    int pad1,pad2;
    bMatrix4 EnvMapMatrix;
};
struct eLightFlare : public bTNode<eLightFlare>
{
    unsigned int NameHash,ColourTint;
    float PositionX,PositionY,PositionZ,ReflectPosZ;
    float DirectionX,DirectionY,DirectionZ;
    unsigned char Type,Flags;
    short ScenerySectionNumber;
    bVector3* GetPosition() { return reinterpret_cast<bVector3*>(&PositionX); }
    bVector3* GetDirection() { return reinterpret_cast<bVector3*>(&DirectionX); }
    static void operator delete(void* memory,std::size_t size)
    { if (memory) gFastMem.Free(memory,static_cast<unsigned int>(size),0); }
};
enum ESHAPER_LIGHT_MODE
{
    LIGHT_WORLD_SPACE=0,
    LIGHT_CAMERA_SPACE=1,
    LIGHT_SUN_DIRECTION=2,
    LIGHT_OPPOSITE_SUN_DIRECTION=3,
    LIGHT_WORLD_POSITION=4,
    LIGHT_INVALID=-1
};
struct eShaperLight
{
    ESHAPER_LIGHT_MODE CameraSpace;
    float Theta,Phi,Red,Green,Blue,Scale;
};
struct eShaperLightRig
{
    unsigned int NameHash;
    eShaperLight Lights[4];
    __declspec(align(16)) bVector3 position;
    int NumOverideSlots;

    // Original default constructor is declaration-only.
    eShaperLightRig();
    // PC004FA970: only position XYZ, hash, count and the four light records.
    eShaperLightRig(ESHAPER_LIGHT_MODE mode0, float theta0, float phi0, float red0, float green0, float blue0, float scale0,
        ESHAPER_LIGHT_MODE mode1, float theta1, float phi1, float red1, float green1, float blue1, float scale1,
        ESHAPER_LIGHT_MODE mode2, float theta2, float phi2, float red2, float green2, float blue2, float scale2,
        ESHAPER_LIGHT_MODE mode3, float theta3, float phi3, float red3, float green3, float blue3, float scale3)
    {
        position.x=0; position.y=0; position.z=0;
        NameHash=0; NumOverideSlots=0;
        Lights[0].CameraSpace=mode0;
        Lights[0].Theta=theta0;
        Lights[0].Phi=phi0;
        Lights[0].Red=red0;
        Lights[0].Green=green0;
        Lights[0].Blue=blue0;
        Lights[0].Scale=scale0;
        Lights[1].CameraSpace=mode1;
        Lights[1].Theta=theta1;
        Lights[1].Phi=phi1;
        Lights[1].Red=red1;
        Lights[1].Green=green1;
        Lights[1].Blue=blue1;
        Lights[1].Scale=scale1;
        Lights[2].CameraSpace=mode2;
        Lights[2].Theta=theta2;
        Lights[2].Phi=phi2;
        Lights[2].Red=red2;
        Lights[2].Green=green2;
        Lights[2].Blue=blue2;
        Lights[2].Scale=scale2;
        Lights[3].CameraSpace=mode3;
        Lights[3].Theta=theta3;
        Lights[3].Phi=phi3;
        Lights[3].Red=red3;
        Lights[3].Green=green3;
        Lights[3].Blue=blue3;
        Lights[3].Scale=scale3;
    }
};
int LoaderShaperLightRigs(bChunk*);
int UnloaderShaperLightRigs(bChunk*);
void SphericalToCartesian(bVector3*,float,float,float);
void CartesianToSpherical(bVector3*,float,float,float);
void elResetLightContext(eDynamicLightContext*);
eLightFlare* eGetNextLightFlareInPool(unsigned int);
void eInitLightFlarePool();
void eResestLightFlarePool();
void RestoreShaperRig(eShaperLightRig*,unsigned int,eShaperLightRig*);
void AddQuickDynamicLight(eShaperLightRig*,unsigned int,float,float,float,float,bVector3*);
void elInit();
void elClose();
void elInitPlat();
void elClosePlat();

// Original named light declarations: FDR11 C31208..C31340.
enum eLightType { ELIGHT_AMBIENT,ELIGHT_FREE_DIRECTIONAL,ELIGHT_OMNI,ELIGHT_FREE_SPOT,ELIGHT_EXCLUDE,ELIGHT_NUM_LIGHTTYPES };
enum eLightAttenuation { ELIGHT_ATTENUATION_NONE=0,ELIGHT_ATTENUATION_NEAR=1,ELIGHT_ATTENUATION_FAR=2,ELIGHT_ATTENUATION_INVERSE=4,ELIGHT_ATTENUATION_INVERSE_SQUARE=8 };
enum eLightShape { ELIGHT_SHAPE_CIRCLE,ELIGHT_SHAPE_RECTANGLE,ELIGHT_SHAPE_SPHERE,ELIGHT_SHAPE_AABB };
enum eLightState { ELIGHT_STATE_OFF,ELIGHT_STATE_ON };
struct eLight
{
    unsigned int NameHash;
    unsigned char Type,AttenuationType,Shape,State;
    unsigned int ExcludeNameHash,Colour;
    float PositionX,PositionY,PositionZ,Size;
    float DirectionX,DirectionY,DirectionZ,Intensity;
    float FarStart,FarEnd,Falloff;
    short ScenerySectionNumber;
    char Name[34];
    // R19: original eLight.hpp own inline scopes; PC access widths retained.
    char* GetName() { return Name; }
    int GetType() { return Type; }
    int GetAttenuationType() { return AttenuationType; }
    int GetState() { return State; }
    bVector3* GetPosition() { return reinterpret_cast<bVector3*>(&PositionX); }
    bVector3* GetDirection() { return reinterpret_cast<bVector3*>(&DirectionX); }
    unsigned int GetColour() { return Colour; }
    float GetSize() { return Size; }
    float GetIntensity() { return Intensity; }
    float GetFarStart() { return FarStart; }
};
class vAABBTree;
struct eLightPack : public bTNode<eLightPack>
{
    short Version;
    signed char EndianSwapped,Pad;
    int ScenerySectionNumber;
    vAABBTree* LightTree;
    int NumTreeNodes;
    eLight* LightArray;
    int NumLights;
    void EndianSwap() { if (!EndianSwapped) EndianSwapped=1; }
};
struct eLightFlarePackHeader : public bTNode<eLightFlarePackHeader>
{
    unsigned int Version,NameHash;
    char Name[32];
    bVector3 BBoxMin,BBoxMax;
    unsigned short NumLightFlares;
    signed char EndianSwapped,Pad;
    unsigned int ScenerySectionNumber;
    bTList<eLightFlare> LightFlareList;
    void EndianSwap() { if (!EndianSwapped) EndianSwapped=1; }
};
int LoaderLights(bChunk*);
int UnloaderLights(bChunk*);

struct eDynamicLight : public bTNode<eDynamicLight>,public eLight {};
struct eDynamicLightPack : public bTNode<eDynamicLightPack>
{
    char Name[32];
    int Enabled;
    bTList<eDynamicLight> DynamicLightList;
};

// Original FDR11 00C312C8/00C312D4 declarations, used by the flare updater.
enum eLightFlareTextures {
    ESLF_TEX_HEADLIGHT_INNER=0,ESLF_TEX_HEADLIGHT_OUTER=1,
    ESLF_TEX_HEADLIGHT_GLOW=2,ESLF_NUM_TEXTURES=3
};
struct eLightFlareParams {
    float MinSize,MaxSize;
    float MaxColour[4];
    float Power,ZBias,MinScale,MaxScale;
    eLightFlareTextures TextureID;
};
void UpdateLightFlareParameters();


// Original FDR11 enums C311FC/C312EC and original eLight.cpp method signature.
enum flareType { FLARE_NORM=0, FLARE_ENV=1, FLARE_REFLECT=2, FLARE_CAT_P1=3, FLARE_CAT_P2=4 };
enum eLightReflexionType { REF_NONE=0, REF_TOPO=1, REF_FAST=2 };
class eView;
int eRenderLightFlare(eView*,eLightFlare*,bMatrix4*,float,eLightReflexionType,
    flareType,float,unsigned int,float);
void eRenderWorldLightFlares(eView*,flareType);
void eRenderLightFlarePool(eView*);
