#include "../generated/attribsys/classes/engine.h"
#include "../generated/attribsys/classes/transmission.h"
#include "../generated/attribsys/classes/tires.h"
#include "../generated/attribsys/classes/nos.h"
#include "../generated/attribsys/classes/brakes.h"
#include "../generated/attribsys/classes/pvehicle.h"
#include "../generated/attribsys/classes/chassis.h"
#include "../physics/PhysicsTunings.h"
#include "../physics/PhysicsInfo.hpp"
#include "../physics/PhysicsUpgrades.hpp"
#include "../generated/attribsys/classes/induction.h"

#include "../../libs/support/utility/UStandard.h"
#include "../../libs/support/utility/UCrc.h"
#include "../../bware/inc/bMath.hpp"
#include <cstddef>

struct bVector2;

// Original CPP-local values. The PC tagged list is12 bytes with52-byte nodes.
struct PerfStats {
    float Time0To100, TopSpeed, HandlingRating;
    PerfStats() : Time0To100(0.0f), TopSpeed(0.0f), HandlingRating(0.0f) {}
    bool Fetch(const Attrib::Gen::pvehicle&,bVector2*,int*);
};
struct PerfLevel {
    PerfStats Stats;
    Physics::Info::Performance Stock, Upgraded;
    unsigned int Key;
    bool Analyzed;
    PerfLevel(unsigned int key) : Key(key), Analyzed(false) {}
    bool Analyze(const Attrib::Gen::pvehicle&);
    void Rate();
    void Print(const char*);
    float Normalize(float,float) const;
};
struct _type_PerformanceMaps {};
struct PerformanceMaps : UTL::Std::list<PerfLevel,_type_PerformanceMaps> {
    
    
    void FindLimits(float,PerfStats&) const;
};
#pragma bss_seg(push, ".bss$W72")
static PerformanceMaps TheStockCars;
#pragma bss_seg(pop)
// Original file-static names01412DF8/01412E04/013E9590; PC0092C578,
// 0092619C and00926184 respectively.
#pragma bss_seg(push, ".bss$W74")
static PerfStats bottom_stats;
#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$W73")
static PerfStats top_stats;
#pragma bss_seg(pop)
static bool Physics_Info_initialized = false;
// Literal view of the initialized PC table at008F8928. This compiler-only
// data view avoids introducing a dynamic call to the unproved three-float
// Performance constructor; the public Performance type is unchanged.
struct PerformanceWeightData {
    float TopSpeed, Handling, Acceleration;
};
static_assert(sizeof(PerformanceWeightData)==12 &&
              offsetof(PerformanceWeightData,TopSpeed)==0 &&
              offsetof(PerformanceWeightData,Handling)==4 &&
              offsetof(PerformanceWeightData,Acceleration)==8,"Native performance weight fields");
static PerformanceWeightData PerformanceWeights[7] = {
    {0.25f,1.5f,0.25f}, {0.0f,0.5f,0.0f}, {0.25f,1.0f,0.2f},
    {1.0f,0.0f,0.75f}, {0.5f,0.0f,1.0f}, {0.25f,0.0f,1.25f},
    {0.25f,0.0f,1.5f}
};


Physics::Info::eInductionType Physics::Info::InductionType(const Attrib::Gen::induction& induction)
{
    if (!(induction.HIGH_BOOST()>0.0f) && !(induction.LOW_BOOST()>0.0f)) return INDUCTION_NONE;
    return induction.SPOOL()>0.0f ? INDUCTION_TURBO_CHARGER : INDUCTION_SUPER_CHARGER;
}


bool Physics::Info::HasRunflatTires(const Attrib::Gen::pvehicle& vehicle )
{
    return false;
}


float Physics::Info::AerodynamicDownforce(const Attrib::Gen::chassis& chassis,float speed)
{
    return (speed*chassis.AERO_COEFFICIENT())*2000.0f;
}


float Physics::Info::EngineInertia(const Attrib::Gen::engine& engine,bool loaded)
{
    const float scale=loaded?1.0f:0.35f;
    return (engine.FLYWHEEL_MASS()*0.025f+0.25f)*scale;
}


bool Physics::Info::HasNos(const Attrib::Gen::pvehicle& vehicle)
{
    Attrib::Gen::nos data(vehicle.nos(0),0,0);
    return data.TORQUE_BOOST()>0.0f && data.NOS_CAPACITY()>0.0f;
}


float Physics::Info::NosBoost(const Attrib::Gen::nos& nos,const Physics::Tunings* tunings)
{
    float boost=nos.TORQUE_BOOST();
    if(tunings) boost*=tunings->Value[Physics::Tunings::NOS]*0.25f+1.0f;
    return boost+1.0f;
}


float Physics::Info::NosCapacity(const Attrib::Gen::nos& nos,const Physics::Tunings* tunings)
{
    float capacity=nos.NOS_CAPACITY();
    if(tunings) capacity-=(capacity*tunings->Value[Physics::Tunings::NOS])*0.25f;
    return capacity;
}


float Physics::Info::InductionRPM(const Attrib::Gen::engine& engine,const Attrib::Gen::induction& induction,const Physics::Tunings* tunings)
{
    float spool=induction.SPOOL();
    if(tunings && spool>0.0f) {
        const float value=tunings->Value[Physics::Tunings::INDUCTION];
        const float range=(value<0.0f?spool:1.0f-spool)*0.25f;
        spool+=range*value;
    }
    return spool*(engine.RED_LINE()-engine.IDLE())+engine.IDLE();
}


float Physics::Info::WheelDiameter(const Attrib::Gen::tires& tires,bool front)
{
    const int axle=front?0:1;
    return ((tires.ASPECT_RATIO().At(axle)*0.01f)*tires.SECTION_WIDTH().At(axle))*0.002f+tires.RIM_SIZE().At(axle)*0.0254f;
}


float Physics::Info::WheelDiameter(const Attrib::Gen::pvehicle& vehicle,bool front)
{
    float rim,section,aspect;
    {
        Attrib::Gen::tires tires(vehicle.tires(0),0,0);
        const int axle=front?0:1;
        rim=tires.RIM_SIZE().At(axle);
        section=tires.SECTION_WIDTH().At(axle);
        aspect=tires.ASPECT_RATIO().At(axle);
    }
    return ((aspect*0.01f)*section)*0.002f+rim*0.0254f;
}


float Physics::Info::MaxInductedTorque(const Attrib::Gen::engine& engine,const Attrib::Gen::induction& induction,float& rpm,const Physics::Tunings* tunings)
{
    if(engine.Num_TORQUE()<=1) { rpm=engine.IDLE(); return 0.0f; }
    rpm=engine.IDLE();
    float sample=engine.IDLE();
    float maximum=0.0f;
    const float step=(engine.MAX_RPM()-engine.IDLE())/static_cast<float>(engine.Num_TORQUE()-1);
    for(unsigned int i=0;i<engine.Num_TORQUE();++i) {
        const float& torque=engine.TORQUE(i);
        const float boost=InductionBoost(engine,induction,sample,1.0f,tunings,0);
        const float value=(boost+1.0f)*torque;
        if(value>maximum) { maximum=value; rpm=sample; }
        sample+=step;
    }
    const float redline=engine.RED_LINE();
    const float idle=engine.IDLE();
    float bounded=rpm<redline?rpm:redline;
    if(idle>bounded) bounded=idle;
    rpm=bounded;
    return maximum;
}


float Physics::Info::MaxInductedTorque(const Attrib::Gen::pvehicle& vehicle,float& rpm,const Physics::Tunings* tunings)
{
    Attrib::Gen::engine engine(vehicle.engine(0),0,0);
    Attrib::Gen::induction induction(vehicle.induction(0),0,0);
    const float result=MaxInductedTorque(engine,induction,rpm,tunings);
    return result;
}

// Native0066BFA0..0066C176; original PhysicsInfo.cpp procedure013DE4CC.
float Physics::Info::MaxInductedPower(const Attrib::Gen::pvehicle& pvehicle,const Physics::Tunings* tunings)
{
    Attrib::Gen::engine engine(pvehicle.engine(0),0,0);
    Attrib::Gen::induction induction(pvehicle.induction(0),0,0);
    if(engine.Num_TORQUE()<=1)return 0.0f;
    float result=0.0f;
    float rpm=engine.IDLE();
    const float delta_rpm=static_cast<float>((static_cast<long double>(engine.MAX_RPM())-engine.IDLE())/
        static_cast<long double>(engine.Num_TORQUE()-1));
    for(unsigned int i=0;i<engine.Num_TORQUE();++i)
    {
        const float& pt_torque=engine.TORQUE(i);
        const long double power=(static_cast<long double>(InductionBoost(engine,induction,rpm,1.0f,tunings,0))+1.0f)*
            pt_torque*rpm*0.00019040366169065237f;
        if(power>result)result=static_cast<float>(power);
        rpm=static_cast<float>(static_cast<long double>(delta_rpm)+rpm);
    }
    return result;
}


float Physics::Info::MaxTorque(const Attrib::Gen::engine& engine,float& atrpm)
{
    float maximum=0.0f;
    int peak=0;
    const unsigned int count=engine.Num_TORQUE();
    if(count==0) { atrpm=0.0f; return 0.0f; }
    for(unsigned int i=0;i<engine.Num_TORQUE();++i) {
        const float torque=engine.TORQUE(i);
        if(torque>maximum) { maximum=torque; peak=static_cast<int>(i); }
    }
    atrpm=engine.IDLE();
    if(count>1) atrpm=static_cast<float>(peak)/static_cast<float>(count-1)*(engine.MAX_RPM()-engine.IDLE())+engine.IDLE();
    const float redline=engine.RED_LINE();
    const float idle=engine.IDLE();
    float bounded=atrpm<redline?atrpm:redline;
    if(idle>bounded) bounded=idle;
    atrpm=bounded;
    return maximum;
}


float Physics::Info::MaxTorque(const Attrib::Gen::pvehicle& vehicle,float& rpm)
{
    Attrib::Gen::engine engine(vehicle.engine(0),0,0);
    const float result=MaxTorque(engine,rpm);
    return result;
}


float Physics::Info::Redline(const Attrib::Gen::engine& engine)
{
    return engine.RED_LINE();
}


float Physics::Info::Redline(const Attrib::Gen::pvehicle& vehicle)
{
    return Attrib::Gen::engine(vehicle.engine(0),0,0).RED_LINE();
}


float Physics::Info::Idle(const Attrib::Gen::engine& engine)
{
    return engine.IDLE();
}


float Physics::Info::Idle(const Attrib::Gen::pvehicle& vehicle)
{
    return Attrib::Gen::engine(vehicle.engine(0),0,0).IDLE();
}


float Physics::Info::Speedometer(const Attrib::Gen::transmission& transmission,const Attrib::Gen::engine& engine,const Attrib::Gen::tires& tires,float rpm,GearID gear,const Physics::Tunings* tunings )
{
    float speed=0.0f;
    const float& gearRatio=transmission.GEAR_RATIO(static_cast<unsigned int>(gear));
    float ratio=transmission.FINAL_GEAR()*gearRatio;
    const float range=engine.RED_LINE()-engine.IDLE();
    if(ratio<0.0f) ratio=-ratio;
    if(ratio>0.0f && range>0.0f) {
        const float radiusScale=0.5f;
        const volatile float rearRadius=WheelDiameter(tires,false)*radiusScale;
        const volatile float frontRadius=WheelDiameter(tires,true)*radiusScale;
        const float radius=(rearRadius+frontRadius)*0.5f;
        speed=((((rpm-engine.IDLE())/ratio)/range*engine.RED_LINE())*radius)*0.10471975803375244f;
    }
    const float limit=engine.SPEED_LIMITER(0)*0.4470300078392029f;
    if(limit>0.0f) return speed<limit?speed:limit;
    return speed;
}


float Physics::Info::MaximumSpeed(const Attrib::Gen::pvehicle& vehicle,GearID gear,const Physics::Tunings* tunings)
{
    Attrib::Gen::transmission transmission(vehicle.transmission(0),0,0);
    Attrib::Gen::engine engine(vehicle.engine(0),0,0);
    Attrib::Gen::tires tires(vehicle.tires(0),0,0);
    const float result=Speedometer(transmission,engine,tires,engine.RED_LINE(),gear,tunings);
    return result;
}


unsigned int Physics::Info::NumFowardGears(const Attrib::Gen::transmission& transmission)
{
    const unsigned int count=transmission.Num_GEAR_RATIO();
    return count>2?count-2:0;
}


unsigned int Physics::Info::NumFowardGears(const Attrib::Gen::pvehicle& vehicle)
{
    return NumFowardGears(Attrib::Gen::transmission(vehicle.transmission(0),0,0));
}


bool Physics::Info::HasPerformanceRatings(const Attrib::Gen::pvehicle& vehicle)
{
    const float first=vehicle.HandlingRating(0);
    const float second=vehicle.HandlingRating(1);
    return first<second && second>0.0f;
}


Physics::Info::eInductionType Physics::Info::InductionType(const Attrib::Gen::pvehicle& vehicle)
{
    Attrib::Gen::induction induction(vehicle.induction(0),0,0);
    return InductionType(induction);
}

// PC 00679660; original static list and caller identity retained in R24 audit.
#pragma optimize("s", on)
bool Physics::Info::GetStockPerformance(const Attrib::Gen::pvehicle& pvehicle,Performance& perf)
{
    if(!HasPerformanceRatings(pvehicle)) return false;
    unsigned int key=pvehicle.GetCollection();
    if(pvehicle.IsDynamic()) key=pvehicle.GetParent();
    PerformanceMaps::const_iterator it=TheStockCars.begin();
    const PerformanceMaps::const_iterator end=TheStockCars.end();
    while(it!=end && it->Key!=key) ++it;
    if(it==end) return false;
    perf=it->Stock;
    return true;
}
#pragma optimize("", on)

// PC 006796C0.
#pragma optimize("s", on)
bool Physics::Info::GetMaximumPerformance(const Attrib::Gen::pvehicle& pvehicle,Performance& perf)
{
    if(!HasPerformanceRatings(pvehicle)) return false;
    unsigned int key=pvehicle.GetCollection();
    if(pvehicle.IsDynamic()) key=pvehicle.GetParent();
    PerformanceMaps::const_iterator it=TheStockCars.begin();
    const PerformanceMaps::const_iterator end=TheStockCars.end();
    while(it!=end && it->Key!=key) ++it;
    if(it==end) return false;
    perf=it->Upgraded;
    return true;
}
#pragma optimize("", on)

// PC006794B0. The complete native Fetch dependency is restored below.
bool PerfLevel::Analyze(const Attrib::Gen::pvehicle& pvehicle)
{
    Analyzed=false;
    if(!Stats.Fetch(pvehicle,0,0)) return false;
    Analyzed=true;
    return true;
}

// PC 006794E0. The comparison retains both unrounded native products.
#pragma optimize("y", off)
void PerformanceMaps::FindLimits(float direction,PerfStats& out) const
{
    out.Time0To100=0.0f;
    out.TopSpeed=0.0f;
    out.HandlingRating=0.0f;
    for(const_iterator iter=begin();iter!=end();++iter) {
        if(iter==begin()) out=iter->Stats;
        else {
            if((direction)*out.HandlingRating < (direction)*iter->Stats.HandlingRating)
                out.HandlingRating=iter->Stats.HandlingRating;
            if((direction)*out.Time0To100 < (direction)*iter->Stats.Time0To100)
                out.Time0To100=iter->Stats.Time0To100;
            if((direction)*out.TopSpeed < (direction)*iter->Stats.TopSpeed)
                out.TopSpeed=iter->Stats.TopSpeed;
        }
    }
}
#pragma optimize("", on)

// PC 00679580. Original constructor, Analyze and Rate boundaries are preserved.
bool Physics::Info::ComputePerformance(const Attrib::Gen::pvehicle& pvehicle,Performance& perf)
{
    if(!HasPerformanceRatings(pvehicle)) return false;
    for(PerformanceMaps::iterator iter=TheStockCars.begin();iter!=TheStockCars.end();++iter) {
        if(iter->Key==pvehicle.GetCollection()) { perf=iter->Stock; return true; }
    }
    PerfLevel perf_level(pvehicle.GetCollection());
    if(!perf_level.Analyze(pvehicle)) return false;
    perf_level.Rate();
    perf=perf_level.Stock;
    return true;
}

// PC 0067C570. Original weights and all memory-rounded/extended stages are retained.
bool Physics::Info::EstimatePerformance(const Attrib::Gen::pvehicle& pvehicle,Performance& perf)
{
    Performance stock,upgraded;
    if(!GetStockPerformance(pvehicle,stock) || !GetMaximumPerformance(pvehicle,upgraded)) return false;
    perf.Acceleration=0.0f;
    perf.Handling=0.0f;
    perf.TopSpeed=0.0f;
    Performance weights,junk,junk_weights;
    for(int i=0;i<7;++i) {
        const float value=Physics::Upgrades::GetPercent(pvehicle,static_cast<Physics::Upgrades::Type>(i));
        junk_weights.Handling=static_cast<float>((junk_weights.Handling)+PerformanceWeights[i].Handling);
        junk_weights.Acceleration=static_cast<float>((junk_weights.Acceleration)+PerformanceWeights[i].Acceleration);
        junk_weights.TopSpeed=static_cast<float>((junk_weights.TopSpeed)+PerformanceWeights[i].TopSpeed);
        if(pvehicle.junkman_current() & (1u<<i)) {
            junk.Handling=static_cast<float>((junk.Handling)+PerformanceWeights[i].Handling);
            junk.Acceleration=static_cast<float>((junk.Acceleration)+PerformanceWeights[i].Acceleration);
            junk.TopSpeed=static_cast<float>((junk.TopSpeed)+PerformanceWeights[i].TopSpeed);
        }
        weights.Handling=static_cast<float>((weights.Handling)+PerformanceWeights[i].Handling);
        perf.Handling=static_cast<float>((value)*PerformanceWeights[i].Handling+perf.Handling);
        weights.Acceleration=static_cast<float>((weights.Acceleration)+PerformanceWeights[i].Acceleration);
        perf.Acceleration=static_cast<float>((value)*PerformanceWeights[i].Acceleration+perf.Acceleration);
        weights.TopSpeed=static_cast<float>((weights.TopSpeed)+PerformanceWeights[i].TopSpeed);
        perf.TopSpeed=static_cast<float>((value)*PerformanceWeights[i].TopSpeed+perf.TopSpeed);
    }
    if(weights.Handling>0.000001f) perf.Handling=static_cast<float>((perf.Handling)/weights.Handling);
    if(weights.Acceleration>0.000001f) perf.Acceleration=static_cast<float>((perf.Acceleration)/weights.Acceleration);
    if(weights.TopSpeed>0.000001f) perf.TopSpeed=static_cast<float>((perf.TopSpeed)/weights.TopSpeed);
    if(junk_weights.Handling>0.000001f) {
        const float junkRatio=(junk.Handling)/junk_weights.Handling;
        const float upgradedWide=(1.0f-upgraded.Handling)*junkRatio+upgraded.Handling;
        upgraded.Handling=static_cast<float>(upgradedWide);
        stock.Handling=static_cast<float>(((upgradedWide-stock.Handling)*junkRatio)*0.33f+stock.Handling);
        const float scaledPerformance=(junkRatio*0.33f+1.0f)*perf.Handling;
        perf.Handling=static_cast<float>(scaledPerformance);
        if(!(scaledPerformance<1.0f)) perf.Handling=1.0f;
    }
    if(junk_weights.Acceleration>0.000001f) {
        const float junkRatio=(junk.Acceleration)/junk_weights.Acceleration;
        const float upgradedWide=(1.0f-upgraded.Acceleration)*junkRatio+upgraded.Acceleration;
        upgraded.Acceleration=static_cast<float>(upgradedWide);
        stock.Acceleration=static_cast<float>(((upgradedWide-stock.Acceleration)*junkRatio)*0.33f+stock.Acceleration);
        const float scaledPerformance=(junkRatio*0.33f+1.0f)*perf.Acceleration;
        perf.Acceleration=static_cast<float>(scaledPerformance);
        if(!(scaledPerformance<1.0f)) perf.Acceleration=1.0f;
    }
    if(junk_weights.TopSpeed>0.000001f) {
        const float junkRatio=(junk.TopSpeed)/junk_weights.TopSpeed;
        const float upgradedWide=(1.0f-upgraded.TopSpeed)*junkRatio+upgraded.TopSpeed;
        upgraded.TopSpeed=static_cast<float>(upgradedWide);
        stock.TopSpeed=static_cast<float>(((upgradedWide-stock.TopSpeed)*junkRatio)*0.33f+stock.TopSpeed);
        const float scaledPerformance=(junkRatio*0.33f+1.0f)*perf.TopSpeed;
        perf.TopSpeed=static_cast<float>(scaledPerformance);
        if(!(scaledPerformance<1.0f)) perf.TopSpeed=1.0f;
    }
    perf.Handling=static_cast<float>(((upgraded.Handling)-stock.Handling)*perf.Handling+stock.Handling);
    perf.Acceleration=static_cast<float>(((upgraded.Acceleration)-stock.Acceleration)*perf.Acceleration+stock.Acceleration);
    perf.TopSpeed=static_cast<float>(((upgraded.TopSpeed)-stock.TopSpeed)*perf.TopSpeed+stock.TopSpeed);
    return true;
}

#include "../interfaces/simables/IVehicle.h"

void Physics::Info::Performance::Maximize(const Performance& other)
{
    TopSpeed=bMath::Maximum(TopSpeed, other.TopSpeed);
    Handling=bMath::Maximum(Handling, other.Handling);
    Acceleration=bMath::Maximum(Acceleration, other.Acceleration);
}

void Physics::Info::Performance::Grow(float amount)
{
    long double topSpeed = static_cast<long double>(amount) + TopSpeed;
    float topSpeedValue = static_cast<float>(topSpeed);
    TopSpeed = !(topSpeed < 1.0f) ? 1.0f : (0.0f > topSpeedValue ? 0.0f : topSpeedValue);
    long double handling = static_cast<long double>(amount) + Handling;
    float handlingValue = static_cast<float>(handling);
    Handling = !(handling < 1.0f) ? 1.0f : (0.0f > handlingValue ? 0.0f : handlingValue);
    long double acceleration = static_cast<long double>(amount) + Acceleration;
    float accelerationValue = static_cast<float>(acceleration);
    Acceleration = !(acceleration < 1.0f) ? 1.0f :
        (0.0f > accelerationValue ? 0.0f : accelerationValue);
}

void Physics::Info::FindPerformanceCandidates(
    const Performance& minimum, const Performance& maximum,
    UTL::Std::list<unsigned int, _type_list>& candidates)
{
    candidates.clear();
    for (PerformanceMaps::const_iterator current = TheStockCars.begin();
         current != TheStockCars.end(); ++current)
    {
        const PerfLevel& level = *current;
        if (level.Stock.TopSpeed > maximum.TopSpeed ||
            level.Stock.Acceleration > maximum.Acceleration ||
            level.Stock.Handling > maximum.Handling ||
            level.Upgraded.TopSpeed < minimum.TopSpeed ||
            level.Upgraded.Acceleration < minimum.Acceleration ||
            level.Upgraded.Handling < minimum.Handling)
            continue;
        candidates.push_back(level.Key);
    }
}

// Partial actual native receiver at414180: a Performance value followed
// by byte+12. No full-size, original type spelling or allocating layout claim.
class PcVehiclePerformanceAccumulator
{
public:
    void Accumulate(IVehicle* vehicle);
private:
    Physics::Info::Performance mPcMaximum;
    bool mPcHasValue;
};

void PcVehiclePerformanceAccumulator::Accumulate(IVehicle* vehicle)
{
    Physics::Info::Performance current;
    if(vehicle->GetPerformance(current)) {
        mPcMaximum.Maximize(current);
        mPcHasValue=true;
    }
}

#include "../../bware/inc/bMath.hpp"

float Physics::Info::InductionBoost(const Attrib::Gen::engine& engine,const Attrib::Gen::induction& induction,float rpm,float spool,const Physics::Tunings* tunings,float* psi)
{
    if(psi)*psi=0.0f;
    if(!(spool<1.0f))spool=1.0f;
    else if(0.0f>spool)spool=0.0f;
    const float rpm_min=engine.IDLE();
    const float rpm_max=engine.RED_LINE();
    float induction_boost=0.0f;
    const float spool_rpm=InductionRPM(engine,induction,tunings);
    float high_boost=induction.HIGH_BOOST();
    float low_boost=induction.LOW_BOOST();
    const float drag=induction.VACUUM();
    if(high_boost>0.0f || low_boost>0.0f)
    {
        if(tunings)
        {
            const float tuning=tunings->Value[Physics::Tunings::INDUCTION];
            low_boost=static_cast<float>(low_boost-(static_cast<float>(low_boost)*tuning)*0.25f);
            high_boost=static_cast<float>((tuning*0.25f+1.0f)*high_boost);
        }
        if(rpm>=spool_rpm)
        {
            const float induction_ratio=PcClampedRangeFraction(rpm,spool_rpm,rpm_max);
            induction_boost=static_cast<float>((1.0f-induction_ratio)*low_boost+induction_ratio*high_boost);
            if(psi)
            {
                const float maximumBoost=high_boost>low_boost?high_boost:low_boost;
                const float psiRatio=PcClampedRangeFraction(induction_boost,0.0f,maximumBoost);
                *psi=static_cast<float>((psiRatio*induction.PSI())*spool);
            }
        }
        else if(drag<0.0f)
        {
            const float dragRatio=PcClampedRangeFraction(rpm,rpm_min,spool_rpm);
            const float drag_ratio=static_cast<float>(dragRatio);
            induction_boost=static_cast<float>(dragRatio*drag);
            if(psi)
            {
                const float maximumBoost=high_boost>low_boost?high_boost:low_boost;
                const float psiRatio=PcClampedRangeFraction(-induction_boost,0.0f,maximumBoost);
                *psi=static_cast<float>(-((psiRatio*induction.PSI())*drag_ratio));
            }
        }
    }
    return static_cast<float>(static_cast<float>(spool)*induction_boost);
}

float Physics::Info::Torque(const Attrib::Gen::engine& engine,float rpm)
{
    float boundedRpm=engine.RED_LINE();
    const float rpm_min=engine.IDLE();
    const float rpm_max=engine.MAX_RPM();
    if(rpm<boundedRpm)boundedRpm=rpm;
    if(rpm_min>boundedRpm)boundedRpm=rpm_min;
    rpm=boundedRpm;
    const unsigned int numpts=engine.Num_TORQUE();
    if(numpts<=1u)return 0.0f;
    const unsigned int last_index=numpts-1u;
    const float ratio=((static_cast<float>(rpm)-rpm_min)/(static_cast<float>(rpm_max)-rpm_min))*static_cast<float>(last_index);
    const unsigned int index1=static_cast<unsigned int>(static_cast<long long>(ratio));
    const float value_offset=static_cast<float>(ratio-static_cast<float>(index1));
    const float base=engine.TORQUE(index1);
    const unsigned int currentNext=index1+1u;
    const float step=engine.TORQUE(currentNext<last_index?currentNext:last_index);
    return static_cast<float>((static_cast<float>(step)-base)*value_offset+base);
}

// PC0066C940..0066C998. PcClampedRangeFraction is the already restored actual
// native00401AE0 dependency; its historical provisional name is retained.
void PerfLevel::Rate()
{
    Stock.Handling = PcClampedRangeFraction(Stats.HandlingRating,
        bottom_stats.HandlingRating, top_stats.HandlingRating);
    Stock.Acceleration = static_cast<float>(1.0f - PcClampedRangeFraction(
        Stats.Time0To100, bottom_stats.Time0To100, top_stats.Time0To100));
    Stock.TopSpeed = PcClampedRangeFraction(Stats.TopSpeed,
        bottom_stats.TopSpeed, top_stats.TopSpeed);
}

// PC00683EB0..00684609. Both native temporary lists, the upgrade pass, the
// global limits, all rating passes and the final key-matched copy are retained.
void Physics::Info::Init()
{
    const Attrib::Class* aclass = Attrib::Database::Get()->GetClass(
        Attrib::Gen::pvehicle::ClassKey());
    unsigned int key = aclass->GetFirstCollection();
    PerformanceMaps all_cars;
    PerformanceMaps upgraded_cars;
    while (key)
    {
        Attrib::Gen::pvehicle pvehicle(key, 0, 0);
        if (pvehicle.MODEL().GetHash32() != UCrc32::kNull.GetValue()
            && !pvehicle.IsDynamic() && HasPerformanceRatings(pvehicle))
        {
            PerfLevel performance(key);
            if (performance.Analyze(pvehicle))
            {
                TheStockCars.push_back(performance);
                all_cars.push_back(performance);
            }
            Attrib::Database::Get()->CollectGarbage();
        }
        key = aclass->GetNextCollection(key);
    }
    for (PerformanceMaps::iterator iter = TheStockCars.begin();
         iter != TheStockCars.end(); ++iter)
    {
        Attrib::Gen::pvehicle pvehicle(iter->Key, 0, 0);
        if (Physics::Upgrades::SetMaximum(pvehicle))
        {
            PerfLevel performance(iter->Key);
            if (performance.Analyze(pvehicle))
            {
                upgraded_cars.push_back(performance);
                all_cars.push_back(performance);
            }
            Attrib::Database::Get()->CollectGarbage();
        }
    }
    if (TheStockCars.empty())
        return;
    all_cars.FindLimits(-1.0f, bottom_stats);
    all_cars.FindLimits(1.0f, top_stats);
    for (PerformanceMaps::iterator iter = TheStockCars.begin();
         iter != TheStockCars.end(); ++iter)
        iter->Rate();
    for (PerformanceMaps::iterator iter = upgraded_cars.begin();
         iter != upgraded_cars.end(); ++iter)
        iter->Rate();
    for (PerformanceMaps::iterator iter = TheStockCars.begin();
         iter != TheStockCars.end(); ++iter)
    {
        PerfLevel& p_stock = *iter;
        p_stock.Upgraded = p_stock.Stock;
        for (PerformanceMaps::iterator iter2 = upgraded_cars.begin();
             iter2 != upgraded_cars.end(); ++iter2)
        {
            if (p_stock.Key == iter2->Key)
            {
                p_stock.Upgraded = iter2->Stock;
                break;
            }
        }
    }
    Physics_Info_initialized = true;
}

// PC00678CE0..006794A9. Original locals and the native timestep/gear/graph
// ordering are retained, including the maximum-index write and final-gear
// top-speed replacement. Extended temporaries preserve native unrounded tests.
bool PerfStats::Fetch(const Attrib::Gen::pvehicle& pvehicle,
                      bVector2* graph_data, int* num_data)
{
    Time0To100 = 0.0f;
    TopSpeed = 0.0f;
    HandlingRating = 0.0f;
    Attrib::Gen::engine engine(pvehicle.engine(0), 0, 0);
    Attrib::Gen::induction induction(pvehicle.induction(0), 0, 0);
    Attrib::Gen::transmission transmission(pvehicle.transmission(0), 0, 0);
    Attrib::Gen::chassis chassis(pvehicle.chassis(0), 0, 0);
    Attrib::Gen::tires tires(pvehicle.tires(0), 0, 0);
    Attrib::Gen::brakes brakes(pvehicle.brakes(0), 0, 0);
    Attrib::Gen::nos nos(pvehicle.nos(0), 0, 0);
    float max_torque_rpm;
    Physics::Info::MaxTorque(engine, max_torque_rpm);
    const float wheel_radius = static_cast<float>(
        (Physics::Info::WheelDiameter(pvehicle, false))*0.5f);
    const float final_gear = transmission.FINAL_GEAR();
    const float idle = engine.IDLE();
    const float redline = engine.RED_LINE();
    const float min_w = static_cast<float>((idle)*0.10471975803375244f);
    const float max_w = static_cast<float>((redline)*0.10471975803375244f);
    const float limiter = static_cast<float>((engine.SPEED_LIMITER(0))*0.4470300078392029f);
    float shift_up[12], shift_down[12];
    if (!Physics::Info::ShiftPoints(transmission, engine, induction,
                                   shift_up, shift_down, 12)
        || wheel_radius <= 0.0f || final_gear <= 0.0f)
        return false;

    unsigned int gear = 0;
    float time = 0.0f;
    float speed = 0.0f;
    int data_index = 0;
    const float mass = pvehicle.MASS();
    float dT = graph_data ? 1.0f : 0.125f;
    const int max_data_index = num_data ? *num_data : 0;
    const unsigned int topgear = Physics::Info::NumFowardGears(pvehicle) - 1u;
    const float power_range = static_cast<float>(
        ((max_w)-min_w)/max_w);
    const float inverse_wheel_radius = static_cast<float>(1.0f/wheel_radius);
    const float inverse_mass = static_cast<float>(1.0f/mass);
    do
    {
        const float total_gear_ratio = static_cast<float>(
            (final_gear)*transmission.GEAR_RATIO(gear+2u));
        long double rpmWide = ((((inverse_wheel_radius)*speed)
            *total_gear_ratio)*power_range+min_w)*9.549296379089355f;
        if (!(rpmWide < redline))
            rpmWide = redline;
        if (idle > rpmWide)
            rpmWide = idle;
        if (gear == 0 && !(rpmWide > max_torque_rpm))
            rpmWide = max_torque_rpm;
        const float rpm = static_cast<float>(rpmWide);
        const float torque = Physics::Info::Torque(engine, rpm);
        float force = ((torque)*1.3558000326156616f)
            *((Physics::Info::InductionBoost(
                engine, induction, rpm, 1.0f, 0, 0))+1.0f)
            *total_gear_ratio;
        if (time < nos.NOS_CAPACITY() && speed > 5.0f)
            force *= (nos.TORQUE_BOOST())+1.0f;
        force *= inverse_wheel_radius;
        const float acc = static_cast<float>((inverse_mass)*force);
        if (graph_data)
        {
            const int index = max_data_index < data_index ? max_data_index : data_index;
            graph_data[index].x = speed;
            ++data_index;
            graph_data[index].y = acc;
        }
        float drag = ((chassis.DRAG_COEFFICIENT())*speed)*speed;
        if (drag < 0.0f)
            drag = -drag;
        const float dec = drag*inverse_mass;
        speed = ((acc)*dT+speed)-dec*dT;
        if (speed >= 44.702999114990234f && Time0To100 <= 0.0f)
        {
            Time0To100 = time;
            dT = 1.0f;
        }
        if (limiter > 0.0f && speed >= limiter)
            TopSpeed = limiter;
        else if (gear == topgear && (dec > acc || rpm >= redline)
                 && TopSpeed <= 0.0f)
            TopSpeed = speed;
        time = static_cast<float>((dT)+time);
        if (TopSpeed > 0.0f && Time0To100 > 0.0f)
            break;
        if (rpm >= shift_up[gear+2u])
        {
            ++gear;
            if (gear >= topgear)
                gear = topgear;
        }
    } while (time < 120.0f);
    if (gear == topgear || TopSpeed <= 0.0f)
        TopSpeed = speed;

    const float base_handling = pvehicle.HandlingRating(0);
    const float top_handling = pvehicle.HandlingRating(1);
    float ratio = 0.0f;
    float weights = 0.0f;
    for (int i=0; i<7; ++i)
    {
        weights = static_cast<float>((weights)+PerformanceWeights[i].Handling);
        ratio = static_cast<float>(
            (Physics::Upgrades::GetPercent(
                pvehicle, static_cast<Physics::Upgrades::Type>(i)))
            *PerformanceWeights[i].Handling+ratio);
    }
    if (weights > 0.000001f)
        ratio = static_cast<float>((ratio)/weights);
    HandlingRating = static_cast<float>(
        ((top_handling)-base_handling)*ratio+base_handling);
    if (num_data)
        *num_data = data_index;
    return TopSpeed > 0.0f && Time0To100 > 0.0f;
}

// PC00673400..00673685. The observed InductionBoost argument order is
// deliberately preserved: this caller passes1.0 as rpm and the sampled rpm
// as spool. Fetch uses the other native ordering shown in its own body.
bool Physics::Info::ShiftPoints(const Attrib::Gen::transmission& transmission,
                               const Attrib::Gen::engine& engine,
                               const Attrib::Gen::induction& induction,
                               float* shift_up, float* shift_down,
                               unsigned int numpts)
{
    for (unsigned int i=0; i<numpts; ++i)
    {
        shift_up[i] = 0.0f;
        shift_down[i] = 0.0f;
    }
    const unsigned int num_gear_ratios = transmission.Num_GEAR_RATIO();
    if (numpts < num_gear_ratios)
        return false;
    const float redline = engine.RED_LINE();
    const int topgear = static_cast<int>(num_gear_ratios-1u);
    for (int j=2; j<topgear; ++j)
    {
        const float g1 = transmission.GEAR_RATIO(static_cast<unsigned int>(j));
        const float g2 = transmission.GEAR_RATIO(static_cast<unsigned int>(j+1));
        long double candidateRpm = (static_cast<long double>(redline)+engine.IDLE())*0.5f;
        float rpm = static_cast<float>(candidateRpm);
        int flag = 0;
        while (candidateRpm < redline)
        {
            const float currentBoost = static_cast<float>(
                static_cast<long double>(InductionBoost(engine,induction,1.0f,rpm,0,0))+1.0L);
            const float currenttorque = static_cast<float>(
                static_cast<long double>(Torque(engine,rpm))*currentBoost);
            long double shiftuptorque = 0.0L;
            if ((g1 < 0.0f ? -g1 : g1) > 0.00001f)
            {
                const long double inverseRatio = 1.0L/g1;
                const float ratio = static_cast<float>(inverseRatio);
                const float next_rpm = static_cast<float>((inverseRatio*g2)*rpm);
                const float nextBoost = static_cast<float>(
                    static_cast<long double>(InductionBoost(engine,induction,1.0f,next_rpm,0,0))+1.0L);
                shiftuptorque = ((static_cast<long double>(Torque(engine,next_rpm))*nextBoost)*ratio)*g2;
            }
            if (shiftuptorque > currenttorque)
            {
                shift_up[j] = rpm;
                flag = 1;
                break;
            }
            candidateRpm = static_cast<long double>(rpm)+50.0f;
            rpm = static_cast<float>(candidateRpm);
        }
        if (!flag)
            shift_up[j] = static_cast<float>(static_cast<long double>(redline)-100.0f);
        if ((g1 < 0.0f ? -g1 : g1) > 0.00001f)
            shift_down[j+1] = static_cast<float>(
                (static_cast<long double>(g2)/g1)*shift_up[j]);
        else
            shift_down[j+1] = 0.0f;
    }
    shift_up[topgear] = engine.RED_LINE();
    return true;
}

// Existing native006E83A0; original type/operation resolved through CarBuilder.
void Physics::Info::Performance::Set(float value)
{
    TopSpeed=!(value<1.0f)?1.0f:(0.0f>value?0.0f:value);
    Handling=!(value<1.0f)?1.0f:(0.0f>value?0.0f:value);
    Acceleration=!(value<1.0f)?1.0f:(0.0f>value?0.0f:value);
}


// Whole acceleration table and averaged induced torque kernels. Automatic
// attribute instances keep their actual20-byte lifetime and real allocator.
#include "../Generated/AttribSys/classes/chassis.h"
#include "../Generated/AttribSys/classes/induction.h"
#include "../Misc/Table.hpp"
#include <new>
extern "C" void __CxxFrameHandler3();
float PcClampedRangeFraction(float,float,float);





#include "../Misc/Table.hpp"

bool Physics::Info::ComputeAccelerationTable(const Attrib::Gen::pvehicle& vehicle,float& maximum_speed,
                                             float* accelerations,int count)
{
    Attrib::Gen::transmission transmission(vehicle.transmission(0),0,0);
    Attrib::Gen::tires tires(vehicle.tires(0),0,0);
    Attrib::Gen::chassis chassis(vehicle.chassis(0),0,0);
    Attrib::Gen::engine engine(vehicle.engine(0),0,0);
    Attrib::Gen::induction induction(vehicle.induction(0),0,0);
    const float torque=static_cast<float>(AvgInductedTorque(engine,induction,transmission,true,0)*
        (1.3558000326156616f));
    if (!(torque>0.0f) || count<=1 || !accelerations) return false;
    bVector2 points[10];
    const unsigned int gears=transmission.Num_GEAR_RATIO();
    if (gears<=2) return false;
    const unsigned int forward_gears=gears-2;
    if (!forward_gears) return false;
    const float final_ratio=transmission.FINAL_GEAR();
    const float mass=vehicle.MASS();
    const float wheel_radius=((tires.ASPECT_RATIO().Rear*0.01f)*
        tires.SECTION_WIDTH().Rear*0.002f+tires.RIM_SIZE().Rear*0.0254f)*0.5f;
    if (!(wheel_radius>0.000001f)) return false;

    maximum_speed=0.0f;
    unsigned int written=0;
    float previous_speed=0.0f;
    float previous_acceleration=0.0f;
    const float inverse_radius=1.0f/wheel_radius;
    for (unsigned int gear=2;gear<gears;++gear) {
        const float ratio=final_ratio*transmission.GEAR_RATIO(gear);
        const float force=static_cast<float>(static_cast<double>(ratio*transmission.GEAR_EFFICIENCY(gear))*
            torque*inverse_radius);
        if (!(ratio>0.0f)) return false;
        float speed=(engine.RED_LINE())/ratio*wheel_radius*0.10471975803375244f;
        float acceleration=(force-speed*chassis.DRAG_COEFFICIENT()*speed)/mass;
        if (!(acceleration>0.0f)) {
            if (!(previous_acceleration>0.0f)) break;
            const float blend=1.0f-previous_acceleration/(previous_acceleration-acceleration);
            speed=(speed-previous_speed)*blend+previous_speed;
            acceleration=0.0f;
        }
        if (!(maximum_speed>speed)) maximum_speed=static_cast<float>(speed);
        points[written].x=static_cast<float>(speed);
        points[written].y=static_cast<float>(acceleration);
        ++written;
        previous_acceleration=static_cast<float>(acceleration);
        previous_speed=static_cast<float>(speed);
    }
    if (written<1) return false;
    Graph graph(points,static_cast<int>(written));
    if (!(maximum_speed>0.0f)) return false;
    const float step=maximum_speed/static_cast<float>(count-1);
    for (int index=0;index<count;++index)
        accelerations[index]=graph.GetValue(static_cast<float>(index)*step);
    return true;
}

float Physics::Info::AvgInductedTorque(const Attrib::Gen::engine& engine,
                                      const Attrib::Gen::induction& induction,
                                      const Attrib::Gen::transmission& transmission,
                                      bool from_peak,const Physics::Tunings* tunings)
{
    float peak_torque_rpm;
    if (engine.Num_TORQUE()<=1) return 0.0f;
    if (MaxInductedTorque(engine,induction,peak_torque_rpm,tunings)<=0.0f) return 0.0f;
    const float torque_converter=transmission.TORQUE_CONVERTER();
    float rpm=engine.IDLE();
    float total_torque=0.0f;
    float count=0.0f;
    const float delta_rpm=static_cast<float>(
        ((engine.MAX_RPM())-engine.IDLE())/
        (engine.Num_TORQUE()-1));
    for (unsigned int i=0; i<engine.Num_TORQUE(); ++i) {
        if (!from_peak || rpm>=peak_torque_rpm) {
            const float converter_ratio=static_cast<float>(
                (1.0f-PcClampedRangeFraction(rpm,engine.IDLE(),peak_torque_rpm))*torque_converter+1.0f);
            const float& torque_pt=engine.TORQUE(i);
            const float boost=InductionBoost(engine,induction,rpm,1.0f,tunings,0);
            total_torque=static_cast<float>(((boost)+1.0f)*
                torque_pt*converter_ratio+total_torque);
            count+=1.0f;
        }
        const float next_rpm=(delta_rpm)+rpm;
        rpm=static_cast<float>(next_rpm);
        if (next_rpm>=engine.RED_LINE()) break;
    }
    return count>0.0f?total_torque/count:0.0f;
}
