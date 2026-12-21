#include "../../interfaces/simables/IAI.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../frontend/database/FEDatabase.hpp"
#include "../Behavior.h"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/IRigidBody.h"
#include "../../Input/ActionQueue.h"
#include "../../Sim/SimTypes.h"
#include "../../input/ISteeringWheel.h"
#include "../../interfaces/simables/IResetable.h"
#include "../../camera/CameraAI.hpp"
#include "../../camera/CameraMover.hpp"
#include "../../ecstasy/Ecstasy.hpp"
#include "../../Main/Event.h"

namespace VehicleSystem { extern float PAD_DEAD_ZONE; }
extern bool gCinematicMomementCamera;

// Original event type01218B24, identical to its generated source declaration.
class EPlayerTriggeredNOS : public Event
{
public:
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
    };
    EPlayerTriggeredNOS(HSIMABLE__* phSimable);
    virtual ~EPlayerTriggeredNOS();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};

class IHumanAI;
// The original classes are owned by this CPP, not by an invented PInput.h.
// Named members/bases are retained. R25 records the complete native PInput74 /
// InputPlayer330 allocation geometry; compiled modern MSVC ABI remains unverified.
// GetControls returns the independently confirmed original mutable reference.
class PInput : public Behavior, public IInput {
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    void OnTaskSimulate(float) ;
    void Reset() ;
    void ClearInput() ;
    InputControls& GetControls() const ;
    void SetControlSteering(float) ;
    void SetControlGas(float) ;
    void SetControlBrake(float) ;
    void SetControlHandBrake(float) ;
    bool GetControlHandBrake() const ;
    void SetControlActionButton(bool) ;
    bool GetControlActionButton() const ;
    void SetControlSteeringVertical(float) ;
    void SetControlBanking(float) ;
    float GetControlBanking() ;
    void SetControlNOS(bool) ;
    bool IsLookBackButtonPressed() const ;
    bool IsPullBackButtonPressed() const ;
    bool IsAutomaticShift() const ;
    PInput(const BehaviorParams&);
    ~PInput() ;
    virtual void SetControlStrafeVertical(float);
    virtual void SetControlStrafeHorizontal(float);
    void SetControls(const InputControls&);
private:
    InputControls mControls;
};

class InputPlayer : public PInput, public IInputPlayer {
public:
    static Behavior* Construct(const BehaviorParams&);
protected:
    void BlockInput(bool) ;
    bool IsBlocked() const ;
    void FlushInput() ;
    void FetchInput() ;
    void ClearInput() ;
    bool IsLookBackButtonPressed() const ;
    bool IsPullBackButtonPressed() const ;
    bool IsAutomaticShift() const ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void Reset() ;
    InputPlayer(const BehaviorParams&);
    ~InputPlayer() ;
    virtual bool OnAction(const ActionRef&);
    IVehicle* GetVehicle() const;
private:
    void DoAutoBraking(float,float);
    bool DoShifting(int);
    void DoAutoReverse(float,float);
    IVehicle* mVehicle;
    IHumanAI* mHumanAI;
    ActionQueue mActionQ;
    float mBanking;
    float mSteerRight;
    float mSteerLeft;
    float mGasButton;
    float mBrakeButton;
    float mLookBackButton;
    float mPullBackButton;
    bool mBlocked;
};

class InputPlayerDrag : public InputPlayer {
public:
    static Behavior* Construct(const BehaviorParams&);
    InputPlayerDrag(const BehaviorParams&);
    void FetchInput() ;
protected:
    bool OnAction(const ActionRef&) ;
};


void PInput::SetControlSteering(float value)
{
    mControls.fSteering=value;
}


void PInput::SetControlGas(float value)
{
    mControls.fGas=value;
}


void PInput::SetControlBrake(float value)
{
    mControls.fBrake=value;
}


void PInput::SetControlHandBrake(float value)
{
    mControls.fHandBrake=value;
}


void PInput::SetControlSteeringVertical(float value)
{
    mControls.fSteeringVertical=value;
}


void PInput::SetControlBanking(float value)
{
    mControls.fBanking=value;
}


void PInput::SetControlStrafeVertical(float value)
{
    mControls.fStrafeVertical=value;
}


void PInput::SetControlStrafeHorizontal(float value)
{
    mControls.fStrafeHorizontal=value;
}


void PInput::SetControlActionButton(bool value)
{
    mControls.fActionButton=value ? true : false;
}


void PInput::SetControlNOS(bool value)
{
    mControls.fNOS=value;
}


bool PInput::GetControlHandBrake() const
{
    if (mControls.fHandBrake!=0.0f) return true;
    return false;
}


bool PInput::GetControlActionButton() const
{
    return (mControls.fActionButton) ? true : false;
}


float PInput::GetControlBanking()
{
    return mControls.fBanking;
}


bool PInput::IsLookBackButtonPressed() const
{
    return false;
}


bool PInput::IsPullBackButtonPressed() const
{
    return false;
}


bool PInput::IsAutomaticShift() const
{
    return true;
}


void PInput::OnTaskSimulate(float dT )
{

}


void PInput::Reset()
{
    ClearInput();
}


void PInput::ClearInput()
{
    mControls=InputControls();
}


PInput::PInput(const BehaviorParams& bp) : Behavior(bp,0), IInput(bp.fowner) {}


PInput::~PInput() {}


bool InputPlayer::OnAction(const ActionRef& action )
{
    return true;
}


bool InputPlayer::IsBlocked() const
{
    return mBlocked;
}


bool InputPlayer::IsLookBackButtonPressed() const
{
    return mLookBackButton>0.0f;
}


bool InputPlayer::IsPullBackButtonPressed() const
{
    return mPullBackButton>0.0f;
}


void InputPlayer::Reset()
{
    FlushInput();
    PInput::Reset();
}


void InputPlayer::ClearInput()
{
    PInput::ClearInput();
    mGasButton=0.0f;
    mBrakeButton=0.0f;
    mLookBackButton=0.0f;
    mPullBackButton=0.0f;
    mBanking=0.0f;
    mSteerLeft=0.0f;
    mSteerRight=0.0f;
    mActionQ.Flush();
}


void InputPlayer::FlushInput()
{
    mActionQ.Flush();
}


void InputPlayer::BlockInput(bool block)
{
    if(mBlocked!=block) {
        mBlocked=block;
        if(block) mActionQ.Enable(false);
        else mActionQ.Enable(true);
    }
}


void InputPlayer::OnTaskSimulate(float dT)
{
    if(mVehicle->GetForceStop()) {
        ClearInput();
        SetControlBrake(1.0f);
        if(mVehicle->GetForceStop()&2) {
            GetOwner()->GetRigidBody()->SetAngularVelocity(UMath::Vector3::kZero);
            GetOwner()->GetRigidBody()->SetLinearVelocity(UMath::Vector3::kZero);
        }
    } else {
        PInput::OnTaskSimulate(dT);
    }
}


void InputPlayerDrag::FetchInput()
{
    InputPlayer::FetchInput();
}


InputControls& PInput::GetControls() const
{
    return const_cast<InputControls&>(mControls);
}


bool InputPlayer::IsAutomaticShift() const
{
    if (mHumanAI && mHumanAI->GetAiControl()) return true;
    IPlayer* player=GetOwner()->GetPlayer();
    if (player && player->GetSettings() && player->GetSettings()->Transmission==1) return false;
    return (static_cast<int>(GetVehicle()->GetDriverStyle())!=1) ? true : false;
}


IVehicle* InputPlayer::GetVehicle() const { return mVehicle; }

// Complete original authored destructor; compiler deleting wrapper adds no source body.
InputPlayer::~InputPlayer()
{}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IAI.h"
void InputPlayer::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_AI.GetHash32())
    {
        GetOwner()->PcQueryInterface<IHumanAI>(&mHumanAI);
    }
}

#include "../../interfaces/simables/Itransmission.h"
#include "../../../bware/inc/bMath.hpp"

void InputPlayer::DoAutoBraking(float gas,float brake)
{
    ITransmission* transmission;
    mVehicle->PcQueryInterface(&transmission);
    if(!transmission||gas>0.0f||brake>0.0f) return;
    const GearID gear=transmission->GetGear();
    const float speed=mVehicle->GetSpeed();
    float fraction;
    if(gear>=G_NEUTRAL)
    {
        if(!(speed<8.0f)) return;
        fraction=PcClampedRangeFraction(speed,0.0f,8.0f);
    }
    else fraction=PcClampedRangeFraction(-speed,0.0f,10.0f);
    SetControlBrake(static_cast<float>(1.0f-fraction*0.75f));
}

bool InputPlayer::DoShifting(int direction)
{
    if(!direction||!mVehicle) return false;
    ITransmission* transmission;
    mVehicle->PcQueryInterface(&transmission);
    if(!transmission) return false;
    const int top=transmission->GetTopGear();
    const int current=transmission->GetGear();
    const int requested=static_cast<int>(static_cast<unsigned int>(current)+static_cast<unsigned int>(direction));
    const GearID target=static_cast<GearID>(requested<1?1:(requested>top?top:requested));
    if(!current||target==current) return false;
    if(mVehicle->IsStaging()&&target>G_FIRST) return false;
    if(!IsAutomaticShift()) return transmission->Shift(target);
    ITiptronic* tiptronic;
    if(!transmission->PcQueryInterface(&tiptronic)) return false;
    return tiptronic->SportShift(target);
}

bool InputPlayerDrag::OnAction(const ActionRef& action)
{
    const int id=!action.IsNull() ? action.ID() : 0;
    switch(id)
    {
    case GAMEACTION_TURNRIGHT:
    {
        IHumanAI* ai;
        GetOwner()->PcQueryInterface(&ai);
        if(ai) ai->ChangeDragLanes(false);
        break;
    }
    case GAMEACTION_TURNLEFT:
    {
        IHumanAI* ai;
        GetOwner()->PcQueryInterface(&ai);
        if(ai) ai->ChangeDragLanes(true);
        break;
    }
    }
    return true;
}

InputPlayer::InputPlayer(const BehaviorParams& bp)
    : PInput(bp),IInputPlayer(bp.fowner),mActionQ(false),mBanking(0.0f),
      mSteerRight(0.0f),mSteerLeft(0.0f),mGasButton(0.0f),mBrakeButton(0.0f),
      mLookBackButton(0.0f),mPullBackButton(0.0f),mBlocked(false)
{
    GetOwner()->PcQueryInterface<IVehicle>(&mVehicle);
    GetOwner()->PcQueryInterface<IHumanAI>(&mHumanAI);
}

void InputPlayer::DoAutoReverse(float gas,float brake)
{
    if(!mVehicle) return;
    ITransmission* transmission;
    mVehicle->PcQueryInterface<ITransmission>(&transmission);
    if(!transmission) return;
    const float speed=mVehicle->GetSpeed();
    if(transmission->GetGear()!=G_REVERSE) {
        if(speed<2.5f && brake>0.0f && gas==0.0f)
            transmission->Shift(G_REVERSE);
    } else {
        if(speed>-5.0f && (brake==0.0f || gas>0.0f))
            transmission->Shift(G_FIRST);
    }
    if(transmission->GetGear()==G_REVERSE) {
        SetControlGas(brake);
        SetControlBrake(gas);
    }
}

// Original CPP-local fieldless derived class, raw FDR24 0149B1F0.
class InputNIS : public PInput
{
public:
    static Behavior* Construct(const BehaviorParams& params);
    InputNIS(const BehaviorParams& bp);
};

InputNIS::InputNIS(const BehaviorParams& bp) : PInput(bp) {}
InputPlayerDrag::InputPlayerDrag(const BehaviorParams& bp) : InputPlayer(bp) {}

#include <new>

Behavior* PInput::Construct(const BehaviorParams& params)
{
    return new PInput(params);
}

Behavior* InputNIS::Construct(const BehaviorParams& params)
{
    return new InputNIS(params);
}

Behavior* InputPlayer::Construct(const BehaviorParams& params)
{
    return new InputPlayer(params);
}

Behavior* InputPlayerDrag::Construct(const BehaviorParams& params)
{
    return new InputPlayerDrag(params);
}

// Native006A8870..006A8E20; exact original own definition0149804C.
void InputPlayer::FetchInput()
{
    if(mBlocked) {
        FlushInput();
        return;
    }
    if(mVehicle && mVehicle->GetForceStop()) {
        ClearInput();
        SetControlBrake(1.0f);
        return;
    }

    IPlayer* player=GetOwner()->GetPlayer();
    if(!player || !player->GetSettings()) {
        mActionQ.SetPort(-1);
        mActionQ.SetConfig(0,"InputPlayer");
        return;
    }
    const bool wheelConnected=player->GetSteeringDevice()
        && player->GetSteeringDevice()->IsConnected();
    PlayerSettings* settings=player->GetSettings();
    mActionQ.SetPort(player->GetControllerPort());
    mActionQ.SetConfig(settings->GetControllerAttribs(CA_DRIVING,wheelConnected),
                      "InputPlayer");

    bool player_in_control=!(mHumanAI && mHumanAI->GetAiControl());
    bool drive_cam_in_control=true;
    CameraMover* mover=eViews[1].GetCameraMover();
    if(mover && mover->GetType()!=CM_DRIVE_CUBIC)
        drive_cam_in_control=false;
    if(gCinematicMomementCamera)
        drive_cam_in_control=false;

    int shift_dir=0;
    bool nos=GetControls().fNOS;
    while(!mActionQ.IsEmpty()) {
        ActionRef a=mActionQ.GetAction();
        if(OnAction(a)) {
            switch(a.ID()) {
            case GAMEACTION_SHIFTUP:
                shift_dir=1;
                break;
            case GAMEACTION_SHIFTDOWN:
                shift_dir=-1;
                break;
            case GAMEACTION_NOS:
                nos=a.Data()>0.0f;
                break;
            case GAMEACTION_GAMEBREAKER:
                if(player_in_control && drive_cam_in_control) {
                    SetControlActionButton(!GetControlActionButton());
                    player->ToggleGameBreaker();
                }
                break;
            case GAMEACTION_STEERLEFT:
                mSteerLeft=a.Data();
                break;
            case GAMEACTION_STEERRIGHT:
                mSteerRight=a.Data();
                break;
            case CAMERAACTION_CHANGE:
                if(settings) settings->ScrollDriveCam(1);
                break;
            case CAMERAACTION_LOOKBACK:
                mLookBackButton=a.Data();
                break;
            case CAMERAACTION_PULLBACK:
                if(mPullBackButton>0.0f) mPullBackButton=0.0f;
                else mPullBackButton=a.Data();
                break;
            case GAMEACTION_RESET:
                if(player_in_control && !mVehicle->IsStaging() && drive_cam_in_control) {
                    IResetable* reset;
                    if(GetOwner()->PcQueryInterface(&reset)) {
                        reset->ResetVehicle(true);
                        CameraAI::Reset();
                    }
                }
                break;
            case GAMEACTION_GAS:
                mGasButton=a.Data();
                break;
            case GAMEACTION_BRAKE:
                mBrakeButton=a.Data();
                break;
            case GAMEACTION_HANDBRAKE:
                if(player_in_control)
                    SetControlHandBrake(a.Data()>0.0f ? a.Data() : 0.0f);
                break;
            default:
                break;
            }
        }
        mActionQ.PopAction();
    }

    if((FEDatabase->IsOnlineMode() || FEDatabase->IsLANMode())
       && !FEDatabase->OnlineSettings.UseNOS)
        nos=false;

    if(player_in_control) {
        if(!GetControls().fNOS && nos)
            new EPlayerTriggeredNOS(GetOwner()->GetInstanceHandle());
        SetControlNOS(nos);
        float steering=static_cast<float>(
            (mSteerRight)-mSteerLeft);
        if(mGasButton>1.0f-VehicleSystem::PAD_DEAD_ZONE) mGasButton=1.0f;
        if(mGasButton<VehicleSystem::PAD_DEAD_ZONE) mGasButton=0.0f;
        if(mBrakeButton>1.0f-VehicleSystem::PAD_DEAD_ZONE) mBrakeButton=1.0f;
        if(mBrakeButton<VehicleSystem::PAD_DEAD_ZONE) mBrakeButton=0.0f;
        const float gas=mGasButton;
        const float brake=mBrakeButton;
        SetControlGas(gas);
        SetControlBrake(brake);
        DoShifting(shift_dir);
        DoAutoReverse(gas,brake);
        DoAutoBraking(gas,brake);
        if(mVehicle && GetControls().fHandBrake!=0.0f)
            SetControlBrake(0.0f);
        SetControlSteering(steering);
        SetControlBanking(mBanking);
    }
}

// Original global records01495EB0/01496558/0149B1E4/0149B28C;
// native CRT008883A0/008883E0/00888420/00888460 retains this order.
Behavior::Prototype __PInput(UCrc32("PInput"),&PInput::Construct);
Behavior::Prototype __InputPlayer(UCrc32("InputPlayer"),&InputPlayer::Construct);
Behavior::Prototype __InputPlayerDrag(UCrc32("InputPlayerDrag"),&InputPlayerDrag::Construct);
Behavior::Prototype __InputNIS(UCrc32("InputNIS"),&InputNIS::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(PInput)==0x74,"native PInput allocation");
static_assert(sizeof(InputPlayer)==0x330,"native InputPlayer allocation");
#endif
