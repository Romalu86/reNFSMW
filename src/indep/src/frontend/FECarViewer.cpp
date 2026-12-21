#include "FECarViewer.hpp"
#include "fenginterfaces/FEngInterface.hpp"
#include "FEPackageManager.hpp"
#include "menuscreens/safehouse/FEPkg_GarageMain.hpp"

// Sole native ride owner009BA088. CRT0088DAA0 calls the same default Init;
// the four scalar arguments are supplied by RideInfo's existing constructor.
RideInfo TopOrFullScreenRide;
eSetRideInfoReasons TopOrFullScreenLoadingReason=SET_RIDE_INFO_REASON_VINYL;
static_assert(sizeof(RideInfo)==0x310,"Native viewer ride copy extent");

class RideInfo;class GarageMainScreen;


void CarViewer::HideAllCars()
{
    cFEng::Get()->QueueGameMessage(0x0AD4BBDCu,"GarageMain.fng",255);
}

void CarViewer::ShowAllCars()
{
    cFEng::Get()->QueueGameMessage(0x18883F75u,"GarageMain.fng",255);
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

// Original CPP-local source boundary, completely inlined in both native consumers.
GarageMainScreen* CarViewer::FindWhichScreenToUpdate(eCarViewerWhichCar which_car )
{
    if (cFEng::Get()->IsPackagePushed("GarageMain.fng"))
        return static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    return 0;
}

// PC 007A9DB0; native single-screen build ignores which_car.
void CarViewer::SetRideInfo(RideInfo* ride, eSetRideInfoReasons reason, eCarViewerWhichCar which_car)
{
    GarageMainScreen* screen = FindWhichScreenToUpdate(which_car);
    TopOrFullScreenRide = *ride;
    TopOrFullScreenLoadingReason = reason;
    if (screen)
        screen->SetRideInfo(&TopOrFullScreenRide, reason);
}

// PC 007A9E10; absence of a null guard is intentional and matches native behavior.
void CarViewer::CancelCarLoad(eCarViewerWhichCar which_car)
{
    FindWhichScreenToUpdate(which_car)->CancelCarLoad();
}

// Native single-screen PC build retains the original unused which_car parameter.
RideInfo* CarViewer::GetRideInfo(eCarViewerWhichCar which_car )
{
    return &TopOrFullScreenRide;
}

// Original static member; native zero-initialized storage009B9E64.
bool CarViewer::haveLoadedOnce=false;
