#include "../../Identifiers/FrontEnd.hpp"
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
    FEInfractionsData(unsigned int infractions);
    void operator+=(const FEInfractionsData& other);
    unsigned short NumInfractions() const;
    unsigned short GetValue(GInfractionManager::InfractionType type) const;
    unsigned int GetFineValue() const;
    unsigned short Speeding, Racing, Reckless, Assault, HitAndRun, Damage, Resist, OffRoad;
};
class FEImpoundData
{
public:
    enum eImpoundReasons { IMPOUND_REASON_NONE, IMPOUND_REASON_BUSTED_BY_CROSS,
        IMPOUND_REASON_STRIKE_LIMIT_REACHED, IMPOUND_REASON_INSUFFICIENT_FUNDS, IMPOUND_RELEASED };
    void Default();
    void BecomeImpounded(eImpoundReasons reason);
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
    void SetVehicleHeat(float h);
    float GetVehicleHeat();
    void AdjustHeatOnEventWin();
    void AdjustHeatOnMilestoneComplete();
    void AdjustHeatOnEvadePursuit();
    void AdjustHeatOnVinylApplied(float extraAdjust);
    void AdjustHeatOnDecalApplied(float extraAdjust);
    void AdjustHeatOnPaintApplied(float extraAdjust);
    void AdjustHeatOnBodyKitApplied(float extraAdjust);
    void AdjustHeatOnHoodApplied(float extraAdjust);
    void AdjustHeatOnNumbersApplied(float extraAdjust);
    void AdjustHeatOnRimApplied(float extraAdjust);
    void AdjustHeatOnRimPaintApplied(float extraAdjust);
    void AdjustHeatOnRoofScoopApplied(float extraAdjust);
    void AdjustHeatOnSpoilerApplied(float extraAdjust);
    void AdjustHeatOnWindowTintApplied(float extraAdjust);
    void CommitPursuitCarData(unsigned int infractions, unsigned int accumulated_bounty, bool pursuit_evaded);
    void ServeAllIncractions();
    void WaiveIncractions(unsigned int infractions);
    unsigned int GetNumInfraction(GInfractionManager::InfractionType type, bool get_unserved) const;
    unsigned int GetBounty() const;
    unsigned int GetNumEvadedPursuits() const;
    unsigned int GetNumBustedPursuits() const;
    int GetTimesBusted();
    FEInfractionsData& GetInfractions(bool unserved) const;
    void TweakBounty(unsigned int bounty);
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

    static void* operator new(std::size_t size) noexcept
    { return gFastMem.Alloc(static_cast<unsigned int>(size), 0); }
    static void operator delete(void* memory, std::size_t size) noexcept
    { if (memory) gFastMem.Free(memory, static_cast<unsigned int>(size), 0); }
    FECustomizationRecord();
    void Default();

    bool IsPreset() const { return Preset != 0; }
    int GetNumInstalledPartNames();
    bool WriteRecordIntoPhysics(Attrib::Gen::pvehicle& attributes) const;
    void WritePhysicsIntoRecord(const Attrib::Gen::pvehicle& attributes);
    void WriteRecordIntoRide(RideInfo* ride) const;
    void WriteRideIntoRecord(const RideInfo* ride);
    void BecomePreset(PresetCar* preset);
    CarPart* GetInstalledPart(CarType cartype, int carslotid) const;
    void SetInstalledPart(int carslotid, CarPart* part);
    bool GetInstalledJunkman(Physics::Upgrades::Type type);
    void SetInstalledJunkman(Physics::Upgrades::Type type, bool installed);
    void SetInstalledPhysics(const Physics::Upgrades::Package& package);
    void SetInstalledPhysics(Physics::Upgrades::Type type, int level);
    Physics::Upgrades::Package* GetInstalledPhysics() const;
    void SetTuning(Physics::Tunings::Path id, float value);
    void SetTuning(Physics::Tunings::Path path, eCustomTuningType type, float value);
    float GetTuning(Physics::Tunings::Path path) const;
    const Physics::Tunings* GetTunings() const;
    const Physics::Tunings* GetTunings(unsigned int index) const;
};
class FECarRecord
{
public:
    unsigned int Handle, FEKey, VehicleKey, FilterBits;
    unsigned char Customization, CareerHandle;
    unsigned short Padd;
    FECarRecord();
    FECarRecord& operator=(const FECarRecord& other);
    void Default();
    bool MatchesFilter(int theFilter);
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
    FECarRecord* GetCarByIndex(int index);
    char* SaveToBuffer(char* buffer, int capacity);
    char* LoadFromBuffer(char* buffer, int capacity);
    int GetSaveBufferSize();
    void AwardBonusCars();
    FECarRecord* GetCarRecordByHandle(unsigned int handle);
    FECustomizationRecord* GetCustomizationRecordByHandle(unsigned char handle);
    FECareerRecord* GetCareerRecordByHandle(unsigned char handle);
    FECarRecord* CreateNewCustomCar(unsigned int fromCar);
    void DeleteCustomCar(unsigned int handle);
    void DeleteCareerCar(unsigned int handle, bool was_sold);
    FECarRecord* CreateNewPresetCar(const char* preset_name);
    FECarRecord* CreateNewCareerCar(unsigned int fromCar);

    FECarRecord* AwardRivalCar(unsigned int preset);
    bool CanCreateNewCarRecord();
    bool CanCreateNewCustomizationRecord();
    bool IsBonusCar(const char* preset_name);
    FECarRecord* GetRandomCar(int FilterBits);
    void BuildRideForPlayer(unsigned int car, int player, RideInfo* ride);
    int GetNumQuickRaceCars();
    int GetNumCareerCars();
    int GetNumAvailableCareerCars();
    FECarRecord* GetCheapestEarliestReleaseImpoundCar(FECarRecord* selected_car);
    bool WriteRecordIntoPhysics(unsigned int handle, Attrib::Gen::pvehicle& attributes);
    void WritePhysicsIntoRecord(unsigned int car, const Attrib::Gen::pvehicle& attributes);
    void SetCarToPreset(unsigned int handle, PresetCar* preset);
    unsigned short GetNumInfraction(GInfractionManager::InfractionType type, bool get_unserved);
    unsigned short GetNumInfractionsOnCar(unsigned int car_handle, bool get_unserved);
    unsigned int GetTotalNumInfractions(bool get_unserved);
    unsigned int GetTotalBounty();
    unsigned int GetTotalEvadedPursuits();
    unsigned int GetTotalBustedPursuits();
    unsigned int GetNumImpoundedCars();
    unsigned int GetPreferedCarName();
    unsigned int GetTotalFines(bool get_unserved);
    unsigned int GetNumCareerCarsWithARecord();
    class MyCallback
    {
    public:
        virtual ~MyCallback();
        virtual unsigned int Callback(const FECareerRecord& record) const = 0;
    };
private:
    FECarRecord* CreateCar(unsigned int fromCar, int filter);
    bool DeleteCar(unsigned int handle, unsigned int filter, bool was_sold);
    void DeleteAllCars();
    int GetNumCars(unsigned int filter);
    void DeleteAllCustomizations();
    void DeleteAllCareerRecords();
    FECarRecord* CreateNewCarRecord();
    FECustomizationRecord* CreateNewCustomizationRecord();
    FECareerRecord* CreateNewCareerRecord();
    unsigned int ForAllCareerRecordsSum(const MyCallback& callback);
    void BackupSoldCarHistory(unsigned char sold_car);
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

inline bool FECarRecord::IsValid() { return Handle != FE_CAR_INVALID_HANDLE; }

inline bool FECarRecord::IsCustomized() { return Customization != FE_RECORD_INVALID_HANDLE; }

inline FEPlayerCarDB::MyCallback::~MyCallback()
{}

enum POVTypes;
POVTypes GetPOVTypeFromPlayerCamera(ePlayerSettingsCameras camera);
bool IsPlayerCameraSelectable(POVTypes camera);

inline const Physics::Tunings* FECustomizationRecord::GetTunings() const { return &Tunings[ActiveTuning]; }

inline void FECustomizationRecord::SetTuning(Physics::Tunings::Path id,float value) { Tunings[ActiveTuning].Value[id]=value; }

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

extern unsigned int* gameplayIntegerAllocation;
inline void FECareerRecord::TweakBounty(unsigned int bounty)
{
    Bounty = bounty / *gameplayIntegerAllocation;
}

inline FECarRecord::FECarRecord()
{
    FEKey = 0;
    VehicleKey = 0;
    Handle = FE_CAR_INVALID_HANDLE;
    Customization = FE_RECORD_INVALID_HANDLE;
    CareerHandle = FE_RECORD_INVALID_HANDLE;
    FilterBits = 0;
}

inline unsigned short FEInfractionsData::NumInfractions() const
{ return static_cast<unsigned short>(OffRoad + Resist + Damage + HitAndRun + Assault + Reckless + Racing + Speeding); }

inline int FEPlayerCarDB::GetNumCareerCars()
{ return GetNumCars(FE_CAR_CAREER_FILTER_UINT); }

inline bool FEImpoundData::NotifyBusted()
{
    ++TimesBusted;
    EvadeCount = 0;
    if (TimesBusted >= MaxBusted)
        return true;
    return false;
}

inline char* FEPlayerCarDB::LoadFromBuffer(char* buffer, int capacity )
{ std::memcpy(this, buffer, sizeof(*this)); return buffer + sizeof(*this); }

inline char* FEPlayerCarDB::SaveToBuffer(char* buffer, int capacity )
{ std::memcpy(buffer, this, sizeof(*this)); return buffer + sizeof(*this); }
