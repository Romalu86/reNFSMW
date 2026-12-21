#include "../../generated/attribsys/classes/pvehicle.h"
#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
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
#include "../../interfaces/simables/ISuspension.h"
class ICheater;
#include "../../Main/AEClient.h"
// Original named fields and complete native factory/lifetime chain.
// The documented GNU VehicleBehavior base geometry differs from native MSVC.
class EngineTraffic : protected VehicleBehavior, protected ITransmission, protected IEngine, public IAttributeable {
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
    ShiftStatus GetShiftStatus() const ;
    void Reset() ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnAttributeChange(const Attrib::Collection*,unsigned int) ;
    virtual Physics::Info::eInductionType InductionType() const;
    virtual float GetInductionPSI() const;
    virtual float InductionSpool() const;
    virtual float GetMaxInductionPSI() const;
    ShiftPotential GetShiftPotential() const ;
    virtual ShiftPotential GetShiftPotential(GearID,float) const;
protected:
    EngineTraffic(const BehaviorParams&); ~EngineTraffic() ;
    void DoShifting(float); float GetTorquePoint(float) const; float GetBrakingTorque(float,float) const;
    unsigned int GetNumGearRatios() const;
    float GetGearRatio(unsigned int) const;
    float GetGearEfficiency(unsigned int) const;
    float GetFinalGear() const;
    float GetShiftDelay(unsigned int) const;
    bool RearWheelDrive() const;
    bool FrontWheelDrive() const;
    void AutoShift();
    void CalcShiftPoints();
    float GetDifferentialAngularVelocity() const;
    float GetShiftUpRPM(int) const; float GetShiftDownRPM(int) const;
private:
    float mDriveTorque; int mGear; float mGearShiftTimer; float mThrottle;
    float mShiftUpRPM[10]; float mShiftDownRPM[10];
    float mAngularVelocity; float mClutchVelocity; bool mEngineBraking;
    IInput* mIInput; ISuspension* mSuspension;
    BehaviorSpecsPtr<Attrib::Gen::engine> mEngineInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mTranyInfo;
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    float mRPM; float mPeakTorque; float mPeakTorqueRPM; float mMaxHP;
};


float EngineTraffic::GetMaxHorsePower() const
{
    return mMaxHP;
}


float EngineTraffic::GetRPM() const
{
    return mRPM;
}


float EngineTraffic::GetMaxRPM() const
{
    return mEngineInfo.MAX_RPM();
}


float EngineTraffic::GetPeakTorqueRPM() const
{
    return mPeakTorqueRPM;
}


float EngineTraffic::GetRedline() const
{
    return mEngineInfo.RED_LINE();
}


float EngineTraffic::GetMinRPM() const
{
    return mEngineInfo.IDLE();
}


float EngineTraffic::GetDriveTorque() const
{
    return mDriveTorque;
}


GearID EngineTraffic::GetGear() const
{
    return static_cast<GearID>(mGear);
}


bool EngineTraffic::IsGearChanging() const
{
    if (mGearShiftTimer>0.0f) return true;
    return false;
}


bool EngineTraffic::IsReversing() const
{
    return mGear==G_REVERSE;
}


ShiftStatus EngineTraffic::GetShiftStatus() const
{
    return SHIFT_STATUS_NORMAL;
}


ShiftPotential EngineTraffic::GetShiftPotential() const
{
    return SHIFT_POTENTIAL_NONE;
}


float EngineTraffic::GetShiftPoint(GearID from_gear,GearID to_gear) const
{
    if(from_gear>=G_NEUTRAL && to_gear>G_NEUTRAL) {
        if(to_gear>from_gear) return mShiftUpRPM[static_cast<int>(from_gear)];
        if(to_gear<from_gear) return mShiftDownRPM[static_cast<int>(from_gear)];
    }
    return 0.0f;
}


GearID EngineTraffic::GetTopGear() const
{
    return static_cast<GearID>(GetNumGearRatios()-1);
}


unsigned int EngineTraffic::GetNumGearRatios() const
{
    return mTranyInfo.Num_GEAR_RATIO();
}


bool EngineTraffic::IsEngineBraking()
{
    return mEngineBraking;
}


bool EngineTraffic::IsShiftingGear()
{
    return mGearShiftTimer>0.0f;
}


void EngineTraffic::OnAttributeChange(const Attrib::Collection*,unsigned int)
{

}


float EngineTraffic::GetNOSCapacity() const
{
    return 0.0f;
}


float EngineTraffic::GetNOSBoost() const
{
    return 1.0f;
}


bool EngineTraffic::IsNOSEngaged() const
{
    return false;
}


bool EngineTraffic::HasNOS() const
{
    return false;
}


float EngineTraffic::GetNOSFlowRate() const
{
    return 0.0f;
}


void EngineTraffic::ChargeNOS(float charge )
{

}


float EngineTraffic::GetMinHorsePower() const
{
    const float rpm=mEngineInfo.IDLE();
    return Physics::Info::Torque(mEngineInfo,rpm)*rpm*0.00019040366169065237f;
}


float EngineTraffic::GetHorsePower() const
{
    static const float torqueScale=1.3558000326156616f;
    static const float poundFeetScale=0.7376000285148621f;
    const float rpm=mRPM;
    return Physics::Info::Torque(mEngineInfo,rpm)*static_cast<const volatile float&>(torqueScale)*mThrottle*mRPM*static_cast<const volatile float&>(poundFeetScale)*0.00019040366169065237f;
}


#pragma optimize("s", on)
#pragma inline_depth(1)
float EngineTraffic::GetMaxSpeedometer() const
{
    const GearID gear=GetTopGear();
    const float rpm=GetRedline();
    return Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,gear,0);
}
#pragma inline_depth()
#pragma optimize("", on)


float EngineTraffic::GetSpeedometer() const
{
    const float z=GetVehicle()->GetLocalVelocity().z;
    return z<0.0f?-z:z;
}


Physics::Info::eInductionType EngineTraffic::InductionType() const
{
    return Physics::Info::INDUCTION_NONE;
}


float EngineTraffic::GetInductionPSI() const
{
    return 0.0f;
}


float EngineTraffic::InductionSpool() const
{
    return 0.0f;
}


float EngineTraffic::GetMaxInductionPSI() const
{
    return 0.0f;
}


ShiftPotential EngineTraffic::GetShiftPotential(GearID,float) const
{
    return SHIFT_POTENTIAL_NONE;
}


void EngineTraffic::Reset()
{
    mDriveTorque=0.0f;
    mAngularVelocity=mEngineInfo.IDLE()*0.10471975803375244f;
    mRPM=mEngineInfo.IDLE();
    mClutchVelocity=0.0f;
    mGearShiftTimer=0.0f;
    mGear=G_FIRST;
    mThrottle=0.0f;
    CalcShiftPoints();
}


void EngineTraffic::CalcShiftPoints()
{
    {
        Attrib::Gen::induction induction(static_cast<const Attrib::Collection*>(0),0,0);
        Physics::Info::ShiftPoints(mTranyInfo,mEngineInfo,induction,mShiftUpRPM,mShiftDownRPM,10);
    }
    Attrib::Gen::pvehicle vehicle(GetOwner()->GetAttributes());
    mPeakTorque=Physics::Info::MaxInductedTorque(vehicle,mPeakTorqueRPM,0)*1.3558000326156616f;
    mMaxHP=Physics::Info::MaxInductedPower(vehicle,0);
}


bool EngineTraffic::Shift(GearID gear)
{
    if(static_cast<unsigned int>(gear)>=GetNumGearRatios() || gear==mGear || gear<G_REVERSE) return false;
    if(gear<mGear) {
        const float delay=GetShiftDelay(static_cast<unsigned int>(gear))*0.25f;
        mGear=gear;
        mGearShiftTimer=delay;
    } else {
        mGearShiftTimer=GetShiftDelay(static_cast<unsigned int>(gear));
        mGear=gear;
    }
    return true;
}


float EngineTraffic::GetGearRatio(unsigned int idx) const
{ return mTranyInfo.GEAR_RATIO(idx); }


float EngineTraffic::GetGearEfficiency(unsigned int idx) const
{ return mTranyInfo.GEAR_EFFICIENCY(idx); }


float EngineTraffic::GetShiftDelay(unsigned int gear) const
{
    const Attrib::Gen::transmission::_LayoutStruct* layout =
        static_cast<const Attrib::Gen::transmission::_LayoutStruct*>(mTranyInfo.mLayoutPtr);
    if (gear < layout->_Array_GEAR_RATIO.GetLength())
        return static_cast<const volatile float&>(layout->SHIFT_SPEED) * layout->GEAR_RATIO[gear];
    const float* fallback = static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    return layout->SHIFT_SPEED * *fallback;
}


bool EngineTraffic::RearWheelDrive() const
{ return mTranyInfo.TORQUE_SPLIT()<1.0f; }


bool EngineTraffic::FrontWheelDrive() const
{ return mTranyInfo.TORQUE_SPLIT()>0.0f; }


float EngineTraffic::GetFinalGear() const { return mTranyInfo.FINAL_GEAR(); }


float EngineTraffic::GetTorquePoint(float rpm) const
{
    return static_cast<float>(static_cast<float>(Physics::Info::Torque(mEngineInfo,rpm))*1.35580003261566162109375f);
}


void EngineTraffic::AutoShift()
{
    int initialGear=mGear;
    if(initialGear==G_REVERSE || mGearShiftTimer>0.0f)return;
    const float rpm=static_cast<float>((mAngularVelocity)*9.54929637908935546875f);
    if(initialGear==G_NEUTRAL){mGear=G_FIRST;return;}
    if(!(mGearShiftTimer<=0.0f))return;
    const float shift_up_rpm=mShiftUpRPM[initialGear];
    float shift_down_rpm=mShiftDownRPM[initialGear];
    float lower_gear_shift_up_rpm=0.0f;
    const float lower_gear_ratio=GetGearRatio(static_cast<unsigned int>(initialGear-1));
    if(mGear!=G_FIRST && lower_gear_ratio>0.0f)
    {
        lower_gear_shift_up_rpm=mShiftUpRPM[mGear-1];
        const float currentRatio=GetGearRatio(static_cast<unsigned int>(mGear));
        lower_gear_shift_up_rpm=static_cast<float>(((lower_gear_shift_up_rpm)/lower_gear_ratio)*currentRatio-200.0f);
    }
    int currentGear=mGear;
    if(currentGear<=G_FIRST)
        shift_down_rpm=mThrottle<0.2f?static_cast<float>((mEngineInfo.IDLE())+100.0f):0.0f;
    if(rpm>=shift_up_rpm)
    {
        currentGear=static_cast<const volatile int&>(mGear);
        if(currentGear<GetTopGear())
        {
            Shift(static_cast<GearID>(currentGear+1));
            return;
        }
    }
    if(rpm<=shift_down_rpm && currentGear>G_NEUTRAL && rpm<=lower_gear_shift_up_rpm)
        Shift(static_cast<GearID>(currentGear-1));
}


float EngineTraffic::GetDifferentialAngularVelocity() const
{
    float into_gearbox=0.0f;
    const bool in_reverse=GetGear()==G_REVERSE;
    if(FrontWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(1);
        const float w_vel=((suspension->GetWheelAngularVelocity(0))+firstVelocity)*0.5f;
        into_gearbox=static_cast<float>(in_reverse?(w_vel<0.0L?w_vel:0.0L):(w_vel>0.0L?w_vel:0.0L));
    }
    if(RearWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(3);
        const float w_vel=((suspension->GetWheelAngularVelocity(2))+firstVelocity)*0.5f;
        if(in_reverse){if(w_vel<into_gearbox)return static_cast<float>(w_vel);}
        else if(w_vel>into_gearbox)return static_cast<float>(w_vel);
    }
    return into_gearbox;
}


void EngineTraffic::DoShifting(float dT)
{
    if(mGear>=G_NEUTRAL)AutoShift();
    if(mGearShiftTimer>0.0f)
    {
        const float unroundedTimer=static_cast<float>(mGearShiftTimer)-dT;
        mGearShiftTimer=static_cast<float>(unroundedTimer);
        if(unroundedTimer<=0.0f)mGearShiftTimer=0.0f;
    }
}


void EngineTraffic::MatchSpeed(float speed)
{
    const float wheelrear=static_cast<float>((Physics::Info::WheelDiameter(mTireInfo,false))*0.5f);
    const float wheelfront=(Physics::Info::WheelDiameter(mTireInfo,true))*0.5f;
    const float unroundedRadius=(wheelfront+wheelrear)*0.5f;
    const float avg_wheel_radius=static_cast<float>(unroundedRadius);
    if(unroundedRadius<=0.0f)return;
    const float differential_w=static_cast<float>((speed)/avg_wheel_radius);
    const float rear_end=mTranyInfo.FINAL_GEAR();
    const float max_w=static_cast<float>((mEngineInfo.RED_LINE())*0.10471975803375244140625f);
    const float min_w=static_cast<float>((mEngineInfo.IDLE())*0.10471975803375244140625f);
    if(speed==0.0f)
    {
        mGearShiftTimer=0.0f;mGear=G_FIRST;
        const float idleVelocity=(mEngineInfo.IDLE())*0.10471975803375244140625f;
        mAngularVelocity=static_cast<float>(idleVelocity);
        mClutchVelocity=static_cast<float>(idleVelocity);
        return;
    }
    if(speed<0.0f){mGear=G_REVERSE;mGearShiftTimer=0.0f;}
    else
    {
        mGear=G_FIRST;
        for(unsigned int gear=G_FIRST;gear<mTranyInfo.Num_GEAR_RATIO();++gear)
        {
            const float& gearRatio=mTranyInfo.GEAR_RATIO(gear);
            const float gear_ratio=(rear_end)*gearRatio;
            if(gear_ratio>0.0f && ((max_w)/gear_ratio)*avg_wheel_radius<speed)
                mGear=static_cast<int>(gear);
        }
    }
    const float& gearRatio=mTranyInfo.GEAR_RATIO(static_cast<unsigned int>(mGear));
    const float total_gear_ratio=(rear_end)*gearRatio;
    const float power_range=((max_w)-min_w)/max_w;
    const float currentVelocity=(total_gear_ratio*differential_w)*power_range+min_w;
    mAngularVelocity=static_cast<float>(currentVelocity);
    mClutchVelocity=mAngularVelocity;
    mRPM=static_cast<float>(mAngularVelocity*9.54929637908935546875f);
}


EngineTraffic::~EngineTraffic() {}

// R26: complete PC braking curve, including its native ordered/NaN branches.
float EngineTraffic::GetBrakingTorque(float engine_torque,float rpm) const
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

#include "../../interfaces/simables/IRigidBody.h"
#include "../../../bware/inc/bMath.hpp"

#pragma optimize("s", on)
#pragma inline_depth(0)
void EngineTraffic::OnTaskSimulate(float dT)
{
    IInput* iinput=mIInput;
    if(!iinput || !mSuspension || mSuspension->GetNumWheels()!=4)return;
    mThrottle=mIInput->GetControls().fGas;
    (void)iinput->GetControls();
    DoShifting(dT);
    const float max_w=static_cast<float>(static_cast<float>(mEngineInfo.RED_LINE())*0.10471975803375244140625f);
    const float min_w=static_cast<float>(static_cast<float>(mEngineInfo.IDLE())*0.10471975803375244140625f);
    const float target_w=static_cast<float>(static_cast<float>(max_w)*mThrottle);
    const float engine_inertia=Physics::Info::EngineInertia(mEngineInfo,true);
    const float differential_w=GetDifferentialAngularVelocity();
    float clutch_ratio=1.0f;
    if(mGearShiftTimer>0.0f)clutch_ratio=0.0f;
    float torque_total=0.0f;
    const float gear_direction=mGear==G_REVERSE?-1.0f:1.0f;
    const float converter_ratio=mTranyInfo.FINAL_GEAR();
    float total_gear_ratio=static_cast<float>((static_cast<float>(GetGearRatio(static_cast<unsigned int>(mGear)))*converter_ratio)*gear_direction);
    const float torque_converter=mTranyInfo.TORQUE_CONVERTER();
    if(torque_converter>0.0f)
    {
        const float _rpm_=static_cast<float>(static_cast<float>(mAngularVelocity)*9.54929637908935546875f);
        const float converter=PcClampedRangeFraction(_rpm_,mEngineInfo.IDLE(),mPeakTorqueRPM);
        total_gear_ratio=static_cast<float>(((((1.0f-converter)*torque_converter)*clutch_ratio)*mThrottle+1.0f)*total_gear_ratio);
    }
    UMath::Vector3 vUp=UMath::Vector3::kZero;
    GetOwner()->GetRigidBody()->GetUpVector(vUp);
    const bool collision_disengage=vUp.y<0.300000011920928955078125f;
    mEngineBraking=false;
    if(mGear!=G_NEUTRAL && !collision_disengage && total_gear_ratio!=0.0f)
    {
        const float _rpm_=static_cast<float>(static_cast<float>(mAngularVelocity)*9.54929637908935546875f);
        const float drive_torque=GetTorquePoint(_rpm_);
        float breaking_torque=GetBrakingTorque(drive_torque,_rpm_);
        const float differential=static_cast<float>(total_gear_ratio)*differential_w;
        float dW=static_cast<float>(differential);
        if(differential<0.0f)breaking_torque*=-1.0f;
        if(differential_w==0.0f)breaking_torque=0.0f;
        const float power_range=1.0f-mThrottle;
        torque_total=static_cast<float>(power_range*breaking_torque+static_cast<float>(drive_torque)*mThrottle);
        const float inverseMax=1.0f/max_w;
        dW=static_cast<float>(((static_cast<float>(max_w)-min_w)*inverseMax)*dW+min_w);
        mClutchVelocity=dW;
        if(dW>max_w)torque_total=static_cast<float>((static_cast<float>(dW)*inverseMax-1.0f+power_range)*breaking_torque);
        if(dW>target_w)
        {
            const float d=static_cast<float>(static_cast<float>(dW)-mAngularVelocity);
            // PC pushes the literal zero before this scalar call. Preserve it.
            const float angularVelocityStep=(static_cast<float>(PcScalarAbsoluteOrdered(0.0f))/engine_inertia)*dT;
            const float limited=PcScalarMinimum(static_cast<float>(angularVelocityStep),d);
            mAngularVelocity=static_cast<float>(limited+mAngularVelocity);
            mEngineBraking=true;
        }
        else if(dW==target_w)torque_total=0.0f;
        else if(dW<target_w)
        {
            const float delta=(static_cast<float>(torque_total)/engine_inertia)*dT;
            const float delta_w=static_cast<float>(mAngularVelocity)-dW;
            if(delta_w>delta)mAngularVelocity=static_cast<float>(mAngularVelocity-delta*4.0f);
            else if(delta_w<-delta)mAngularVelocity=static_cast<float>(delta+mAngularVelocity);
            else mAngularVelocity=dW;
            mAngularVelocity=PcScalarMinimum(mAngularVelocity,target_w);
        }
    }
    else
    {
        const float _rpm_=static_cast<float>(static_cast<float>(mAngularVelocity)*9.54929637908935546875f);
        const float engine_torque=static_cast<float>(static_cast<float>(Physics::Info::Torque(mEngineInfo,_rpm_))*1.35580003261566162109375f);
        const float neutral_torque=GetBrakingTorque(engine_torque,_rpm_);
        const float dW=static_cast<float>(((1.0f-mThrottle)*neutral_torque+static_cast<float>(engine_torque)*mThrottle)/engine_inertia);
        float localVelocity=(static_cast<float>(dW)*dT)*4.0f+mAngularVelocity;
        mAngularVelocity=static_cast<float>(localVelocity);
        if(dW>0.0f)
        {
            if(!(localVelocity<target_w))localVelocity=target_w;
        }
        else if(!(localVelocity>target_w))localVelocity=target_w;
        mDriveTorque=0.0f;
        mClutchVelocity=min_w;
        clutch_ratio=0.0f;
        mAngularVelocity=static_cast<float>(localVelocity);
    }
    mAngularVelocity=PcClampScalarUpperFirst(mAngularVelocity,min_w,max_w);
    const float efficiency=GetGearEfficiency(static_cast<unsigned int>(mGear));
    mDriveTorque=static_cast<float>(((efficiency*total_gear_ratio)*torque_total)*clutch_ratio);
    mRPM=static_cast<float>(static_cast<float>(mAngularVelocity)*9.54929637908935546875f);
}
#pragma inline_depth()
#pragma optimize("", on)

// Native006B4340..006B4526. Reset performs the first CalcShiftPoints call;
// the constructor then invokes CalcShiftPoints a second time, as in the EXE.
EngineTraffic::EngineTraffic(const BehaviorParams& bp)
    : VehicleBehavior(bp,0),ITransmission(bp.fowner),IEngine(bp.fowner),
      IAttributeable(),mDriveTorque(0.0f),mGear(G_NEUTRAL),mGearShiftTimer(0.0f),
      mThrottle(0.0f),mAngularVelocity(0.0f),mClutchVelocity(0.0f),
      mEngineBraking(false),mIInput(0),mSuspension(0),
      mEngineInfo(GetOwner(),0),mTranyInfo(GetOwner(),0),mTireInfo(GetOwner(),0),
      mRPM(0.0f),mPeakTorque(0.0f),mPeakTorqueRPM(0.0f),mMaxHP(0.0f)
{
    EnableProfile("EngineTraffic");
    GetOwner()->PcQueryInterface<IInput>(&mIInput);
    GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
    Reset();
    CalcShiftPoints();
}

// Native006A2DA0..006A2DEB; independent checks preserve the observed order.
void EngineTraffic::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
}

// Native006B6EB0..006B6F12.
Behavior* EngineTraffic::Construct(const BehaviorParams& params)
{
    return new EngineTraffic(params);
}

// Native CRT008887F0 registers this factory and its original name.
Behavior::Prototype __EngineTraffic(UCrc32("EngineTraffic"),&EngineTraffic::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(EngineTraffic)==0x120,"PC EngineTraffic allocation geometry");
#endif
