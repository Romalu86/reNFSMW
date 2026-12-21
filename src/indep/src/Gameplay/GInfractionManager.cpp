#include "GInfractionManager.h"
#include "GManager.h"
#include "GRaceStatus.h"
#include "../Main/Event.h"

// Original declaration also owned by Generated/Events/EReportInfraction.cpp.
// Its constructor is already restored; this declaration adds no source credit.
class EReportInfraction : public Event
{
public:
    struct StaticData : public Event::StaticData { GInfractionManager::InfractionType fInfraction; };
    EReportInfraction(GInfractionManager::InfractionType pInfraction);
    virtual ~EReportInfraction();
    virtual const char* GetEventName() const;
private:
    GInfractionManager::InfractionType fInfraction;
};

// PC005FDDA0; pursuit-race evaluation occurs even when already roaming.
void GInfractionManager::ReportInfraction(InfractionType infraction)
{
    if (!GRaceStatus::Exists()) return;
    bool roaming=GRaceStatus::Get().GetPlayMode()==GRaceStatus::kPlayMode_Roaming;
    bool pursuitRace=GRaceStatus::Get().GetRaceParameters() &&
        GRaceStatus::Get().GetRaceParameters()->GetIsPursuitRace();
    if (roaming || pursuitRace)
    {
        if (!(mInfractions&infraction))
        {
            mInfractions|=infraction;
            new EReportInfraction(infraction);
            GManager::Get().TrackValue("total_infractions",static_cast<int>(GetNumInfractions()));
        }
        ++mNumThisPursuit;
    }
}

#pragma bss_seg(".bss$276")
GInfractionManager* GInfractionManager::mObj;
#pragma bss_seg(MW_ZERO_SECTION)

GInfractionManager::GInfractionManager()
    : mInfractions(0), mNumThisPursuit(0), mSpeeding(false),
      mDrivingRecklessly(false), mRacing(false)
{
}

GInfractionManager::~GInfractionManager()
{
}

void GInfractionManager::Init()
{
    mObj = new (__FILE__, __LINE__) GInfractionManager;
}

void GInfractionManager::Shutdown()
{
    delete mObj;
    mObj = 0;
}

void GInfractionManager::PursuitStarted()
{
    ClearInfractions();
}

unsigned int GInfractionManager::GetNumInfractions()
{
    unsigned int flags = mInfractions;
    unsigned int count = 0;
    while (flags)
    {
        count += flags & 1;
        flags >>= 1;
    }
    return count;
}

bool GInfractionManager::DidInfractionOccur(InfractionType infraction)
{
    if ((mInfractions & infraction) != 0)
        return true;
    return false;
}
