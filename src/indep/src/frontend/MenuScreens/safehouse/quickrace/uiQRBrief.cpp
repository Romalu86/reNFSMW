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
char* GetLocalizedString(unsigned int);bool DoesStringExist(unsigned int);
int FEngMapJoyParamToJoyport(int);
// Original CPP-local static boundary; no instance/layout or body is credited.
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
        if (car->Handle == 0xFFFFFFFFu || !car->MatchesFilter(0xF0001)) continue;
        Attrib::Gen::frontend attributes(car->FEKey, 0, 0);
        int unlockedAt = attributes.UnlockedAt();
        if (unlockedAt < bin - 1 || unlockedAt > bin + 3 || attributes.GetCollection() == 0xC1C32DAFu) continue;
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
    cFEng::Get()->QueueGameMessage(0xC519BFC4u, GetPackageName(), 0xFFu);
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
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0x3E01AD1Du),logo);
    else {
        package=GetPackageName();
        FEngSetTextureHash(FEngFindImage(package,0x3E01AD1Du),FEHashUpper("GENERICPLACEHOLDER"));
    }
    logo=car_record->GetLogoHash();
    if (GetTextureInfo(logo,0,0))
        FEngSetTextureHash(FEngFindImage(GetPackageName(),0xB05DD708u),logo);
    else {
        package=GetPackageName();
        FEngSetTextureHash(FEngFindImage(package,0xB05DD708u),FEHashUpper("GENERICPLACEHOLDER"));
    }
    GRaceParameters* track=pSelectedTrack->pRaceParams;
    package=GetPackageName();GRace::Type type=track->GetRaceType();
    unsigned int hash=FEDatabase->GetRaceNameHash(type);FEngSetLanguageHash(package,0xB5154998u,hash);
    package=GetPackageName();type=track->GetRaceType();hash=FEDatabase->GetRaceIconHash(type);
    FEngSetTextureHash(FEngFindImage(package,0x2521E5EBu),hash);
    hash=CalcLanguageHash("TRACKNAME_",track);
    if(DoesStringExist(hash)) FEngSetLanguageHash(GetPackageName(),0xB5154999u,hash);
    else { package=GetPackageName();const char* id=track->GetEventID();FEPrintf(package,0xB5154999u,id); }
    const char* suffix;
    if(FEDatabase->GetGameplaySettings()->SpeedoUnits==1)
        suffix=GetLocalizedString(0x8569A26Au);
    else
        suffix=GetLocalizedString(0x867DCFD9u);
    package=GetPackageName();
    FEPrintf(package,0xB515499Au,"%$0.1f %s",track->GetRaceLengthMeters()*0.001f,suffix);
    switch (static_cast<int>(track->GetRaceType())) {
    case 1:
    case 3: FEPrintf(GetPackageName(),0xB515499Bu,"%d",raceSettings.NumLaps); break;
    default: FEPrintf(GetPackageName(),0xB515499Bu,"--"); break;
    }
    FEPrintf(GetPackageName(),0xB515499Cu,"%d",raceSettings.NumOpponents);
    switch(raceSettings.TrafficDensity) {
    case 1:hash=0x73C615A3u;break;case 2:hash=0xA2CCA838u;break;case 3:hash=0x61D1C5A5u;break;case 0:hash=0x8CDC3937u;break;default:hash=0;break;
    }
    if(track->GetRaceType()==static_cast<GRace::Type>(0)||track->GetRaceType()==static_cast<GRace::Type>(2)) hash=0x7F2F7AD6u;
    FEngSetLanguageHash(GetPackageName(),0xB515499Du,hash);
    switch(raceSettings.AISkill) {
    case 0:hash=0x61973E01u;break;case 1:hash=0x3747F6D0u;break;case 2:hash=0x6198E2EEu;break;default:hash=0;break;
    }
    FEngSetLanguageHash(GetPackageName(),0xB515499Eu,hash);
    if (raceSettings.CatchUp) hash=0x417B2604u; else hash=0x70DFE5C2u;
    FEngSetLanguageHash(GetPackageName(),0xB515499Eu,hash);
    UpdateSliders();
}


void UIQRBrief::NotificationMessage(unsigned int msg,FEObject* pobj ,unsigned int param1,unsigned int param2 )
{
    switch(msg) {
    case 0x911AB364u:cFEng::Get()->QueuePackageSwitch("MainMenu_Sub.fng",0,0,false);break;
    case 0x406415E3u: {
        int port=FEngMapJoyParamToJoyport(param1);FEDatabase->SetPlayersJoystickPort(0,static_cast<signed char>(port));break;
    }
    case 0xC519BFC4u:
        pSelectedCar=GetRandomCar();pSelectedTrack=GetRandomTrack();randomCount=30;
        GarageMainScreen::GetInstance()->DisableCarRendering();
        cFEng::Get()->QueuePackageMessage(0xA05A328Eu,0,0);
        FEngSetScript(GetPackageName(),0xFE8FDBF7u,0x0016A259u,true);break;
    case 0xE1FDE1D1u: {
        FEDatabase->GetQuickRaceSettings(static_cast<GRace::Type>(11))->SetSelectedCar(0x12345678u,0);
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record=stable->GetCarRecordByHandle(0x12345678u);
        FECarRecord* from_car=stable->GetCarRecordByHandle(pSelectedCar->mHandle);*record=*from_car;
        record->FilterBits=0x000F0020u;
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
    case 0xC98356BAu: {
        if(randomCount<=0) break;
        pSelectedCar=FilteredCarsList.GetNextCircular(pSelectedCar);pSelectedTrack=FilteredTracksList.GetNextCircular(pSelectedTrack);
        GRace::Type type=pSelectedTrack->pRaceParams->GetRaceType();
        FEDatabase->GetRandomRaceOptions(&raceSettings,type);RefreshHeader();--randomCount;
        g_pEAXSound->PlayUISoundFX(static_cast<eMenuSoundTriggers>(0x8B));
        if(randomCount!=0) break;
        FEPlayerCarDB* stable=FEDatabase->GetPlayerCarStable(0);
        FECarRecord* record=stable->GetCarRecordByHandle(pSelectedCar->mHandle);
        Attrib::Gen::frontend fe_attrib(record->FEKey,0,0);
        int bl_num=fe_attrib.UnlockedAt();
        if(bl_num<FEDatabase->GetCareerSettings()->CurrentBin) {
            FEngSetScript(GetPackageName(),0xFE8FDBF7u,0x5079C8F8u,true);++bl_num;
            char rival_name_locdb[128];FEngSNPrintf(rival_name_locdb,128,"blacklist_rival_%02d_aka",bl_num);
            const char* package=GetPackageName();unsigned int hash=FEHashUpper(rival_name_locdb);
            const char* rival=GetLocalizedString(hash);const char* format=GetLocalizedString(0x4EF2A115u);
            FEPrintf(package,0xFE8FDBF7u,format,rival,bl_num);
        }
        RideInfo ride;stable->BuildRideForPlayer(pSelectedCar->mHandle,0,&ride);ride.SetRandomPaint();ride.SetRandomParts();
        CarViewer::SetRideInfo(&ride,SET_RIDE_INFO_REASON_LOAD_CAR,eCARVIEWER_PLAYER1_CAR);break;
    }
    default:break;
    }
}
