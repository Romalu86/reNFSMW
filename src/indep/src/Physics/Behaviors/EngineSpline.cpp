#include "../VehicleBehaviors.h"
#include "../PhysicsObject.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../../bware/inc/bMath.hpp"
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
// Original named fields and complete native engine/factory/lifetime chain.
#include "../../interfaces/simables/INISCarControl.h"
class EngineSpline : protected VehicleBehavior, protected ITransmission, protected IEngine, public IAttributeable, public INISCarEngine {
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
    ShiftPotential GetShiftPotential() const ;
    void Reset() ;
    void OnTaskSimulate(float) ;
    void OnBehaviorChange(const UCrc32&) ;
    void OnAttributeChange(const Attrib::Collection*,unsigned int) ;
    virtual ShiftPotential GetShiftPotential(GearID,float) const;
    void RestoreState() ; void SetNitro(bool) ; void SetNeutralRev(bool,float,float) ;
protected:
    EngineSpline(const BehaviorParams&); ~EngineSpline() ;
    float GetAVRpmRatio(int); float GetGearMaxAV(int); float GetTorquePoint(float) const;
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
    float CalcSpeedometer(float,unsigned int) const;
    float GetShiftUpRPM(int); float GetShiftDownRPM(int);
private:
    int mGear; int mDesiredGear; float mGearShiftTimer; float mThrottle;
    float mShiftUpRPM[10]; float mShiftDownRPM[10];
    float mAngularVelocity; bool mEngineBraking; IInput* mIInput; ISuspension* mSuspension;
    BehaviorSpecsPtr<Attrib::Gen::engine> mEngineInfo;
    BehaviorSpecsPtr<Attrib::Gen::transmission> mTranyInfo;
    BehaviorSpecsPtr<Attrib::Gen::tires> mTireInfo;
    BehaviorSpecsPtr<Attrib::Gen::induction> mInductionInfo;
    BehaviorSpecsPtr<Attrib::Gen::nos> mNOSInfo;
    float mRPM; bool mNeutralRev; float mNeutralRevRPM; float mNeutralRevSpeed;
    bool mNitro; float mNOSCapacity; float mMaxTorque; float mMaxTorqueRPM; float mMaxHP;
};


float EngineSpline::GetMaxHorsePower() const
{
    return mMaxHP;
}


float EngineSpline::GetRPM() const
{
    return mRPM;
}


float EngineSpline::GetMaxRPM() const
{
    return mEngineInfo.MAX_RPM();
}


float EngineSpline::GetPeakTorqueRPM() const
{
    return mMaxTorqueRPM;
}


float EngineSpline::GetRedline() const
{
    return mEngineInfo.RED_LINE();
}


float EngineSpline::GetMinRPM() const
{
    return mEngineInfo.IDLE();
}


float EngineSpline::GetDriveTorque() const
{
    return 0.0f;
}


GearID EngineSpline::GetGear() const
{
    return static_cast<GearID>(mGear);
}


bool EngineSpline::IsGearChanging() const
{
    if (mGearShiftTimer>0.0f) return true;
    return false;
}


bool EngineSpline::IsReversing() const
{
    return mGear==G_REVERSE;
}


ShiftStatus EngineSpline::GetShiftStatus() const
{
    return SHIFT_STATUS_NORMAL;
}


ShiftPotential EngineSpline::GetShiftPotential() const
{
    return SHIFT_POTENTIAL_NONE;
}


float EngineSpline::GetShiftPoint(GearID from_gear,GearID to_gear) const
{
    if(from_gear>=G_NEUTRAL && to_gear>G_NEUTRAL) {
        if(to_gear>from_gear) return mShiftUpRPM[static_cast<int>(from_gear)];
        if(to_gear<from_gear) return mShiftDownRPM[static_cast<int>(from_gear)];
    }
    return 0.0f;
}


GearID EngineSpline::GetTopGear() const
{
    return static_cast<GearID>(GetNumGearRatios()-1);
}


unsigned int EngineSpline::GetNumGearRatios() const
{
    return mTranyInfo.Num_GEAR_RATIO();
}


bool EngineSpline::IsEngineBraking()
{
    return mEngineBraking;
}


bool EngineSpline::IsShiftingGear()
{
    return mGearShiftTimer>0.0f;
}


void EngineSpline::OnAttributeChange(const Attrib::Collection*,unsigned int)
{

}


float EngineSpline::GetNOSCapacity() const
{
    return mNOSCapacity;
}


float EngineSpline::GetNOSBoost() const
{
    return 1.0f;
}


bool EngineSpline::IsNOSEngaged() const
{
    return mNitro;
}


bool EngineSpline::HasNOS() const
{
    return mNOSInfo.NOS_CAPACITY()>0.0f;
}


float EngineSpline::GetNOSFlowRate() const
{
    return mNOSInfo.FLOW_RATE();
}


void EngineSpline::ChargeNOS(float charge)
{
    const float amount=charge+mNOSCapacity;
    if (amount<1.0f) {
        float clipped=amount;
        if (0.0f>amount) clipped=0.0f;
        mNOSCapacity=clipped;
    }
    else mNOSCapacity=1.0f;
}


float EngineSpline::GetMinHorsePower() const
{
    const float rpm=mEngineInfo.IDLE();
    return Physics::Info::Torque(mEngineInfo,rpm)*rpm*0.00019040366169065237f;
}


float EngineSpline::GetHorsePower() const
{
    static const float torqueScale=1.3558000326156616f;
    static const float poundFeetScale=0.7376000285148621f;
    const float rpm=mRPM;
    const float torque=Physics::Info::Torque(mEngineInfo,rpm);
    const float boost=Physics::Info::InductionBoost(mEngineInfo,mInductionInfo,rpm,1.0f,0,0);
    return (boost+1.0f)*torque*static_cast<const volatile float&>(torqueScale)*mThrottle*mRPM*static_cast<const volatile float&>(poundFeetScale)*0.00019040366169065237f;
}


float EngineSpline::GetSpeedometer() const
{
    const float rpm=mAngularVelocity*9.549296379089355f;
    const GearID gear=static_cast<GearID>(mGear);
    return Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,gear,0);
}


ShiftPotential EngineSpline::GetShiftPotential(GearID,float) const
{
    return SHIFT_POTENTIAL_NONE;
}


void EngineSpline::SetNitro(bool nitro)
{
    mNitro=nitro;
}


void EngineSpline::SetNeutralRev(bool enabled,float fraction,float speed)
{
    mNeutralRev=enabled;
    const float rpm=(mEngineInfo.RED_LINE()-mEngineInfo.IDLE())*fraction+mEngineInfo.IDLE();
    mNeutralRevSpeed=speed;
    mNeutralRevRPM=rpm;
}


void EngineSpline::RestoreState()
{
    mNeutralRev=false;
    mNeutralRevRPM=0.0f;
    mNeutralRevSpeed=0.0f;
    mNitro=false;
    const float idle=mEngineInfo.IDLE();
    mRPM=idle;
    mThrottle=0.0f;
    mAngularVelocity=idle*0.10471975803375244f;
}


void EngineSpline::Reset()
{
    mAngularVelocity=0.0f;
    mGearShiftTimer=0.0f;
    mDesiredGear=G_FIRST;
    mThrottle=0.0f;
    mGear=G_FIRST;
    CalcShiftPoints();
}


void EngineSpline::CalcShiftPoints()
{
    Physics::Info::ShiftPoints(mTranyInfo,mEngineInfo,mInductionInfo,mShiftUpRPM,mShiftDownRPM,10);
}


bool EngineSpline::Shift(GearID gear)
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


float EngineSpline::GetMaxSpeedometer() const
{
    const unsigned int count=GetNumGearRatios();
    if(count==0) return 0.0f;
    const float limit=mEngineInfo.SPEED_LIMITER(0)*0.4470300078392029f;
    const float rpm=mEngineInfo.RED_LINE();
    const Physics::Tunings* tunings=0;
    const float speed=Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,static_cast<GearID>(count-1),tunings);
    if(limit>0.0f && !(speed<limit)) return limit;
    return speed;
}


float EngineSpline::GetGearRatio(unsigned int idx) const
{ return mTranyInfo.GEAR_RATIO(idx); }


float EngineSpline::GetGearEfficiency(unsigned int idx) const
{ return mTranyInfo.GEAR_EFFICIENCY(idx); }


float EngineSpline::GetShiftDelay(unsigned int gear) const
{
    const Attrib::Gen::transmission::_LayoutStruct* layout =
        static_cast<const Attrib::Gen::transmission::_LayoutStruct*>(mTranyInfo.mLayoutPtr);
    if (gear < layout->_Array_GEAR_RATIO.GetLength())
        return static_cast<const volatile float&>(layout->SHIFT_SPEED) * layout->GEAR_RATIO[gear];
    const float* fallback = static_cast<const float*>(Attrib::DefaultDataArea(sizeof(float)));
    return layout->SHIFT_SPEED * *fallback;
}


bool EngineSpline::RearWheelDrive() const
{ return mTranyInfo.TORQUE_SPLIT()<1.0f; }


bool EngineSpline::FrontWheelDrive() const
{ return mTranyInfo.TORQUE_SPLIT()>0.0f; }


float EngineSpline::GetFinalGear() const { return mTranyInfo.FINAL_GEAR(); }


float EngineSpline::GetTorquePoint(float rpm) const
{
    const float ftlbs=Physics::Info::Torque(mEngineInfo,rpm);
    const float boost=static_cast<float>(Physics::Info::InductionBoost(mEngineInfo,mInductionInfo,rpm,1.0f,0,0))+1.0f;
    return static_cast<float>((boost*ftlbs)*1.35580003261566162109375f);
}


float EngineSpline::GetShiftUpRPM(int gear) { return mShiftUpRPM[gear]; }


float EngineSpline::GetShiftDownRPM(int gear) { return mShiftDownRPM[gear]; }


float EngineSpline::CalcSpeedometer(float rpm,unsigned int gear) const
{
    return Physics::Info::Speedometer(mTranyInfo,mEngineInfo,mTireInfo,rpm,static_cast<GearID>(gear),0);
}


void EngineSpline::AutoShift()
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
        currentGear=mGear;
        if(currentGear<GetTopGear())
        {
            int have_traction=1;
            for(int i=0;i<4;++i)
            {
                int wheelTraction=0;
                if(mSuspension->IsWheelOnGround(static_cast<unsigned int>(i)))
                    wheelTraction=mSuspension->GetWheelSlip(static_cast<unsigned int>(i))<4.0f?1:0;
                have_traction&=wheelTraction;
            }
            if(have_traction)Shift(static_cast<GearID>(mGear+1));
            return;
        }
    }
    if(rpm<=shift_down_rpm && currentGear>G_NEUTRAL && rpm<=lower_gear_shift_up_rpm)
        Shift(static_cast<GearID>(currentGear-1));
}


float EngineSpline::GetDifferentialAngularVelocity() const
{
    float into_gearbox=0.0f;
    if(RearWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(3);
        into_gearbox=static_cast<float>(((suspension->GetWheelAngularVelocity(2))+firstVelocity)*0.5f);
    }
    if(FrontWheelDrive())
    {
        ISuspension* suspension=mSuspension;
        const float firstVelocity=suspension->GetWheelAngularVelocity(1);
        const float ave_front=((suspension->GetWheelAngularVelocity(0))+firstVelocity)*0.5f;
        const float sum=ave_front+into_gearbox;
        if(RearWheelDrive())return static_cast<float>(sum*0.5f);
        return static_cast<float>(sum);
    }
    return into_gearbox;
}


void EngineSpline::MatchSpeed(float speed)
{
    float avg_wheel_radius=0.0f;
    if(!mSuspension)return;
    const unsigned int numwheels=mSuspension->GetNumWheels();
    for(unsigned int i=0;i<numwheels;++i)
        avg_wheel_radius=static_cast<float>(static_cast<float>(mSuspension->GetWheelRadius(i))+avg_wheel_radius);
    const float unroundedRadius=static_cast<float>(avg_wheel_radius)/numwheels;
    avg_wheel_radius=static_cast<float>(unroundedRadius);
    if(unroundedRadius<=0.0f)return;
    const float differential_w=static_cast<float>(static_cast<float>(speed)/avg_wheel_radius);
    const float max_w=static_cast<float>(static_cast<float>(mEngineInfo.RED_LINE())*0.10471975803375244140625f);
    const float min_w=static_cast<float>(static_cast<float>(mEngineInfo.IDLE())*0.10471975803375244140625f);
    if(speed==0.0f)
    {
        mGearShiftTimer=0.0f;mGear=G_FIRST;
        mAngularVelocity=static_cast<float>(static_cast<float>(mEngineInfo.IDLE())*0.10471975803375244140625f);
        return;
    }
    if(speed<0.0f){mGear=G_REVERSE;mGearShiftTimer=0.0f;}
    else
    {
        mGear=G_FIRST;
        for(unsigned int gear=G_FIRST;gear<mTranyInfo.Num_GEAR_RATIO();++gear)
        {
            const float& gearRatio=mTranyInfo.GEAR_RATIO(gear);
            const float gear_ratio=static_cast<float>(mTranyInfo.FINAL_GEAR())*gearRatio;
            if(gear_ratio>0.0f && (static_cast<float>(max_w)/gear_ratio)*avg_wheel_radius<speed)
                mGear=static_cast<int>(gear);
        }
    }
    const float& gearRatio=mTranyInfo.GEAR_RATIO(static_cast<unsigned int>(mGear));
    const float total_gear_ratio=static_cast<float>(mTranyInfo.FINAL_GEAR())*gearRatio;
    const float power_range=(static_cast<float>(max_w)-min_w)/max_w;
    mAngularVelocity=static_cast<float>((total_gear_ratio*differential_w)*power_range+min_w);
}


EngineSpline::~EngineSpline() {}

// Native006A1480..006A1518. The ratio stays in the x87 register stack.
float EngineSpline::GetGearMaxAV(int whichGear)
{
    const float efficiency=mTranyInfo.GEAR_EFFICIENCY(static_cast<unsigned int>(whichGear));
    const float& gearRatio=mTranyInfo.GEAR_RATIO(static_cast<unsigned int>(whichGear));
    const float ratio=static_cast<float>(mTranyInfo.FINAL_GEAR())*gearRatio*efficiency;
    if(ratio==0.0f)return 0.0f;
    return static_cast<float>((static_cast<float>(mEngineInfo.RED_LINE())/ratio)*0.10471975803375244f);
}

// Native006A1520..006A155D.
float EngineSpline::GetAVRpmRatio(int whichGear)
{
    const float gearMaxVel=GetGearMaxAV(whichGear);
    if(gearMaxVel==0.0f)return 0.0f;
    return static_cast<float>((1.0f/gearMaxVel)*mEngineInfo.RED_LINE());
}

// Native006A13E0..006A142D; the two checks are independent.
void EngineSpline::OnBehaviorChange(const UCrc32& mechanic)
{
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_INPUT.GetHash32())
        GetOwner()->PcQueryInterface<IInput>(&mIInput);
    if(mechanic.GetValue()==BEHAVIOR_MECHANIC_SUSPENSION.GetHash32())
        GetOwner()->PcQueryInterface<ISuspension>(&mSuspension);
}

float Engine_SmoothRPM(bool is_shifting,GearID gear,float dT,float old_rpm,float new_rpm,float engine_inertia);

// Native006A1AC0..006A1DA6; includes both neutral-rev and road-speed branches.
void EngineSpline::OnTaskSimulate(float dT)
{
    if(!mIInput||!mSuspension)return;
    if(mNeutralRev)
    {
        const float rpm_diff=(mEngineInfo.RED_LINE())-mEngineInfo.IDLE();
        if(mNeutralRevSpeed<=0.0000009999999974752427f)
            mRPM=mNeutralRevRPM;
        else if(mRPM<mNeutralRevRPM)
            mRPM=PcScalarMinimum(mNeutralRevRPM,static_cast<float>(rpm_diff*mNeutralRevSpeed*dT+mRPM));
        else
            mRPM=PcScalarMaximum(mNeutralRevRPM,static_cast<float>((mRPM)-rpm_diff*mNeutralRevSpeed*dT));
        mGear=G_NEUTRAL;
        mAngularVelocity=static_cast<float>((mRPM)*0.10471975803375244f);
        mThrottle=PcClampedRangeFraction(mRPM,mEngineInfo.IDLE(),mEngineInfo.RED_LINE());
    }
    else
    {
        const float differential_w=GetDifferentialAngularVelocity();
        if(differential_w<-3.1415927410125732f&&GetGear()!=G_REVERSE)
            Shift(G_REVERSE);
        else if(differential_w>3.1415927410125732f&&GetGear()<=G_NEUTRAL)
            Shift(G_FIRST);
        else
            AutoShift();
        if(mGearShiftTimer>0.0f)
        {
            const float remaining=(mGearShiftTimer)-dT;
            mGearShiftTimer=remaining<0.0f?0.0f:static_cast<float>(remaining);
        }
        else mGearShiftTimer=0.0f;
        const float max_w=static_cast<float>((mEngineInfo.RED_LINE())*0.10471975803375244f);
        const float min_w=static_cast<float>((mEngineInfo.IDLE())*0.10471975803375244f);
        const float engine_inertia=Physics::Info::EngineInertia(mEngineInfo,mGear!=G_NEUTRAL);
        const float finalGear=mTranyInfo.FINAL_GEAR();
        const float total_gear_ratio=(GetGearRatio(static_cast<unsigned int>(mGear)))*finalGear;
        const float powerRange=(max_w)-min_w;
        const float power_range=static_cast<float>(powerRange);
        const float absoluteVelocity=differential_w<0.0f?-(differential_w):differential_w;
        const float velocity=(absoluteVelocity*total_gear_ratio)*(powerRange/max_w)+min_w;
        const float av=static_cast<float>(velocity);
        mEngineBraking=velocity<mAngularVelocity;
        mAngularVelocity=PcClampScalarUpperFirst(av,min_w,max_w);
        const float newRPM=static_cast<float>((mAngularVelocity)*9.549296379089355f);
        mRPM=Engine_SmoothRPM(IsShiftingGear(),GetGear(),dT,mRPM,newRPM,engine_inertia);
        const float throttle=((mAngularVelocity)-min_w)/power_range;
        const float throttleSpill=static_cast<float>(throttle);
        mThrottle=throttle<1.0f?(0.0f>throttleSpill?0.0f:throttleSpill):1.0f;
    }
    mIInput->SetControlGas(mThrottle);
}

// Native006B3EF0..006B41C1. Both native ShiftPoints calls are preserved.
EngineSpline::EngineSpline(const BehaviorParams& bp)
    : VehicleBehavior(bp,0),ITransmission(bp.fowner),IEngine(bp.fowner),
      IAttributeable(),INISCarEngine(bp.fowner),mGear(G_NEUTRAL),mDesiredGear(G_NEUTRAL),
      mGearShiftTimer(0.0f),mThrottle(0.0f),mAngularVelocity(0.0f),mEngineBraking(false),
      mIInput(0),mSuspension(0),mEngineInfo(GetOwner(),0),mTranyInfo(GetOwner(),0),
      mTireInfo(GetOwner(),0),mInductionInfo(GetOwner(),0),mNOSInfo(GetOwner(),0),
      mRPM(0.0f),mNeutralRev(false),mNeutralRevRPM(0.0f),mNeutralRevSpeed(0.0f),
      mNitro(false),mNOSCapacity(0.0f)
{
    EnableProfile("EngineSpline");
    GetOwner()->PcQueryInterface(&mIInput);
    GetOwner()->PcQueryInterface(&mSuspension);
    Reset();
    Attrib::Gen::pvehicle pvehicle(GetOwner()->GetAttributes());
    mMaxTorque=static_cast<float>(static_cast<float>(Physics::Info::MaxInductedTorque(pvehicle,mMaxTorqueRPM,0))*1.3558000326156616f);
    mMaxHP=Physics::Info::MaxInductedPower(pvehicle,0);
    CalcShiftPoints();
}

// Native006B6DA0..006B6E02.
Behavior* EngineSpline::Construct(const BehaviorParams& params)
{
    return new EngineSpline(params);
}

// Original __EngineSpline prototype; native CRT00888770 storage009382C4.
Behavior::Prototype __EngineSpline(UCrc32("EngineSpline"),&EngineSpline::Construct);

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(EngineSpline)==0x160,"PC EngineSpline allocation geometry");
#endif
