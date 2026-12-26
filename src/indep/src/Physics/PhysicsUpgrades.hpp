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
int GetMaxLevel(const Attrib::Gen::pvehicle& vehicle, Type type);
int GetLevel(const Attrib::Gen::pvehicle& vehicle, Type type);
bool SetLevel(Attrib::Gen::pvehicle& vehicle, Type type, int level);
bool MatchPerformance(Attrib::Gen::pvehicle& vehicle, const Physics::Info::Performance& matched_performance);
bool ApplyPreset(Attrib::Gen::pvehicle& vehicle, const Attrib::Gen::presetride& presetRide);
void Clear(Attrib::Gen::pvehicle& vehicle);
bool SetPackage(Attrib::Gen::pvehicle& vehicle, const Package& package);
void GetPackage(const Attrib::Gen::pvehicle& vehicle, Package& package);
bool CanInstallJunkman(const Attrib::Gen::pvehicle& vehicle, Type type);
bool SetJunkman(Attrib::Gen::pvehicle& vehicle, Type type);
const char* GetPartName(Type t);
float GetPercent(const Attrib::Gen::pvehicle& vehicle, Type type);
bool GetJunkman(const Attrib::Gen::pvehicle& vehicle, Type type);
void RemovePart(Attrib::Gen::pvehicle& vehicle, Type type);
void RemoveJunkman(Attrib::Gen::pvehicle& vehicle, Type type);
bool Validate(const Attrib::Gen::pvehicle& vehicle, Type type);
bool SetMaximum(Attrib::Gen::pvehicle& vehicleSpecs);
} }

inline Physics::Upgrades::Package::Package() { std::memset(this, 0, sizeof(*this)); Junkman = 0; }

inline void Physics::Upgrades::Package::Default() { std::memset(this, 0, sizeof(*this)); Junkman = 0; }
