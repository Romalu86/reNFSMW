#pragma once
class RideInfo;
class GarageMainScreen;
enum eSetRideInfoReasons { SET_RIDE_INFO_REASON_VINYL=0,SET_RIDE_INFO_REASON_LOAD_CAR=1,SET_RIDE_INFO_REASON_CATCHALL=2 };
enum eCarViewerWhichCar { eCARVIEWER_PLAYER1_CAR=0,eCARVIEWER_PLAYER2_CAR=1 };
class CarViewer
{
public:
    static RideInfo* GetRideInfo(eCarViewerWhichCar);
    static void SetRideInfo(RideInfo*,eSetRideInfoReasons,eCarViewerWhichCar);
    static void HideAllCars();static void ShowAllCars();static void ShowCarScreen();static void UnshowCarScreen();
    static void CancelCarLoad(eCarViewerWhichCar);
    static bool haveLoadedOnce;
private:
    static GarageMainScreen* FindWhichScreenToUpdate(eCarViewerWhichCar);
    static RideInfo* FindWhichRideInfoToUpdate(eCarViewerWhichCar);
};
