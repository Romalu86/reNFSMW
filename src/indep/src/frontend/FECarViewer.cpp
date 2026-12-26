#include "../Identifiers/FrontEnd.hpp"
#include "FECarViewer.hpp"
#include "fenginterfaces/FEngInterface.hpp"
#include "FEPackageManager.hpp"
#include "menuscreens/safehouse/FEPkg_GarageMain.hpp"

RideInfo TopOrFullScreenRide;
eSetRideInfoReasons TopOrFullScreenLoadingReason=SET_RIDE_INFO_REASON_VINYL;

class RideInfo;class GarageMainScreen;

void CarViewer::HideAllCars()
{
    cFEng::Get()->QueueGameMessage(FE_MSG_HIDE_ALL_CARS,"GarageMain.fng",255);
}

void CarViewer::ShowAllCars()
{
    cFEng::Get()->QueueGameMessage(FE_MSG_SHOW_ALL_CARS,"GarageMain.fng",255);
}

void CarViewer::ShowCarScreen()
{
    if(!cFEng::Get()->IsPackagePushed("GarageMain.fng")) cFEng::Get()->PushNoControlPackage("GarageMain.fng",static_cast<FE_PACKAGE_PRIORITY>(100));
}

void CarViewer::UnshowCarScreen()
{
    if(cFEng::Get()->IsPackagePushed("GarageMain.fng")) cFEng::Get()->PopNoControlPackage("GarageMain.fng");
}

extern RideInfo TopOrFullScreenRide;
extern eSetRideInfoReasons TopOrFullScreenLoadingReason;

GarageMainScreen* CarViewer::FindWhichScreenToUpdate(eCarViewerWhichCar which_car )
{
    if (cFEng::Get()->IsPackagePushed("GarageMain.fng"))
        return static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    return 0;
}

void CarViewer::SetRideInfo(RideInfo* ride, eSetRideInfoReasons reason, eCarViewerWhichCar which_car)
{
    GarageMainScreen* screen = FindWhichScreenToUpdate(which_car);
    TopOrFullScreenRide = *ride;
    TopOrFullScreenLoadingReason = reason;
    if (screen)
        screen->SetRideInfo(&TopOrFullScreenRide, reason);
}

void CarViewer::CancelCarLoad(eCarViewerWhichCar which_car)
{
    FindWhichScreenToUpdate(which_car)->CancelCarLoad();
}

RideInfo* CarViewer::GetRideInfo(eCarViewerWhichCar which_car )
{
    return &TopOrFullScreenRide;
}

bool CarViewer::haveLoadedOnce=false;
