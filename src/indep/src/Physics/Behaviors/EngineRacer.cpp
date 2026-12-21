#include "../Behavior.h"
#include "../../interfaces/simables/ISuspension.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/Iengine.h"
#include "../../interfaces/simables/Itransmission.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../generated/attribsys/classes/engine.h"
#include "../../generated/attribsys/classes/transmission.h"
#include "../../generated/attribsys/classes/tires.h"
#include "../../generated/attribsys/classes/nos.h"
#include "../../generated/attribsys/classes/induction.h"
#include "../../physics/PhysicsInfo.hpp"
#include "../../Sim/SimTypes.h"
#include "../../Sim/Simulation.h"
class ISuspension; class ICheater;
#include "../../Main/AEClient.h"
// Native fields, COM subobjects and attribute instances retain the PC layout.
#include "../../interfaces/simables/IEngineDamage.h"
#include "../../interfaces/simables/IInductable.h"
#include "../../Main/Event.h"
struct Clutch {
public:
    enum State { ENGAGED,ENGAGING,DISENGAGED };
    Clutch(); void Disengage(); void Engage(float); void Reset(); float Update(float); State GetState() const;
private:
    State mState; float mTime; float mEngageTime;
};
// Identical original generated-event declaration; allocation is Event::operator new.
class EEngineBlown : public Event {
public:
    struct StaticData : public Event::StaticData { HSIMABLE__* fhSimable; };
    EEngineBlown(HSIMABLE__*);
    virtual ~EEngineBlown();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
};
class EPlayerShift : public Event {
public:
    EPlayerShift(HSIMABLE__*,ShiftStatus,bool,GearID,GearID);
    virtual ~EPlayerShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable; ShiftStatus fStatus; bool fAutomatic; GearID fFrom; GearID fTo;
};
class EngineRacer : protected VehicleBehavior, protected ITransmission, protected IEngine,
    public IAttributeable, public IInductable, public ITiptronic, public IRaceEngine, public IEngineDamage {
public:
    static Behavior* Construct(const BehaviorParams&);
    float GetMaxHorsePower() const ;
    float GetMinHorsePower() const ;
    float GetHorsePower() const ;
    float GetRPM() const ;
    float GetMaxRPM() const ;
    float GetPeakTorqueRPM() const ;
    float GetRedline() const ;
    float GetMinRPM() const ;
    void MatchSpeed(float) ;
    float GetNOSCapacity() const ;
    float GetNOSBoost() const ;
    bool IsNOSEngaged() const ;
    bool HasNOS() const ;
    float GetNOSFlowRate() const ;
    void ChargeNOS(float) ;
    virtual bool IsEngineBraking();
    virtual bool IsShiftingGear();
    bool IsReversing() const ;
    float GetDriveTorque() const ;
    GearID GetTopGear() const ;
    GearID GetGear() const ;
    bool IsGearChanging() const ;
    bool Shift(GearID) ;
    float GetSpeedometer() const ;
    float GetMaxSpeedometer() const ;
    float GetShiftPoint(GearID,GearID) const ;
    // Original method remains emitted on PC, without a PC interface vtable entry.
    float GetOptimalShiftRange(GearID) const;
    ShiftStatus GetShiftStatus() const ;
    ShiftPotential GetShiftPotential() const ;
    void Reset() ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnAttributeChange(const Attrib::Collection*,unsigned int) ;
    float GetPerfectLaunchRange(float&) ;
    Physics::Info::eInductionType InductionType() const ;
    float GetInductionPSI() const ;
    float InductionSpool() const ;
    float GetMaxInductionPSI() const ;
    bool IsBlown() const ;
    bool Blow() ;
    void Sabotage(float) ;
    void Repair() ;
    bool IsSabotaged() const ;
    bool SportShift(GearID) ;
protected:
    EngineRacer(const BehaviorParams&);
    ~EngineRacer() ;
    virtual ShiftStatus OnGearChange(GearID);
    virtual bool UseRevLimiter() const;
    virtual void DoECU();
    virtual float DoThrottle();
    virtual void DoInduction(const Physics::Tunings*,float);
    virtual float DoNos(const Physics::Tunings*,float,bool);
    virtual void DoShifting(float);
    virtual ShiftPotential UpdateShiftPotential(GearID,float);
    virtual float GetEngineTorque(float) const;
    float GetBrakingTorque(float,float) const;
    unsigned int GetNumGearRatios() const;
    float GetGearRatio(unsigned int) const;
    float GetGearEfficiency(unsigned int) const;
    float GetFinalGear() const;
    float GetShiftDelay(unsigned int) const;
    bool RearWheelDrive() const;
    bool FrontWheelDrive() const;
    void AutoShift();
    void CalcShiftPoints();
    float GetRatioChange(unsigned int,unsigned int) const;
    float GetDifferentialAngularVelocity(bool) const;
    float GetDriveWheelSlippage() const;
    void SetDifferentialAngularVelocity(float);
    void LimitFreeWheels(float);
    float CalcSpeedometer(float,unsigned int) const;
    float GetShiftUpRPM(int) const;
    float GetShiftDownRPM(int) const;
private:
    GearID GuessGear(float) const;
    float GuessRPM(float,GearID) const;
    bool DoGearChange(GearID,bool);
    ShiftPotential FindShiftPotential(GearID,float) const;
    float mDriveTorque; int mGear; float mGearShiftTimer; float mThrottle;
    float mSpool; float mPSI; float mInductionBoost;
    float mShiftUpRPM[10]; float mShiftDownRPM[10];
    float mAngularVelocity; float mAngularAcceleration; float mTransmissionVelocity;
    float mNOSCapacity; float mNOSBoost; float mNOSEngaged; float mClutchRPMDiff;
    bool mEngineBraking; float mSportShifting;
    IInput* mIInput; ISuspension* mSuspension; ICheater* mCheater;
    BehaviorSpecsPtr<Attrib::Gen::nos> mNOSInfo;
    BehaviorSpecsPtr<Attrib::Gen::induction> mInductionInfo;
    BehaviorSpecsPtr<Attrib::Gen::engine> mEngineInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mTranyInfo;
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    float mRPM; ShiftStatus mShiftStatus; ShiftPotential mShiftPotential;
    float mPeakTorque; float mPeakTorqueRPM; float mMaxHP;
    Clutch mClutch; bool mBlown; float mSabotage;
};
class EngineDragster : public EngineRacer, public IDragEngine, public IDragTransmission {
public:
    EngineDragster(const BehaviorParams&); ~EngineDragster() ;
    static Behavior* Construct(const BehaviorParams&);
    void Reset() ; void OnTaskSimulate(float) ;
    ShiftPotential UpdateShiftPotential(GearID,float) ;
    void OnBehaviorChange(const UCrc32&) ;
    bool Blow() ; void Repair() ; bool SportShift(GearID) ;
    float GetEngineTorque(float) const ;
    float GetShiftBoost() const ; float GetOverRev() const ; float GetHeat() const ;
    bool UseRevLimiter() const ;
protected:
    ShiftStatus OnGearChange(GearID) ;
    float CalcPotentialShiftBonus(float,GearID,GearID) const; void ComputeEngineHeat(float);
private:
    // mShiftBonus in PS2 type is absent in original PC; no synthetic filler.
    float mPotentialBonus; float mPerfectShiftTime; float mBoost; float mOverrev; float mHeat;
    ISuspension* mSuspension;
};


float EngineRacer::GetMaxHorsePower() const
{
    return mMaxHP;
}


float EngineRacer::GetRPM() const
{
    return mRPM;
}


float EngineRacer::GetMaxRPM() const
{
    return mEngineInfo.MAX_RPM();
}


float EngineRacer::GetPeakTorqueRPM() const
{
    return mPeakTorqueRPM;
}


float EngineRacer::GetRedline() const
{
    return mEngineInfo.RED_LINE();
}


float EngineRacer::GetMinRPM() const
{
    return mEngineInfo.IDLE();
}


float EngineRacer::GetDriveTorque() const
{
    return mDriveTorque;
}


GearID EngineRacer::GetGear() const
{
    return static_cast<GearID>(mGear);
}


bool EngineRacer::IsGearChanging() const
{
    if (mGearShiftTimer>0.0f) return true;
    return false;
}


bool EngineRacer::IsReversing() const
{
    return mGear==G_REVERSE;
}


ShiftStatus EngineRacer::GetShiftStatus() const
{
    return mShiftStatus;
}


ShiftPotential EngineRacer::GetShiftPotential() const
{
    return mShiftPotential;
}


float EngineRacer::GetShiftPoint(GearID from_gear,GearID to_gear) const
{
    if(from_gear>=G_NEUTRAL && to_gear>G_NEUTRAL) {
        if(to_gear>from_gear) return mShiftUpRPM[static_cast<int>(from_gear)];
        if(to_gear<from_gear) return mShiftDownRPM[static_cast<int>(from_gear)];
    }
    return 0.0f;
}


GearID EngineRacer::GetTopGear() const
{
    return static_cast<GearID>(GetNumGearRatios()-1);
}


unsigned int EngineRacer::GetNumGearRatios() const
{
    return mTranyInfo.Num_GEAR_RATIO();
}


bool EngineRacer::IsEngineBraking()
{
    return mEngineBraking;
}


bool EngineRacer::IsShiftingGear()
{
    return mGearShiftTimer>0.0f;
}


void EngineRacer::OnAttributeChange(const Attrib::Collection*,unsigned int)
{

}


float EngineRacer::GetNOSCapacity() const
{
    return mNOSCapacity;
}


float EngineRacer::GetNOSBoost() const
{
    return mNOSBoost;
}


bool EngineRacer::IsNOSEngaged() const
{
    return mNOSEngaged>=1.0f;
}


bool EngineRacer::HasNOS() const
{
    return mNOSInfo.NOS_CAPACITY()>0.0f && mNOSInfo.TORQUE_BOOST()>0.0f;
}


float EngineRacer::GetNOSFlowRate() const
{
    return mNOSInfo.FLOW_RATE();
}


void EngineRacer::ChargeNOS(float charge)
{
    if(!HasNOS()) return;
    const float amount=charge+mNOSCapacity;
    float result = amount < 1.0f ? amount : 1.0f;
    if (0.0f > result) result = 0.0f;
    mNOSCapacity = result;
}


float EngineRacer::GetPerfectLaunchRange(float& range)
{
    if(mGear!=G_FIRST) { range=0.0f; return 0.0f; }
    const float width=(mEngineInfo.RED_LINE()-mEngineInfo.IDLE())*0.25f;
    range=width;
    const float upper=mEngineInfo.RED_LINE()-500.0f;
    const float candidate=mPeakTorqueRPM+width;
    return (candidate<upper?candidate:upper)-width;
}


void EngineRacer::Repair()
{
    mSabotage=0.0f;
    mBlown=false;
}


bool EngineRacer::IsBlown() const
{
    return mBlown;
}


bool EngineRacer::IsSabotaged() const
{
    return mSabotage>0.0f;
}


void EngineRacer::Sabotage(float time)
{
    if(mSabotage<=0.0f && time>9.999999974752427e-7f && !IsBlown())
        mSabotage=Sim::GetTime()+time;
}


bool EngineRacer::Blow()
{
    if (!mBlown) {
        mSabotage=0.0f;
        mBlown=true;
        new EEngineBlown(GetOwner()->GetInstanceHandle());
        return true;
    }
    return false;
}


Physics::Info::eInductionType EngineRacer::InductionType() const
{
    return Physics::Info::InductionType(mInductionInfo);
}


float EngineRacer::GetInductionPSI() const
{
    return mPSI;
}


float EngineRacer::InductionSpool() const
{
    return mSpool;
}


float EngineRacer::GetMaxInductionPSI() const
{
    return mInductionInfo.PSI();
}


bool EngineRacer::UseRevLimiter() const
{
    return true;
}


bool EngineRacer::Shift(GearID gear)
{
    return DoGearChange(gear,false);
}


ShiftPotential EngineRacer::UpdateShiftPotential(GearID gear,float rpm)
{
    return FindShiftPotential(gear,rpm);
}


float EngineRacer::DoThrottle()
{
    if(IsBlown()) return 0.0f;
    if(mIInput) return mIInput->GetControls().fGas;
    return 0.0f;
}


float EngineRacer::GetEngineTorque(float rpm) const
{
    const float base=Physics::Info::Torque(mEngineInfo,rpm)*1.3558000326156616f;
    const float torque=base*(mInductionBoost+1.0f);
    if(static_cast<int>(GetVehicle()->GetDriverClass())==6) return torque;
    return torque*mNOSBoost;
}


float EngineRacer::GetMinHorsePower() const
{
    const float rpm=mEngineInfo.IDLE();
    return Physics::Info::Torque(mEngineInfo,rpm)*rpm*0.00019040366169065237f;
}


float EngineRacer::GetHorsePower() const
{
    const float torque=GetEngineTorque(mRPM)*mThrottle;
    const float power=torque*mRPM*0.7376000285148621f;
    return power*0.00019040366169065237f;
}


float EngineRacer::CalcSpeedometer(float rpm,unsigned int gear) const
{
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    return Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,static_cast<GearID>(gear),tunings);
}


void EngineRacer::Reset()
{
    mDriveTorque=0.0f;
    const float _rpm_=mEngineInfo.IDLE();
    mAngularAcceleration=0.0f;
    mAngularVelocity=_rpm_*0.10471975803375244f;
    mRPM=mEngineInfo.IDLE();
    mTransmissionVelocity=0.0f;
    mClutch.Reset();
    mGearShiftTimer=0.0f;
    mSpool=0.0f;
    mPSI=0.0f;
    mInductionBoost=0.0f;
    mShiftStatus=SHIFT_STATUS_NONE;
    mShiftPotential=SHIFT_POTENTIAL_NONE;
    mGear=G_FIRST;
    mNOSEngaged=0.0f;
    mClutchRPMDiff=0.0f;
    mThrottle=0.0f;
    mNOSBoost=1.0f;
    mSportShifting=0.0f;
    CalcShiftPoints();
}


void EngineDragster::Repair()
{
    EngineRacer::Repair();
    mHeat=0.0f;
}


void EngineDragster::Reset()
{
    EngineRacer::Reset();
    mPotentialBonus=0.0f;
    mPerfectShiftTime=0.0f;
    mBoost=0.0f;
    mOverrev=0.0f;
}


bool EngineDragster::Blow()
{
    if (EngineRacer::Blow()) {
        mHeat=1.0f;
        return true;
    }
    return false;
}


bool EngineDragster::SportShift(GearID)
{
    return false;
}


float EngineDragster::GetShiftBoost() const
{
    if(!IsGearChanging() && mBoost>0.0f)
        return mPerfectShiftTime*mBoost*0.3333333432674408f+1.0f;
    return 1.0f;
}


float EngineDragster::GetOverRev() const
{
    return mOverrev;
}


#include "../../../bware/inc/bMath.hpp"
float EngineDragster::GetHeat() const
{
    return bMath::Maximum(0.0f,bMath::Minimum(mHeat,1.0f));
}


bool EngineDragster::UseRevLimiter() const
{
    return (GetVehicle()->IsStaging()!=false) ? true : false;
}


inline void Clutch::Reset()
{
    mState=ENGAGED;
    mTime=0.0f;
}


void EngineRacer::CalcShiftPoints()
{
    Physics::Info::ShiftPoints(mTranyInfo,mEngineInfo,mInductionInfo,mShiftUpRPM,mShiftDownRPM,10);
    Attrib::Gen::pvehicle vehicle(GetOwner()->GetAttributes());
    mPeakTorque=Physics::Info::MaxInductedTorque(vehicle,mPeakTorqueRPM,0)*1.3558000326156616f;
    mMaxHP=Physics::Info::MaxInductedPower(vehicle,0);
}


float EngineRacer::GetSpeedometer() const
{
    const float rpm=mTransmissionVelocity*9.549296379089355f;
    const GearID gear=static_cast<GearID>(mGear);
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    return Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,gear,tunings);
}


float EngineRacer::GetMaxSpeedometer() const
{
    const unsigned int count=GetNumGearRatios();
    if(count==0) return 0.0f;
    const float limit=mEngineInfo.SPEED_LIMITER(0)*0.4470300078392029f;
    const float rpm=mEngineInfo.RED_LINE();
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    const float speed=Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,static_cast<GearID>(count-1),tunings);
    if(limit>0.0f && !(speed<limit)) return limit;
    return speed;
}


bool EngineRacer::DoGearChange(GearID gear,bool automatic)
{
    if(gear>GetTopGear() || gear<G_REVERSE) return false;
    const GearID previous=static_cast<GearID>(mGear);
    const ShiftStatus status=OnGearChange(gear);
    if(status==SHIFT_STATUS_NONE) return false;
    mShiftStatus=status;
    mShiftPotential=SHIFT_POTENTIAL_NONE;
    ISimable* owner=GetOwner();
    if(owner->IsPlayer()) new EPlayerShift(owner->GetInstanceHandle(),status,automatic,previous,gear);
    return true;
}


inline void Clutch::Disengage()
{
    if(mState==ENGAGED) mState=DISENGAGED;
}


ShiftStatus EngineRacer::OnGearChange(GearID gear)
{
    if(static_cast<unsigned int>(gear)>=GetNumGearRatios() || gear==mGear || gear<G_REVERSE)
        return SHIFT_STATUS_NONE;
    if(gear<mGear) mGearShiftTimer=GetShiftDelay(static_cast<unsigned int>(gear))*0.25f;
    else mGearShiftTimer=GetShiftDelay(static_cast<unsigned int>(gear));
    mGear=gear;
    mClutch.Disengage();
    return SHIFT_STATUS_NORMAL;
}

// Identical original generated-event declaration; no constructor/body credit.
class EPerfectShift : public Event
{
public:
    // Original nested type record 0x01217570.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EPerfectShift(HSIMABLE__* phSimable, float pBonus);
    virtual ~EPerfectShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};

// Identical original generated-event declaration; no constructor/body credit.
class EMissShift : public Event
{
public:
    // Original nested type record 0x012087BC.
    struct StaticData : public Event::StaticData
    {
        HSIMABLE__* fhSimable;
        float fBonus;
    };
    EMissShift(HSIMABLE__* phSimable, float pBonus);
    virtual ~EMissShift();
    virtual const char* GetEventName() const;
private:
    HSIMABLE__* fhSimable;
    float fBonus;
};


float EngineRacer::GetGearRatio(unsigned int idx) const
{
    return mTranyInfo.GEAR_RATIO(idx);
}


float EngineRacer::GetGearEfficiency(unsigned int idx) const
{
    return mTranyInfo.GEAR_EFFICIENCY(idx);
}


bool EngineRacer::SportShift(GearID gear)
{
    if (gear==mGear || gear<G_FIRST || IsGearChanging()) return false;
    const ShiftPotential potential=GetShiftPotential();
    if ((gear>mGear && potential==SHIFT_POTENTIAL_DOWN) || (gear<mGear && potential==SHIFT_POTENTIAL_UP)) return false;
    if (!DoGearChange(gear,false)) return false;
    mSportShifting=1.25f;
    return true;
}


float Engine_SmoothRPM(bool is_shifting,GearID gear,float dT,float old_rpm,float new_rpm,float engine_inertia)
{
    const bool fast_shifting=(is_shifting && gear>G_FIRST) || gear==G_NEUTRAL;
    const float max_rpm_decel=fast_shifting ? -15.0f : -2.5f;
    float rpm=new_rpm;
    const float max_decel=static_cast<float>(((max_rpm_decel)/engine_inertia)*1000.0f);
    if (dT>0.0f && ((new_rpm)-old_rpm)/dT<max_decel)
    {
        const float unroundedRPM=(max_decel)*dT+old_rpm;
        const float newrpm=static_cast<float>(unroundedRPM);
        if (!(unroundedRPM<new_rpm)) rpm=newrpm;
    }
    return static_cast<float>((rpm)*0.550000011920928955078125f+
                              (old_rpm)*0.449999988079071044921875f);
}


float EngineRacer::GetDriveWheelSlippage() const
{
    float retval=0.0f;
    int drivewheels=0;
    if (RearWheelDrive())
    {
        drivewheels=2;
        ISuspension* suspension=mSuspension;
        const float firstSlip=suspension->GetWheelSlip(2);
        retval=static_cast<float>((suspension->GetWheelSlip(3))+firstSlip);
    }
    if (FrontWheelDrive())
    {
        drivewheels+=2;
        ISuspension* suspension=mSuspension;
        const float firstSlip=suspension->GetWheelSlip(1);
        return static_cast<float>(((suspension->GetWheelSlip(0))+firstSlip+retval)/drivewheels);
    }
    return static_cast<float>((retval)/drivewheels);
}


float EngineRacer::GetDifferentialAngularVelocity(bool locked) const
{
    float into_gearbox=0.0f;
    const bool in_reverse=GetGear()==G_REVERSE;
    if (FrontWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(1);
        const float w_vel=((suspension->GetWheelAngularVelocity(0))+firstVelocity)*0.5f;
        if (!locked)
        {
            if ((w_vel<0.0L ? -w_vel : w_vel)>0.0L) into_gearbox=static_cast<float>(w_vel);
        }
        else if (in_reverse) into_gearbox=static_cast<float>(w_vel<0.0L ? w_vel : 0.0L);
        else into_gearbox=static_cast<float>(w_vel>0.0L ? w_vel : 0.0L);
    }
    if (RearWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(3);
        const float w_vel=((suspension->GetWheelAngularVelocity(2))+firstVelocity)*0.5f;
        if (!locked)
        {
            if ((w_vel<0.0L ? -w_vel : w_vel)>(into_gearbox<0.0f ? -into_gearbox : into_gearbox)) return static_cast<float>(w_vel);
        }
        else if (in_reverse)
        {
            if (w_vel<into_gearbox) return static_cast<float>(w_vel);
        }
        else if (w_vel>into_gearbox) return static_cast<float>(w_vel);
    }
    return into_gearbox;
}


void EngineRacer::LimitFreeWheels(float w)
{
    const unsigned int numwheels=mSuspension->GetNumWheels();
    for (unsigned int i=0;i<numwheels;++i)
    {
        if (mSuspension->IsWheelOnGround(i)) continue;
        if (i<2) { if (!FrontWheelDrive()) continue; }
        else if (!RearWheelDrive()) continue;
        const float unroundedWheelVelocity=mSuspension->GetWheelAngularVelocity(static_cast<int>(i));
        float ww=static_cast<float>(unroundedWheelVelocity);
        if (unroundedWheelVelocity*w<0.0f) ww=0.0f;
        else if (ww>0.0f) ww=ww<w ? ww : w;
        else if (ww<0.0f) ww=ww>w ? ww : w;
        mSuspension->SetWheelAngularVelocity(static_cast<int>(i),ww);
    }
}


GearID EngineRacer::GuessGear(float speed) const
{
    if (speed<0.0f) return G_REVERSE;
    GearID result=G_FIRST;
    for (int i=G_FIRST;i<static_cast<int>(GetTopGear());++i)
    {
        const GearID next_gear=static_cast<GearID>(i+1);
        const float shift_at=GetShiftPoint(static_cast<GearID>(i),next_gear);
        if (!(GuessRPM(speed,static_cast<GearID>(i))>shift_at)) break;
        result=next_gear;
    }
    return result;
}


float EngineRacer::GuessRPM(float speed,GearID atgear) const
{
    const float wheelrear=Physics::Info::WheelDiameter(mTireInfo,false)*0.5f;
    const float wheelfront=(Physics::Info::WheelDiameter(mTireInfo,true))*0.5f;
    const float avg_wheel_radius=(wheelfront+wheelrear)*0.5f;
    if (avg_wheel_radius<=0.0f) return mEngineInfo.IDLE();
    const float differential_w=static_cast<float>((speed<0.0f ? -(speed) : speed)/avg_wheel_radius);
    const float finalDrive=GetFinalGear();
    const float max_w=mEngineInfo.RED_LINE()*0.10471975803375244140625f;
    const float min_w=mEngineInfo.IDLE()*0.10471975803375244140625f;
    const float gearRatio=GetGearRatio(static_cast<unsigned int>(atgear));
    const float upperLimit=mEngineInfo.RED_LINE();
    const float lowerLimit=mEngineInfo.IDLE();
    const float total_gear_ratio=(finalDrive)*gearRatio;
    const float av=(total_gear_ratio*differential_w)*(((max_w)-min_w)/max_w)+min_w;
    const float unroundedRPM=av*9.54929637908935546875f;
    const float roundedRPM=static_cast<float>(unroundedRPM);
    float selectedRPM=unroundedRPM<upperLimit ? roundedRPM : upperLimit;
    if (lowerLimit>selectedRPM) selectedRPM=lowerLimit;
    return static_cast<float>(selectedRPM);
}


void EngineRacer::MatchSpeed(float speed)
{
    Reset();
    mAngularAcceleration=0.0f;
    mSportShifting=0.0f;
    mGearShiftTimer=0.0f;
    mGear=GuessGear(speed);
    const float rPM=GuessRPM(speed,static_cast<GearID>(mGear));
    mRPM=static_cast<float>(rPM);
    const float angularVelocity=rPM*0.10471975803375244140625f;
    mAngularVelocity=static_cast<float>(angularVelocity);
    mTransmissionVelocity=static_cast<float>(angularVelocity);
    mClutch.Engage(0.0f);
}


void EngineRacer::SetDifferentialAngularVelocity(float w)
{
    float diff=GetDifferentialAngularVelocity(false);
    diff=w-diff;
    const float unroundedSpeed=GetVehicle()->GetAbsoluteSpeed()*2.2369899749755859375f;
    const float speed=static_cast<float>(unroundedSpeed);
    int lockdiff=unroundedSpeed<40.0f;
    if (RearWheelDrive())
    {
        if (!mSuspension->IsWheelOnGround(2) && !mSuspension->IsWheelOnGround(3)) lockdiff=1;
        float w1=static_cast<float>(mSuspension->GetWheelAngularVelocity(2));
        float w2=mSuspension->GetWheelAngularVelocity(3);
        if (lockdiff) { w1=((w2)+w1)*0.5f; w2=static_cast<float>(w1); }
        mSuspension->SetWheelAngularVelocity(2,static_cast<float>(w1+diff));
        mSuspension->SetWheelAngularVelocity(3,static_cast<float>((w2)+diff));
    }
    lockdiff=speed<40.0f;
    if (FrontWheelDrive())
    {
        if (!mSuspension->IsWheelOnGround(0) && !mSuspension->IsWheelOnGround(1)) lockdiff=1;
        float w1=static_cast<float>(mSuspension->GetWheelAngularVelocity(0));
        float w2=mSuspension->GetWheelAngularVelocity(1);
        if (lockdiff) { w1=((w2)+w1)*0.5f; w2=static_cast<float>(w1); }
        mSuspension->SetWheelAngularVelocity(0,static_cast<float>(w1+diff));
        mSuspension->SetWheelAngularVelocity(1,static_cast<float>((w2)+diff));
    }
}


ShiftPotential EngineRacer::FindShiftPotential(GearID gear,float rpm) const
{
    if (gear<=G_NEUTRAL) return SHIFT_POTENTIAL_NONE;
    const float shift_up_rpm=GetShiftUpRPM(static_cast<int>(gear));
    float shift_down_rpm=GetShiftDownRPM(static_cast<int>(gear));
    const float lower_gear_ratio=GetGearRatio(static_cast<unsigned int>(gear-1));
    if (gear!=G_FIRST && lower_gear_ratio>0.0f)
    {
        const float lower_gear_shift_up_rpm=GetShiftUpRPM(static_cast<int>(gear)-1);
        const float currentRatio=GetGearRatio(static_cast<unsigned int>(gear));
        const float lowerShiftLimit=((lower_gear_shift_up_rpm)/lower_gear_ratio)*currentRatio-200.0f;
        const float idle=mEngineInfo.IDLE();
        const float baseDownshiftRpm=idle+((shift_down_rpm)-idle)*0.64999997615814208984375f;
        const float target=baseDownshiftRpm+((shift_down_rpm)-baseDownshiftRpm)*mThrottle;
        const float roundedTarget=static_cast<float>(target);
        shift_down_rpm=static_cast<float>(target<lowerShiftLimit ? roundedTarget : lowerShiftLimit);
    }
    if (rpm>=shift_up_rpm && gear<GetTopGear()) return SHIFT_POTENTIAL_UP;
    if (rpm<=shift_down_rpm && gear>G_FIRST) return SHIFT_POTENTIAL_DOWN;
    return SHIFT_POTENTIAL_NONE;
}


void EngineRacer::DoShifting(float dT)
{
    if (mIInput && mIInput->IsAutomaticShift()) AutoShift();
    if (mGearShiftTimer>0.0f)
    {
        const float remainingShiftTime=static_cast<float>(mGearShiftTimer)-dT;
        mGearShiftTimer=static_cast<float>(remainingShiftTime);
        if (remainingShiftTime<=0.0f) mGearShiftTimer=0.0f;
    }
    if (mSportShifting>0.0f && mShiftPotential!=SHIFT_POTENTIAL_NONE)
    {
        if (mIInput)
        {
            const float gas=mIInput->GetControls().fGas;
            const float remainingShiftTime=static_cast<float>(mSportShifting)-(2.0f-gas)*dT;
            mSportShifting=static_cast<float>(remainingShiftTime>0.0f ? remainingShiftTime : 0.0f);
        }
        else mSportShifting=0.0f;
    }
}


ShiftStatus EngineDragster::OnGearChange(GearID gear)
{
    if (gear==G_REVERSE) return SHIFT_STATUS_NONE;
    if (GetVehicle()->IsStaging())
    {
        if (gear<=G_REVERSE || gear>G_FIRST) return SHIFT_STATUS_NONE;
        return EngineRacer::OnGearChange(gear);
    }
    if (!GetOwner()->IsPlayer()) return EngineRacer::OnGearChange(gear);
    const GearID oldgear=GetGear();
    const ShiftPotential potential=GetShiftPotential();
    mPerfectShiftTime=0.0f;
    mBoost=0.0f;
    const ShiftStatus status=EngineRacer::OnGearChange(gear);
    if (status==SHIFT_STATUS_NONE || gear<=oldgear || oldgear<=G_NEUTRAL) return status;
    if (potential==SHIFT_POTENTIAL_PERFECT)
    {
        mPerfectShiftTime=3.0f;
        mBoost=mPotentialBonus*0.75f;
        new EPerfectShift(GetOwner()->GetInstanceHandle(),mPotentialBonus);
        return SHIFT_STATUS_PERFECT;
    }
    if (potential==SHIFT_POTENTIAL_MISS)
    {
        new EMissShift(GetOwner()->GetInstanceHandle(),mPotentialBonus);
        return SHIFT_STATUS_MISSED;
    }
    if (potential==SHIFT_POTENTIAL_GOOD) return SHIFT_STATUS_GOOD;
    return status;
}


void Clutch::Engage(float time)
{
    if (mState==DISENGAGED)
    {
        if(time>0.0f) mState=ENGAGING;
        else mState=ENGAGED;
        mTime=time;
        mEngageTime=time;
    }
}


float EngineRacer::GetFinalGear() const { return mTranyInfo.FINAL_GEAR(); }


float EngineRacer::GetShiftUpRPM(int gear) const { return mShiftUpRPM[gear]; }


float EngineRacer::GetShiftDownRPM(int gear) const { return mShiftDownRPM[gear]; }


bool EngineRacer::RearWheelDrive() const { return mTranyInfo.TORQUE_SPLIT()<1.0f; }


bool EngineRacer::FrontWheelDrive() const { return mTranyInfo.TORQUE_SPLIT()>0.0f; }


float EngineRacer::GetRatioChange(unsigned int from,unsigned int to) const
{
    const float ratio1=mTranyInfo.GEAR_RATIO(from);
    const float ratio2=mTranyInfo.GEAR_RATIO(to);
    if (ratio1>0.0f && ratio2>9.999999974752427078783512115478515625e-7f)
        return ratio1/ratio2;
    return 0.0f;
}


float EngineRacer::GetShiftDelay(unsigned int gear) const
{
    const volatile float& shiftSpeed=mTranyInfo.SHIFT_SPEED();
    const Attrib::Gen::transmission::_LayoutStruct* layout =
        static_cast<const Attrib::Gen::transmission::_LayoutStruct*>(mTranyInfo.mLayoutPtr);
    if (gear < layout->_Array_GEAR_RATIO.GetLength())
        return shiftSpeed * layout->GEAR_RATIO[gear];
    const float* fallback = static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    return shiftSpeed * *fallback;
}


void EngineRacer::AutoShift()
{
    if (mGear==G_REVERSE || mGearShiftTimer>0.0f) return;
    if (GetVehicle()->IsStaging() || mSportShifting>0.0f) return;
    if (mGear==G_NEUTRAL) { mGear=G_FIRST; return; }
    switch (mShiftPotential)
    {
    case SHIFT_POTENTIAL_DOWN:
    {
        int next_gear=mGear-1;
        if (next_gear>G_FIRST)
        {
            const float current_rpm=mTransmissionVelocity*9.54929637908935546875f;
            float rpm=static_cast<float>((GetRatioChange(static_cast<unsigned int>(next_gear),static_cast<unsigned int>(mGear)))*current_rpm);
            while (next_gear>G_FIRST && FindShiftPotential(static_cast<GearID>(next_gear),rpm)==SHIFT_POTENTIAL_DOWN)
            {
                --next_gear;
                rpm=static_cast<float>((GetRatioChange(static_cast<unsigned int>(next_gear),static_cast<unsigned int>(mGear)))*current_rpm);
            }
        }
        DoGearChange(static_cast<GearID>(next_gear),true);
        return;
    }
    case SHIFT_POTENTIAL_UP:
    case SHIFT_POTENTIAL_PERFECT:
    case SHIFT_POTENTIAL_MISS:
    {
        int have_traction=1;
        for (int i=0;i<4;++i)
            have_traction&=mSuspension->IsWheelOnGround(static_cast<unsigned int>(i)) && mSuspension->GetWheelSlip(static_cast<unsigned int>(i))<4.0f;
        if (have_traction) DoGearChange(static_cast<GearID>(mGear+1),true);
        return;
    }
    default:
        return;
    }
}

#include "../../interfaces/simentities/IPlayer.h"

void EngineDragster::ComputeEngineHeat(float t)
{
    if (GetVehicle()->IsStaging()) return;
    if (GetVehicle()->GetDriverClass() != static_cast<DriverClass>(0)) return;
    IPlayer* player = GetOwner()->GetPlayer();
    if (player && player->InGameBreaker()) return;
    if (IsBlown()) return;
    if (GetGear() == static_cast<GearID>(2) && mBoost > 0.0f) return;
    const float delta = mOverrev > 0.0f ? 0.449999988079071044921875f : -0.100000001490116119384765625f;
    float f = static_cast<float>(delta) * t + mHeat;
    if (0.0f > f) f = 0.0f;
    mHeat = static_cast<float>(f);
    if (f >= 1.0f && Blow()) mHeat = 1.0f;
}

// Complete original authored destructor; compiler deleting wrapper adds no source body.
EngineRacer::~EngineRacer()
{}

#include "../../../bware/inc/bMath.hpp"

float EngineRacer::GetOptimalShiftRange(GearID to_gear) const
{
    const float& ratio=mTranyInfo.GEAR_RATIO(static_cast<unsigned int>(to_gear));
    return mTranyInfo.OPTIMAL_SHIFT()*ratio;
}

float EngineDragster::GetEngineTorque(float rpm) const
{
    const float base=EngineRacer::GetEngineTorque(rpm);
    const float boosted=static_cast<float>(GetShiftBoost())*base;
    const volatile float torque=static_cast<float>(boosted);
    if(mHeat>0.0f && boosted>0.0f) {
        if(GetGear()>G_FIRST) {
            return static_cast<float>((1.0f-static_cast<float>(PcClampedRangeFraction(mHeat,0.0f,0.6000000238418579f))*0.75f)*torque);
        }
        return torque;
    }
    return static_cast<float>(boosted);
}

float EngineDragster::CalcPotentialShiftBonus(float rpm,GearID gear,GearID nextgear) const
{
    if(!GetOwner()->IsPlayer()) return 0.0f;
    if(gear>=nextgear||gear==G_REVERSE||nextgear<=G_NEUTRAL||gear<=G_NEUTRAL||nextgear>GetTopGear()) return 0.0f;
    const float redline=GetRedline();
    if(rpm>=redline) return -1.0f;
    const float shiftUp=GetShiftUpRPM(static_cast<int>(gear));
    const float diff=shiftUp-GetOptimalShiftRange(nextgear);
    if(!(rpm>=diff)) return 0.0f;
    return PcClampedRangeFraction(rpm, diff, redline) * -0.5f + 1.0f;
}

ShiftPotential EngineDragster::UpdateShiftPotential(GearID gear,float rpm)
{
    // The complete original base method is inlined in both native branches.
    if(!GetOwner()->IsPlayer()) return EngineRacer::UpdateShiftPotential(gear,rpm);
    rpm=GetRPM();
    ShiftPotential potential=EngineRacer::UpdateShiftPotential(gear,rpm);
    if(potential==SHIFT_POTENTIAL_DOWN) return potential;
    if(GetVehicle()->IsStaging()) return SHIFT_POTENTIAL_NONE;
    int have_traction=1;
    if(gear==G_FIRST)
        for(int i=0;i<4;++i)
            have_traction&=mSuspension->IsWheelOnGround(i)&&mSuspension->GetWheelSlip(i)<4.0f;
    if(gear<GetTopGear()&&gear>G_NEUTRAL&&have_traction)
    {
        const GearID nextgear=static_cast<GearID>(static_cast<int>(gear)+1);
        const float bonus=CalcPotentialShiftBonus(rpm,gear,nextgear);
        mPotentialBonus=bonus;
        if(bonus>0.0f) return SHIFT_POTENTIAL_PERFECT;
        if(bonus<0.0f) return SHIFT_POTENTIAL_MISS;
        const float shiftUp=GetShiftUpRPM(static_cast<int>(gear));
        const float good_shift=static_cast<float>(shiftUp)-static_cast<float>(GetOptimalShiftRange(nextgear))*1.5f;
        if(good_shift<rpm) return SHIFT_POTENTIAL_GOOD;
    }
    return SHIFT_POTENTIAL_NONE;
}

void EngineDragster::OnTaskSimulate(float dT)
{
    mPotentialBonus=0.0f;
    EngineRacer::OnTaskSimulate(dT);
    ComputeEngineHeat(dT);
    if(mBoost>0.0f&&!IsGearChanging())
    {
        const long double remaining=static_cast<float>(mPerfectShiftTime)-dT;
        mPerfectShiftTime=static_cast<float>(remaining);
        if(remaining<=0.0f){mPerfectShiftTime=0.0f;mBoost=0.0f;}
    }
    const float redline=GetRedline();
    const float maximum=GetMaxRPM();
    const float rpm=GetRPM();
    if(rpm>redline)
    {
        const long double range=static_cast<float>(maximum)-redline;
        if(range>0.0f)
        {
            const float fraction=static_cast<float>((static_cast<float>(rpm)-redline)/range);
            if(!(fraction<1.0f)) mOverrev=1.0f;
            else mOverrev=fraction<0.0f?0.0f:fraction;
        }
    }
    else mOverrev=0.0f;
}

#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/ICheater.h"
#include "../../interfaces/simables/IINput.h"
#include "../../interfaces/simables/ISuspension.h"
void EngineRacer::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
    {
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    }
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_AI.GetHash32())
    {
        GetOwner()->PcQueryInterface<ICheater>(&mCheater);
    }
}

void EngineDragster::OnBehaviorChange(const UCrc32& mechanic)
{
    EngineRacer::OnBehaviorChange(mechanic);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
    {
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    }
}

#include "../PhysicsObject.h"

EngineDragster::EngineDragster(const BehaviorParams& bp)
    : EngineRacer(bp),IDragEngine(bp.fowner),IDragTransmission(bp.fowner),
      mPotentialBonus(0.0f),mPerfectShiftTime(0.0f),mBoost(0.0f),mOverrev(0.0f),
      mHeat(0.0f),mSuspension(0)
{
    mSuspension=GetOwner()->PcQueryInterface<ISuspension>();
}

void EngineRacer::DoECU()
{
    if(GetGear()<=G_NEUTRAL) return;
    const float nativeLimit=static_cast<float>(mEngineInfo.SPEED_LIMITER(0))*0.4470300078392029f;
    const float limit=static_cast<float>(nativeLimit);
    if(!(nativeLimit>0.0f)) return;
    const float nativeRange=static_cast<float>(mEngineInfo.SPEED_LIMITER(1))*0.4470300078392029f;
    const float range=static_cast<float>(nativeRange);
    if(!(nativeRange>0.0f)) return;
    const float speed=GetSpeedometer();
    if(speed>limit) {
        mThrottle*=1.0f-PcClampScalarUpperFirst((speed-limit)/range,0.0f,1.0f);
    }
}

// R26: complete PC braking curve, including its native ordered/NaN branches.
float EngineRacer::GetBrakingTorque(float engine_torque,float rpm) const
{
    const unsigned int numpts=mEngineInfo.Num_ENGINE_BRAKING();
    if(numpts>1u)
    {
        const float rpm_min=mEngineInfo.IDLE();
        const float rpm_max=mEngineInfo.MAX_RPM();
        float value=mEngineInfo.RED_LINE();
        const float limit_min=mEngineInfo.IDLE();
        if(rpm<value)value=rpm;
        if(limit_min>value)value=limit_min;
        const unsigned int last=numpts-1u;
        const float ratio=((value-rpm_min)/(rpm_max-rpm_min))*static_cast<float>(last);
        unsigned int index1=static_cast<unsigned int>(static_cast<long long>(ratio));
        const float value_offset=static_cast<float>(ratio-static_cast<float>(index1));
        const float base=mEngineInfo.ENGINE_BRAKING(index1);
        ++index1;
        const unsigned int last_index=index1<last?index1:last;
        const float step=mEngineInfo.ENGINE_BRAKING(last_index);
        const float load_pct=(static_cast<float>(step)-base)*value_offset+base;
        const float result=static_cast<float>(load_pct);
        if(!(load_pct<1.0f))value=1.0f;
        else
        {
            value=result;
            if(0.0f>result)value=0.0f;
        }
        return static_cast<float>(-(value*engine_torque));
    }
    const float base=mEngineInfo.ENGINE_BRAKING(0);
    return static_cast<float>(-(static_cast<float>(engine_torque)*base));
}

// Actual byte at937804; its original name and owner remain unproved.
unsigned char gPcUnlimitedNos;

float EngineRacer::DoNos(const Physics::Tunings* tunings,float dT,bool engaged)
{
    if(!HasNOS())return 1.0f;
    const float speed_mph=static_cast<float>(static_cast<long double>(GetVehicle()->GetAbsoluteSpeed())*2.2369899749755859375f);
    float recharge_rate=0.0f;
    IPlayer* player=GetOwner()->GetPlayer();
    bool gearDisabled=false;
    if(!player || player->CanRechargeNOS())
    {
        const float min_speed=mNOSInfo.RECHARGE_MIN_SPEED();
        if(speed_mph>=min_speed)
        {
            if(mGear<G_FIRST)
            {
                engaged=false;
                gearDisabled=true;
            }
            else
            {
                const float max_speed=mNOSInfo.RECHARGE_MAX_SPEED();
                recharge_rate=mNOSInfo.RECHARGE_MIN();
                const long double t=PcClampedRangeFraction(speed_mph,min_speed,max_speed);
                recharge_rate=static_cast<float>((static_cast<long double>(mNOSInfo.RECHARGE_MAX())-recharge_rate)*t+recharge_rate);
            }
        }
    }
    if(!gearDisabled && (mGear<G_FIRST || mThrottle<=0.0f || IsBlown()))engaged=false;
    if((speed_mph<10.0f && !IsNOSEngaged()) || (speed_mph<5.0f && IsNOSEngaged()))engaged=false;
    const float nos_discharge=Physics::Info::NosCapacity(mNOSInfo,tunings);
    float nos_torque_scale=1.0f;
    if(!(nos_discharge>0.0f))
    {
        mNOSCapacity=0.0f;
        mNOSEngaged=0.0f;
        return nos_torque_scale;
    }
    const float nos_disengage=mNOSInfo.NOS_DISENGAGE();
    if(engaged && mNOSCapacity>0.0f)
    {
        float discharge=static_cast<float>(static_cast<long double>(dT)/nos_discharge);
        if(gPcUnlimitedNos || GetVehicle()->GetDriverClass()==DRIVER_REMOTE)discharge=0.0f;
        if(mCheater)discharge=static_cast<float>((static_cast<long double>(mCheater->GetCatchupCheat())*-0.5f+1.0f)*discharge);
        mNOSCapacity=static_cast<float>(static_cast<long double>(mNOSCapacity)-discharge);
        nos_torque_scale=Physics::Info::NosBoost(mNOSInfo,tunings);
        mNOSEngaged=1.0f;
        if(!(mNOSCapacity>0.0f))mNOSCapacity=0.0f;
        return nos_torque_scale;
    }
    if(mNOSEngaged>0.0f && nos_disengage>0.0f)
    {
        const long double fading=static_cast<long double>(mNOSEngaged)-static_cast<long double>(dT)/nos_disengage;
        mNOSEngaged=static_cast<float>(fading);
        if(!(fading>0.0f))mNOSEngaged=0.0f;
        return nos_torque_scale;
    }
    if(mNOSCapacity<1.0f && recharge_rate>0.0f)
    {
        long double recharge=static_cast<long double>(dT)/recharge_rate;
        const float roundedRecharge=static_cast<float>(recharge);
        if(mCheater)recharge=(static_cast<long double>(mCheater->GetCatchupCheat())+1.0f)*roundedRecharge;
        mNOSCapacity=PcScalarMinimum(static_cast<float>(recharge+mNOSCapacity),1.0f);
    }
    mNOSEngaged=0.0f;
    return nos_torque_scale;
}

void EngineRacer::DoInduction(const Physics::Tunings* tunings,float dT)
{
    const Physics::Info::eInductionType type=Physics::Info::InductionType(mInductionInfo);
    if(type==Physics::Info::INDUCTION_NONE)
    {
        mSpool=0.0f;
        mInductionBoost=0.0f;
        mPSI=0.0f;
        return;
    }
    float desired_spool=PcClampedRangeFraction(mThrottle,0.0f,0.5f);
    const float rpm=static_cast<float>(static_cast<long double>(mAngularVelocity)*9.54929637908935546875f);
    if(IsGearChanging())desired_spool=0.0f;
    if(type==Physics::Info::INDUCTION_TURBO_CHARGER && Physics::Info::InductionRPM(mEngineInfo,mInductionInfo,tunings)>rpm)desired_spool=0.0f;
    if(mSpool>desired_spool)
    {
        const float spool_time=mInductionInfo.SPOOL_TIME_DOWN();
        if(spool_time>9.9999999747524270788e-7f)
        {
            const long double spool=static_cast<long double>(mSpool)-static_cast<long double>(dT)/spool_time;
            mSpool=static_cast<float>(spool);
            if(!(spool>desired_spool))mSpool=desired_spool;
        }
        else mSpool=desired_spool;
    }
    else if(mSpool<desired_spool)
    {
        const float spool_time=mInductionInfo.SPOOL_TIME_UP();
        if(spool_time>9.9999999747524270788e-7f)
        {
            const long double spool=static_cast<long double>(mSpool)+static_cast<long double>(dT)/spool_time;
            mSpool=static_cast<float>(spool);
            if(!(spool<desired_spool))mSpool=desired_spool;
        }
        else mSpool=desired_spool;
    }
    if(!(mSpool<1.0f))mSpool=1.0f;
    else if(0.0f>mSpool)mSpool=0.0f;
    float target_psi;
    mInductionBoost=Physics::Info::InductionBoost(mEngineInfo,mInductionInfo,rpm,mSpool,tunings,&target_psi);
    if(mPSI>target_psi)
    {
        const long double psi=static_cast<long double>(mPSI)-static_cast<long double>(dT)*20.0f;
        mPSI=static_cast<float>(psi>target_psi?psi:target_psi);
    }
    else if(mPSI<target_psi)
    {
        const long double psi=static_cast<long double>(mPSI)+static_cast<long double>(dT)*20.0f;
        mPSI=static_cast<float>(psi<target_psi?psi:target_psi);
    }
}

Clutch::Clutch() : mState(ENGAGED),mTime(0.0f),mEngageTime(0.0f) {}

Clutch::State Clutch::GetState() const { return mState; }

float Clutch::Update(float dT)
{
    if(mTime>0.0f)
    {
        const float updatedTime=static_cast<float>(mTime)-dT;
        mTime=static_cast<float>(updatedTime);
        if(updatedTime<=0.0f) {
            switch(mState) {
            case ENGAGING: mState=ENGAGED; break;
            }
        }
    }
    switch(mState)
    {
    case ENGAGED:
        return 1.0f;
    case ENGAGING:
        return static_cast<float>(1.0f-static_cast<float>(PcClampedRangeFraction(mTime,0.0f,mEngageTime))*0.75f);
    case DISENGAGED:
        return 0.25f;
    default:
        return 1.0f;
    }
}

#include "../../Misc/Table.hpp"
#include <cmath>

// Original globals014FA0F8/014FD2F0..014FD308; the supplied PC image retains
// these exact float values and the five-entry graph at008F8DA0/008F8FD8.
float ClutchStiffness=20.0f;
GraphEntry<float> ClutchPlayData[5]={
    {-10.0f,1.0f},
    {-7.5f,0.9599999785423279f},
    {-3.5f,0.925000011920929f},
    {-0.30000001192092896f,0.875f},
    {-0.05000000074505806f,0.0f}
};
tGraph<float> ClutchPlayTable(ClutchPlayData,5);
float ClutchLimiter=300.0f;

// Native006B37B0..006B3B2F; original own definition014EE6E0.
#pragma optimize("s", on)
EngineRacer::EngineRacer(const BehaviorParams& bp)
    : VehicleBehavior(bp,0),ITransmission(bp.fowner),IEngine(bp.fowner),
      IAttributeable(),IInductable(bp.fowner),ITiptronic(bp.fowner),
      IRaceEngine(bp.fowner),IEngineDamage(bp.fowner),
      mDriveTorque(0.0f),mGear(G_NEUTRAL),mGearShiftTimer(0.0f),mThrottle(0.0f),
      mSpool(0.0f),mPSI(0.0f),mInductionBoost(0.0f),
      mAngularVelocity(0.0f),mAngularAcceleration(0.0f),mTransmissionVelocity(0.0f),
      mNOSCapacity(1.0f),mNOSBoost(1.0f),mNOSEngaged(0.0f),mClutchRPMDiff(0.0f),
      mEngineBraking(false),mSportShifting(0.0f),mIInput(0),mSuspension(0),
      mNOSInfo(GetOwner(),0),mInductionInfo(GetOwner(),0),mEngineInfo(GetOwner(),0),
      mTranyInfo(GetOwner(),0),mTireInfo(GetOwner(),0),mRPM(0.0f),
      mShiftStatus(SHIFT_STATUS_NONE),mShiftPotential(SHIFT_POTENTIAL_NONE),
      mPeakTorque(0.0f),mPeakTorqueRPM(0.0f),mMaxHP(0.0f),mClutch(),
      mBlown(false),mSabotage(0.0f)
{
    EnableProfile(0);
    mIInput=GetOwner()->PcQueryInterface<IInput>();
    mSuspension=GetOwner()->PcQueryInterface<ISuspension>();
    mCheater=GetOwner()->PcQueryInterface<ICheater>();
    Reset();
    mNOSCapacity=mNOSInfo.NOS_CAPACITY()>0.0f?1.0f:0.0f;
    CalcShiftPoints();
}
#pragma optimize("", on)

// Native006AF740..006B00EB; original own definition014FD32C.
void EngineRacer::OnTaskSimulate(float dT)
{
    IInput* iinput=mIInput;
    if(!iinput || !mSuspension || mSuspension->GetNumWheels()!=4) return;
    const Physics::Tunings* tunings=GetVehicle()->GetTunings();
    const bool is_staging=GetVehicle()->IsStaging();
    mThrottle=DoThrottle();
    mNOSBoost=DoNos(tunings,dT,iinput->GetControls().fNOS);
    DoECU();
    DoInduction(tunings,dT);
    DoShifting(dT);

    const float max_rpm=UseRevLimiter()?mEngineInfo.RED_LINE():mEngineInfo.MAX_RPM();
    const float max_w=static_cast<float>((max_rpm)*0.10471975803375244f);
    const float min_w=static_cast<float>((mEngineInfo.IDLE())*0.10471975803375244f);
    const float engine_inertia=Physics::Info::EngineInertia(mEngineInfo,mGear!=G_NEUTRAL);
    const float axle_w=GetDifferentialAngularVelocity(false);
    const float differential_w=GetDifferentialAngularVelocity(true);
    const int num_wheels_onground=mSuspension->GetNumWheelsOnGround();
    float wheel_ratio=static_cast<float>((num_wheels_onground)*0.25f);
    if(0.25f>wheel_ratio) wheel_ratio=0.25f;
    const float clutch_ratio=mClutch.Update(dT);
    const float gear_direction=mGear==G_REVERSE?-1.0f:1.0f;
    GetGearRatio(static_cast<unsigned int>(mGear));
    const float final_gear=mTranyInfo.FINAL_GEAR();
    float total_gear_ratio=static_cast<float>(
        (GetGearRatio(static_cast<unsigned int>(mGear)))*final_gear*gear_direction);
    const float rpm=static_cast<float>((mAngularVelocity)*9.549296379089355f);
    const float torque_converter=mTranyInfo.TORQUE_CONVERTER();
    if(torque_converter>0.0f)
    {
        const float converter_ratio=static_cast<float>(
            (1.0f-PcClampedRangeFraction(rpm,mEngineInfo.IDLE(),mPeakTorqueRPM))*torque_converter*mThrottle);
        float converted=converter_ratio;
        if(IsGearChanging()) converted*=clutch_ratio;
        total_gear_ratio=static_cast<float>((converted+1.0f)*total_gear_ratio);
    }
    if(total_gear_ratio==0.0f && mGear!=G_NEUTRAL) return;

    if(mGear==G_REVERSE || mGear==G_FIRST)
    {
        const float idle_w=(mGear==G_REVERSE?2400.0f:800.0f)*
            0.10471975803375244f+min_w;
        if(idle_w>=mAngularVelocity && idle_w>=mTransmissionVelocity && mThrottle<0.1f)
            mClutch.Disengage();
        else
            mClutch.Engage(0.05f);
    }
    else if(mGear==G_NEUTRAL) mClutch.Disengage();
    else mClutch.Engage(0.25f);

    float engine_torque=GetEngineTorque(rpm);
    float braking_torque=GetBrakingTorque(engine_torque,rpm);
    const float saved_braking_torque=static_cast<float>(braking_torque);
    if(!is_staging)
    {
        if(GetVehicle()->GetPerfectLaunch()>0.0f && mThrottle>0.0f)
        {
            mThrottle=1.0f;
            engine_torque=static_cast<float>((mPeakTorque)*mNOSBoost);
            braking_torque=0.0f;
        }
        else braking_torque=saved_braking_torque;
    }
    const float old_clutchv=mTransmissionVelocity;
    const int current_gear=mGear;
    mTransmissionVelocity=static_cast<float>(
        (((max_w)-min_w)/max_w)*total_gear_ratio*differential_w+min_w);
    const float trans_acceleration=static_cast<float>(
        ((mTransmissionVelocity)-old_clutchv)/dT);
    if(current_gear!=G_NEUTRAL && mClutch.GetState()==Clutch::ENGAGED &&
       (gear_direction)*braking_torque*axle_w>0.0f)
        braking_torque*=-1.0f;

    const float total_engine_torque=static_cast<float>(
        (1.0f-mThrottle)*braking_torque+(engine_torque)*mThrottle);
    float drive_torque=0.0f;
    float road_torque=0.0f;
    mEngineBraking=total_engine_torque<0.0f;
    if(current_gear!=G_NEUTRAL)
    {
        switch(mClutch.GetState())
        {
        case Clutch::ENGAGING:
        {
            float diff=(mAngularVelocity)-mTransmissionVelocity;
            if(diff>ClutchLimiter) diff=ClutchLimiter;
            else
            {
                const float negative_limit=-ClutchLimiter;
                if(diff<negative_limit) diff=negative_limit;
            }
            float stiffness=ClutchStiffness;
            const float rpmdiff=((mTransmissionVelocity)-mAngularVelocity)*
                9.549296379089355f;
            if(mClutchRPMDiff!=0.0f && rpmdiff*mClutchRPMDiff<0.0f &&
               std::fabs(rpmdiff)>2000.0f && std::fabs(mClutchRPMDiff)>2000.0f)
                stiffness*=0.5f;
            mClutchRPMDiff=static_cast<float>(rpmdiff);
            const float clutchingtorque=diff*stiffness*clutch_ratio;
            drive_torque=static_cast<float>(clutchingtorque);
            road_torque=static_cast<float>(-(clutchingtorque*wheel_ratio));
            break;
        }
        case Clutch::ENGAGED:
            mClutchRPMDiff=0.0f;
            drive_torque=total_engine_torque;
            road_torque=static_cast<float>(-((total_engine_torque)*wheel_ratio));
            break;
        case Clutch::DISENGAGED:
            mClutchRPMDiff=0.0f;
            break;
        }

        if(mClutch.GetState()==Clutch::ENGAGED)
        {
            const float ae=1.0f/engine_inertia;
            const float diff=static_cast<float>(
                ((road_torque)+total_engine_torque)*ae-trans_acceleration);
            float response=static_cast<float>(ae);
            const float torquesplit=static_cast<float>(1.0f-mTranyInfo.TORQUE_SPLIT());
            if(FrontWheelDrive())
            {
                const float a=PcScalarAbsoluteOrdered(total_gear_ratio);
                response=static_cast<float>(((1.0f-torquesplit)*a)*a*0.05f+response);
            }
            float wheel_response=response;
            if(RearWheelDrive())
            {
                const float a=PcScalarAbsoluteOrdered(total_gear_ratio);
                wheel_response=(a*a)*torquesplit*0.05f+response;
            }
            const float delta_torque=static_cast<float>((diff)/wheel_response);
            drive_torque=static_cast<float>(
                (PcScalarMinimum(delta_torque,0.0f))+drive_torque);
            road_torque=static_cast<float>(
                (road_torque)-(delta_torque)*wheel_ratio);
        }

        if(mClutch.GetState()==Clutch::ENGAGED && num_wheels_onground>0)
        {
            const float slip=GetDriveWheelSlippage();
            const float delta=static_cast<float>((mTransmissionVelocity)-mAngularVelocity);
            if(mThrottle>0.2f && (gear_direction)*slip>0.1f &&
               mGear<=G_FIRST && delta<0.0f)
            {
                mTransmissionVelocity=mAngularVelocity;
                SetDifferentialAngularVelocity(static_cast<float>(
                    (mAngularVelocity)/total_gear_ratio));
            }
            else
            {
                const float limit=std::fabs(total_engine_torque);
                road_torque=static_cast<float>((
                    PcClampScalar(static_cast<float>((delta)*ClutchStiffness),-limit,limit))+
                    road_torque);
            }
        }
        if(mGear==G_FIRST || mGear==G_REVERSE)
        {
            const float clutch_torque=static_cast<float>((road_torque)+total_engine_torque);
            if(road_torque<total_engine_torque && clutch_torque<0.0f)
            {
                const float argument=static_cast<float>((clutch_torque)*1000.0f);
                road_torque=static_cast<float>((ClutchPlayTable.GetValue(argument))*
                    mTranyInfo.CLUTCH_SLIP()*clutch_torque+road_torque);
            }
        }
    }

    if(mSabotage>0.0f)
    {
        const float count_down=(mSabotage)-Sim::GetTime();
        if(count_down<=0.0f)
        {
            mSabotage=0.0f;
            Blow();
        }
        else
            mAngularVelocity=static_cast<float>(
                (std::sin(count_down*75.39822387695312f)*0.5f+1.0f)*mAngularVelocity);
    }
    if(mGear!=G_NEUTRAL && mThrottle>0.0f && mGear<=G_FIRST &&
       mClutch.GetState()==Clutch::ENGAGED &&
       (road_torque)*total_engine_torque<0.0f)
    {
        const float converter_ratio=1.0f-
            (PcClampedRangeFraction(rpm,mEngineInfo.IDLE(),mPeakTorqueRPM))*mThrottle;
        const float clutch_response=1.0f-
            ((mTranyInfo.CLUTCH_SLIP())*mThrottle)*converter_ratio;
        road_torque=static_cast<float>((clutch_response*clutch_response)*road_torque);
    }
    const float acceleration=((road_torque)+total_engine_torque)/engine_inertia;
    mAngularAcceleration=static_cast<float>(acceleration);
    mAngularVelocity=PcClampScalarUpperFirst(static_cast<float>(acceleration*dT+mAngularVelocity),min_w,max_w);
    if(total_gear_ratio!=0.0f)
        LimitFreeWheels(static_cast<float>((max_w)/total_gear_ratio));
    if(mTransmissionVelocity>max_w && total_gear_ratio!=0.0f)
    {
        if((drive_torque)*total_gear_ratio>0.0f) drive_torque=0.0f;
        mTransmissionVelocity=max_w;
        SetDifferentialAngularVelocity(static_cast<float>((max_w)/total_gear_ratio));
    }
    if(drive_torque>0.0f && mCheater)
        drive_torque=static_cast<float>(((mCheater->GetCatchupCheat())*0.5f+1.0f)*drive_torque);
    mDriveTorque=static_cast<float>((GetGearEfficiency(static_cast<unsigned int>(mGear)))*
        drive_torque*total_gear_ratio);
    const bool is_shifting=IsShiftingGear() || mClutch.GetState()==Clutch::DISENGAGED;
    const float new_rpm=static_cast<float>((mAngularVelocity)*9.549296379089355f);
    mRPM=Engine_SmoothRPM(is_shifting,GetGear(),dT,mRPM,new_rpm,engine_inertia);
    if(mClutch.GetState()==Clutch::ENGAGED && !GetVehicle()->IsStaging())
        mShiftPotential=UpdateShiftPotential(static_cast<GearID>(mGear),
            static_cast<float>((mTransmissionVelocity)*9.549296379089355f));
    else mShiftPotential=SHIFT_POTENTIAL_NONE;
}

// Native006B3DF0..006B3E75 has only the two real interface destructors and
// EngineRacer base destruction; no additional authored cleanup.
EngineDragster::~EngineDragster() {}

Behavior* EngineRacer::Construct(const BehaviorParams& params)
{
    return new EngineRacer(params);
}

Behavior* EngineDragster::Construct(const BehaviorParams& parms)
{
    return new EngineDragster(parms);
}

// Original globals014EE6BC/01500D10; native CRT008886F0/00888730.
Behavior::Prototype __EngineRacer(UCrc32("EngineRacer"),&EngineRacer::Construct);
Behavior::Prototype __EngineDragster(UCrc32("EngineDragster"),&EngineDragster::Construct);

#if (defined(_MSC_VER) && defined(_M_IX86)) || defined(__i386__)
static_assert(sizeof(VehicleBehavior) == 0x4C, "PC VehicleBehavior storage extent");
static_assert(sizeof(EngineRacer)==0x1AC,"PC EngineRacer allocation geometry");
static_assert(sizeof(EngineDragster)==0x1D4,"PC EngineDragster allocation geometry");
static_assert(sizeof(EngineRacer)-sizeof(VehicleBehavior)==0x160,"Recovered EngineRacer payload extent");
static_assert(sizeof(EngineDragster)-sizeof(VehicleBehavior)==0x188,"Recovered EngineDragster payload extent");
#endif
