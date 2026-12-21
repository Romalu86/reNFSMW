#pragma once
namespace Attrib { namespace Gen { class pvehicle; } }
class IVehicle;
namespace Physics { namespace Info {
void Init();
enum eInductionType { INDUCTION_NONE, INDUCTION_TURBO_CHARGER, INDUCTION_SUPER_CHARGER };
// Original named payload; methods without PC evidence remain declarations.
struct Performance {
    float TopSpeed, Handling, Acceleration;
    Performance() { Default(); }
    Performance(float, float, float);
    void Scale(float);
    void Grow(float);
    void Set(float);
    void Clamp();
    void Maximize(const Performance&);
    void Default() { TopSpeed=0.0f; Handling=0.0f; Acceleration=0.0f; }
};
// Original named declaration boundaries; implementations remain pending.
bool HasNos(const Attrib::Gen::pvehicle&);
eInductionType InductionType(const Attrib::Gen::pvehicle&);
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
float Torque(const Attrib::Gen::engine&,float);
float InductionBoost(const Attrib::Gen::engine&,const Attrib::Gen::induction&,float,float,const Physics::Tunings*,float*);
eInductionType InductionType(const Attrib::Gen::induction&);
float Speedometer(const Attrib::Gen::transmission&,const Attrib::Gen::engine&,const Attrib::Gen::tires&,float,GearID,const Physics::Tunings*);
bool ShiftPoints(const Attrib::Gen::transmission&,const Attrib::Gen::engine&,const Attrib::Gen::induction&,float*,float*,unsigned int);
} }

namespace Physics { namespace Info {
float MaxInductedTorque(const Attrib::Gen::pvehicle&,float&,const Physics::Tunings*);
float MaxInductedPower(const Attrib::Gen::pvehicle&,const Physics::Tunings*);
} }

namespace Physics { namespace Info { bool HasRunflatTires(const Attrib::Gen::pvehicle&); } }

namespace Attrib { namespace Gen { class chassis; class nos; } }
namespace Physics { namespace Info {
float AerodynamicDownforce(const Attrib::Gen::chassis&,float);
float EngineInertia(const Attrib::Gen::engine&,bool);
float NosBoost(const Attrib::Gen::nos&,const Physics::Tunings*);
float NosCapacity(const Attrib::Gen::nos&,const Physics::Tunings*);
float InductionRPM(const Attrib::Gen::engine&,const Attrib::Gen::induction&,const Physics::Tunings*);
float WheelDiameter(const Attrib::Gen::tires&,bool);
float WheelDiameter(const Attrib::Gen::pvehicle&,bool);
float MaxInductedTorque(const Attrib::Gen::engine&,const Attrib::Gen::induction&,float&,const Physics::Tunings*);
float MaxTorque(const Attrib::Gen::engine&,float&);
float MaxTorque(const Attrib::Gen::pvehicle&,float&);
float Redline(const Attrib::Gen::engine&);
float Redline(const Attrib::Gen::pvehicle&);
float Idle(const Attrib::Gen::engine&);
float Idle(const Attrib::Gen::pvehicle&);
float MaximumSpeed(const Attrib::Gen::pvehicle&,GearID,const Physics::Tunings*);
unsigned int NumFowardGears(const Attrib::Gen::transmission&);
unsigned int NumFowardGears(const Attrib::Gen::pvehicle&);
bool HasPerformanceRatings(const Attrib::Gen::pvehicle&);
bool EstimatePerformance(const Attrib::Gen::pvehicle&,Performance&);
} }

namespace Physics { namespace Info {
bool GetStockPerformance(const Attrib::Gen::pvehicle&,Performance&);
bool GetMaximumPerformance(const Attrib::Gen::pvehicle&,Performance&);
bool ComputePerformance(const Attrib::Gen::pvehicle&,Performance&);
} }

namespace Physics { namespace Info {
float AvgInductedTorque(const Attrib::Gen::engine&,const Attrib::Gen::induction&,const Attrib::Gen::transmission&,bool,const Physics::Tunings*);
bool ComputeAccelerationTable(const Attrib::Gen::pvehicle&,float&,float*,int);
} }
