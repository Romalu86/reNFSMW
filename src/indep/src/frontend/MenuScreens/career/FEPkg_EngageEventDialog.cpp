#include "../common/FEMenuScreen.hpp"
#include "../safehouse/quickrace/uiTrackMapStreamer.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../../feng/FEObject.h"
#include "../../../Gameplay/GRaceDatabase.h"
#include "../../../misc/Timer.hpp"
#include "../../../Generated/Messages/MAcceptEnterCareerEvent.h"
#include "../../../Generated/Messages/MDeclineEnterCareerEvent.h"
#include "../../../../bware/inc/bware.hpp"

unsigned int CalcLanguageHash(const char*,GRaceParameters*);
char* GetLocalizedString(unsigned int);

class GRuntimeInstance;
class GRaceParameters;
namespace nsEngageEventDialog
{
class EngageEventDialog : public MenuScreen
{
public:
    EngageEventDialog(ScreenConstructorData*);
    ~EngageEventDialog() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
private:
    const char* GetEventTypeName(GRaceParameters*);
    void NotifyTheGameAcceptEvent();
    void NotifyTheGameDeclineEvent();
    void NotifyTheGameButton3();
    GRuntimeInstance* mpRaceActivity;
    UITrackMapStreamer* MapStreamer;
    FEMultiImage* TrackMap;
};

EngageEventDialog::EngageEventDialog(ScreenConstructorData* sd)
    : MenuScreen(sd),mpRaceActivity(reinterpret_cast<GRuntimeInstance*>(sd->Arg)),MapStreamer(0)
{
    GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromActivity(reinterpret_cast<GActivity*>(mpRaceActivity));
    const char* currentPackageName = GetPackageName();
    GRace::Type raceType = parms->GetRaceType();
    unsigned int hash = FEDatabase->GetRaceIconHash(raceType);
    FEngSetTextureHash(FEngFindImage(currentPackageName,0xAD9E232Au),hash);
    currentPackageName = GetPackageName();
    raceType = parms->GetRaceType();
    hash = FEDatabase->GetRaceNameHash(raceType);
    FEngSetLanguageHash(currentPackageName,0xA01B9361u,hash);
    currentPackageName = GetPackageName();
    hash = CalcLanguageHash("TRACKNAME_",parms);
    FEngSetLanguageHash(currentPackageName,0xF601F2D4u,hash);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,0x644AB208u,"%d",parms->GetNumLaps());

    const char* distUnits;
    bool kph = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    if (kph) distUnits = GetLocalizedString(0x8569A26Au);
    else distUnits = GetLocalizedString(0x867DCFD9u);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,0xBCE13923u,"%$0.1f %s",
             static_cast<double>(parms->GetRaceLengthMeters()) / (kph ? 1000.0f : 1609.3399658203125f),distUnits);
    hash = parms->GetCopsEnabled() ? 0x61D1C5A5u : 0x73C615A3u;
    FEngSetLanguageHash(GetPackageName(),0x762F1D7Au,hash);

    GRaceDatabase* database = &GRaceDatabase::Get();
    unsigned int eventHash = parms->GetEventHash();
    GRaceSaveInfo* info = database->GetScoreInfo(eventHash);
    if (parms->GetRaceType() == static_cast<GRace::Type>(0) ||
        parms->GetRaceType() == static_cast<GRace::Type>(1) ||
        parms->GetRaceType() == static_cast<GRace::Type>(2) ||
        parms->GetRaceType() == static_cast<GRace::Type>(3) ||
        parms->GetRaceType() == static_cast<GRace::Type>(4))
    {
        Timer t(info->mHighScores.mBestTime);
        char buf[64];
        t.PrintToString(buf,0);
        FEPrintf(GetPackageName(),0x8FD41BB4u,"%s",buf);
    }
    else
    {
        currentPackageName = GetPackageName();
        FEPrintf(currentPackageName,0x8FD41BB4u,"%s",GetLocalizedString(0x472AA00Au));
    }

    const char* speedUnits;
    float avg_speed,top_speed;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits == 1)
    {
        speedUnits = GetLocalizedString(0x8569A25Fu);
        avg_speed = static_cast<float>(info->mAverageSpeed) * 3.5999999046325684f;
        top_speed = static_cast<float>(info->mTopSpeed) * 3.5999999046325684f;
    }
    else
    {
        speedUnits = GetLocalizedString(0x8569AB44u);
        avg_speed = static_cast<float>(info->mAverageSpeed) * 2.236989974975586f;
        top_speed = static_cast<float>(info->mTopSpeed) * 2.236989974975586f;
    }
    FEPrintf(GetPackageName(),0x35D1AB83u,"%$0.0f %s",avg_speed,speedUnits);
    FEPrintf(GetPackageName(),0xDE9145FBu,"%$0.0f %s",top_speed,speedUnits);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,0x45276F1Fu,"%$0.0f",parms->GetCashValue());
    currentPackageName = GetPackageName();
    TrackMap = static_cast<FEMultiImage*>(FEngFindObject(currentPackageName,FEngHashString("TRACK_MAP")));
    MapStreamer = ::new ("MapStreamer", 0) UITrackMapStreamer();
    MapStreamer->Init(parms,TrackMap,0,0);
}

EngageEventDialog::~EngageEventDialog()
{
    if (MapStreamer) delete MapStreamer;
    MapStreamer = 0;
}

void EngageEventDialog::NotifyTheGameAcceptEvent()
{
    MAcceptEnterCareerEvent().Post(UCrc32(0x20D60DBFu));
}

void EngageEventDialog::NotifyTheGameDeclineEvent()
{
    MDeclineEnterCareerEvent().Post(UCrc32(0x20D60DBFu));
}

void EngageEventDialog::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1 , unsigned int param2 )
{
    if (msg == 0xC98356BAu) MapStreamer->UpdateAnimation();
    else if (msg == 0x911AB364u)
    {
        NotifyTheGameDeclineEvent();
        cFEng::Get()->QueuePackagePop(0);
    }
    else if (msg == 0x0C407210u)
    {
        if (obj->NameHash == 0xD72F002Au)
        {
            NotifyTheGameAcceptEvent();
            cFEng::Get()->QueuePackagePop(0);
        }
        else if (obj->NameHash == 0x694B896Eu)
        {
            NotifyTheGameDeclineEvent();
            cFEng::Get()->QueuePackagePop(0);
        }
    }
}
}
