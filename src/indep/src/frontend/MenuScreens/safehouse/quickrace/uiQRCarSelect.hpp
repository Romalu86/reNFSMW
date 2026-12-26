#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../Common/Slider.hpp"
#include "../../Common/feWidget.hpp"
#include "../Customize/CarCustomize.hpp"
#include "../../../database/VehicleDB.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../../bware/inc/bList.hpp"

class SelectableCar : public bTNode<SelectableCar>
{
public:
    SelectableCar(unsigned int handle, bool locked) : mHandle(handle), bLocked(locked) {}
    unsigned int mHandle;
    bool bLocked;
};

class QRCarSelectBustedManager
{
public:
    enum eBustedAnimationTypes { BUSTED_ANIM_NOTHING=0, BUSTED_ANIM_SHOW_STRIKE=1, BUSTED_ANIM_SHOW_IMPOUNDED=2 };
    FECareerRecord* WorkingCareerRecord;
    FECarRecord* WorkingCarRecord;
    eBustedAnimationTypes Flags;
    QRCarSelectBustedManager(const char* pkg_name, int flags);
    virtual ~QRCarSelectBustedManager();
    void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2);
    static void TextureLoadedCallbackAccessor(unsigned int this_screen);
    void TextureLoadedCallback();
    void LoadImpoundTexture();
    void MaybeReleaseCar();
    void MaybeAddImpoundBox();
    void SetSelectedCar(FECarRecord* record);
    static void SetPlayerBusted();
    static void SetIsCross();
    bool IsImpoundInfoVisible();
    bool ShowImpoundedTexture();
    bool ShowNewStrikeAnimation();
    bool ShowImpoundedAnimation();
private:
    const char* GetPackageName();
    void RefreshHeader();
    void PayInfractions();
    void UseInfractionMarker();
    void UseImpoundMarker();
    bool CalcGameOver();
    void CalcInfractionStatus();
    void BustCar();
    void ImpoundCar();
    static bool bPlayerJustGotBusted, bIsCross;
    unsigned int ImpoundStampHash;
    const char* ParentPkg;
    bool bWantsImpound;
};

class UIQRCarSelect : public MenuScreen
{
public:
    enum CarLists { LIST_STOCK=0, LIST_CAREER=1, LIST_QUICK_RACE=2, LIST_BONUS=3, LIST_PRESET=4, LIST_DEBUG=5, NUM_LISTS=6 };
    UIQRCarSelect(ScreenConstructorData* sd);
    ~UIQRCarSelect() ;
    void NotificationMessage(unsigned int message, FEObject* object, unsigned int param1, unsigned int param2) ;
private:
    void Setup();
    void SetupForPlayer(int player);
    void InitStatsSliders();
    void RefreshCarList();
    void ClearCarList();
    void ScrollCars(eScrollDir dir);
    void ScrollLists(eScrollDir dir);
    void RefreshHeader();
    void UpdateSliders();
    void ChooseTransmission();
    void SetSelectedCar(SelectableCar* newCar, int player_num);
    FECarRecord* GetSelectedCarRecord();
    bool IsCarImpounded(unsigned int handle);
    int GetFilterType();
    bTList<SelectableCar> FilteredCarsList;
    SelectableCar* pSelectedCar;
    Timer tLastEventTimer;
    FEImage *pManuLogo, *pCarBadge;
    FEString *pCarName, *pCarNameShadow, *pFilter;
    unsigned int ListHandles[NUM_LISTS], originalCar;
    QRCarSelectBustedManager TheBustedManager;
    CustomizeMeter TheHeatMeter;
    TwoStageSlider AccelerationSlider, TopSpeedSlider, HandlingSlider;
    bool bLoadingBarActive, bShowcaseMode;
    int iPlayerNum, filter;
    unsigned int iPrevButtonMsg;
};

inline const char* QRCarSelectBustedManager::GetPackageName() { return ParentPkg; }

inline bool QRCarSelectBustedManager::ShowImpoundedAnimation() { return Flags == BUSTED_ANIM_SHOW_IMPOUNDED; }

inline bool QRCarSelectBustedManager::ShowNewStrikeAnimation() { return Flags == BUSTED_ANIM_SHOW_STRIKE; }

inline void QRCarSelectBustedManager::SetPlayerBusted() { bPlayerJustGotBusted = true; }

inline void QRCarSelectBustedManager::TextureLoadedCallbackAccessor(unsigned int this_screen) { reinterpret_cast<QRCarSelectBustedManager*>(this_screen)->TextureLoadedCallback(); }
