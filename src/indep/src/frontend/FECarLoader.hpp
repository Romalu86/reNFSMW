#pragma once
#include "../world/CarInfo.hpp"

class GarageCarLoader
{
public:
    ~GarageCarLoader();
    bool IsThereALoadingRideInfo();bool IsThereACurrentRideInfo();bool HasSwitched();
    RideInfo* GetLoadingRideInfo();RideInfo* GetCurrentRideInfo();
    void Switch();void CancelCarLoad();void LoadRideInfo(RideInfo* ride_info);void Update();
private:
    GarageCarLoader();void Init();void CleanUp();

    friend void InitGarageCarLoaders();friend void CleanUpGarageCarLoaders();
    friend GarageCarLoader* GetGarageCarLoader();
    friend class GarageMainScreen;
    RideInfo LoadingRideInfo,CurrentRideInfo;
    bool IsLoadingRide,IsCurrentRide;int LoadingCar,CurrentCar;
    bool IsDifferent,UseFirstDummyTexturesForNextLoad;
};
GarageCarLoader* GetGarageCarLoader();
void InitGarageCarLoaders();void CleanUpGarageCarLoaders();void UpdateGarageCarLoaders();

inline bool GarageCarLoader::HasSwitched() { return IsDifferent; }

inline RideInfo* GarageCarLoader::GetCurrentRideInfo()
{
    return IsCurrentRide?&CurrentRideInfo:0;
}
