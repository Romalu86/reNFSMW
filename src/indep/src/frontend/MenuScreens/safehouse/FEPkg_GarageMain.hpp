#include "../../FECarViewer.hpp"
#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FECarLoader.hpp"
#include "../../../world/Car.hpp"
class FEString;class SelectCarCameraMover;class ActionQueue;class eView;
class FEGeometryModels
{
public:
    FEGeometryModels();void Init(char*);void UnInit();void Render(eView*,bMatrix4*,unsigned int);
private:
    unsigned int mModelCastsShadowMapFlags,mModelCurrGenOnly,mModelNextGenOnly;
    int mNumModels;eModel* mModels;
};
// Complete own PC140: PS2-only DesiredCamKey is absent, shifting following members by4.
// CameraMover/FrontEndRenderingCar dependencies retain their separate ABI gates.
class GarageMainScreen : public MenuScreen
{
    friend class UIQRCarSelect;
    friend class MyCarsManager;
public:
    GarageMainScreen(ScreenConstructorData*,int,RideInfo*,int);~GarageMainScreen() ;
    void NotificationMessage(unsigned int,FEObject*,unsigned int,unsigned int) ;
    static GarageMainScreen* GetInstance();
    void SetRideInfo(RideInfo*,eSetRideInfoReasons);void CancelCarLoad();
    void RequestCameraPush();void CancelCameraPush();void UpdateCurrentCameraView(bool);
    void EnableCarRendering();void DisableCarRendering();bool IsCarRendering();
    void SetCustomizationCategory(int);bool IsVisable();void GetLocalMatrix(bMatrix4*);
    void HandleRender(unsigned int);void RefreshBackground();static void BackgroundLoaded(int);
    GarageCarLoader* TheGarageCarLoader;eSetRideInfoReasons LoadingReason;
private:
    void HandleTick(unsigned int);void UpdateRenderingCarParameters(FrontEndRenderingCar*);
    void HandleShowPackage(unsigned int);void HandleHidePackage(unsigned int);void HandleJoyEvents();
    void HandleMouseEvents();
    float GetCarRotationX();float GetCarRotationY();float GetCarRotationZ();
    float GetGeometryXPos();float GetGeometryYPos();float GetGeometryZPos();float GetGeometryZAngle();
    FrontEndRenderingCar* RenderingCar;FEGeometryModels mGeometryModels;SelectCarCameraMover* pCameraMover;
    int Player,CarState;bool CameraPushRequested;ActionQueue* mActionQ[2];FEString *pCarName,*pPlayerName;
    int HideEntireScreen,ViewID;unsigned int mScreenKeyCamIsSetTo;bool bUserRotate;
    float mOrbitV,mOrbitH,mZoom;int mCustomizationCategory;
};

inline bool GarageMainScreen::IsVisable()
{
    return HideEntireScreen==0;
}

inline void GarageMainScreen::CancelCameraPush()
{
    CameraPushRequested=false;
}

inline void GarageMainScreen::RequestCameraPush()
{
    CameraPushRequested=true;
}

inline void GarageMainScreen::SetCustomizationCategory(int category)
{
    mCustomizationCategory=category;
}

inline FEGeometryModels::FEGeometryModels()
{
    mModelCastsShadowMapFlags=0;mModelCurrGenOnly=0;mModelNextGenOnly=0;mNumModels=0;mModels=0;
}
