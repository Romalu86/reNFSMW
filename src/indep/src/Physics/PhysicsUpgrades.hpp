#include <cstring>
#pragma once
namespace Attrib { namespace Gen { class pvehicle; class presetride; } }
namespace Physics { namespace Info { struct Performance; } }
namespace Physics { namespace Upgrades {
enum Type { PUT_TIRES, PUT_BRAKES, PUT_CHASSIS, PUT_TRANSMISSION, PUT_ENGINE, PUT_INDUCTION, PUT_NOS, PUT_MAX };
struct Package
{
    int Part[7];
    int Junkman;
    Package();
    void Default();
};
int GetMaxLevel(const Attrib::Gen::pvehicle&, Type);
int GetLevel(const Attrib::Gen::pvehicle&, Type);
bool SetLevel(Attrib::Gen::pvehicle&, Type, int);
bool MatchPerformance(Attrib::Gen::pvehicle&, const Physics::Info::Performance&);
bool ApplyPreset(Attrib::Gen::pvehicle&, const Attrib::Gen::presetride&);
void Clear(Attrib::Gen::pvehicle&);
bool SetPackage(Attrib::Gen::pvehicle&, const Package&);
void GetPackage(const Attrib::Gen::pvehicle&, Package&);
bool CanInstallJunkman(const Attrib::Gen::pvehicle&, Type);
bool SetJunkman(Attrib::Gen::pvehicle&, Type);
const char* GetPartName(Type);
float GetPercent(const Attrib::Gen::pvehicle&, Type);
bool GetJunkman(const Attrib::Gen::pvehicle&, Type);
void RemovePart(Attrib::Gen::pvehicle&, Type);
void RemoveJunkman(Attrib::Gen::pvehicle&, Type);
bool Validate(const Attrib::Gen::pvehicle&, Type);
bool SetMaximum(Attrib::Gen::pvehicle&);
} }

inline Physics::Upgrades::Package::Package() { std::memset(this, 0, sizeof(*this)); Junkman = 0; }

inline void Physics::Upgrades::Package::Default() { std::memset(this, 0, sizeof(*this)); Junkman = 0; }
