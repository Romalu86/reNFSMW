#pragma once

class GInfractionManager
{
    friend struct VehicleFamilyBindings;
    friend struct CopManagerBindings;
public:
    enum InfractionType
    {
        kInfraction_Speeding = 1,
        kInfraction_Racing = 2,
        kInfraction_Reckless = 4,
        kInfraction_Assault = 8,
        kInfraction_HitAndRun = 16,
        kInfraction_Damage = 32,
        kInfraction_Resist = 64,
        kInfraction_OffRoad = 128
    };
    static void Init();
    static void Shutdown();
    static GInfractionManager& Get() { return *mObj; }
    static bool Exists();
    void ClearInfractions()
    {
        mInfractions = 0;
        mNumThisPursuit = 0;
        mSpeeding = false;
        mDrivingRecklessly = false;
        mRacing = false;
    }
    void PursuitStarted();
    void ReportResistingArrest() { ReportInfraction(kInfraction_Resist); }
    void ReportSpeeding(bool speeding)
    {
        if (speeding && !mSpeeding)
            ReportInfraction(kInfraction_Speeding);
        mSpeeding = speeding;
    }
    void ReportRecklessDriving(bool reckless)
    {
        if (reckless && !mDrivingRecklessly)
            ReportInfraction(kInfraction_Reckless);
        mDrivingRecklessly = reckless;
    }
    void ReportRacing(bool racing)
    {
        if (racing && !mRacing)
            ReportInfraction(kInfraction_Racing);
        mRacing = racing;
    }
    void ReportAssaultingPoliceOfficer() { ReportInfraction(kInfraction_Assault); }
    void ReportHitAndRun() { ReportInfraction(kInfraction_HitAndRun); }
    void ReportDamageToProperty() { ReportInfraction(kInfraction_Damage); }
    void ReportDrivingOffRoadWay() { ReportInfraction(kInfraction_OffRoad); }
    float GetRecklessSpeedThreshold() { return 89.4f; }
    float GetSpeedLimit() { return 80.5f; }
    float GetRacingSpeedLimit() { return 67.0f; }
    unsigned int GetInfractions() { return mInfractions; }
    bool DidInfractionOccur(InfractionType infraction);
    unsigned int GetNumInfractions();
private:
    GInfractionManager();
    ~GInfractionManager();
    void ReportInfraction(InfractionType infraction);
    static GInfractionManager* mObj;
    unsigned int mInfractions;
    unsigned int mNumThisPursuit;
    bool mSpeeding;
    bool mDrivingRecklessly;
    bool mRacing;
};

#if defined(_M_IX86) || defined(__i386__)
static_assert(sizeof(GInfractionManager) == 12, "PC GInfractionManager layout");
#endif
