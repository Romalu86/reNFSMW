#pragma once
#include "CarInfo.hpp"
#include "Damagezones.h"
#include "../World/interfaces/IVehicleDamageBehaviour.h"
#include "../generated/attribsys/classes/ecar.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../ecstasy/eLight.hpp"
#include "WWorldPos.h"
#include <cstddef>
#include <cstring>

class WCollider;
// Original CPP-local type, shared here for the original CarRenderConn consumer.
// Only its established20-byte node geometry is exposed; ownership stays in CPP.
class CarEmitterPosition : public bSNode<CarEmitterPosition>
{
public:
    float X,Y,Z;
    ePositionMarker* PositionMarker;
    static void* operator new(std::size_t);
    static void operator delete(void*);
    explicit CarEmitterPosition(ePositionMarker*);
    CarEmitterPosition(float,float,float);
};
static_assert(sizeof(CarEmitterPosition)==20,"PC emitter-position pool slot size");
namespace VehicleFX { enum ID; }

// Original CarRender.cpp-local type. The shared declaration location is
// provisional; see the temporary-name journal. Its native size is four bytes.
class CarPartModel
{
    friend class CarRenderInfo;
    friend class VehicleRenderConn;
    unsigned int mModel;
public:
    CarPartModel();
    ~CarPartModel();
    void Clear();
    int IsHidden();
    void Hide(int hide);
    eModel* GetModel();
    void SetModel(eModel* model);
    bool IsLodMissing() const;
};

enum eCullableCarParts
{
    CULLABLE_CAR_PART_TIRE_FL=0,CULLABLE_CAR_PART_TIRE_FR=1,CULLABLE_CAR_PART_TIRE_RR=2,CULLABLE_CAR_PART_TIRE_RL=3,
    CULLABLE_CAR_PART_BRAKE_FL=4,CULLABLE_CAR_PART_BRAKE_FR=5,CULLABLE_CAR_PART_BRAKE_RR=6,CULLABLE_CAR_PART_BRAKE_RL=7,
    CULLABLE_CAR_PART_SIDE_FRONT=8,CULLABLE_CAR_PART_SIDE_REAR=9,CULLABLE_CAR_PART_UNDERNEATH=10,NUM_CULLABLE_CAR_PARTS=11
};
struct __declspec(align(16)) CarPartInfo
{
    bVector3 Position;
    int NumCulledNotVisible,NumCulledVisible;
    bool IsVisible;
};
class CarPartCuller
{
    CarPartInfo CarPartInfoTable[11];
public:
    // PC0075F717..0075F727; original CarRender.cpp local definition line455.
    CarPartCuller() { std::memset(CarPartInfoTable,0,sizeof(CarPartInfoTable)); }
    void InitPart(eCullableCarParts,const bVector3*);
    void CullParts(bVector3*,unsigned short);
    void RenderPart(eCullableCarParts,eView*,const bMatrix4*,unsigned short);
    // PC00736FE0..00736FEE; original local definition line463.
    bool IsPartVisible(eCullableCarParts type) { return CarPartInfoTable[type].IsVisible; }
};
static_assert(sizeof(CarPartInfo)==32,"PC culling part stride");
static_assert(sizeof(CarPartCuller)==352,"PC culling table size");

// Original named members: PS2 own records017F2D24..017F2D48. PC constructor
// 0075F5D0 and destructor007556C0 independently establish this layout; the
// native WWorldPos is0x3C and PC bool fields occupy one byte.
class CarRenderInfo
{
    friend class VehicleRenderConn;
public:
    enum CarReplacementTexID;
    float AnimTime;
    __declspec(align(16)) bVector3 mVelocity;
    bVector3 mAngularVelocity,mAcceleration;
    IVehiclePartDamageBehaviour* mDamageBehaviour;
    const WCollider* mWCollider;
    WWorldPos mWorldPos;
    RideInfo* pRideInfo;
    CarTypeInfo* pCarTypeInfo;
    unsigned short LastCarPartChanged;
    __declspec(align(16)) bVector3 AABBMin;
    bVector3 AABBMax,ModelOffset,PivotPosition;
    TextureInfo *ShadowTexture,*ShadowRampTexture;
    eLightMaterial *LightMaterial_CarSkin,*LightMaterial_Carbon,*LightMaterial_WindowTint,
        *LightMaterial_WheelRim,*LightMaterial_Caliper,*LightMaterial_Spoiler,
        *LightMaterial_Roof,*LightMaterial_Spinner;
    int CarbonHood;
    eDynamicLightContext* Car_light_context;
    unsigned int CarFrame;
    bTList<eLightFlare> LightFlareList;
    float CarTimebaseStart;
    float WheelYRenderOffset[4],WheelWidths[2],WheelRadius[2],WheelWidthScales[4],WheelRadiusScales[4],WheelBrakeMarkerY[2];
    bool mEmitterPositionsInitialized;
    bSList<CarEmitterPosition> EmitterPositionList[28];
    eReplacementTextureTable MasterReplacementTextureTable[73],CarbonReplacementTextureTable[73];
    eReplacementTextureTable DecalReplacementTextureTable[48],BrakeLeftReplacementTextureTable[2],BrakeRightReplacementTextureTable[2];
    CarPartModel mCarPartModels[76][1][5];
    int SpecialFX;
    float mCar_elevation;
    int NOSstate;
    unsigned short mSteeringR,mSteeringL;
    __declspec(align(16)) bMatrix4 LastFewMatrices[3];
    bVector3 LastFewPositions[3];
    int matrixIndex;
    ePositionMarker *SpoilerPositionMarker,*SpoilerPositionMarker2,*RoofScoopPositionMarker;
    unsigned int AAflags;
    int AAdraw_solid,AAdraw_alpha,AAdraw_shadows;
private:
    UsedCarTextureInfo mUsedTextureInfos;
    unsigned int mOnLights,mBrokenLights;
    CARPART_LOD mMinLodLevel,mMaxLodLevel,mMinReflectionLodLevel;
    __declspec(align(16)) CarPartCuller TheCarPartCuller;
    DamageZone::Info mDamageZoneInfo;
    float mDeltaTime,mRadius;
    Attrib::Gen::ecar mAttributes;
    bool mFlashing;
    float mFlashInterval;
    DamageZone::Info mDamageInfoCache;
    bool mWheelWobbleEnabled[4];
    bool mMirrorLeftWheels;
public:
    explicit CarRenderInfo(RideInfo* ride);
    const Attrib::Gen::ecar& GetAttributes() const;
    void SetDeltaTime(float dt);
    float GetDeltaTime() const;
    void SetRadius(float radius);
    void SetCollider(const WCollider* collider);
    void SetAnimationTime(float time);
    void SetWheelWobble(unsigned int wheel,bool enable);
    void SetFlashing(bool value);
    void UpdateFlashing();
    void SetCarRenderFlags(int draw_solid,int draw_alpha,int draw_shadows);
    RideInfo* GetRideInfo() const;
    CARPART_LOD GetMinLodLevel() const;
    CARPART_LOD GetMaxLodLevel() const;
    void SetBrokenLights(unsigned int ids);
    void SetLights(unsigned int ids);
    bool IsLightBroken(VehicleFX::ID id) const;
    bool IsLightOn(VehicleFX::ID id) const;
    ~CarRenderInfo();
    void Init();
    void Refresh();
    int GetEmitterPositions(bSList<CarEmitterPosition>&,const unsigned int*,int);
    void GetLightPositions(bSList<CarEmitterPosition>&,unsigned int);
    void RenderPart(eView*,CarPartModel*,bMatrix4*,eDynamicLightContext*,unsigned int);
    void UpdateCarReplacementTextures();
    void SwitchSkin(RideInfo* ride);
    void UpdateDecalTextures(RideInfo* ride);
    void CreateCarLightFlares();
    void InitEmitterPositions(bVector4*);
    void UpdateWheelYRenderOffset();
    void UpdateLightStateTextures();
    void UpdateCarParts();
    void SetDamageInfo(const DamageZone::Info&);
    void SetPlayerDamage(const DamageZone::Info&);
    unsigned int FindCarPart(int);
    unsigned int HideCarPart(int,bool);
    void SetCarDamageState(bool,unsigned int,unsigned int);
    void SetCarGlassDamageState(bool,CarReplacementTexID,unsigned int,unsigned int);
    bool Render(eView* view,const bVector3* position,const bMatrix4* body_matrix,
        bMatrix4* tire_matrices,bMatrix4* brake_matrices,bMatrix4* spinner_matrices,
        unsigned int extra_render_flags,int force_light_state,int reflexion,
        float shadow_scale,CARPART_LOD tireLOD,CARPART_LOD carLOD);
    void RenderFlaresOnCar(eView* view,const bVector3* position,const bMatrix4* body_matrix,
        int force_light_state,int reflexion,int renderFlareFlags);
    void RenderTextureHeadlights(eView*,bMatrix4*,unsigned int);
    void DrawAmbientShadow(eView*,const bVector3*,float,bMatrix4*,bMatrix4*,bMatrix4*);
    void DrawKeithProjShadow(eView*,const bVector3*,bMatrix4*,bMatrix4*,bMatrix4*,int);
};
static_assert(offsetof(CarRenderInfo,pRideInfo)==0x84,"PC ride access");
static_assert(offsetof(CarRenderInfo,EmitterPositionList)==0x15C,"PC emitter-list vector construction");
static_assert(offsetof(CarRenderInfo,mCarPartModels)==0xB84,"PC model vector construction");
static_assert(sizeof(CarRenderInfo)==0x17E0,"PC allocation in VehicleRenderConn::UpdateLoading");

inline CARPART_LOD CarRenderInfo::GetMaxLodLevel() const { return mMaxLodLevel; }

inline void CarRenderInfo::SetCollider(const WCollider* collider) { mWCollider=collider; }

inline CARPART_LOD CarRenderInfo::GetMinLodLevel() const { return mMinLodLevel; }

inline RideInfo* CarRenderInfo::GetRideInfo() const { return pRideInfo; }

inline float CarRenderInfo::GetDeltaTime() const { return mDeltaTime; }

inline int CarPartModel::IsHidden() { return mModel&1; }

inline void CarRenderInfo::SetAnimationTime(float time) { AnimTime=time; }

inline void CarRenderInfo::SetBrokenLights(unsigned int ids) { mBrokenLights=ids; }

inline void CarRenderInfo::SetDeltaTime(float dt) { mDeltaTime=dt; }

inline void CarRenderInfo::SetFlashing(bool value) { mFlashing=value; }

inline void CarRenderInfo::SetLights(unsigned int ids) { mOnLights=ids; }

inline void CarRenderInfo::SetRadius(float radius) { mRadius=radius; }

inline void CarRenderInfo::SetWheelWobble(unsigned int wheel,bool enable) { mWheelWobbleEnabled[wheel]=enable; }
