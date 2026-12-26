#pragma once
namespace Attrib { namespace Gen { class pvehicle; } }
class IVehicle;
namespace Physics { namespace Info {
void Init();
enum eInductionType { INDUCTION_NONE, INDUCTION_TURBO_CHARGER, INDUCTION_SUPER_CHARGER };

struct Performance {
    float TopSpeed, Handling, Acceleration;
    Performance() { Default(); }
    Performance(float topSpeed, float handling, float acceleration);
    void Scale(float factor);
    void Grow(float amount);
    void Set(float value);
    void Clamp();
    void Maximize(const Performance& other);
    void Default() { TopSpeed=0.0f; Handling=0.0f; Acceleration=0.0f; }
};

bool HasNos(const Attrib::Gen::pvehicle& vehicle);
eInductionType InductionType(const Attrib::Gen::pvehicle& vehicle);
} }

struct _type_list;
namespace UTL { namespace Std { template<class Value, class Tag> class list; } }
namespace Physics { namespace Info {
void FindPerformanceCandidates(const Performance& minimum, const Performance& maximum,
                               UTL::Std::list<unsigned int, _type_list>& candidates);
} }

#include "../Physics/PhysicsTypes.h"
namespace Attrib { namespace Gen { class engine; class transmission; class induction; class tires; } }
namespace Physics { struct Tunings; namespace Info {
float Torque(const Attrib::Gen::engine& engineSpecs,float rpm);
float InductionBoost(const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::induction& inductionSpecs,float rpm,float spool,const Physics::Tunings* tunings,float* psi);
eInductionType InductionType(const Attrib::Gen::induction& inductionSpecs);
float Speedometer(const Attrib::Gen::transmission& transmissionSpecs,const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::tires& tireSpecs,float rpm,GearID gear,const Physics::Tunings* tunings);
bool ShiftPoints(const Attrib::Gen::transmission& transmissionSpecs,const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::induction& inductionSpecs,float* shift_up,float* shift_down,unsigned int numpts);
} }

namespace Physics { namespace Info {
float MaxInductedTorque(const Attrib::Gen::pvehicle& vehicle,float& atrpm,const Physics::Tunings* tunings);
float MaxInductedPower(const Attrib::Gen::pvehicle& vehicleSpecs,const Physics::Tunings* tunings);
} }

namespace Physics { namespace Info { bool HasRunflatTires(const Attrib::Gen::pvehicle& vehicle); } }

namespace Attrib { namespace Gen { class chassis; class nos; } }
namespace Physics { namespace Info {
float AerodynamicDownforce(const Attrib::Gen::chassis& chassisSpecs,float speed);
float EngineInertia(const Attrib::Gen::engine& engineSpecs,bool loaded);
float NosBoost(const Attrib::Gen::nos& nosSpecs,const Physics::Tunings* tunings);
float NosCapacity(const Attrib::Gen::nos& nosSpecs,const Physics::Tunings* tunings);
float InductionRPM(const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::induction& inductionSpecs,const Physics::Tunings* tunings);
float WheelDiameter(const Attrib::Gen::tires& tireSpecs,bool front);
float WheelDiameter(const Attrib::Gen::pvehicle& vehicle,bool front);
float MaxInductedTorque(const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::induction& inductionSpecs,float& atrpm,const Physics::Tunings* tunings);
float MaxTorque(const Attrib::Gen::engine& engineSpecs,float& atrpm);
float MaxTorque(const Attrib::Gen::pvehicle& vehicle,float& rpm);
float Redline(const Attrib::Gen::engine& engineSpecs);
float Redline(const Attrib::Gen::pvehicle& vehicle);
float Idle(const Attrib::Gen::engine& engineSpecs);
float Idle(const Attrib::Gen::pvehicle& vehicle);
float MaximumSpeed(const Attrib::Gen::pvehicle& vehicle,GearID gear,const Physics::Tunings* tunings);
unsigned int NumFowardGears(const Attrib::Gen::transmission& transmissionSpecs);
unsigned int NumFowardGears(const Attrib::Gen::pvehicle& vehicle);
bool HasPerformanceRatings(const Attrib::Gen::pvehicle& vehicle);
bool EstimatePerformance(const Attrib::Gen::pvehicle& vehicleSpecs,Performance& perf);
} }

namespace Physics { namespace Info {
bool GetStockPerformance(const Attrib::Gen::pvehicle& vehicleSpecs,Performance& perf);
bool GetMaximumPerformance(const Attrib::Gen::pvehicle& vehicleSpecs,Performance& perf);
bool ComputePerformance(const Attrib::Gen::pvehicle& vehicleSpecs,Performance& perf);
} }

namespace Physics { namespace Info {
float AvgInductedTorque(const Attrib::Gen::engine& engineSpecs,const Attrib::Gen::induction& inductionSpecs,const Attrib::Gen::transmission& transmissionSpecs,bool from_peak,const Physics::Tunings* tunings);
bool ComputeAccelerationTable(const Attrib::Gen::pvehicle& vehicle,float& top_speed,float* accelerations,int num_entries);
} }
