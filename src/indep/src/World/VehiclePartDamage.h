#pragma once
#include "interfaces/IVehicleDamageBehaviour.h"
#include "../world/CarInfo.hpp"
#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UMath.h"
#include "../../bware/inc/bSlotPool.hpp"
#include <cstddef>
class CarRenderInfo;
struct ePositionMarker;
extern SlotPool* VehicleDamagePartSlotPool;
extern SlotPool* VehiclePartDamageZoneSlotPool;
class VehicleDamagePart
{
    friend class VehiclePartDamageBehaviour;
public:
    static void* operator new(std::size_t) { return bOMalloc(VehicleDamagePartSlotPool); }
    static void operator delete(void* memory) { bFree(VehicleDamagePartSlotPool,memory); }
    VehicleDamagePart(CarRenderInfo*,int);
    ~VehicleDamagePart();
    void Reset();
    CarPart* GetDamagePart(int ix) { return mDamageParts[ix]; }
    int GetSlotID() const;
    unsigned short GetDamageLevel() const { return mDamageLevel; }
    void SetDamageLevel(unsigned short level) { mDamageLevel=level; }
    bMatrix4* GetMatrix() { return &mMatrix; }
    void SetMatrix(bMatrix4*);
    bool IsAnimatable() const;
    bool IsHidden() const { return mHidden; }
    void Hide() { mHidden=true; }
    void UnHide();
    const UMath::Vector3& GetPivot() const { return mPivot; }
    void SetPivot(float x,float y,float z) { mPivot.x=x; mPivot.y=y; mPivot.z=z; }
private:
    unsigned short mDamageLevel;
    int mSlotId;
    CarPart* mDamageParts[2];
    UMath::Vector3 mPivot; // Original COORD3 alias resolves to UMath::Vector3.
    __declspec(align(16)) bMatrix4 mMatrix;
    bool mAnimatable,mHidden;
    unsigned int mSlotHash;
};
class VehiclePartDamageZone
{
    friend class VehiclePartDamageBehaviour;
public:
    struct DamageZoneSlotMapDataType { int mZoneId,mSlotId; };
    static void* operator new(std::size_t) { return bOMalloc(VehiclePartDamageZoneSlotPool); }
    static void operator delete(void* memory) { bFree(VehiclePartDamageZoneSlotPool,memory); }
    VehiclePartDamageZone(int,DamageZoneSlotMapDataType*);
    
    void Reset();
    void SetDamageLevel(unsigned short);
    int GetSlotNum() const; int GetSlotID(int) const; int GetZoneID() const;
private:
    int mZoneId;
    unsigned short mDamageLevel;
    // Original legacy STL vector has16-byte PC storage. Modern STL layout and
    // its original clear/storage-release contract remain open; no filler field.
    UTL::Std::vector<int,_type_vector> mSlotIdList;
};
class VehiclePartDamageBehaviour : public IVehiclePartDamageBehaviour
{
public:
    struct BreakableWindowInfoDataType {
        int mPartSlotId; unsigned int mOriginalHash,mReplaceTexId,mReplaceTexId2;
    };
    struct BreakableWindowHashDataType { unsigned int mWindowHash,mWindowHash2; };
    VehiclePartDamageBehaviour(CarRenderInfo*);
    ~VehiclePartDamageBehaviour() ;
    void Init() ; void Reset() ;
    bMatrix4* GetPartMatrix(unsigned int) ;
    bool IsPartHidden(unsigned int) ;
    void HidePart(unsigned int) ;
    void Update(bMatrix4*) ; void Pose(bMatrix4*) ;
    void DamageVehicle(const DamageZone::Info&) ;
    void UnitTest() ;
private:
    void ManageGlassDamage(); void DamageZone(int,int); void ApplyDamage();
    void ManageHoodAnimation(); float ManageTrunkAnimation(bMatrix4*); void ManageDoorAnimation();
    float CalcPartRotation(bMatrix4*,float,float,float,float);
    void AnimatePart(unsigned int,const bVector3&,bMatrix4*);
    ePositionMarker* FindPositionMarker(const char*);
    void InitAnimationPivot(unsigned int,const char*);
    static BreakableWindowInfoDataType mBreakableWindowInfoList[5];
    static BreakableWindowHashDataType mDamageWindowHashList[1];
    static VehiclePartDamageZone::DamageZoneSlotMapDataType mSlotZoneMapList[120];
    CarRenderInfo* mCarRenderInfo;
    unsigned int mDamageZoneNum;
    VehiclePartDamageZone* mDamageZoneList[10];
    VehicleDamagePart* mDamagePartList[23];
    __declspec(align(16)) bVector3 linearAcc_ch;
    bVector3 linearVel_ch,angularVel_ch;
    float mTrunkVel,mTrunkAngle;
};
void InitVehicleDamage(); void CloseVehicleDamage();
static_assert(sizeof(VehicleDamagePart)==112,"PC VehicleDamagePart layout");
static_assert(sizeof(VehiclePartDamageBehaviour)==208,"PC damage behaviour layout");


inline void VehicleDamagePart::SetMatrix(bMatrix4* matrix)
{ PcCopyMatrix4(&mMatrix,matrix); }
