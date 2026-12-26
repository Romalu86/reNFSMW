#include "../../../Identifiers/Events.hpp"
#include "../../../Identifiers/MenuObjects.hpp"
#include "../../../Identifiers/MenuText.hpp"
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

unsigned int CalcLanguageHash(const char* prefix,GRaceParameters* pRaceParams);
char* GetLocalizedString(unsigned int string_label);

class GRuntimeInstance;
class GRaceParameters;
namespace nsEngageEventDialog
{
class EngageEventDialog : public MenuScreen
{
public:
    EngageEventDialog(ScreenConstructorData* sd);
    ~EngageEventDialog() ;
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
private:
    const char* GetEventTypeName(GRaceParameters* gRaceParameters);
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
    FEngSetTextureHash(FEngFindImage(currentPackageName,FE_KEY_ENGAGE_EVENT_ICON),hash);
    currentPackageName = GetPackageName();
    raceType = parms->GetRaceType();
    hash = FEDatabase->GetRaceNameHash(raceType);
    FEngSetLanguageHash(currentPackageName,FE_KEY_EVENT_NAME,hash);
    currentPackageName = GetPackageName();
    hash = CalcLanguageHash("TRACKNAME_",parms);
    FEngSetLanguageHash(currentPackageName,FE_KEY_TRACK_NAME,hash);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,FE_KEY_ENGAGE_EVENT_LAPS,"%d",parms->GetNumLaps());

    const char* distUnits;
    bool kph = FEDatabase->GetGameplaySettings()->SpeedoUnits == 1;
    if (kph) distUnits = GetLocalizedString(FE_KEY_HUD_KMS);
    else distUnits = GetLocalizedString(FE_KEY_HUD_MILES);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,FE_KEY_ENGAGE_EVENT_DISTANCE,"%$0.1f %s",
             static_cast<double>(parms->GetRaceLengthMeters()) / (kph ? 1000.0f : 1609.3399658203125f),distUnits);
    hash = parms->GetCopsEnabled() ? FE_KEY_COMMON_MAXIMUM : FE_KEY_COMMON_MINIMUM;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_ENGAGE_EVENT_TITLE,hash);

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
        char dialogText[64];
        t.PrintToString(dialogText,0);
        FEPrintf(GetPackageName(),FE_KEY_ENGAGE_EVENT_VALUE,"%s",dialogText);
    }
    else
    {
        currentPackageName = GetPackageName();
        FEPrintf(currentPackageName,FE_KEY_ENGAGE_EVENT_VALUE,"%s",GetLocalizedString(FE_TEXT_CAPTION));
    }

    const char* speedUnits;
    float avg_speed,top_speed;
    if (FEDatabase->GetGameplaySettings()->SpeedoUnits == 1)
    {
        speedUnits = GetLocalizedString(FE_KEY_HUD_KMH);
        avg_speed = static_cast<float>(info->mAverageSpeed) * 3.5999999046325684f;
        top_speed = static_cast<float>(info->mTopSpeed) * 3.5999999046325684f;
    }
    else
    {
        speedUnits = GetLocalizedString(FE_KEY_HUD_MPH);
        avg_speed = static_cast<float>(info->mAverageSpeed) * 2.236989974975586f;
        top_speed = static_cast<float>(info->mTopSpeed) * 2.236989974975586f;
    }
    FEPrintf(GetPackageName(),FE_KEY_ENGAGE_AVERAGE_SPEED,"%$0.0f %s",avg_speed,speedUnits);
    FEPrintf(GetPackageName(),FE_KEY_ENGAGE_TOP_SPEED,"%$0.0f %s",top_speed,speedUnits);
    currentPackageName = GetPackageName();
    FEPrintf(currentPackageName,FE_KEY_ENGAGE_CASH_REWARD,"%$0.0f",parms->GetCashValue());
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
    MAcceptEnterCareerEvent().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
}

void EngageEventDialog::NotifyTheGameDeclineEvent()
{
    MDeclineEnterCareerEvent().Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
}

void EngageEventDialog::NotificationMessage(unsigned int msg, FEObject* obj, unsigned int param1 , unsigned int param2 )
{
    if (msg == FE_KEY_INPUT_NOTIFICATION) MapStreamer->UpdateAnimation();
    else if (msg == FE_KEY_PAD_BACK)
    {
        NotifyTheGameDeclineEvent();
        cFEng::Get()->QueuePackagePop(0);
    }
    else if (msg == FE_KEY_BUTTON_PRESSED)
    {
        if (obj->NameHash == FE_KEY_ACCEPT_EVENT)
        {
            NotifyTheGameAcceptEvent();
            cFEng::Get()->QueuePackagePop(0);
        }
        else if (obj->NameHash == FE_KEY_DECLINE_EVENT)
        {
            NotifyTheGameDeclineEvent();
            cFEng::Get()->QueuePackagePop(0);
        }
    }
}
}
