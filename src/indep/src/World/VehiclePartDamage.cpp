#include "../Identifiers/Vehicles.hpp"
#include "../world/CarRenderInfo.hpp"
#include "VehiclePartDamage.h"
#include "../world/CarInfo.hpp"
#include "../generated/attribsys/classes/ecar.h"
#include "../ecstasy/Ecstasy.hpp"
#include "../../bware/inc/bware.hpp"
#include <stdint.h>
#include "../ecstasy/eMath.hpp"
#include <cmath>
class WCollider;
namespace VehicleFX { enum ID; }
extern float RealTimeElapsed;

SlotPool* VehicleDamagePartSlotPool=0;
SlotPool* VehiclePartDamageZoneSlotPool=0;
VehiclePartDamageZone::DamageZoneSlotMapDataType VehiclePartDamageBehaviour::mSlotZoneMapList[120] = {
    {0,12},
    {0,11},
    {0,2},
    {0,10},
    {0,3},
    {0,2},
    {0,6},
    {0,7},
    {0,8},
    {0,9},
    {0,1},
    {0,17},
    {0,18},
    {0,19},
    {0,20},
    {1,15},
    {1,16},
    {1,2},
    {1,6},
    {1,7},
    {1,8},
    {1,9},
    {1,1},
    {1,17},
    {1,18},
    {1,19},
    {1,20},
    {2,21},
    {2,22},
    {2,18},
    {2,17},
    {2,3},
    {2,2},
    {2,6},
    {2,7},
    {2,8},
    {2,9},
    {2,1},
    {2,17},
    {2,18},
    {2,19},
    {2,20},
    {3,13},
    {3,14},
    {3,2},
    {3,3},
    {3,6},
    {3,7},
    {3,8},
    {3,9},
    {3,1},
    {3,17},
    {3,18},
    {3,19},
    {3,20},
    {4,10},
    {4,2},
    {4,6},
    {4,7},
    {4,8},
    {4,9},
    {4,18},
    {4,1},
    {4,17},
    {4,18},
    {4,19},
    {4,20},
    {6,15},
    {6,2},
    {6,6},
    {6,7},
    {6,8},
    {6,9},
    {6,17},
    {6,1},
    {6,17},
    {6,18},
    {6,19},
    {6,20},
    {5,10},
    {5,2},
    {5,6},
    {5,7},
    {5,8},
    {5,9},
    {5,1},
    {5,17},
    {5,18},
    {5,19},
    {5,20},
    {7,15},
    {7,2},
    {7,6},
    {7,7},
    {7,8},
    {7,9},
    {7,1},
    {7,17},
    {7,18},
    {7,19},
    {7,20},
    {8,11},
    {8,3},
    {8,10},
    {8,2},
    {8,15},
    {8,13},
    {8,14},
    {8,21},
    {8,22},
    {8,6},
    {8,7},
    {8,8},
    {8,9},
    {8,1},
    {8,17},
    {8,18},
    {8,19},
    {8,20},
    {65535,65535},
};
VehiclePartDamageBehaviour::BreakableWindowInfoDataType VehiclePartDamageBehaviour::mBreakableWindowInfoList[5] = {
    {1,CAR_PART_KEY_WINDOW_FRONT,13,20},
    {18,CAR_PART_KEY_WINDOW_LEFT_FRONT,15,22},
    {17,CAR_PART_KEY_WINDOW_LEFT_REAR,16,23},
    {19,CAR_PART_KEY_WINDOW_RIGHT_FRONT,17,24},
    {20,CAR_PART_KEY_WINDOW_RIGHT_REAR,18,25},
};
VehiclePartDamageBehaviour::BreakableWindowHashDataType VehiclePartDamageBehaviour::mDamageWindowHashList[1] = {{CAR_PART_KEY_WINDOW_DAMAGE0_UINT,CAR_PART_KEY_WINDOW_DAMAGE0_UINT}};
#pragma data_seg(push, ".data$W63")
static unsigned int unitTestDelay=400;
#pragma data_seg(pop)
#pragma bss_seg(push, ".bss$W64")
static unsigned int uniTestLevel;
#pragma bss_seg(pop)

float VehiclePartDamageBehaviour::CalcPartRotation(bMatrix4* worldMatrix,float maxAngle,
    float springRate,float dampingRate,float inertia)
{
    bMatrix4 inverse,localBasis;
    PcCopyMatrix4(&inverse,worldMatrix);
    bInvertMatrix(&inverse,&inverse);
    eMulMatrix(&localBasis,worldMatrix,&inverse);
    angularVel_ch=mCarRenderInfo->mAngularVelocity;
    linearVel_ch=mCarRenderInfo->mVelocity;
    linearAcc_ch=mCarRenderInfo->mAcceleration;
    eMulVector(&angularVel_ch,&localBasis,&mCarRenderInfo->mAngularVelocity);
    eMulVector(&linearVel_ch,&localBasis,&mCarRenderInfo->mVelocity);
    eMulVector(&linearAcc_ch,&localBasis,&mCarRenderInfo->mAcceleration);
    angularVel_ch.x*=0.15915493667125702f;
    angularVel_ch.y*=0.15915493667125702f;
    angularVel_ch.z*=0.15915493667125702f;
    if (maxAngle<=0.0f) {
        mTrunkAngle=0.0f;
        return mTrunkAngle;
    }
    const float dt=mCarRenderInfo->GetDeltaTime();
    const float incline=worldMatrix->v2.z*0.25f;
    const float target=-(incline<0.0f?incline:0.0f);
    static float spring=springRate;
    static float damping=dampingRate;
    static float friction=inertia;
    float acceleration=((target)-mTrunkAngle)*spring-
        (damping)*mTrunkVel;
    if (std::fabs(linearAcc_ch.x)>0.1f) acceleration-=(linearAcc_ch.x)/friction;
    if (std::fabs(linearAcc_ch.z)>0.35f) acceleration-=((linearAcc_ch.z)/friction)*3.0f;
    if (std::fabs(-angularVel_ch.y)>0.01f) acceleration-=(angularVel_ch.y)*36.0f;
    mTrunkVel=static_cast<float>(acceleration*dt+mTrunkVel);
    const float angle=(dt)*mTrunkVel+mTrunkAngle;
    mTrunkAngle=static_cast<float>(angle);
    if (angle<0.0f) {
        mTrunkVel*=-0.2f;
        mTrunkAngle=0.0f;
    }
    else if (angle>maxAngle) {
        mTrunkAngle=maxAngle;
        mTrunkVel*=-0.5f;
    }
    return mTrunkAngle;
}

void VehiclePartDamageBehaviour::AnimatePart(unsigned int slotId,const bVector3& rotation,bMatrix4* worldMatrix)
{
    Init();
    if (slotId>23) return;
    VehicleDamagePart* part=mDamagePartList[slotId];
    for (int lod=static_cast<int>(mCarRenderInfo->GetMinLodLevel());
         lod<=static_cast<int>(mCarRenderInfo->GetMaxLodLevel());++lod) {
        if (mCarRenderInfo->mCarPartModels[slotId][0][lod].IsHidden()) return;
        if (!part) continue;
        bMatrix4 inverse;
        PcCopyMatrix4(&inverse,worldMatrix);
        bInvertMatrix(&inverse,&inverse);
        bMatrix4* matrix=part->GetMatrix();
        eMulMatrix(matrix,worldMatrix,&inverse);
        const UMath::Vector3& pivot=part->GetPivot();
        bVector3 translation(pivot.x, pivot.y, pivot.z, 0.0f);
        eTranslate(matrix,matrix,&translation);
        eRotateX(matrix,matrix,static_cast<unsigned short>(static_cast<int>(rotation.x*65536.0f)/360));
        eRotateY(matrix,matrix,static_cast<unsigned short>(static_cast<int>(rotation.y*65536.0f)/360));
        eRotateZ(matrix,matrix,static_cast<unsigned short>(static_cast<int>(rotation.z*65536.0f)/360));
        translation.x=-pivot.x;translation.y=-pivot.y;translation.z=-pivot.z;
        eTranslate(matrix,matrix,&translation);
        eMulMatrix(matrix,matrix,worldMatrix);
    }
}

VehiclePartDamageBehaviour::VehiclePartDamageBehaviour(CarRenderInfo* carRenderInfo)
    : mCarRenderInfo(carRenderInfo),mDamageZoneNum(0),mTrunkVel(0.0f),mTrunkAngle(0.0f)
{
    for (unsigned int slot=0;slot<23;++slot)
        mDamagePartList[slot]=new VehicleDamagePart(carRenderInfo,slot);
    for (int zone=0;zone<10;++zone)
        mDamageZoneList[mDamageZoneNum++]=new VehiclePartDamageZone(zone,mSlotZoneMapList);
}
#pragma inline_depth(2)
VehiclePartDamageBehaviour::~VehiclePartDamageBehaviour()
{
    for (unsigned int slot=0;slot<23;++slot)
    {
        if (mDamagePartList[slot]) { delete mDamagePartList[slot]; mDamagePartList[slot]=0; }
    }
    for (unsigned int zone=0;zone<mDamageZoneNum;++zone)
    {
        if (mDamageZoneList[zone]) { delete mDamageZoneList[zone]; mDamageZoneList[zone]=0; }
    }
}
#pragma inline_depth()
void VehiclePartDamageBehaviour::Init()
{
    mDamagePartList[15]->SetPivot(1.73f,-0.96f,0.0f);
    mDamagePartList[10]->SetPivot(-1.13f,-0.86f,0.0f);
}
void VehiclePartDamageBehaviour::Reset()
{
    for (unsigned int slot=0;slot<23;++slot)
    {
        mDamagePartList[slot]->mDamageLevel=0;
        mDamagePartList[slot]->mHidden=false;
        mDamagePartList[slot]->mAnimatable=true;
    }
    for (unsigned int zone=0;zone<mDamageZoneNum;++zone)
    {
        mDamageZoneList[zone]->mDamageLevel=0;
        DamageZone(zone,0);
    }
    ApplyDamage();
}
void VehiclePartDamageBehaviour::DamageZone(int zone,int damageLevel)
{
    VehiclePartDamageZone* damageZone=mDamageZoneList[zone];
    if (!damageZone) return;
    damageZone->mDamageLevel=static_cast<unsigned short>(damageLevel);
    for (int slotIx=0;slotIx<(damageZone->mSlotIdList.data() ? static_cast<int>(damageZone->mSlotIdList.end()-damageZone->mSlotIdList.begin()) : 0);++slotIx)
    {
        int slotID=damageZone->mSlotIdList[slotIx];
        VehicleDamagePart* damagePart=mDamagePartList[slotID];
        if (damagePart)
        {
            int partDamageLevel=damagePart->GetDamageLevel();
            if (partDamageLevel<=damageLevel) partDamageLevel=damageLevel;
            if (partDamageLevel>=1) partDamageLevel=1;
            damagePart->SetDamageLevel(static_cast<unsigned short>(partDamageLevel));
            RideInfo* rideInfo=mCarRenderInfo->GetRideInfo();
            if (rideInfo) rideInfo->SetPart(slotID,damagePart->GetDamagePart(partDamageLevel),false);
            ManageGlassDamage();
        }
    }
}
void VehiclePartDamageBehaviour::ApplyDamage()
{
    if (mCarRenderInfo)
    {
        RideInfo* rideInfo=mCarRenderInfo->GetRideInfo();
        if (rideInfo) rideInfo->UpdatePartsEnabled();
        mCarRenderInfo->UpdateCarParts();
    }
}
void VehiclePartDamageBehaviour::ManageGlassDamage()
{
    for (int window=0;window<5;++window)
    {
        const BreakableWindowInfoDataType& info=mBreakableWindowInfoList[window];
        int level=mDamagePartList[info.mPartSlotId]->GetDamageLevel();
        if (level>=1) level=1;
        if (mCarRenderInfo)
        {
            if (level>0)
            {
                mCarRenderInfo->MasterReplacementTextureTable[info.mReplaceTexId].SetNewNameHash(CAR_PART_KEY_WINDOW_DAMAGE0);
                mCarRenderInfo->MasterReplacementTextureTable[19].SetNewNameHash(CAR_PART_KEY_WINDOW_DAMAGE0);
            }
            else {
                const unsigned int hash=info.mOriginalHash;
                eReplacementTextureTable& entry=mCarRenderInfo->MasterReplacementTextureTable[info.mReplaceTexId];
                if (hash!=entry.hNewNameHash) {
                    entry.hNewNameHash=hash;
                    entry.InvalidateTexture();
                }
            }
        }
    }
}
bMatrix4* VehiclePartDamageBehaviour::GetPartMatrix(unsigned int slotId)
{
    return slotId<=23 ? mDamagePartList[slotId]->GetMatrix() : 0;
}
bool VehiclePartDamageBehaviour::IsPartHidden(unsigned int slotId)
{
    return slotId<23 ? mDamagePartList[slotId]->IsHidden() : true;
}
void VehiclePartDamageBehaviour::HidePart(unsigned int slotId)
{
    if (slotId<=23) mDamagePartList[slotId]->Hide();
}
void VehiclePartDamageBehaviour::Update(bMatrix4* worldMatrix)
{
    Pose(worldMatrix);
    if (mDamagePartList[15]->GetDamageLevel()==1)
    {
        bVector3 rotation;
        rotation.x=0.0f;
        rotation.y=CalcPartRotation(worldMatrix,10.0f/360.0f,2.4f,0.2f,80.0f)*360.0f;
        rotation.z=0.0f;
        AnimatePart(15,rotation,worldMatrix);
    }
    if (mDamagePartList[10]->GetDamageLevel()==1)
    {
        bVector3 rotation;
        rotation.x=0.0f;
        rotation.y=-(CalcPartRotation(worldMatrix,10.0f/360.0f,2.4f,0.2f,130.0f)*360.0f);
        rotation.z=0.0f;
        AnimatePart(10,rotation,worldMatrix);
    }
    if (mDamagePartList[16]->GetDamageLevel()==1)
        CalcPartRotation(worldMatrix,10.0f/360.0f,2.4f,0.2f,80.0f);
}
void VehiclePartDamageBehaviour::DamageVehicle(const DamageZone::Info& damageInfo)
{
    for (unsigned int zone=0;zone<mDamageZoneNum;++zone)
        DamageZone(zone,damageInfo.Get(static_cast<DamageZone::ID>(zone)));
    ApplyDamage();
}
void VehiclePartDamageBehaviour::UnitTest()
{
    --unitTestDelay;
    if (unitTestDelay==0)
    {
        unitTestDelay=30;
        if (++uniTestLevel>1) uniTestLevel=0;
        for (unsigned int zone=0;zone<mDamageZoneNum;++zone) DamageZone(zone,uniTestLevel);
        ApplyDamage();
    }
}
#pragma inline_depth(1)
VehiclePartDamageZone::VehiclePartDamageZone(int zoneId,DamageZoneSlotMapDataType* zoneSlotMappingDataList)
    : mZoneId(zoneId),mDamageLevel(0)
{
    mSlotIdList.reserve(20);
    if (zoneSlotMappingDataList)
    {
        int zone;
        do {
            zone=zoneSlotMappingDataList->mZoneId;
            if (zone==mZoneId) mSlotIdList.push_back(zoneSlotMappingDataList->mSlotId);
            ++zoneSlotMappingDataList;
        } while (zone!=65535);
    }
}
#pragma inline_depth()
void VehiclePartDamageZone::Reset() { mDamageLevel=0; }
void VehiclePartDamageZone::SetDamageLevel(unsigned short damageLevel) { mDamageLevel=damageLevel; }
int VehiclePartDamageZone::GetSlotNum() const {
    if (!mSlotIdList.data()) return 0;
    return static_cast<int>(mSlotIdList.end()-mSlotIdList.begin());
}
int VehiclePartDamageZone::GetSlotID(int index) const { return mSlotIdList[index]; }
VehicleDamagePart::VehicleDamagePart(CarRenderInfo* carRenderInfo,int slotId)
{
    mSlotId=slotId; mDamageLevel=0; mAnimatable=true; mHidden=false;
    mPivot.x=0.0f; mPivot.y=0.0f; mPivot.z=0.0f;
    mMatrix.v0.x=1.0f; mMatrix.v1.y=1.0f; mMatrix.v2.z=1.0f; mMatrix.v3.w=1.0f;
    mMatrix.v0.y=0.0f; mMatrix.v0.z=0.0f; mMatrix.v0.w=0.0f;
    mMatrix.v1.x=0.0f; mMatrix.v1.z=0.0f; mMatrix.v1.w=0.0f;
    mMatrix.v2.x=0.0f; mMatrix.v2.y=0.0f; mMatrix.v2.w=0.0f;
    mMatrix.v3.x=0.0f; mMatrix.v3.y=0.0f; mMatrix.v3.z=0.0f;
    if (carRenderInfo)
    {
        RideInfo* rideInfo=carRenderInfo->GetRideInfo();
        if (rideInfo)
        {
            mDamageParts[0]=rideInfo->GetInstalledPart(mSlotId);
            if (mDamageParts[0])
                mDamageParts[1]=CarPartDB.NewGetCarPart(rideInfo->Type,mSlotId,0,mDamageParts[0],-1);
        }
    }
}
VehicleDamagePart::~VehicleDamagePart() { mDamageParts[0]=0; mDamageParts[1]=0; }
void VehicleDamagePart::Reset() { mDamageLevel=0; mHidden=false; mAnimatable=true; }
void InitVehicleDamage()
{
    VehicleDamagePartSlotPool=bNewSlotPool(112,240,"VehicleDamagePartSlotPool",0);
    VehiclePartDamageZoneSlotPool=bNewSlotPool(24,100,"VehiclePartDamageZoneSlotPool",0);
}
void CloseVehicleDamage()
{
    bDeleteSlotPool(VehicleDamagePartSlotPool);
    bDeleteSlotPool(VehiclePartDamageZoneSlotPool);
}

void VehiclePartDamageBehaviour::Pose(bMatrix4* worldMatrix)
{
    for (unsigned int partIx=0;partIx<23;++partIx)
        mDamagePartList[partIx]->SetMatrix(worldMatrix);
}
