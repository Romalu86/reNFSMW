#include "../AIVehicle.h"
#include "../AdaptivePIDController.h"
#include "../../Physics/PhysicsObject.h"

void AIVehiclePid::Reset()
{
    mThrottleBrake = 0.0f;
    ResetDriveToNav(SELECT_CURRENT_LANE);
}

bool AIVehicleRacecar::ShouldDoSimplePhysics() const
{
    if (!GetVehicle()->IsAnimating() && !GetVehicle()->IsStaging() && !GetOwner()->IsPlayer())
        return GetVehicle()->IsOffWorld() ? true : false;
    return false;
}

#pragma inline_depth(0)
void AIVehicleRacecar::Update(float dT)
{
    GetSimable();
    const bool have_simple_physics = IsSimplePhysicsActive();
    if (ShouldDoSimplePhysics()) {
        if (!have_simple_physics) EnableSimplePhysics();
    } else if (have_simple_physics) {
        DisableSimplePhysics();
    }
    AIPerpVehicle::Update(dT);
    UpdateSpawnTimer(dT);
    UpdateReverseOverride(dT);
    UpdateTargeting();
    if (GetGoal()) GetGoal()->Update(dT);
}
#pragma inline_depth()

AIVehiclePid::~AIVehiclePid()
{
    delete pBodyError;
    delete pHeadingError;
    delete pVelocityError;
    delete pSteeringController;
    delete pThrottleBrakeController;
}

AIVehicleRacecar::AIVehicleRacecar(const BehaviorParams& bp)
    : AIPerpVehicle(bp),IRacer(bp.fowner)
{
    SetGoal(UCrc32("AIGoalRacer"));
}

AIVehicleRacecar::~AIVehicleRacecar() {}

int nThrottleIntegralTerms=4;
int nThrottleDerivativeTerms=4;

AIVehiclePid::AIVehiclePid(const BehaviorParams& bp,float update_rate,float stagger,Sim::TaskMode taskmode)
    : AIVehicle(bp,update_rate,stagger,taskmode),mThrottleBrake(0.0f),mPrevDesiredSpeed(0.0f)
{
    pBodyError=new PidError(5,5,30.0f);
    pHeadingError=new PidError(5,5,30.0f);
    pVelocityError=new PidError(nThrottleIntegralTerms,nThrottleDerivativeTerms,30.0f);
    pSteeringController=new AdaptivePIDControllerComplicated(eMIT_RULE,0.1f);
    pThrottleBrakeController=new AdaptivePIDControllerSimple(eMIT_RULE,0.1f,nThrottleIntegralTerms,nThrottleDerivativeTerms);
    pThrottleBrakeController->SetTimeSlice(0.1f);
    pThrottleBrakeController->SetAdaptationGain(eP_TERM,0.000005f);
    pThrottleBrakeController->SetAdaptationGain(eI_TERM,0.000005f);
    pThrottleBrakeController->SetAdaptationGain(eD_TERM,0.000005f);
    pThrottleBrakeController->SetTuningThreshold(eP_TERM,0.01f);
    pThrottleBrakeController->SetTuningThreshold(eI_TERM,0.01f);
    pThrottleBrakeController->SetTuningThreshold(eD_TERM,0.01f);
    pThrottleBrakeController->SetCoefficientClamp(eP_TERM,-0.4f,0.0f);
    pThrottleBrakeController->SetCoefficientClamp(eI_TERM,-0.6f,0.0f);
    pThrottleBrakeController->SetCoefficientClamp(eD_TERM,-0.01f,0.0f);
    pSteeringController->SetTimeSlice(0.1f);
    pSteeringController->SetAdaptationGain(eP_TERM,0.00001f);
    pSteeringController->SetAdaptationGain(eI_TERM,0.00001f);
    pSteeringController->SetAdaptationGain(eD_TERM,0.00001f);
    pSteeringController->SetTuningThreshold(eP_TERM,0.01f);
    pSteeringController->SetTuningThreshold(eI_TERM,0.01f);
    pSteeringController->SetTuningThreshold(eD_TERM,0.01f);
    IVehicle* vehicle=GetVehicle();
    const bool drag_racing=vehicle && static_cast<int>(vehicle->GetDriverStyle())==1 && vehicle->GetDriverClass()==DRIVER_HUMAN;
    const float min_p=drag_racing ? 0.6f : 0.4f;
    const float max_p=drag_racing ? 1.2f : 1.0f;
    const float min_i=drag_racing ? 0.05f : 0.01f;
    const float max_i=drag_racing ? 0.5f : 0.1f;
    const float min_d=drag_racing ? 0.02f : 0.1f;
    const float max_d=drag_racing ? 0.6f : 0.4f;
    pSteeringController->SetCoefficientClamp(eP_TERM,min_p,max_p);
    pSteeringController->SetCoefficientClamp(eI_TERM,min_i,max_i);
    pSteeringController->SetCoefficientClamp(eD_TERM,min_d,max_d);
}

#include "../AITarget.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IRBVehicle.h"
#include "../../interfaces/simables/IDamageable.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simentities/IPlayer.h"

void AIVehicleRacecar::PcEndRaceDriving()
{
    GetVehicle()->SetDriverStyle(static_cast<DriverStyle>(0));
    IInputPlayer* input;
    GetOwner()->PcQueryInterface<IInputPlayer>(&input);
    if(input) input->BlockInput(false);
    AITarget* target=GetTarget();
    if(target) target->Clear();
    IRBVehicle* body;
    GetOwner()->PcQueryInterface<IRBVehicle>(&body);
    if(body)
    {
        body->SetInvulnerability(INVULNERABLE_NONE,0.0f);
        body->EnableObjectCollisions(true);
    }
    WRoadNav* nav=GetDriveToNav();
    if(nav)
    {
        nav->SetNavType(WRoadNav::kTypeDirection);
        nav->SetLaneType(WRoadNav::kLaneRacing);
        nav->SetRaceFilter(false);
        nav->CancelPathFinding();
        ResetDriveToNav(SELECT_VALID_LANE);
    }
}

void AIVehicleRacecar::PcBeginRaceDriving(DriverStyle style)
{
    ClearGoal();
    GetVehicle()->SetDriverStyle(style);
    SetGoal(UCrc32("AIGoalRacer"));
    IInputPlayer* input;
    GetOwner()->PcQueryInterface(&input);
    if(input) input->BlockInput(false);
    IRBVehicle* body;
    GetOwner()->PcQueryInterface(&body);
    if(body)
    {
        body->SetInvulnerability(INVULNERABLE_NONE,0.0f);
        body->EnableObjectCollisions(true);
    }
    WRoadNav* nav=GetDriveToNav();
    if(!nav) return;
    nav->SetLaneType(static_cast<int>(style)==1?WRoadNav::kLaneDrag:WRoadNav::kLaneRacing);
    nav->SetRaceFilter(true);
    nav->CancelPathFinding();
    nav->SetNavType(WRoadNav::kTypeDirection);
    ResetDriveToNav(SELECT_VALID_LANE);
    if(nav->IsValid())
    {
        AITarget* target=GetTarget();
        if(target->IsValid()) nav->FindPath(&target->GetPosition(),&target->GetDirection(),0);
        const UMath::Matrix4& orientation=GetOrientation();
        nav->IncNavPosition(static_cast<int>(style)==1?30.0f:60.0f,
            reinterpret_cast<const UMath::Vector3&>(orientation.v2),0.0f);
        nav->UpdateOccludedPosition(false);
    }
}

void AIVehicleRacecar::PrepareForRace(const RacePreparationInfo& rpi)
{
    ClearGoal();
    ComputeSkill();
    IVehicle* vehicle=GetVehicle();
    vehicle->Activate();
    vehicle->SetVehicleOnGround(rpi.Position,rpi.Direction);
    ClearReverseOverride();
    vehicle->SetSpeed(rpi.Speed);
    vehicle->ForceStopOff(vehicle->GetForceStop());
    SetHeat(rpi.HeatLevel>1.0f?rpi.HeatLevel:1.0f);
    if(rpi.Flags&1)
    {
        IDamageable* damage=GetOwner()->PcQueryInterface<IDamageable>();
        if(damage) damage->ResetDamage();
    }
    IEngine* engine=GetOwner()->PcQueryInterface<IEngine>();
    if(engine) engine->ChargeNOS(1.0f);
    IPlayer* player=GetOwner()->GetPlayer();
    if(player) player->ResetGameBreaker(true);
}

// Native initialized lookup tables: exact array values and actual20-byte Table objects.
float PidProportionalData[10]={0.328000009f,0.219999999f,0.148000002f,0.115000002f,0.0900000036f,0.074000001f,0.057f,0.0489999987f,0.0430000015f,0.0399999991f};
float PidDerivativeData[10]={0.0f,0.0758289993f,0.0758289993f,0.0738260001f,0.0604030006f,0.046980001f,0.046980001f,0.0402680002f,0.0402680002f,0.0402680002f};
float PidIntegralData[10]={0.209999993f,0.244000003f,0.26699999f,0.289999992f,0.305000007f,0.32100001f,0.328000009f,0.335999995f,0.340999991f,0.344000012f};
bVector2 vHeadingErrorModelData[10]= {bVector2(0.0f, 0.0f),bVector2(3.0f, -1.0f),bVector2(6.0f, -2.04999995f),bVector2(9.0f, -3.5f),bVector2(12.0f, -4.94000006f),bVector2(15.0f, -6.13999987f),bVector2(18.0f, -7.3499999f),bVector2(21.0f, -8.55000019f),bVector2(24.0f, -9.39999962f),bVector2(27.0f, -10.0f)};
Graph HeadingErrorModelGraph(vHeadingErrorModelData,10);
bVector2 vVelocityErrorModelData[9]= {bVector2(-20.0f, 100.0f),bVector2(-10.0f, 10.0f),bVector2(-5.0f, 7.0f),bVector2(-2.0f, 3.0f),bVector2(0.0f, 0.0f),bVector2(2.0f, 0.0f),bVector2(10.0f, -3.0f),bVector2(20.0f, -10.0f),bVector2(30.0f, -100.0f)};
Graph VelocityErrorModelGraph(vVelocityErrorModelData,9);
Table PidProportionalTable(PidProportionalData,10,0.0f,160.0f);
Table PidDerivativeTable(PidDerivativeData,10,0.0f,160.0f);
Table PidIntegralTable(PidIntegralData,10,0.0f,160.0f);

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../VehicleBehaviorBindings.hpp"

Behavior* AIVehicleRacecar::Construct(const BehaviorParams& bp) { return new AIVehicleRacecar(bp); }
Behavior::Prototype __AIVehicleRacecar(UCrc32("AIVehicleRacecar"),&AIVehicleRacecar::Construct);

#include <cmath>
#include "../../Interfaces/simables/Itransmission.h"
#include "../../Interfaces/simables/ISuspension.h"
#include "../../Interfaces/simables/IRigidBody.h"

void AIVehiclePid::OnGasBrake(float dT)
{
    if (!(GetDriveFlags()&2)) return;
    IInput* input=GetInput();
    if (!input) return;
    input->SetControlGas(0.0f);
    input->SetControlBrake(0.0f);
    input->SetControlHandBrake(0.0f);
    input->SetControlSteeringVertical(0.0f);
    if (GetVehicle()->IsStaging()) mThrottleBrake=0.800000011920929f;
    else if (!mReversingSpeed && mSteeringBehind)
    {
        mThrottleBrake=1.0f;
        input->SetControlHandBrake(1.0f);
    }
    else
    {
        ITransmission* transmission=GetTransmission();
        const bool reversing=transmission && transmission->IsReversing();
        const float currentSpeed=GetVehicle()->GetSpeed();
        const float desiredSpeed=mDriveSpeed;
        const float speed_error=currentSpeed-desiredSpeed;
        pVelocityError->Record(speed_error,dT,false,false);
        if (desiredSpeed<0.5f) mThrottleBrake=-1.0f;
        else if (reversing) mThrottleBrake=currentSpeed>1.0f?-1.0f:1.0f;
        else if (currentSpeed<-1.0f) mThrottleBrake=-1.0f;
        else
        {
            const float i=PcClampScalar(pVelocityError->GetErrorIntegral(),-5.0f,5.0f)*-0.009999999776482582f;
            const long double d=static_cast<long double>(PcClampScalar(pVelocityError->GetErrorDerivative(),-10.0f,10.0f))*-0.10000000149011612f;
            const long double p=static_cast<long double>(speed_error)*-0.4000000059604645f;
            mThrottleBrake=static_cast<float>(((d+i)+p)+mThrottleBrake);
        }
    }
    mPrevDesiredSpeed=mDriveSpeed;
    mThrottleBrake=PcClampScalarUpperFirst(mThrottleBrake,-1.0f,1.0f);
    input->SetControlGas(PcClampScalar(mThrottleBrake,0.0f,1.0f));
    input->SetControlBrake(PcClampScalar(-mThrottleBrake,0.0f,1.0f));
}

void AIVehiclePid::OnSteering(float dT)
{
    (void)GetVehicle()->GetDriverStyle();
    if (GetReverseOverride())
    {
        AIVehicle::OnSteering(dT);
        return;
    }
    if (!(GetDriveFlags()&1)) return;
    IInput* input=GetInput();
    ISuspension* suspension=GetSuspension();
    if (!input || !suspension) return;
    input->SetControlSteering(0.0f);
    input->SetControlSteeringVertical(0.0f);
    ISimable* simable=GetSimable();
    const IRigidBody* rigid_body=simable->GetRigidBody();
    const float currentSpeed=rigid_body->GetSpeedXZ();
    if (mDriveSpeed==0.0f && currentSpeed<1.0f) return;
    UMath::Vector3 dirVector;
    PcSubtractUMathVector3(mDest,simable->GetPosition(),dirVector);
    dirVector.y=0.0f;
    PcNormalizeUMathVector3Threshold(dirVector,dirVector);
    UMath::Vector3 forwardVector;
    rigid_body->GetForwardVector(forwardVector);
    forwardVector.y=0.0f;
    PcNormalizeUMathVector3Threshold(forwardVector,forwardVector);
    UMath::Vector3 velocity=rigid_body->GetLinearVelocity();
    velocity.y=0.0f;
    if (currentSpeed>0.009999999776482582f) PcNormalizeUMathVector3Threshold(velocity,velocity);
    const float forward_blend=PcClampScalarUpperFirst(currentSpeed,0.0f,1.0f);
    UMath::Vector3 heading;
    PcScaleUMathVector3(forwardVector,1.0f-forward_blend,heading);
    PcMultiplyAddUMathVector3(velocity,forward_blend,heading,heading);
    PcNormalizeUMathVector3Threshold(heading,heading);
    UMath::Vector3 steerProd;
    PcCrossUMathVector3(forwardVector,dirVector,steerProd);
    pBodyError->Record(std::asin(PcClampScalarSymmetric(steerProd.y,1.0f)),dT,false,false);
    UMath::Vector3 headingProd;
    PcCrossUMathVector3(heading,dirVector,headingProd);
    pHeadingError->Record(std::asin(PcClampScalarSymmetric(headingProd.y,1.0f)),dT,false,false);
    const float angle_error=static_cast<float>(static_cast<long double>(pHeadingError->GetError())*0.0f+pBodyError->GetError());
    const float heading_integral=static_cast<float>(static_cast<long double>(pHeadingError->GetErrorIntegral())*0.0f);
    const float angle_error_integral=PcClampScalar(static_cast<float>(static_cast<long double>(pBodyError->GetErrorIntegral())+heading_integral),-0.5f,0.5f);
    const float angle_error_derivative=PcClampScalar(static_cast<float>(static_cast<long double>(pHeadingError->GetErrorDerivative())*0.0f+pBodyError->GetErrorDerivative()),-10.0f,10.0f);
    const bool error_growing=static_cast<long double>(angle_error)*angle_error_derivative<0.0f;
    const float angle_error_abs_derivative=error_growing?-std::fabs(angle_error_derivative):std::fabs(angle_error_derivative);
    pSteeringController->SetTerm(eP_TERM,angle_error);
    pSteeringController->SetTerm(eI_TERM,angle_error_integral);
    pSteeringController->SetTerm(eD_TERM,angle_error_derivative);
    const float radians=angle_error_abs_derivative*57.2957763671875f;
    const float model=HeadingErrorModelGraph.GetValue(std::fabs(radians));
    pSteeringController->Update(model,radians,dT,-99999.0f);
    if (currentSpeed<10.0f)
    {
        const float i_coefficient=PidIntegralTable.GetValue(currentSpeed);
        const float p_coefficient=PidProportionalTable.GetValue(currentSpeed);
        const float d_coefficient=PidDerivativeTable.GetValue(currentSpeed);
        pSteeringController->ForceCoefficient(eP_TERM,p_coefficient);
        pSteeringController->ForceCoefficient(eI_TERM,i_coefficient);
        pSteeringController->ForceCoefficient(eD_TERM,d_coefficient);
    }
    const float maxSteering=suspension->GetMaxSteering();
    float steer=static_cast<float>(static_cast<long double>(pSteeringController->GetOutput())/(static_cast<long double>(maxSteering)*6.2831854820251465f));
    mSteeringBehind=false;
    ITransmission* transmission=GetTransmission();
    if (transmission && transmission->IsReversing())
    {
        if (GetVehicle()->GetSpeed()<0.0f) steer=steer<0.0f?1.0f:-1.0f;
        else steer=0.0f;
    }
    input->SetControlSteering(PcClampScalarUpperFirst(steer,-1.0f,1.0f));
}
