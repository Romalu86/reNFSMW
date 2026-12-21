#include "../AIVehicle.h"
#include "../../Physics/PhysicsObject.h"

// Original CPP-local class declaration. StartDriving(float) is the separately
// audited PC variation already declared in ITrafficAI; full base ABI is open.
class AIVehicleTraffic : public AIVehicle, public ITrafficAI
{
public:
    static Behavior* Construct(const BehaviorParams& bp);
    void Update(float dT) ;
    void StartDriving(float) ;
protected:
    AIVehicleTraffic(const BehaviorParams& bp);
    ~AIVehicleTraffic() ;
private:
    static float mStagger;
};

void AIVehicleTraffic::Update(float dT)
{
    AIVehicle::Update(dT);
    UpdateSpawnTimer(dT);
    if (GetGoal()) GetGoal()->Update(dT);
}

float AIVehicleTraffic::mStagger=0.0f;

AIVehicleTraffic::AIVehicleTraffic(const BehaviorParams& bp)
    : AIVehicle(bp,0.1f,mStagger,Sim::TASK_FRAME_VARIABLE),ITrafficAI(bp.fowner)
{
    SetGoal(UCrc32("AIGoalNone"));
    const float nextStagger=static_cast<float>(mStagger)+0.1f;
    mStagger=static_cast<float>(nextStagger);
    if(nextStagger>=1.0f) mStagger=0.0f;
}

AIVehicleTraffic::~AIVehicleTraffic() {}

// Complete native vehicle behavior chain; current typed code/data owners only.
#include "../VehicleBehaviorBindings.hpp"

Behavior* AIVehicleTraffic::Construct(const BehaviorParams& bp) { return new AIVehicleTraffic(bp); }
Behavior::Prototype __AIVehicleTraffic(UCrc32("AIVehicleTraffic"),&AIVehicleTraffic::Construct);
static_assert(sizeof(AIVehicleTraffic)==0x744,"Native traffic allocation extent");

#include "../../Interfaces/simables/IDamageable.h"
#include "../../Interfaces/simables/IINput.h"
#include "../../Interfaces/simables/IRBVehicle.h"

void AIVehicleTraffic::StartDriving(float driveSpeed)
{
    ClearGoal();
    SetGoal(UCrc32("AIGoalTraffic"));
    IDamageable* damageable=GetOwner()->PcQueryInterface<IDamageable>();
    if (damageable) damageable->ResetDamage();
    IInput* input=GetOwner()->PcQueryInterface<IInput>();
    if (input) input->ClearInput();
    IRBVehicle* vehicle=GetOwner()->PcQueryInterface<IRBVehicle>();
    if (vehicle)
    {
        vehicle->SetInvulnerability(INVULNERABLE_NONE,0.0f);
        vehicle->EnableObjectCollisions(true);
    }
    GetVehicle()->SetSpeed(driveSpeed);
    SetDriveSpeed(driveSpeed);
    WRoadNav* road=GetDriveToNav();
    AITarget* target=GetTarget();
    if (target && target->IsValid()) SetDriveTarget(target->GetPosition());
    else if (road && road->IsValid()) SetDriveTarget(road->GetPosition());
    else
    {
        UMath::Vector3 heading;
        GetVehicle()->ComputeHeading(&heading);
        heading.x*=10.0f;
        heading.y*=10.0f;
        heading.z*=10.0f;
        SetDriveTarget(heading);
    }
    DoDriving(3);
}
