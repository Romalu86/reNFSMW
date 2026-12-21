#include <cstring>
#include "../../../libs/support/utility/FastMem.h"
#include <cstddef>
#include "../../world/CarInfo.hpp"
#include "../../physics/PhysicsTunings.h"
#include "../../physics/PhysicsUpgrades.hpp"
#pragma once
#include "../../Gameplay/GInfractionManager.h"
enum ePlayerSettingsCameras { PSC_BUMPER = 0, PSC_HOOD = 1, PSC_CLOSE = 2, PSC_FAR = 3, PSC_SUPER_FAR = 4, PSC_DRIFT = 5, PSC_PURSUIT = 6, NUM_CAMERAS_IN_OPTIONS = 7, PSC_DEFAULT = 2 };

class FEInfractionsData
{
public:
    FEInfractionsData();
    FEInfractionsData(unsigned int);
    void operator+=(const FEInfractionsData&);
    unsigned short NumInfractions() const;
    unsigned short GetValue(GInfractionManager::InfractionType) const;
    unsigned int GetFineValue() const;
    unsigned short Speeding, Racing, Reckless, Assault, HitAndRun, Damage, Resist, OffRoad;
};
class FEImpoundData
{
public:
    enum eImpoundReasons { IMPOUND_REASON_NONE, IMPOUND_REASON_BUSTED_BY_CROSS,
        IMPOUND_REASON_STRIKE_LIMIT_REACHED, IMPOUND_REASON_INSUFFICIENT_FUNDS, IMPOUND_RELEASED };
    void Default();
    void BecomeImpounded(eImpoundReasons);
    bool IsImpounded() const;
    bool IsReleasable() const { return ImpoundedState==IMPOUND_RELEASED; }
    void NotifyPlayerPaidToRelease();
    void NotifyPlayerUsedMarkerToRelease();
    bool NotifyWin();
    bool NotifyEvade();
    bool NotifyBusted();
    void AddMaxBusted();
    bool CanAddMaxBusted();
    int GetDaysBeforeRelease();
    unsigned char MaxBusted;
    signed char TimesBusted, ImpoundedState;
    unsigned char DaysBeforeRelease;
    signed char EvadeCount, Pad1;
    short Pad2;
};
class FECareerRecord
{
public:
    FECareerRecord();
    void Default();
    void SetVehicleHeat(float);
    float GetVehicleHeat();
    void AdjustHeatOnEventWin();
    void AdjustHeatOnMilestoneComplete();
    void AdjustHeatOnEvadePursuit();
    void AdjustHeatOnVinylApplied(float);
    void AdjustHeatOnDecalApplied(float);
    void AdjustHeatOnPaintApplied(float);
    void AdjustHeatOnBodyKitApplied(float);
    void AdjustHeatOnHoodApplied(float);
    void AdjustHeatOnNumbersApplied(float);
    void AdjustHeatOnRimApplied(float);
    void AdjustHeatOnRimPaintApplied(float);
    void AdjustHeatOnRoofScoopApplied(float);
    void AdjustHeatOnSpoilerApplied(float);
    void AdjustHeatOnWindowTintApplied(float);
    void CommitPursuitCarData(unsigned int, unsigned int, bool);
    void ServeAllIncractions();
    void WaiveIncractions(unsigned int);
    unsigned int GetNumInfraction(GInfractionManager::InfractionType, bool) const;
    unsigned int GetBounty() const;
    unsigned int GetNumEvadedPursuits() const;
    unsigned int GetNumBustedPursuits() const;
    int GetTimesBusted();
    FEInfractionsData& GetInfractions(bool) const;
    void TweakBounty(unsigned int);
    unsigned char Handle;
    FEImpoundData TheImpoundData;
    float VehicleHeat;
private:
    unsigned int Bounty;
    unsigned short NumEvadedPursuits, NumBustedPursuits;
    FEInfractionsData UnservedInfractions, ServedInfractions;
};

enum eCustomTuningType { CTT_SETTING_1, CTT_SETTING_2, CTT_SETTING_3, NUM_CUSTOM_TUNINGS };
class FECustomizationRecord
{
    friend class CustomTuningScreen;
private:
    short InstalledPartIndices[139];
    Physics::Upgrades::Package InstalledPhysics;
    Physics::Tunings Tunings[3];
    eCustomTuningType ActiveTuning;
    int Preset;
public:
    unsigned char Handle;
    // Original allocation declarations013705A0; native PVehicle copy allocation.
    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    FECustomizationRecord();
    void Default();
    // Original own header line69; native inline005E8F83..005E8F8E.
    bool IsPreset() const { return Preset != 0; }
    int GetNumInstalledPartNames();
    bool WriteRecordIntoPhysics(Attrib::Gen::pvehicle&) const;
    void WritePhysicsIntoRecord(const Attrib::Gen::pvehicle&);
    void WriteRecordIntoRide(RideInfo*) const;
    void WriteRideIntoRecord(const RideInfo*);
    void BecomePreset(PresetCar*);
    CarPart* GetInstalledPart(CarType, int) const;
    void SetInstalledPart(int, CarPart*);
    bool GetInstalledJunkman(Physics::Upgrades::Type);
    void SetInstalledJunkman(Physics::Upgrades::Type, bool);
    void SetInstalledPhysics(const Physics::Upgrades::Package&);
    void SetInstalledPhysics(Physics::Upgrades::Type, int);
    Physics::Upgrades::Package* GetInstalledPhysics() const;
    void SetTuning(Physics::Tunings::Path, float);
    void SetTuning(Physics::Tunings::Path, eCustomTuningType, float);
    float GetTuning(Physics::Tunings::Path) const;
    const Physics::Tunings* GetTunings() const;
    const Physics::Tunings* GetTunings(unsigned int) const;
};
class FECarRecord
{
public:
    unsigned int Handle, FEKey, VehicleKey, FilterBits;
    unsigned char Customization, CareerHandle;
    unsigned short Padd;
    FECarRecord();
    FECarRecord& operator=(const FECarRecord&);
    void Default();
    bool MatchesFilter(int);
    bool IsValid();
    bool IsCustomized();
    bool IsCareer();
    const char* GetDebugName();
    const char* GetManufacturerName();
    CarType GetType();
    unsigned int GetNameHash();
    unsigned int GetLogoHash();
    unsigned int GetManuLogoHash();
    unsigned int GetCost();
    unsigned int GetReleaseFromImpoundCost();
};
class FEPlayerCarDB
{
    friend class DebugCarCustomizeScreen;
    friend class cFrontendDatabase;
public:
    FEPlayerCarDB() throw();
    ~FEPlayerCarDB() {}
    void Default();
    FECarRecord* GetCarByIndex(int);
    char* SaveToBuffer(char*, int);
    char* LoadFromBuffer(char*, int);
    int GetSaveBufferSize();
    void AwardBonusCars();
    FECarRecord* GetCarRecordByHandle(unsigned int);
    FECustomizationRecord* GetCustomizationRecordByHandle(unsigned char);
    FECareerRecord* GetCareerRecordByHandle(unsigned char);
    FECarRecord* CreateNewCustomCar(unsigned int);
    void DeleteCustomCar(unsigned int);
    void DeleteCareerCar(unsigned int, bool);
    FECarRecord* CreateNewPresetCar(const char*);
    FECarRecord* CreateNewCareerCar(unsigned int);
    // Native005A4378 returns the new career FECarRecord in EAX.
    FECarRecord* AwardRivalCar(unsigned int);
    bool CanCreateNewCarRecord();
    bool CanCreateNewCustomizationRecord();
    bool IsBonusCar(const char*);
    FECarRecord* GetRandomCar(int);
    void BuildRideForPlayer(unsigned int, int, RideInfo*);
    int GetNumQuickRaceCars();
    int GetNumCareerCars();
    int GetNumAvailableCareerCars();
    FECarRecord* GetCheapestEarliestReleaseImpoundCar(FECarRecord*);
    bool WriteRecordIntoPhysics(unsigned int, Attrib::Gen::pvehicle&);
    void WritePhysicsIntoRecord(unsigned int, const Attrib::Gen::pvehicle&);
    void SetCarToPreset(unsigned int, PresetCar*);
    unsigned short GetNumInfraction(GInfractionManager::InfractionType, bool);
    unsigned short GetNumInfractionsOnCar(unsigned int, bool);
    unsigned int GetTotalNumInfractions(bool);
    unsigned int GetTotalBounty();
    unsigned int GetTotalEvadedPursuits();
    unsigned int GetTotalBustedPursuits();
    unsigned int GetNumImpoundedCars();
    unsigned int GetPreferedCarName();
    unsigned int GetTotalFines(bool);
    unsigned int GetNumCareerCarsWithARecord();
    class MyCallback
    {
    public:
        virtual ~MyCallback();
        virtual unsigned int Callback(const FECareerRecord&) const = 0;
    };
private:
    FECarRecord* CreateCar(unsigned int, int);
    bool DeleteCar(unsigned int, unsigned int, bool);
    void DeleteAllCars();
    int GetNumCars(unsigned int);
    void DeleteAllCustomizations();
    void DeleteAllCareerRecords();
    FECarRecord* CreateNewCarRecord();
    FECustomizationRecord* CreateNewCustomizationRecord();
    FECareerRecord* CreateNewCareerRecord();
    unsigned int ForAllCareerRecordsSum(const MyCallback&);
    void BackupSoldCarHistory(unsigned char);
    FECarRecord CarTable[200];
    FECustomizationRecord Customizations[75];
    FECareerRecord CareerRecords[25];
    unsigned int SoldHistoryBounty;
    unsigned short SoldHistoryNumEvadedPursuits, SoldHistoryNumBustedPursuits;
    FEInfractionsData SoldHistoryUnservedInfractions, SoldHistoryServedInfractions;
};

inline FEInfractionsData::FEInfractionsData() { std::memset(this, 0, sizeof(*this)); }

inline unsigned int FECareerRecord::GetNumEvadedPursuits() const { return NumEvadedPursuits; }

inline unsigned int FECareerRecord::GetNumBustedPursuits() const { return NumBustedPursuits; }

inline unsigned int FECareerRecord::GetBounty() const { return Bounty; }

inline FEInfractionsData& FECareerRecord::GetInfractions(bool unserved) const { return const_cast<FEInfractionsData&>(unserved ? UnservedInfractions : ServedInfractions); }

inline bool FEImpoundData::IsImpounded() const { return ImpoundedState != IMPOUND_REASON_NONE; }

inline bool FECarRecord::IsValid() { return Handle != 0xFFFFFFFFu; }

inline bool FECarRecord::IsCustomized() { return Customization != 0xFF; }

// PC 0056ED50 | PS2 _$_Q213FEPlayerCarDB10MyCallback
inline FEPlayerCarDB::MyCallback::~MyCallback()
{}

// Original global enum name and PC32-bit contract. Its full original header
// owner is not yet established; this is only an opaque consumer declaration.
enum POVTypes;
POVTypes GetPOVTypeFromPlayerCamera(ePlayerSettingsCameras camera);
bool IsPlayerCameraSelectable(POVTypes camera);


inline const Physics::Tunings* FECustomizationRecord::GetTunings() const { return &Tunings[ActiveTuning]; }


inline void FECustomizationRecord::SetTuning(Physics::Tunings::Path id,float value) { Tunings[ActiveTuning].Value[id]=value; }

// Original header operations. The native manager/tuning callers inline these
// accesses at +118/+134/+138 (the complete record is408 bytes).
inline Physics::Upgrades::Package* FECustomizationRecord::GetInstalledPhysics() const
{ return const_cast<Physics::Upgrades::Package*>(&InstalledPhysics); }
inline bool FECustomizationRecord::GetInstalledJunkman(Physics::Upgrades::Type type)
{ return (static_cast<unsigned int>(InstalledPhysics.Junkman)&(1u<<(static_cast<unsigned int>(type)&31u)))!=0; }
inline void FECustomizationRecord::SetInstalledJunkman(Physics::Upgrades::Type type,bool installed)
{
    const unsigned int bit=1u<<(static_cast<unsigned int>(type)&31u);
    unsigned int flags=static_cast<unsigned int>(InstalledPhysics.Junkman);
    InstalledPhysics.Junkman=static_cast<int>(installed ? flags|bit : flags&~bit);
}
inline void FECustomizationRecord::SetInstalledPhysics(Physics::Upgrades::Type type,int level)
{ InstalledPhysics.Part[type]=level; }
inline const Physics::Tunings* FECustomizationRecord::GetTunings(unsigned int index) const
{ return &Tunings[index]; }
inline void FECustomizationRecord::SetTuning(Physics::Tunings::Path path,eCustomTuningType type,float value)
{ Tunings[type].Value[path]=value; }

ePlayerSettingsCameras GetPlayerCameraFromPOVType(POVTypes camera);

// GManager::Init registers this same pointer at PC008F5A50.
extern unsigned int* gameplayIntegerAllocation;
inline void FECareerRecord::TweakBounty(unsigned int bounty)
{
    Bounty = bounty / *gameplayIntegerAllocation;
}

// PC 0056F140 | PS2 __11FECarRecord
inline FECarRecord::FECarRecord()
{
    FEKey = 0;
    VehicleKey = 0;
    Handle = 0xFFFFFFFFu;
    Customization = 0xFF;
    CareerHandle = 0xFF;
    FilterBits = 0;
}

// PC 0056F480 | PS2 NumInfractions__C17FEInfractionsData
inline unsigned short FEInfractionsData::NumInfractions() const
{ return static_cast<unsigned short>(OffRoad + Resist + Damage + HitAndRun + Assault + Reckless + Racing + Speeding); }

// PC 00590700 | PS2 GetNumCareerCars__13FEPlayerCarDB
inline int FEPlayerCarDB::GetNumCareerCars()
{ return GetNumCars(0x000F0002u); }

// PC 0056F6A0 | PS2 NotifyBusted__13FEImpoundData
inline bool FEImpoundData::NotifyBusted()
{
    ++TimesBusted;
    EvadeCount = 0;
    if (TimesBusted >= MaxBusted)
        return true;
    return false;
}

// PC 0056F090 | PS2 LoadFromBuffer__13FEPlayerCarDBPci
inline char* FEPlayerCarDB::LoadFromBuffer(char* buffer, int capacity )
{ std::memcpy(this, buffer, sizeof(*this)); return buffer + sizeof(*this); }

// PC 0056F070 | PS2 SaveToBuffer__13FEPlayerCarDBPci
inline char* FEPlayerCarDB::SaveToBuffer(char* buffer, int capacity )
{ std::memcpy(buffer, this, sizeof(*this)); return buffer + sizeof(*this); }
