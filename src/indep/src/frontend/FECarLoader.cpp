#include "FECarLoader.hpp"
#include "../world/CarLoader.hpp"
#include <new>
#include <cstdlib>


// Whole PC007B41C0..007B421C. The guard bit is set before construction,
// and the real destructor is registered only after construction succeeds.
GarageCarLoader* GetGarageCarLoader()
{
    static GarageCarLoader loader;
    return &loader;
}

GarageCarLoader::GarageCarLoader() : IsLoadingRide(false),IsCurrentRide(false),LoadingCar(0),CurrentCar(0),IsDifferent(false),UseFirstDummyTexturesForNextLoad(true)
{

}

void GarageCarLoader::Init()
{
    LoadingCar=0;CurrentCar=0;IsLoadingRide=false;IsCurrentRide=false;
}

void GarageCarLoader::CleanUp()
{
    if(IsLoadingRide && LoadingCar) TheCarLoader.Unload(LoadingCar);
    if(IsCurrentRide && CurrentCar) TheCarLoader.Unload(CurrentCar);
    LoadingCar=0;CurrentCar=0;IsLoadingRide=false;IsCurrentRide=false;
}

void GarageCarLoader::CancelCarLoad()
{
    if(IsLoadingRide) TheCarLoader.Unload(LoadingCar);
}

void GarageCarLoader::LoadRideInfo(RideInfo* ride_info)
{
    if(IsLoadingRide) TheCarLoader.Unload(LoadingCar);
    int dummy_texture_number=1;
    if(!UseFirstDummyTexturesForNextLoad) dummy_texture_number=2;
    ride_info->SetCompositeNameHash(dummy_texture_number);
    LoadingCar=TheCarLoader.Load(ride_info);
    TheCarLoader.BeginLoading(0,0);
    IsLoadingRide=true;LoadingRideInfo=*ride_info;IsDifferent=false;
}

RideInfo* GarageCarLoader::GetLoadingRideInfo()
{
    return IsLoadingRide?&LoadingRideInfo:0;
}


void GarageCarLoader::Switch()
{
    IsDifferent=false;
}

void GarageCarLoader::Update()
{
    if(IsLoadingRide && TheCarLoader.IsLoaded(LoadingCar))
    {
        if(IsCurrentRide) TheCarLoader.Unload(CurrentCar);
        int loaded=LoadingCar;CurrentRideInfo=LoadingRideInfo;
        bool next=UseFirstDummyTexturesForNextLoad ^ true;
        CurrentCar=loaded;IsCurrentRide=true;IsDifferent=true;
        LoadingCar=0;IsLoadingRide=false;UseFirstDummyTexturesForNextLoad=next;
    }
}

void InitGarageCarLoaders()
{
    GetGarageCarLoader()->Init();
}

void CleanUpGarageCarLoaders()
{
    GetGarageCarLoader()->CleanUp();
}

void UpdateGarageCarLoaders()
{
    GetGarageCarLoader()->Update();
}

GarageCarLoader::~GarageCarLoader()
{
    CleanUp();
}

static_assert(__alignof(GarageCarLoader) == 4, "Preserve source alignment");
