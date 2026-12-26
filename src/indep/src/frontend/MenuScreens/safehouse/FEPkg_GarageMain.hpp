#include "../../FECarViewer.hpp"
#pragma once
#include "../common/FEMenuScreen.hpp"
#include "../../FECarLoader.hpp"
#include "../../../world/Car.hpp"
class FEString;class SelectCarCameraMover;class ActionQueue;class eView;
class FEGeometryModels
{
public:
    FEGeometryModels();void Init(char* filterPrefix);void UnInit();void Render(eView* view,bMatrix4* local,unsigned int render_flags);
private:
    unsigned int mModelCastsShadowMapFlags,mModelCurrGenOnly,mModelNextGenOnly;
    int mNumModels;eModel* mModels;
};

class GarageMainScreen : public MenuScreen
{
    friend class UIQRCarSelect;
    friend class MyCarsManager;
public:
    GarageMainScreen(ScreenConstructorData* sd,int eview_id,RideInfo* start_ride,int player);~GarageMainScreen() ;
    void NotificationMessage(unsigned int message,FEObject* pObject,unsigned int Param1,unsigned int Param2) ;
    static GarageMainScreen* GetInstance();
    void SetRideInfo(RideInfo* ride,eSetRideInfoReasons reason);void CancelCarLoad();
    void RequestCameraPush();void CancelCameraPush();void UpdateCurrentCameraView(bool bForce);
    void EnableCarRendering();void DisableCarRendering();bool IsCarRendering();
    void SetCustomizationCategory(int category);bool IsVisable();void GetLocalMatrix(bMatrix4* matrix);
    void HandleRender(unsigned int render_flags);void RefreshBackground();static void BackgroundLoaded(int param);
    GarageCarLoader* TheGarageCarLoader;eSetRideInfoReasons LoadingReason;
private:
    void HandleTick(unsigned int msg);void UpdateRenderingCarParameters(FrontEndRenderingCar* fe_car);
    void HandleShowPackage(unsigned int msg);void HandleHidePackage(unsigned int msg);void HandleJoyEvents();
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
