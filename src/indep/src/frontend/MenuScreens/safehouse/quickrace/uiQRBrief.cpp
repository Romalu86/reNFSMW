#include "../../../../Identifiers/Menus.hpp"
#include "../../../FECarViewer.hpp"
#include "uiQRBrief.hpp"
#include "../FEPkg_GarageMain.hpp"
#include "../../../database/FEDatabase.hpp"
#include "../../../fenginterfaces/FEngInterface.hpp"
#include "../../../fenginterfaces/FEngInterfaceFEImages.hpp"
#include "../../../../ecstasy/Texture.hpp"
#include "../../../../generated/attribsys/classes/pvehicle.h"
#include "../../../../generated/attribsys/classes/frontend.h"
#include "../../../../physics/PhysicsInfo.hpp"
#include "../../../../physics/PhysicsUpgrades.hpp"
#include "../../../../eaxsound/EAXSound.hpp"
#include "../../../../../bware/inc/bware.hpp"
char* GetLocalizedString(unsigned int string_label);bool DoesStringExist(unsigned int label);
int FEngMapJoyParamToJoyport(int feng_param);

#include "../../../RaceStarter.hpp"
#include "../../../careers/UnlockSystem.hpp"
#include <new>

UIQRBrief::UIQRBrief(ScreenConstructorData* data)
    :MenuScreen(data),FilteredCarsList(),pSelectedCar(0),FilteredTracksList(),pSelectedTrack(0),raceSettings(0),randomCount(0),AccelerationSlider(),TopSpeedSlider(),HandlingSlider()
{
    Setup();raceSettings.CopsOn=false;
    AccelerationSlider.Init(GetPackageName(),"ACCELERATION",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    TopSpeedSlider.Init(GetPackageName(),"TOPSPEED",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
    HandlingSlider.Init(GetPackageName(),"HANDLING",0.0f,1.0f,0.0f,0.0f,0.0f,160.0f);
}

UIQRBrief::~UIQRBrief() {}

void UIQRBrief::Setup()
{
    FilteredCarsList.DeleteAllElements();
    FEPlayerCarDB* cars = FEDatabase->GetPlayerCarStable(0);
    int bin = FEDatabase->GetCareerSettings()->CurrentBin;
    for (int i = 0; i < 200; ++i)
    {
        FECarRecord* car = cars->GetCarByIndex(i);
        if (car->Handle == FE_CAR_INVALID_HANDLE || !car->MatchesFilter(FE_KEY_QUICK_RACE_CAR_FILTER)) continue;
        Attrib::Gen::frontend attributes(car->FEKey, 0, 0);
        int unlockedAt = attributes.UnlockedAt();
        if (unlockedAt < bin - 1 || unlockedAt > bin + 3 || attributes.GetCollection() == FE_KEY_QUICK_RACE_EXCLUDED_COLLECTION) continue;
        void* memory = ::operator new[](sizeof(SelectableCar));
        SelectableCar* selected = memory ? ::new(memory) SelectableCar(car->Handle, false) : 0;
        FilteredCarsList.bList::AddTail(selected);
    }
    for (unsigned int i = 0; i < GRaceDatabase::Get().GetRaceCount(); ++i)
    {
        GRaceParameters* race = GRaceDatabase::Get().GetRaceParameters(i);
        if (race->GetRaceType() == static_cast<GRace::Type>(8) ||
            race->GetRaceType() == static_cast<GRace::Type>(9) ||
            race->GetRaceType() == static_cast<GRace::Type>(10) ||
            race->GetRaceType() == static_cast<GRace::Type>(-1) ||
            race->GetRaceType() == static_cast<GRace::Type>(4)) continue;
        if (race->GetEventHash() == Attrib::StringHash32("19.8.31")) continue;
        if (!UnlockSystem::IsEventAvailable(race->GetEventHash())) continue;
        if (!UnlockSystem::IsTrackUnlocked(UNLOCK_QUICK_RACE, race->GetEventHash(), 0)) continue;
        void* memory = ::operator new[](sizeof(SelectableTrack));
        SelectableTrack* selected = memory ? ::new(memory) SelectableTrack(race, true, 0) : 0;
        FilteredTracksList.bList::AddTail(selected);
    }
    cFEng::Get()->QueueGameMessage(FE_MSG_PAD_BUTTON5, GetPackageName(), FE_MSG_ALL_PLAYERS_UINT);
}

SelectableCar* UIQRBrief::GetRandomCar()
{
    int size=FilteredCarsList.CountElements();
    return static_cast<SelectableCar*>(FilteredCarsList.GetNode(bRandom(size)));
}

SelectableTrack* UIQRBrief::GetRandomTrack()
{
    int size=FilteredTracksList.CountElements();
    return static_cast<SelectableTrack*>(FilteredTracksList.GetNode(bRandom(size)));
}

void UIQRBrief::UpdateSliders()
{
    Physics::Info::Performance performance;
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    FECarRecord* car_record=stable->GetCarRecordByHandle(pSelectedCar->mHandle);
    Attrib::Gen::pvehicle pvehicle(car_record->VehicleKey,0,0);
    unsigned char customization=car_record->Customization;
    if(customization!=255) stable->GetCustomizationRecordByHandle(customization)->WriteRecordIntoPhysics(pvehicle);
    Physics::Info::EstimatePerformance(pvehicle,performance);
    AccelerationSlider.SetValue(performance.Acceleration);AccelerationSlider.SetPreviewValue(performance.Acceleration);AccelerationSlider.Draw();
    TopSpeedSlider.SetValue(performance.TopSpeed);TopSpeedSlider.SetPreviewValue(performance.TopSpeed);TopSpeedSlider.Draw();
    HandlingSlider.SetValue(performance.Handling);HandlingSlider.SetPreviewValue(performance.Handling);HandlingSlider.Draw();
}

void UIQRBrief::RefreshHeader()
{
    FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
    FECarRecord* car_record=stable->GetCarRecordByHandle(pSelectedCar->mHandle);
    unsigned int logo=car_record->GetManuLogoHash();const char* package;
    if (GetTextureInfo(logo,0,0))
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_KEY_QUICK_RACE_LOGO),logo);
    else {
        package=GetPackageName();
        FEngSetTextureHash(FEngFindImage(package,FE_KEY_QUICK_RACE_LOGO),FEHashUpper("GENERICPLACEHOLDER"));
    }
    logo=car_record->GetLogoHash();
    if (GetTextureInfo(logo,0,0))
        FEngSetTextureHash(FEngFindImage(GetPackageName(),FE_CUSTOM_CAR_BADGE),logo);
    else {
        package=GetPackageName();
        FEngSetTextureHash(FEngFindImage(package,FE_CUSTOM_CAR_BADGE),FEHashUpper("GENERICPLACEHOLDER"));
    }
    GRaceParameters* track=pSelectedTrack->pRaceParams;
    package=GetPackageName();GRace::Type type=track->GetRaceType();
    unsigned int hash=FEDatabase->GetRaceNameHash(type);FEngSetLanguageHash(package,FE_KEY_OPTION01,hash);
    package=GetPackageName();type=track->GetRaceType();hash=FEDatabase->GetRaceIconHash(type);
    FEngSetTextureHash(FEngFindImage(package,FE_ICON_SPRINT),hash);
    hash=CalcLanguageHash("TRACKNAME_",track);
    if(DoesStringExist(hash)) FEngSetLanguageHash(GetPackageName(),FE_KEY_OPTION02,hash);
    else { package=GetPackageName();const char* id=track->GetEventID();FEPrintf(package,FE_KEY_OPTION02,id); }
    const char* suffix;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
        suffix=GetLocalizedString(FE_KEY_HUD_KMS);
    else
        suffix=GetLocalizedString(FE_KEY_HUD_MILES);
    package=GetPackageName();
    FEPrintf(package,FE_KEY_OPTION03,"%$0.1f %s",track->GetRaceLengthMeters()*0.001f,suffix);
    switch (static_cast<int>(track->GetRaceType())) {
    case 1:
    case 3: FEPrintf(GetPackageName(),FE_KEY_OPTION04,"%d",raceSettings.NumLaps); break;
    default: FEPrintf(GetPackageName(),FE_KEY_OPTION04,"--"); break;
    }
    FEPrintf(GetPackageName(),FE_KEY_OPTION05,"%d",raceSettings.NumOpponents);
    switch(raceSettings.TrafficDensity) {
    case 1:hash=FE_KEY_COMMON_MINIMUM;break;case 2:hash=FE_KEY_COMMON_MODERATE;break;case 3:hash=FE_KEY_COMMON_MAXIMUM;break;case 0:hash=FE_KEY_COMMON_NONE;break;default:hash=0;break;
    }
    if(track->GetRaceType()==static_cast<GRace::Type>(0)||track->GetRaceType()==static_cast<GRace::Type>(2)) hash=FE_TEXT_NA_UPPER;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_OPTION06,hash);
    switch(raceSettings.AISkill) {
    case 0:hash=FE_TEXT_EASY;break;case 1:hash=FE_TEXT_MEDIUM;break;case 2:hash=FE_TEXT_HARD;break;default:hash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),FE_KEY_OPTION07,hash);
    if (raceSettings.CatchUp) hash=FE_KEY_COMMON_ON; else hash=FE_KEY_COMMON_OFF;
    FEngSetLanguageHash(GetPackageName(),FE_KEY_OPTION07,hash);
    UpdateSliders();
}

void UIQRBrief::NotificationMessage(unsigned int msg,FEObject* pobj ,unsigned int param1,unsigned int param2 )
{
    switch(msg) {
    case FE_KEY_PAD_BACK:cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);break;
    case FE_MSG_PAD_ACCEPT: {
        int port=FEngMapJoyParamToJoyport(param1);FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));break;
    }
    case FE_MSG_PAD_BUTTON5:
        pSelectedCar=GetRandomCar();pSelectedTrack=GetRandomTrack();randomCount=30;
        GarageMainScreen::GetInstance()->DisableCarRendering();
        cFEng::Get()->QueuePackageMessage(FE_CUSTOM_HIDE_CAR,0,0);
        FEngSetScript(GetPackageName(),FE_KEY_QUICK_RACE_BRIEF,FE_KEY_HIDE,true);break;
    case FE_KEY_EXIT_COMPLETE: {
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(FE_CAR_INTRO_HANDLE,0);
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record=stable->GetCarRecordByHandle(FE_CAR_INTRO_HANDLE);
        FECarRecord* from_car=stable->GetCarRecordByHandle(pSelectedCar->mHandle);*record=*from_car;
        record->FilterBits=FE_CAR_DEBUG_FILTER;
        FECustomizationRecord* customization=stable->GetCustomizationRecordByHandle(record->Customization);
        customization->WriteRideIntoRecord(CarViewer::GetRideInfo(eCARVIEWER_PLAYER1_CAR));
        Attrib::Gen::pvehicle car_physics(record->VehicleKey,0,0);
        int max_level=Physics::Upgrades::GetMaxLevel(car_physics,Physics::Upgrades::PUT_NOS);
        Physics::Upgrades::SetLevel(car_physics,Physics::Upgrades::PUT_NOS,max_level);
        customization->WritePhysicsIntoRecord(car_physics);
        GRaceParameters* parameters=pSelectedTrack->pRaceParams;
        GRaceCustom* race=GRaceDatabase::Get().AllocCustomRace(parameters);
        FEDatabase->FillCustomRace(race,&raceSettings);
        GRaceDatabase::Get().SetStartupRace(race,static_cast<GRace::Context>(0));
        GRaceDatabase::Get().FreeCustomRace(race);RaceStarter::StartRace();break;
    }
    case FE_KEY_INPUT_NOTIFICATION: {
        if(randomCount<=0) break;
        pSelectedCar=FilteredCarsList.GetNextCircular(pSelectedCar);pSelectedTrack=FilteredTracksList.GetNextCircular(pSelectedTrack);
        GRace::Type type=pSelectedTrack->pRaceParams->GetRaceType();
        FEDatabase->GetRandomRaceOptions(&raceSettings,type);RefreshHeader();--randomCount;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(UISND_QUICK_GAMBLE_BLIP));
        if(randomCount!=0) break;
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record=stable->GetCarRecordByHandle(pSelectedCar->mHandle);
        Attrib::Gen::frontend fe_attrib(record->FEKey,0,0);
        int bl_num=fe_attrib.UnlockedAt();
        if(bl_num<FEDatabase->GetCareerSettings()->CurrentBin) {
            FEngSetScript(GetPackageName(),FE_KEY_QUICK_RACE_BRIEF,FE_KEY_APPEAR,true);++bl_num;
            char rival_name_locdb[128];FEngSNPrintf(rival_name_locdb,128,"blacklist_rival_%02d_aka",bl_num);
            const char* package=GetPackageName();unsigned int hash=FEHashUpper(rival_name_locdb);
            const char* rival=GetLocalizedString(hash);const char* format=GetLocalizedString(FE_TEXT_UNLOCK_CAR_BY_DEFEATING_RIVAL);
            FEPrintf(package,FE_KEY_QUICK_RACE_BRIEF,format,rival,bl_num);
        }
        RideInfo ride;stable->BuildRideForPlayer(pSelectedCar->mHandle,0,&ride);ride.SetRandomPaint();ride.SetRandomParts();
        CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);break;
    }
    default:break;
    }
}
