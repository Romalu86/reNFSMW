#include "../AIVehicleHelicopter.h"
#include "../../Physics/PhysicsObject.h"
#include "../../world/WRoadNetwork.h"

// Original global declaration FDR0 00797B58; PC90D61C.
#pragma bss_seg(".bss$098")
AIVehicleHelicopter* gHeliVehicle;
#pragma bss_seg(MW_ZERO_SECTION)
// Own original bool declaration0079ACB4; native storage90D621 is shared with pursuit.
bool bIgnoreHeliSheet;

// PC 004098D0 | PS2 HeliVehicleActive__Fv
bool HeliVehicleActive()
{
    return gHeliVehicle!=0;
}


void AIVehicleHelicopter::SetDestinationVelocity(const UMath::Vector3& v)
{
    mDestinationVelocity = v;
    mDestinationVelocity.x *= 9.0f;
    mDestinationVelocity.y *= 9.0f;
    mDestinationVelocity.z *= 9.0f;
    mDestinationVelocity.x = (mDestinationVelocity.x + v.x) * 0.1f;
    mDestinationVelocity.y = (mDestinationVelocity.y + v.y) * 0.1f;
    mDestinationVelocity.z = (mDestinationVelocity.z + v.z) * 0.1f;
}


bool AIVehicleHelicopter::StartPathToPoint(UMath::Vector3& point)
{
    ResetDriveToNav(SELECT_CENTER_LANE);
    WRoadNav* road=GetDriveToNav();
    return road->FindPath(&point, 0, 0);
}


bool AIVehicleHelicopter::FilterHeliAltitude(UMath::Vector3& point)
{
    bVector2 query;
    query.x = point.z;
    query.y = -point.x;
    bool valid;
    float elevation = mHeliSheetCoord.GetElevation(query, 0, &valid);
    if (valid) {
        if (elevation > point.y)
            point.y = elevation;
        return true;
    }
    return false;
}

AIVehicleHelicopter::~AIVehicleHelicopter()
{
    gHeliVehicle=0;
}

void AIVehicleHelicopter::UpdateFuel(float dT)
{
    mHeliFuelTimeRemaining-=dT;
    if(mHeliFuelTimeRemaining<0.0f)
    {
        mHeliFuelTimeRemaining=0.0f;
        if(!IsCurrentGoal(UCrc32("AIGoalHeliExit")))
            SetGoal(UCrc32("AIGoalHeliExit"));
    }
}

#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IRigidBody.h"

void AIVehicleHelicopter::RestrictPointToRoadNet(UMath::Vector3& seekPosition)
{
    WRoadNav* road_nav=GetDriveToNav();
    road_nav->SetNavType(WRoadNav::kTypeTraffic);
    road_nav->SetLaneType(WRoadNav::kLaneTraffic);
    UMath::Vector3 forward;
    IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody()->GetForwardVector(forward);
    road_nav->InitAtPoint(seekPosition,forward,false,0.0f);
    if(road_nav->IsValid())
    {
        seekPosition.x=road_nav->GetPosition().x;
        seekPosition.z=road_nav->GetPosition().z;
    }
}

#include "../../generated/attribsys/classes/pursuitlevels.h"

void AIVehicleHelicopter::SetFuelFull()
{
    gHeliVehicle=this;
    ISimable* simable=IPlayer::First(PLAYER_LOCAL)->GetSimable();
    if(!simable) return;
    IPerpetrator* perp;
    simable->PcQueryInterface<IPerpetrator>(&perp);
    if(!perp) return;
    Attrib::Gen::pursuitlevels* level=perp->GetPursuitLevelAttrib();
    if(level) mHeliFuelTimeRemaining=level->HeliFuelTime();
}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../VehicleBehaviorBindings.hpp"

// Original scalar declaration identity00797BE8, with identical PS2/PC75.0f value.
float kHeliVisualSphere=75.0f;
// Only the two original ctor operations access this zero-filled live scalar.
// Its source identifier is unproved; no other semantic role is asserted.
static float HelicopterConstructionAccumulator;
AIVehicleHelicopter::AIVehicleHelicopter(const BehaviorParams& bp)
    : AIVehiclePursuit(bp),IAIHelicopter(bp.fowner),
      mPerpHiddenFromMe((HelicopterConstructionAccumulator=static_cast<float>(
          static_cast<long double>(HelicopterConstructionAccumulator)+0.125f),false)),
      mHeliFuelTimeRemaining(30.0f),mShadowScale(0.0f),mDustStormIntensity(0.0f)
{
    mISimpleChopper=GetOwner()->PcQueryInterface<ISimpleChopper>();
    mStrafeToDest=false;
    mLookAtPosition=UMath::Vector3::kZero;
    mLastPlaceHeliSawPerp=UMath::Vector3::kZero;
    mDestinationVelocity=UMath::Vector3::kZero;
}

Behavior* AIVehicleHelicopter::Construct(const BehaviorParams& bp) { return new AIVehicleHelicopter(bp); }
Behavior::Prototype __AIVehicleHelicopter(UCrc32("AIVehicleHelicopter"),&AIVehicleHelicopter::Construct);

void AIVehicleHelicopter::SteerToNav(WRoadNav* road_nav,float height,float speed,bool bStopAtDest)
{
    UMath::Vector3 seekPosition=road_nav->GetPosition();
    seekPosition.y+=height;
    SetDriveTarget(seekPosition);
    SetLookAtPosition(road_nav->GetPosition());
    SetDriveSpeed(speed);
    if (!bStopAtDest && road_nav->IsValid())
    {
        UMath::Vector3 navForward=road_nav->GetForwardVector();
        PcNormalizeUMathVector3Threshold(navForward,navForward);
        const IRigidBody* irigidbody=GetOwner()->GetRigidBody();
        const UMath::Vector3 currVel=irigidbody->GetLinearVelocity();
        const long double projection=(static_cast<long double>(currVel.z)*navForward.z+static_cast<long double>(currVel.x)*navForward.x)+static_cast<long double>(currVel.y)*navForward.y;
        if (!(projection<0.0f))
        {
            const UMath::Vector3 destinationVelocity={static_cast<float>(navForward.x*projection),static_cast<float>(navForward.y*projection),static_cast<float>(navForward.z*projection)};
            SetDestinationVelocity(destinationVelocity);
            return;
        }
    }
    SetDestinationVelocity(UMath::Vector3::kZero);
}

void AIVehicleHelicopter::Update(float dT)
{
    AIVehiclePursuit::Update(dT);
    GetTarget()->Aquire(IPlayer::First(PLAYER_LOCAL)->GetSimable());
    UpdateSpawnTimer(dT);
    if (mTarget->IsValid()) mDrivableToTargetPos=!WorldCollision(GetPosition(),mTarget->GetPosition());
    UpdateFuel(dT);
    if (GetGoal()) GetGoal()->Update(dT);
    const UMath::Vector3& position=GetOwner()->GetRigidBody()->GetPosition();
    WWorldPos pTopo=GetSimable()->GetWPos();
    const float ground=pTopo.HeightAtPoint(position);
    if (ground!=0.0f)
        SetShadowScale(static_cast<float>(1.0L-(static_cast<long double>(position.y)-(static_cast<long double>(ground)+5.0f))*0.02500000037252903f));
}

#include "../../Camera/Camera.hpp"
#include <cmath>

bool AIVehicleHelicopter::CheckHeliSheet(const UMath::Vector3& myPosition,const UMath::Vector3& LookAheadDest,
    const UMath::Vector3& myWorkingPosition,UMath::Vector3& dest,UMath::Vector3& smoothingVel)
{
    if (bIgnoreHeliSheet) return false;
    UMath::Vector3 adjustedWorkingPosition=myWorkingPosition;
    FilterHeliAltitude(dest);
    const UMath::Vector3 lookAheadDest=LookAheadDest;
    bVector3 normal;
    bool bSmoothingValid;
    const bVector2 point2Dsmooth(lookAheadDest.z, -lookAheadDest.x);
    float elevation=mThirdHeliSheetCoord.GetElevation(point2Dsmooth,&normal,&bSmoothingValid);
    if (bSmoothingValid && elevation>lookAheadDest.y)
    {
        UMath::Vector3 me2lookAhead;
        PcSubtractUMathVector3(lookAheadDest,myPosition,me2lookAhead);
        PcNormalizeUMathVector3Threshold(me2lookAhead,me2lookAhead);
        const UMath::Vector3 normal2d={-normal.y,0.0f,normal.x};
        const long double side=std::fabs(static_cast<long double>(me2lookAhead.z)*normal2d.x-static_cast<long double>(me2lookAhead.x)*normal2d.z);
        const float lateralZ=static_cast<float>(side*normal2d.z*0.4000000059604645f);
        smoothingVel.y=me2lookAhead.y;
        smoothingVel.x=static_cast<float>(me2lookAhead.x+normal2d.x*side*0.4000000059604645f);
        smoothingVel.z=me2lookAhead.z+lateralZ;
    }
    const bVector2 point2D(adjustedWorkingPosition.z, -adjustedWorkingPosition.x);
    bool bAdjustedWorkingFiltered;
    elevation=mSecondaryHeliSheetCoord.GetElevation(point2D,&normal,&bAdjustedWorkingFiltered);
    if (bAdjustedWorkingFiltered && elevation>adjustedWorkingPosition.y)
    {
        adjustedWorkingPosition.y=elevation;
        UMath::Vector3 me2adjusted;
        PcSubtractUMathVector3(adjustedWorkingPosition,myPosition,me2adjusted);
        const float adjustedDistance=PcMagnitudeUMathVector3(me2adjusted);
        UMath::Vector3 me2dest;
        PcSubtractUMathVector3(dest,myPosition,me2dest);
        const float destinationDistance=PcMagnitudeUMathVector3(me2dest);
        if (adjustedDistance>0.20000000298023224f)
            PcMultiplyAddUMathVector3(me2adjusted,destinationDistance/adjustedDistance,myPosition,adjustedWorkingPosition);
        if (adjustedWorkingPosition.y>dest.y) dest.y=adjustedWorkingPosition.y;
        PcNormalizeUMathVector3Threshold(me2adjusted,me2adjusted);
        const UMath::Vector3 normal2d={-normal.y,0.0f,normal.x};
        const float side=PcScalarAbsoluteOrdered(static_cast<float>(static_cast<long double>(me2adjusted.z)*normal2d.x-static_cast<long double>(me2adjusted.x)*normal2d.z));
        const float lateralZ=static_cast<float>(static_cast<long double>(side)*normal2d.z*0.30000001192092896f);
        me2adjusted.x=static_cast<float>(me2adjusted.x+static_cast<long double>(normal2d.x)*side*0.30000001192092896f);
        me2adjusted.z+=lateralZ;
        IRigidBody* irigidbody=GetOwner()->GetRigidBody();
        const long double speed=irigidbody->GetSpeed();
        me2adjusted.x=static_cast<float>(me2adjusted.x*speed);
        me2adjusted.y=static_cast<float>(me2adjusted.y*speed);
        me2adjusted.z=static_cast<float>(me2adjusted.z*speed);
        irigidbody->SetLinearVelocity(me2adjusted);
    }
    return bAdjustedWorkingFiltered;
}

void AIVehicleHelicopter::AvoidCamera(UMath::Vector3& dest)
{
    IRigidBody* irigidbody=GetOwner()->GetRigidBody();
    const UMath::Vector3& myPosition=irigidbody->GetPosition();
    const UMath::Vector3& Vlin=irigidbody->GetLinearVelocity();
    Camera* camera=eViews[EVIEW_PLAYER1].GetCamera();
    const UMath::Vector3 myWorkingPosition={
        static_cast<float>(static_cast<long double>(Vlin.x)*0.20000000298023224f+myPosition.x),
        static_cast<float>(static_cast<long double>(Vlin.y)*0.20000000298023224f+myPosition.y),
        static_cast<float>(static_cast<long double>(Vlin.z)*0.20000000298023224f+myPosition.z)};
    const bVector3& cPos=*camera->GetPosition();
    UMath::Vector3 cameraPos={-cPos.y,cPos.z,cPos.x};
    const bVector3& cForward=*camera->GetDirection();
    const UMath::Vector3 cameraForward={-cForward.y,cForward.z,cForward.x};
    cameraPos.x=static_cast<float>(static_cast<long double>(cameraForward.x)*4.0f+cameraPos.x);
    cameraPos.y=static_cast<float>(static_cast<long double>(cameraForward.y)*4.0f+cameraPos.y);
    cameraPos.z=static_cast<float>(static_cast<long double>(cameraForward.z)*4.0f+cameraPos.z);
    const float dz=myPosition.z-cameraPos.z;
    const float dy=myPosition.y-cameraPos.y;
    const float dx=myPosition.x-cameraPos.x;
    const float distance=rsqrt((dz*dz+dy*dy)+dx*dx);
    float CamRad=7.0f;
    if (distance<7.0f && distance>2.0f) CamRad=distance-0.5f;
    UMath::Vector3 intersectPoint;
    if (AI::Math::SegmentSphereIntersect(myPosition,myWorkingPosition,cameraPos,CamRad,intersectPoint))
    {
        UMath::Vector3 direction;
        PcSubtractUMathVector3(intersectPoint,cameraPos,direction);
        PcNormalizeUMathVector3Threshold(direction,direction);
        const long double projection=((static_cast<long double>(intersectPoint.z)-myWorkingPosition.z)*direction.z+
            (static_cast<long double>(intersectPoint.y)-myWorkingPosition.y)*direction.y)+
            (static_cast<long double>(intersectPoint.x)-myWorkingPosition.x)*direction.x;
        dest.x=static_cast<float>(direction.x*projection+myWorkingPosition.x);
        dest.y=static_cast<float>(direction.y*projection+myWorkingPosition.y);
        dest.z=static_cast<float>(direction.z*projection+myWorkingPosition.z);
        const long double velocityProjection=(static_cast<long double>(direction.x)*Vlin.x+static_cast<long double>(direction.z)*Vlin.z)+static_cast<long double>(direction.y)*Vlin.y;
        const float strength=static_cast<float>((7.0L-CamRad)*0.5f+1.2000000476837158f);
        const long double repel=std::fabs(velocityProjection)*strength;
        UMath::Vector3 newVelocity;
        newVelocity.x=static_cast<float>(direction.x*repel+Vlin.x);
        newVelocity.y=static_cast<float>(direction.y*repel+Vlin.y);
        newVelocity.z=static_cast<float>(direction.z*repel+Vlin.z);
        irigidbody->SetLinearVelocity(newVelocity);
    }
}

void AIVehicleHelicopter::OnDriving(float dT)
{
    (void)dT;
    IRigidBody* irigidbody=GetOwner()->GetRigidBody();
    const UMath::Vector3& Vlin=irigidbody->GetLinearVelocity();
    const UMath::Vector3& myPosition=irigidbody->GetPosition();
    const UMath::Vector3 myWorkingPosition={
        static_cast<float>(static_cast<long double>(Vlin.x)*0.44999998807907104f+myPosition.x),
        static_cast<float>(static_cast<long double>(Vlin.y)*0.44999998807907104f+myPosition.y),
        static_cast<float>(static_cast<long double>(Vlin.z)*0.44999998807907104f+myPosition.z)};
    const UMath::Vector3 compensationVelocity=mDestinationVelocity;
    const UMath::Vector3 lookAheadDest={
        static_cast<float>(static_cast<long double>(Vlin.x)*0.6499999761581421f+myPosition.x),
        static_cast<float>(static_cast<long double>(Vlin.y)*0.6499999761581421f+myPosition.y),
        static_cast<float>(static_cast<long double>(Vlin.z)*0.6499999761581421f+myPosition.z)};
    UMath::Vector3 dest={
        static_cast<float>(static_cast<long double>(compensationVelocity.x)*0.44999998807907104f+mDest.x),
        mDest.y,
        static_cast<float>(static_cast<long double>(compensationVelocity.z)*0.44999998807907104f+mDest.z)};
    AvoidCamera(dest);
    UMath::Vector3 smoothingVel=UMath::Vector3::kZero;
    CheckHeliSheet(myPosition,lookAheadDest,myWorkingPosition,dest,smoothingVel);
    UMath::Vector3 moveDirVector;
    PcSubtractUMathVector3(dest,myWorkingPosition,moveDirVector);
    const float distance=rsqrt((moveDirVector.z*moveDirVector.z+moveDirVector.x*moveDirVector.x)+
                               moveDirVector.y*moveDirVector.y);
    const float rbSpeed=irigidbody->GetSpeed();
    const float yDelt=moveDirVector.y;
    moveDirVector.y=0.0f;
    const UMath::Vector3 Vdif={Vlin.x-compensationVelocity.x,Vlin.y,Vlin.z-compensationVelocity.z};
    UMath::Vector3 unitMoveDir;
    PcNormalizeUMathVector3Threshold(moveDirVector,unitMoveDir);
    const float velocityError=static_cast<float>((static_cast<long double>(unitMoveDir.z)*Vdif.z+static_cast<long double>(unitMoveDir.y)*Vdif.y)+static_cast<long double>(unitMoveDir.x)*Vdif.x);
    const float forwardVelocity=static_cast<float>((static_cast<long double>(unitMoveDir.x)*Vlin.x+static_cast<long double>(unitMoveDir.z)*Vlin.z)+static_cast<long double>(unitMoveDir.y)*Vlin.y);
    mISimpleChopper->MaxDeceleration(false);
    if (velocityError>3.0f)
    {
        float decelAvailable=static_cast<float>(static_cast<long double>(rbSpeed)*0.20000000298023224f+Min_Chopper_Accel);
        if (decelAvailable>Max_Chopper_Accel) decelAvailable=Max_Chopper_Accel;
        long double decelToBeUsed=static_cast<long double>(Chopper_Ratio)*velocityError;
        if (decelToBeUsed>decelAvailable) decelToBeUsed=decelAvailable;
        const long double brakingDistance=(static_cast<long double>(velocityError)*velocityError)/(decelToBeUsed*1.5499999523162842f);
        if (brakingDistance>=distance)
        {
            mDriveSpeed*=0.4000000059604645f;
            mISimpleChopper->MaxDeceleration(true);
        }
    }
    else if (forwardVelocity<-1.0f && distance<15.0f) mISimpleChopper->MaxDeceleration(true);
    if (bIgnoreHeliSheet) mISimpleChopper->MaxDeceleration(true);
    if (distance>2.0f)
    {
        const long double scale=static_cast<long double>(mDriveSpeed)/distance;
        moveDirVector.x=static_cast<float>(moveDirVector.x*scale);
        moveDirVector.z=static_cast<float>(moveDirVector.z*scale);
    }
    long double vertical=yDelt;
    if (!(vertical<0.0f) && vertical<7.0f)
    {
        vertical*=5.0f;
        if (mDestinationVelocity.y>0.0f) vertical+=static_cast<long double>(mDestinationVelocity.y)*2.0f;
    }
    else if (vertical<0.0f && vertical>-5.0f)
    {
        vertical*=3.0f;
        if (mDestinationVelocity.y<0.0f) vertical+=mDestinationVelocity.y;
    }
    moveDirVector.y=static_cast<float>(vertical);
    const float smoothingLength=rsqrt((smoothingVel.z*smoothingVel.z+smoothingVel.y*smoothingVel.y)+
                                      smoothingVel.x*smoothingVel.x);
    if (smoothingLength>0.10000000149011612f)
    {
        const long double scale=(static_cast<long double>(mDriveSpeed)/smoothingLength)*0.30000001192092896f;
        const long double smoothingX=smoothingVel.x*scale;
        smoothingVel.y=static_cast<float>(smoothingVel.y*scale);
        smoothingVel.z=static_cast<float>(smoothingVel.z*scale);
        moveDirVector.x=static_cast<float>(static_cast<long double>(moveDirVector.x)*0.699999988079071f+smoothingX);
        moveDirVector.y=static_cast<float>(static_cast<long double>(moveDirVector.y)*0.699999988079071f+smoothingVel.y);
        moveDirVector.z=static_cast<float>(static_cast<long double>(moveDirVector.z)*0.699999988079071f+smoothingVel.z);
    }
    mISimpleChopper->SetDesiredVelocity(moveDirVector);
    UMath::Vector3 lookVector;
    PcSubtractUMathVector3(mLookAtPosition,irigidbody->GetPosition(),lookVector);
    mISimpleChopper->SetDesiredFacingVector(lookVector);
}

bool AIVehicleHelicopter::CanSeeTarget(AITarget* target)
{
    bool isperphidden=false;
    ISimable* targetSimable=target->GetSimable();
    IPerpetrator* iperp=targetSimable?targetSimable->PcQueryInterface<IPerpetrator>():0;
    if (iperp && iperp->IsHiddenFromHelicopters())
    {
        isperphidden=true;
        if (mPerpHiddenFromMe) return false;
    }
    mPerpHiddenFromMe=false;
    float frontDist=250.0f;
    if (GetPursuit())
    {
        Attrib::Gen::pursuitlevels* pursuitLevels=iperp->GetPursuitLevelAttrib();
        if (pursuitLevels)
        {
            const float distance=pursuitLevels->heliLOSdistance();
            if (!(distance<0.0f)) frontDist=distance;
        }
    }
    const UMath::Vector3& targetPosition=target->GetPosition();
    const UMath::Vector3& position=GetOwner()->GetRigidBody()->GetPosition();
    UMath::Vector3 forwardVector;
    GetOwner()->GetRigidBody()->GetForwardVector(forwardVector);
    UMath::Vector3 dirToTarget;
    PcSubtractUMathVector3(targetPosition,position,dirToTarget);
    const float distance=PcNormalizeUMathVector3InPlace(dirToTarget);
    bool visible=distance<=kHeliVisualSphere;
    if (!visible && distance<frontDist)
    {
        const long double dot=(static_cast<long double>(forwardVector.z)*dirToTarget.z+static_cast<long double>(forwardVector.y)*dirToTarget.y)+static_cast<long double>(forwardVector.x)*dirToTarget.x;
        visible=dot>0.0f;
    }
    if (visible && !AmIinATunnel(&eViews[EVIEW_PLAYER1],1))
    {
        UMath::Vector4 posToDest[2]={
            {position.x,position.y,position.z,1.0f},
            {targetPosition.x,targetPosition.y+1.0f,targetPosition.z,1.0f}};
        WCollisionMgr::WorldCollisionInfo cInfo;
        WCollisionMgr world(0,3);
        if (!world.CheckHitWorld(posToDest,cInfo,1))
        {
            mLastPlaceHeliSawPerp=targetPosition;
            return true;
        }
    }
    if (isperphidden)
    {
        mPerpHiddenFromMe=true;
        return false;
    }
    if (kHeliVisualSphere*2.0f>distance && PcDistanceSquaredUMathVector3(targetPosition,mLastPlaceHeliSawPerp)<400.0f)
        return true;
    return false;
}
