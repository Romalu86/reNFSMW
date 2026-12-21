#pragma once
#include "../../common/FEMenuScreen.hpp"
#include "../../Common/Slider.hpp"
#include "../../Common/feWidget.hpp"
#include "../Customize/CarCustomize.hpp"
#include "../../../database/VehicleDB.hpp"
#include "../../../../misc/Timer.hpp"
#include "../../../../../bware/inc/bList.hpp"

// Original header owner is uiQRCarSelect.hpp in the supplied raw scopes.
// PC layout is 0x10. Constructor remains a declaration; implicit destruction
// has no separately credited source body.
class SelectableCar : public bTNode<SelectableCar>
{
public:
    SelectableCar(unsigned int handle, bool locked) : mHandle(handle), bLocked(locked) {}
    unsigned int mHandle;
    bool bLocked;
};

// All original named members form the PC 0x1C layout with leading vptr.
class QRCarSelectBustedManager
{
public:
    enum eBustedAnimationTypes { BUSTED_ANIM_NOTHING=0, BUSTED_ANIM_SHOW_STRIKE=1, BUSTED_ANIM_SHOW_IMPOUNDED=2 };
    FECareerRecord* WorkingCareerRecord;
    FECarRecord* WorkingCarRecord;
    eBustedAnimationTypes Flags;
    QRCarSelectBustedManager(const char*, int);
    virtual ~QRCarSelectBustedManager();
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int);
    static void TextureLoadedCallbackAccessor(unsigned int);
    void TextureLoadedCallback();
    void LoadImpoundTexture();
    void MaybeReleaseCar();
    void MaybeAddImpoundBox();
    void SetSelectedCar(FECarRecord*);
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

// Named PC layout 0x1B4: the adjacent bools are at0x1A4/0x1A5,
// iPlayerNum0x1A8, filter0x1AC, iPrevButtonMsg0x1B0.
// R20 ctor uses an explicitly provisional name for the PC global0x009B9D5C.
class UIQRCarSelect : public MenuScreen
{
public:
    enum CarLists { LIST_STOCK=0, LIST_CAREER=1, LIST_QUICK_RACE=2, LIST_BONUS=3, LIST_PRESET=4, LIST_DEBUG=5, NUM_LISTS=6 };
    UIQRCarSelect(ScreenConstructorData*);
    ~UIQRCarSelect() ;
    void NotificationMessage(unsigned int, FEObject*, unsigned int, unsigned int) ;
private:
    void Setup();
    void SetupForPlayer(int);
    void InitStatsSliders();
    void RefreshCarList();
    void ClearCarList();
    void ScrollCars(eScrollDir);
    void ScrollLists(eScrollDir);
    void RefreshHeader();
    void UpdateSliders();
    void ChooseTransmission();
    void SetSelectedCar(SelectableCar*, int);
    FECarRecord* GetSelectedCarRecord();
    bool IsCarImpounded(unsigned int);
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

inline void QRCarSelectBustedManager::TextureLoadedCallbackAccessor(unsigned int screen) { reinterpret_cast<QRCarSelectBustedManager*>(screen)->TextureLoadedCallback(); }
