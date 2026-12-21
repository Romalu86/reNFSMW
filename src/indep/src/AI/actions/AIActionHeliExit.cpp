#include "../AIAction.h"
#include "../AITarget.h"
#include "../../Debug/Debugable.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../interfaces/simables/IHelicopter.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../misc/Hermes.h"
class IArticulatedVehicle; class IEngine; class ICheater;
class MSetTrafficSpeed; class MJackKnife;
namespace Attrib { namespace Gen { class pursuitlevels; } }

// Original named fields and method declarations. Legacy base ABI remains open.
class AIActionHeliExit : public AIAction, public Debugable {
  public:
    enum kExitMode {
        kSeekUp = 0,
        kSeekCar = 1,
        kFlyOut = 2,
    };

    AIActionHeliExit(AIActionParams *params, float score);
    

    static AIAction *Construct(AIActionParams *params);

    
    bool CanBeAttempted(float dT) ;

    bool IsFinished();
    void BeginAction(float dT);
    void FinishAction(float dT);
    void Update(float dT);

    void OnBehaviorChange(const UCrc32 &mechanic) ;

    virtual void OnDebugDraw();

  protected:
    bool ShouldRestartWhenFinished() ;

  private:
    WRoadNav *GetPursuitNav() ;

    IVehicleAI *mIVehicleAI;                 
    IVehicle *mIVehicle;                     
    IRigidBody *mIRigidBody;                 
    IAIHelicopter *mIAIHelicopter;           
    IPursuitAI *mIPursuitAI;                 
    float mExitTime;                         
    bool mBuildingPath;                      
    UMath::Vector3 mSeekPosition; 
    kExitMode mExitMode;                     
};


bool AIActionHeliExit::CanBeAttempted(float dT )
{
    return true;
}


void AIActionHeliExit::OnBehaviorChange(const UCrc32& mechanic )
{

}


bool AIActionHeliExit::ShouldRestartWhenFinished()
{
    return true;
}


void AIActionHeliExit::OnDebugDraw()
{

}


AIAction* AIActionHeliExit::Construct(AIActionParams* params)
{
    return new AIActionHeliExit(params, 0.0f);
}

AIAction::Prototype _AIActionHeliExit(UCrc32("AIActionHeliExit"), AIActionHeliExit::Construct);


void AIActionHeliExit::FinishAction(float dT )
{
    mExitTime = 0.0f;
    mExitMode = kSeekUp;
}

float Exit_Height = 25.0f;


void AIActionHeliExit::BeginAction(float dT )
{
    mExitMode = kSeekUp;
    mSeekPosition = mIRigidBody->GetPosition();
    mIAIHelicopter->RestrictPointToRoadNet(mSeekPosition);
    mSeekPosition.y += Exit_Height;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../Sim/Simulation.h"

AIActionHeliExit::AIActionHeliExit(AIActionParams* params,float score)
    : AIAction(params,score),mExitTime(0.0f),mBuildingPath(false),mExitMode(kSeekUp)
{
    params->mOwner->PcQueryInterface<IVehicleAI>(&mIVehicleAI);
    params->mOwner->PcQueryInterface<IPursuitAI>(&mIPursuitAI);
    params->mOwner->PcQueryInterface<IVehicle>(&mIVehicle);
    params->mOwner->PcQueryInterface<IAIHelicopter>(&mIAIHelicopter);
    mIRigidBody=params->mOwner->GetRigidBody();
}

#include "../../interfaces/simentities/IPlayer.h"

bool AIActionHeliExit::IsFinished()
{
    IRigidBody* player=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
    const UMath::Vector3& position=mIRigidBody->GetPosition();
    const UMath::Vector3& playerPosition=player->GetPosition();
    if(mExitMode!=kFlyOut || !(static_cast<long double>(position.y)-playerPosition.y>25.0f))
        return false;
    UMath::Vector3 forward;
    player->GetForwardVector(forward);
    const long double dx=static_cast<long double>(position.x)-playerPosition.x;
    const long double dy=static_cast<long double>(position.y)-playerPosition.y;
    const long double dz=static_cast<long double>(position.z)-playerPosition.z;
    const float storedX=static_cast<float>(dx);
    const long double dot=(static_cast<long double>(forward.z)*dz+
        dx*forward.x)+static_cast<long double>(forward.y)*dy;
    if(!(dot<0.0f))
        return false;
    if (!((static_cast<long double>(storedX)*storedX+dy*dy)+dz*dz>22500.0f)) return false;
    return true;
}

void AIActionHeliExit::Update(float dT)
{
    mExitTime+=dT;
    IRigidBody* player=IPlayer::First(PLAYER_LOCAL)->GetSimable()->GetRigidBody();
    const UMath::Vector3 playerPosition=player->GetPosition();
    const UMath::Vector3 position=mIRigidBody->GetPosition();
    UMath::Vector3 forward;
    player->GetForwardVector(forward);
    if(mExitMode==kSeekUp)
    {
        if(static_cast<long double>(position.y)-playerPosition.y>15.0f)
        {
            mSeekPosition.x=static_cast<float>(static_cast<long double>(forward.x)*85.0f+playerPosition.x);
            mSeekPosition.y=static_cast<float>(static_cast<long double>(forward.y)*85.0f+playerPosition.y);
            mSeekPosition.z=static_cast<float>(static_cast<long double>(forward.z)*85.0f+playerPosition.z);
            mExitMode=kSeekCar;
            mSeekPosition.y+=Exit_Height;
        }
    }
    else if(mExitMode==kSeekCar)
    {
        const long double dx=static_cast<long double>(mSeekPosition.x)-position.x;
        const long double dy=static_cast<long double>(mSeekPosition.y)-position.y;
        const long double dz=static_cast<long double>(mSeekPosition.z)-position.z;
        if((dx*dx+dy*dy)+dz*dz<25.0f)
        {
            UMath::Vector3 right;
            player->GetRightVector(right);
            const UMath::Vector3& velocity=mIRigidBody->GetLinearVelocity();
            const long double dot=(static_cast<long double>(right.z)*velocity.z+
                static_cast<long double>(right.y)*velocity.y)+static_cast<long double>(right.x)*velocity.x;
            const float scale=dot>=0.0f?-9.0f:3.0f;
            forward.x=static_cast<float>(static_cast<long double>(right.x)*scale+forward.x);
            forward.y=static_cast<float>(static_cast<long double>(right.y)*scale+forward.y);
            forward.z=static_cast<float>(static_cast<long double>(right.z)*scale+forward.z);
            mSeekPosition.x=static_cast<float>(static_cast<long double>(forward.x)*-200.0f+playerPosition.x);
            mSeekPosition.y=static_cast<float>(static_cast<long double>(forward.y)*-200.0f+playerPosition.y);
            mSeekPosition.z=static_cast<float>(static_cast<long double>(forward.z)*-200.0f+playerPosition.z);
            mExitMode=kFlyOut;
            mSeekPosition.y=static_cast<float>((static_cast<long double>(Exit_Height)+playerPosition.y)+5.0f);
        }
    }
    mIAIHelicopter->SetLookAtPosition(mSeekPosition);
    mIVehicleAI->SetDriveSpeed(100.0f);
    mIAIHelicopter->SetDestinationVelocity(mIRigidBody->GetLinearVelocity());
    mIVehicleAI->SetDriveTarget(mSeekPosition);
    mIVehicleAI->DoDriving(7);
}
