#pragma once
#include "../world/CarInfo.hpp"
// Complete PC storage1584. PS2 bool packing differs; every named PC field is retained.
class GarageCarLoader
{
public:
    ~GarageCarLoader();
    bool IsThereALoadingRideInfo();bool IsThereACurrentRideInfo();bool HasSwitched();
    RideInfo* GetLoadingRideInfo();RideInfo* GetCurrentRideInfo();
    void Switch();void CancelCarLoad();void LoadRideInfo(RideInfo*);void Update();
private:
    GarageCarLoader();void Init();void CleanUp();
    // Pinned reference explicitly declares these two free functions as friends;
    // original raw private methods and native calls independently agree.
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
