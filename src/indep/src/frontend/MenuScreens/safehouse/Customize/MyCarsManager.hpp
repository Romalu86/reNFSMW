#pragma once
#include "../../../database/VehicleDB.hpp"
#include "../../Common/Slider.hpp"
#include "../../common/feArrayScrollerMenu.hpp"
#include "../../../../misc/Timer.hpp"

// Native ArrayDatum24 + original Handle4.
class CarDatum : public ArrayDatum
{
public:
    CarDatum(unsigned int hash,unsigned int desc,unsigned int handle)
        : ArrayDatum(hash,desc),Handle(handle) {}
    ~CarDatum()  {}
    void NotificationMessage(unsigned int msg,FEObject* pObj,unsigned int param1,unsigned int param2) ;
    unsigned int Handle;
};

// Complete PC440: base224, three68-byte sliders, pointer,Timer,bool.
class MyCarsManager : public ArrayScrollerMenu
{
public:
    MyCarsManager(ScreenConstructorData* sd);
    ~MyCarsManager()  {}
    void NotificationMessage(unsigned int msg,FEObject* obj,unsigned int param1,unsigned int param2) ;
    // Independently identified PC virtual override; own authored scope remains pending.
    eMenuSoundTriggers NotifySoundMessage(unsigned int,eMenuSoundTriggers) ;
private:
    void Setup();
    void RefreshHeader() ;
    void RefreshCarList();
    void UpdateSliders();
    void UpdateCar();
    bool CanAddMoreCars();
    TwoStageSlider AccelerationSlider,TopSpeedSlider,HandlingSlider;
    FECarRecord* pSelectedCar;
    Timer tCarLoadTimer;
    bool bGoToShowcase;
};
