#include "FEPkg_GarageMain.hpp"
#include "../../FEPackageManager.hpp"
#include "../../../ecstasy/Ecstasy.hpp"
#include "../../../ecstasy/eMath.hpp"
#include "../../../ecstasy/EmitterSystem.h"
#include "../../../world/Scenery.hpp"
#include "../../../misc/Timer.hpp"

GarageMainScreen* GarageMainScreen::GetInstance()
{
    return static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
}

#include "../../FEManager.hpp"
#include "../../database/FEDatabase.hpp"
#include "../../fenginterfaces/FEngInterface.hpp"
#include "../../fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../../../camera/CameraMover.hpp"
#include "../../../generated/attribsys/classes/frontend.h"
#include "../../../Main/Event.h"
#include "../../../../bware/inc/bware.hpp"
#include "../../../Input/ActionQueue.h"
#include "../../../EAXSound/EAXSound.hpp"
#include "../../../World/ScreenEffects.hpp"
#include "../../../misc/ResourceLoader.hpp"
#include "../../../../../pc/src/Input/PCMouseInput.hpp"
#include "../../../feng/FEPackage.h"
#include <new>
#include <cmath>

void SetSelectCarLighting(int,float,int);
int FEngMapJoyParamToJoyport(int);
void eRemoveFEEnvMapPlat();
void eInitFEEnvMapPlat();
void PcLoadFrontEndGarage(void (*callback)(int),int parameter);
extern bool AllowUnrestrictedCarCamera;
extern int CarTypeInfoArrayUpdated;
float carPosX,carPosY;
float CarSelectTireSteerAngle=21.672300338745117f;
static int sNumTicksSinceUserMovedCamera;
static int sNumTicksBeforeCamMovesBackToScreenPosition=300;
static float CarRotateSpeed=0.5f;
static bool bPass1,bAutoMovement;
static float cam_blur;

static void SetGarageMatrixIdentity(bMatrix4& matrix)
{
    matrix.v0={1.0f,0.0f,0.0f,0.0f};
    matrix.v1={0.0f,1.0f,0.0f,0.0f};
    matrix.v2={0.0f,0.0f,1.0f,0.0f};
    matrix.v3={0.0f,0.0f,0.0f,1.0f};
}

static unsigned short GarageAngleFromDegrees(float degrees)
{
    const long long turn=static_cast<long long>(static_cast<double>(degrees)*65536.0);
    return static_cast<unsigned short>(static_cast<int>(turn)/360);
}
class EFadeScreenOff : public Event
{
public:
    // Original nested type record 0x011FF108.
    struct StaticData : public Event::StaticData
    {
        int fDurationScript;
    };
    EFadeScreenOff(int pDurationScript);
    virtual ~EFadeScreenOff();
    virtual const char* GetEventName() const;
private:
    int fDurationScript;
};

GarageMainScreen::GarageMainScreen(ScreenConstructorData* sd,int view,RideInfo* ride,int player)
    : MenuScreen(sd),LoadingReason(SET_RIDE_INFO_REASON_LOAD_CAR),RenderingCar(nullptr)
{
    static_assert(sizeof(GarageMainScreen)==140,"Garage screen fields");
    static_assert(sizeof(ActionQueue)==0x28C,"Garage input queue fields");
    ViewID=view;
    Player=player;
    CameraPushRequested=false;
    HideEntireScreen=1;
    mScreenKeyCamIsSetTo=0;
    bUserRotate=false;
    mOrbitV=0.0f;mOrbitH=0.0f;mZoom=0.0f;
    mCustomizationCategory=-1;
    mActionQ[1]=new ActionQueue(0,0x82D21520u,"GarageMainScreen",false);
    mActionQ[1]->Enable(true);
    if(player==0)
    {
        pCarName=FEngFindString(GetPackageName(),static_cast<int>(0xDB8CCEF6u));
        pPlayerName=FEngFindString(GetPackageName(),static_cast<int>(0x83003E0Du));
        FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(0)->GetProfileName());
    }
    else if(player==1)
    {
        pCarName=FEngFindString(GetPackageName(),static_cast<int>(0xDB8CCEF7u));
        pPlayerName=FEngFindString(GetPackageName(),static_cast<int>(0x83003E0Eu));
        FEPrintf(pPlayerName,"%s",FEDatabase->GetUserProfile(1)->GetProfileName());
    }
    TheGarageCarLoader=GetGarageCarLoader();
    SetRideInfo(ride,LoadingReason);
    CarState=0;
    void* memory=::operator new[](sizeof(FrontEndRenderingCar));
    try { RenderingCar=memory?::new(memory) FrontEndRenderingCar(nullptr,ViewID):nullptr; }
    catch(...) { ::operator delete[](memory);throw; }
    static_assert(sizeof(SelectCarCameraMover)==0x140,"Garage camera fields");
    memory=::operator new[](sizeof(SelectCarCameraMover));
    try { pCameraMover=memory?::new(memory) SelectCarCameraMover(ViewID):nullptr; }
    catch(...) { ::operator delete[](memory);throw; }
    mGeometryModels.Init(const_cast<char*>("BACKDROP"));
    char name[32];
    FEngSNPrintf(name,32,"CAR_NAME_%s",CarTypeInfoArray[static_cast<int>(ride->Type)].CarTypeName);
    FEngSetLanguageHash(pCarName,FEHashUpper(name));
    SetSelectCarLighting(ViewID,1.0f,0);
    HandleTick(0);
}

GarageMainScreen::~GarageMainScreen()
{
    delete pCameraMover;
    delete RenderingCar;
    mGeometryModels.UnInit();
    EAXFrontEnd* sounds=g_pEAXSound->GetFrontEnd();
    if(sounds) sounds->DestroyAllDriveOnSnds();
    if(mActionQ[1])
    {
        delete mActionQ[1];
        mActionQ[1]=nullptr;
    }
}

void GarageMainScreen::NotificationMessage(unsigned int message,FEObject*,unsigned int,unsigned int)
{
    switch(message)
    {
    case 0x18883F75u:
        HideEntireScreen=0;
        HandleShowPackage(message);
        return;
    case 0x0AD4BBDCu:
        HideEntireScreen=1;
        RenderingCar->Visible=0;
        return;
    case 0xC98356BAu:
        HandleMouseEvents();
        HandleTick(message);
        return;
    case 0xD0678849u:
        HandleJoyEvents();
        return;
    }
}

void GarageMainScreen::HandleMouseEvents()
{
    if(!bUserRotate && !AllowUnrestrictedCarCamera) return;
    FEngGetMouseWheelPC(mZoom);
    pCameraMover->SetZoomSpeed(mZoom*-0.01600000075995922f);
    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
    if (pcFrontendMouse.GetPrimaryButton())
    {
        mOrbitH=static_cast<float>(pcFrontendMouse.GetDeltaX());
        pCameraMover->SetHRotateSpeed(mOrbitH);
        sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
        mOrbitV=static_cast<float>(pcFrontendMouse.GetDeltaY());
        pCameraMover->SetVRotateSpeed(mOrbitV);
        sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
    }
}

void GarageMainScreen::HandleJoyEvents()
{
    static float zoomIn,zoomOut;
    int firstPort=0;
    if(FEDatabase->IsQuickRaceMode() && FEDatabase->iNumPlayers==2)
    {
        FEPackage* package=cFEng::Get()->FindPackageAtBase();
        if(package) firstPort=FEngMapJoyParamToJoyport(static_cast<int>(package->GetControlMask()));
    }
    const int lastPort=firstPort+1;
    for(int port=firstPort;port<lastPort;++port)
    {
        ActionQueue* queue=mActionQ[port+1];
        if(!queue) continue;
        while(!queue->IsEmpty())
        {
            if(bUserRotate || AllowUnrestrictedCarCamera)
            {
                ActionRef action=queue->GetAction();
                const float amount=queue->IsConnected()?action.Data():0.0f;
                int id=action.ID();
                switch(id)
                {
                case FRONTENDACTION_UP:id=FRONTENDACTION_RUP;break;
                case FRONTENDACTION_DOWN:id=FRONTENDACTION_RDOWN;break;
                case FRONTENDACTION_LEFT:id=FRONTENDACTION_RLEFT;break;
                case FRONTENDACTION_RIGHT:id=FRONTENDACTION_RRIGHT;break;
                }
                switch(id)
                {
                case FRONTENDACTION_RUP:
                    mOrbitV=amount;
                    pCameraMover->SetVRotateSpeed(mOrbitV);
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    break;
                case FRONTENDACTION_RDOWN:
                    mOrbitV=-amount;
                    pCameraMover->SetVRotateSpeed(mOrbitV);
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    break;
                case FRONTENDACTION_RLEFT:
                    mOrbitH=amount;
                    pCameraMover->SetHRotateSpeed(mOrbitH);
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    break;
                case FRONTENDACTION_RRIGHT:
                    mOrbitH=-amount;
                    pCameraMover->SetHRotateSpeed(mOrbitH);
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    break;
                case FRONTENDACTION_LTRIGGER:
                case FRONTENDACTION_RTRIGGER:
                    if(action.ID()==FRONTENDACTION_LTRIGGER) zoomOut=amount;
                    else zoomIn=-amount;
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    if(std::fabs(zoomIn)>std::fabs(zoomOut)) mZoom=zoomIn;
                    else if(std::fabs(zoomOut)>std::fabs(zoomIn)) mZoom=zoomOut;
                    else if(zoomOut==0.0f && zoomIn==0.0f) mZoom=0.0f;
                    pCameraMover->SetZoomSpeed(mZoom);
                    break;
                case ACTION_UNPLUGGED:
                    pCameraMover->SetVRotateSpeed(0.0f);
                    pCameraMover->SetHRotateSpeed(0.0f);
                    pCameraMover->SetZoomSpeed(0.0f);
                    sNumTicksSinceUserMovedCamera=sNumTicksBeforeCamMovesBackToScreenPosition;
                    break;
                }
                if(sNumTicksSinceUserMovedCamera>0)
                {
                    if(bAutoMovement && action.ID()!=FRONTENDACTION_RLEFT && action.ID()!=FRONTENDACTION_RRIGHT)
                        pCameraMover->SetHRotateSpeed(0.0f);
                    bAutoMovement=false;
                }
            }
            queue->PopAction();
        }
    }
}

void GarageMainScreen::EnableCarRendering()
{
    if(RenderingCar) RenderingCar->Visible=1;
}

void GarageMainScreen::DisableCarRendering()
{
    if(RenderingCar) RenderingCar->Visible=0;
}

bool GarageMainScreen::IsCarRendering()
{
    if (RenderingCar)
        return RenderingCar->Visible != 0 ? true : false;
    return false;
}

float GarageMainScreen::GetCarRotationX()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:
    case GARAGETYPE_CUSTOMIZATION_SHOP:
        return 0.0f;
    case GARAGETYPE_CAR_LOT:
        return -0.3796229958534241f;
    default:
        return 0.0f;
    }
}

float GarageMainScreen::GetCarRotationY()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:
    case GARAGETYPE_CUSTOMIZATION_SHOP:
        return 0.0f;
    case GARAGETYPE_CAR_LOT:
        return -0.00019299999985378236f;
    default:
        return 0.0f;
    }
}

float GarageMainScreen::GetCarRotationZ()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:
    case GARAGETYPE_CUSTOMIZATION_SHOP:
        return 304.96978759765625f;
    case GARAGETYPE_CAR_LOT:
        return 340.0f;
    default:
        return 304.96978759765625f;
    }
}

float GarageMainScreen::GetGeometryYPos()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:
    case GARAGETYPE_CUSTOMIZATION_SHOP:
        return 0.0f;
    case GARAGETYPE_CAR_LOT:
        return 0.07500000298023224f;
    default:
        return 0.0f;
    }
}

float GarageMainScreen::GetGeometryZAngle()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:
        return 302.85308837890625f;
    case GARAGETYPE_CUSTOMIZATION_SHOP:
    case GARAGETYPE_CAR_LOT:
        return 0.0f;
    default:
        return 134.41250610351562f;
    }
}

float GarageMainScreen::GetGeometryXPos()
{
    float result;
    switch (FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE: result = 0.0f; break;
    case GARAGETYPE_CUSTOMIZATION_SHOP: result = 0.0f; break;
    default: return 0.0f;
    }
    return result;
}

float GarageMainScreen::GetGeometryZPos()
{
    float result;
    switch (FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE: result = 0.0f; break;
    case GARAGETYPE_CUSTOMIZATION_SHOP: result = 0.0f; break;
    default: return 0.0f;
    }
    return result;
}

static const char* GetCurrentGarageName()
{
    switch(FEManager::Get()->GetGarageType())
    {
    case GARAGETYPE_CAREER_SAFEHOUSE:return "career_safehouse";
    case GARAGETYPE_CUSTOMIZATION_SHOP:return "customization_shop";
    case GARAGETYPE_CUSTOMIZATION_SHOP_BACKROOM:return "backroom";
    case GARAGETYPE_CAR_LOT:return "car_lot";
    default:return FEDatabase->IsCareerManagerMode()?"career_manager":"main_fe";
    }
}

static unsigned int FindScreenInfo(const char* screenName,int category)
{
    char name[128];
    bStrCpy(name,screenName?screenName:"");
    const int length=bStrLen(name);
    if(length<4) return 0x3B5AEA62u;
    name[length-4]=0;
    char attributeName[128]={};
    const unsigned int mode=FEDatabase->GetGameMode();
    if(mode&eFE_GAME_MODE_CUSTOMIZE)
    {
        bStrCat(attributeName,"customize_",name);
        if(category>-1)
        {
            char base[128];
            bStrCpy(base,attributeName);
            bSPrintf(attributeName,"%s_%d",base,category);
        }
        const unsigned int key=Attrib::StringToLowerCaseKey(attributeName);
        Attrib::Gen::frontend attributes(key,0,nullptr);
        if(attributes.IsValid()) return key;
        if(category>-1) return FindScreenInfo(screenName,-1);
    }
    else if(mode&eFE_GAME_MODE_CAR_LOT) bStrCat(attributeName,"carlot_",name);
    else if(mode&eFE_GAME_MODE_CAREER) bStrCat(attributeName,"career_",name);
    else if((mode&eFE_GAME_MODE_QUICK_RACE) && (mode&eFE_GAME_MODE_MODE_SELECT))
        bStrCat(attributeName,"quickrace_",name);
    else if(mode&eFE_GAME_MODE_QUICK_RACE) bStrCat(attributeName,"quickracemain_",name);
    else if(mode&(eFE_GAME_MODE_ONLINE|eFE_GAME_MODE_LAN)) bStrCat(attributeName,"online_",name);
    else if(mode&eFE_GAME_MODE_OPTIONS) bStrCat(attributeName,"options_",name);
    else if(mode&eFE_GAME_MODE_CAREER_MANAGER) bStrCat(attributeName,"career_","manager");
    else bStrCat(attributeName,"",name);
    const unsigned int key=Attrib::StringToLowerCaseKey(attributeName);
    Attrib::Gen::frontend attributes(key,0,nullptr);
    return attributes.IsValid()?key:0x3B5AEA62u;
}

static unsigned int FindScreenCameraInfo(unsigned int key)
{
    Attrib::Gen::frontend screen(key,0,nullptr);
    if(!screen.IsValid()) return 0xF907E767u;
    Attrib::Gen::frontend camera(screen.cam_angle(),0,nullptr);
    return camera.GetCollection();
}

void GarageMainScreen::HandleTick(unsigned int)
{
    if(CarState==0 && TheGarageCarLoader->HasSwitched())
    {
        TheGarageCarLoader->IsDifferent=false;
        CarState=1;
        RideInfo* ride=TheGarageCarLoader->GetCurrentRideInfo();
        if(ride)
        {
            RenderingCar->ReInit(ride);
            RenderingCar->Visible=1;
            cFEng::Get()->QueuePackageMessage(0x913FA282u,nullptr,nullptr);
        }
    }
    HandleJoyEvents();
    if(mOrbitV==0.0f && mOrbitH==0.0f && mZoom==0.0f &&
       sNumTicksSinceUserMovedCamera>0 && !AllowUnrestrictedCarCamera)
        --sNumTicksSinceUserMovedCamera;
    bool returnToScreen=false;
    if(sNumTicksSinceUserMovedCamera==0 && bUserRotate && !bAutoMovement)
    {
        if(!bPass1) returnToScreen=true;
        else
        {
            pCameraMover->SetHRotateSpeed(CarRotateSpeed);
            bPass1=false;
            bAutoMovement=true;
        }
    }
    FEPackage* package=cFEng::Get()->FindPackageAtBase();
    if(package)
    {
        const unsigned int key=FindScreenInfo(package->GetName(),mCustomizationCategory);
        Attrib::Gen::frontend camera(FindScreenCameraInfo(key),0,nullptr);
        Attrib::Gen::frontend screen(key,0,nullptr);
        if(key!=mScreenKeyCamIsSetTo || returnToScreen)
        {
            const long long ticks=static_cast<long long>(static_cast<double>(camera.cam_anim_speed())*60.0);
            sNumTicksSinceUserMovedCamera=static_cast<int>(ticks);
            if(key!=mScreenKeyCamIsSetTo)
            {
                bPass1=false;
                bAutoMovement=false;
            }
            else bPass1=true;
            mScreenKeyCamIsSetTo=key;
            bUserRotate=screen.cam_user_rotate();
            if(!CameraPushRequested)
            {
                bVector3 orbit,lookAt;
                orbit.x=camera.cam_orbit_vertical();
                orbit.y=camera.cam_orbit_horizontal();
                orbit.z=camera.cam_orbit_radius();
                lookAt.x=camera.cam_lookat_x();
                lookAt.y=camera.cam_lookat_y();
                lookAt.z=camera.cam_lookat_z();
                pCameraMover->SetDesiredOrientation(orbit,camera.cam_roll_angle(),camera.cam_fov(),
                    lookAt,camera.cam_anim_speed(),camera.cam_damping(),camera.cam_periods());
            }
        }
    }
    static_assert(offsetof(eView,ScreenEffects)==0x64,"View screen effects member");
    ScreenEffectDB* effects=eViews[EVIEW_PLAYER1].ScreenEffects;
    if(effects) effects->AddScreenEffect(SE_FE_BLUR,cam_blur,0.0f,0.0f,0.0f);
    UpdateRenderingCarParameters(RenderingCar);
    RefreshBackground();
}

void GarageMainScreen::UpdateRenderingCarParameters(FrontEndRenderingCar* car)
{
    RideInfo* ride=car->GetRideInfo();
    if(ride->Type==static_cast<CarType>(-1) || HideEntireScreen)
    {
        car->Visible=0;
        return;
    }
    if(CarTypeInfoArrayUpdated) CarTypeInfoArrayUpdated=0;
    bVector4 wheelPositions[4];
    float wheelRadii[4];
    float heightSum=0.0f,radiusSum=0.0f;
    for(unsigned int wheel=0;wheel<4;++wheel)
    {
        if(!car->LookupWheelPosition(wheel,&wheelPositions[wheel]))
            wheelPositions[wheel]={0.0f,0.0f,0.0f,1.0f};
        if(!car->LookupWheelRadius(wheel,wheelRadii[wheel])) wheelRadii[wheel]=1.5f;
        radiusSum+=wheelRadii[wheel];
        wheelPositions[wheel].w=1.0f;
        heightSum+=wheelPositions[wheel].z;
    }
    car->LightsOn=0;car->CopLightsOn=0;
    bVector3 position;
    position.x=carPosX;position.y=carPosY;
    position.z=static_cast<float>(static_cast<double>(radiusSum)*0.25-
        static_cast<double>(heightSum)*0.25-0.02500000037252903);
    bMatrix4 geometry;
    SetGarageMatrixIdentity(geometry);
    eRotateZ(&geometry,&geometry,GarageAngleFromDegrees(GetGeometryZAngle()));
    eMulVector(&position,&geometry,&position);
    car->Position.x=position.x;car->Position.y=position.y;car->Position.z=position.z;
    bMatrix4 body;
    SetGarageMatrixIdentity(body);
    eRotateZ(&body,&body,GarageAngleFromDegrees(GetCarRotationZ()));
    eRotateX(&body,&body,GarageAngleFromDegrees(GetCarRotationX()));
    eRotateY(&body,&body,GarageAngleFromDegrees(GetCarRotationY()));
    car->BodyMatrix=body;
    const unsigned short steer=GarageAngleFromDegrees(CarSelectTireSteerAngle);
    bMatrix4 tires[4],brakes[4];
    for(int wheel=0;wheel<4;++wheel)
    {
        SetGarageMatrixIdentity(tires[wheel]);
        SetGarageMatrixIdentity(brakes[wheel]);
        if(wheel<=1)
        {
            eRotateZ(&brakes[wheel],&brakes[wheel],steer);
            eRotateZ(&tires[wheel],&tires[wheel],steer);
        }
        tires[wheel].v3=wheelPositions[wheel];
        brakes[wheel].v3=wheelPositions[wheel];
    }
    for(int wheel=0;wheel<4;++wheel) car->TireMatrices[wheel]=tires[wheel];
    for(int wheel=0;wheel<4;++wheel) car->BrakeMatrices[wheel]=brakes[wheel];
    EAXSound* sound=g_pEAXSound;
    if(sound->GetFrontEnd() && TheGarageCarLoader->GetCurrentRideInfo())
    {
        const int view=ViewID;
        Camera* camera=eViews[EVIEW_PLAYER1].pCamera;
        bVector3 velocity;
        velocity.x=0.0f;velocity.y=0.0f;velocity.z=0.0f;
        sound->GetFrontEnd()->SetFEDrivingCarState(&position,&velocity,camera,view);
    }
}

void GarageMainScreen::RefreshBackground()
{
    const char* wanted=FEManager::Get()->GetGarageNameFromType();
    ResourceFile* current=FEManager::Get()->GetGarageBackground();
    char filename[128];
    bStrCpy(filename,current->Filename);
    char* extension=const_cast<char*>(bStrIStr(filename,"."));
    bStrCpy(extension,".BIN");
    if(bStrCmp(filename,wanted)!=0)
    {
        new EFadeScreenOn(false);
        eRemoveFEEnvMapPlat();
        eInitFEEnvMapPlat();
        UnloadResourceFile(current);
        PcLoadFrontEndGarage(BackgroundLoaded,0);
    }
}

static unsigned int FindGarageCameraInfo(const char* prefix)
{
    char angle[64];bStrCpy(angle,prefix);
    bStrCat(angle,angle,GetCurrentGarageName());
    unsigned int key=Attrib::StringToLowerCaseKey(angle);
    Attrib::Gen::frontend attributes(key,0,nullptr);
    if(attributes.mCollection) return key;
    return 0xF907E767;
}

static unsigned int FindGarageEntryCameraInfo()
{
    return FindGarageCameraInfo("angle_entry_");
}

static unsigned int FindGarageFinalCameraInfo()
{
    return FindGarageCameraInfo("angle_final_");
}

void GarageMainScreen::CancelCarLoad()
{
    CarState=1;TheGarageCarLoader->CancelCarLoad();
}

void GarageMainScreen::SetRideInfo(RideInfo* ride,eSetRideInfoReasons)
{
    TheGarageCarLoader->LoadRideInfo(ride);CarState=0;
    if(TheGarageCarLoader->GetCurrentRideInfo() && TheGarageCarLoader->GetCurrentRideInfo()->Type!=ride->Type)
    {
        if(RenderingCar) RenderingCar->Visible=0;
        cFEng::Get()->QueuePackageMessage(0xA05A328E,nullptr,nullptr);
    }
    char name[32];
    FEngSNPrintf(name,32,"CAR_NAME_%s",CarTypeInfoArray[static_cast<int>(ride->Type)].CarTypeName);
    FEngSetLanguageHash(pCarName,FEHashUpper(name));
}

void GarageMainScreen::UpdateCurrentCameraView(bool bForce)
{
    if(!CameraPushRequested && !bForce) return;
    Attrib::Gen::frontend current(FindGarageEntryCameraInfo(),0,nullptr);
    bVector3 currentOrbit,currentLookAt;
    currentOrbit.z=current.cam_orbit_radius();currentOrbit.x=current.cam_orbit_vertical();currentOrbit.y=current.cam_orbit_horizontal();
    currentLookAt.x=current.cam_lookat_x();currentLookAt.z=current.cam_lookat_z();currentLookAt.y=current.cam_lookat_y();
    pCameraMover->SetCurrentOrientation(currentOrbit,current.cam_roll_angle(),current.cam_fov(),currentLookAt);
    Attrib::Gen::frontend desired(FindGarageFinalCameraInfo(),0,nullptr);
    bVector3 desiredOrbit,desiredLookAt;
    desiredOrbit.z=desired.cam_orbit_radius();desiredOrbit.x=desired.cam_orbit_vertical();desiredOrbit.y=desired.cam_orbit_horizontal();
    desiredLookAt.x=desired.cam_lookat_x();desiredLookAt.z=desired.cam_lookat_z();desiredLookAt.y=desired.cam_lookat_y();
    pCameraMover->SetDesiredOrientation(desiredOrbit,desired.cam_roll_angle(),desired.cam_fov(),desiredLookAt,desired.cam_anim_speed(),desired.cam_damping(),desired.cam_periods());
    CameraPushRequested=false;
}

void GarageMainScreen::BackgroundLoaded(int)
{
    GarageMainScreen* garage=static_cast<GarageMainScreen*>(FEngFindScreen("GarageMain.fng"));
    if(garage)
    {
        new EFadeScreenOff(0x014035FB);
        garage->mGeometryModels.UnInit();garage->mGeometryModels.Init(const_cast<char*>("BACKDROP"));
        garage->UpdateCurrentCameraView(true);garage->pCameraMover->Update(0.0f);
    }
}

void GarageMainScreen::HandleShowPackage(unsigned int)
{
    RenderingCar->Visible=1;
    if(!FEDatabase->IsQuickRaceMode())
    {
        UpdateCurrentCameraView(true);pCameraMover->Update(0.0f);RequestCameraPush();
    }
}

void GarageMainScreen::HandleHidePackage(unsigned int)
{
    RenderingCar->Visible=0;
}

// Native007A1EF0..007A1F94. Native variable shifts wrap the index modulo32.
void FEGeometryModels::Render(eView* view,bMatrix4* local,unsigned int render_flags)
{
    for(int i=0;i<mNumModels;++i)
    {
        bool renderModel=true;
        if((render_flags&4u) && !(mModelCastsShadowMapFlags&(1u<<(i&31))))
            renderModel=false;
        if((render_flags&1u) && (mModelNextGenOnly&(1u<<(i&31))))
            renderModel=false;
        if((render_flags&2u) && (mModelCurrGenOnly&(1u<<(i&31))))
            renderModel=false;
        if(renderModel) view->Render(&mModels[i],local,nullptr,4u,nullptr);
    }
}

// Native007A2200..007A22FB. Geometry allocation failure still advances the
// emitter system; an entirely hidden screen returns before both operations.
void GarageMainScreen::HandleRender(unsigned int render_flags)
{
    if(HideEntireScreen) return;
    eView* view=&eViews[ViewID];
    bMatrix4* local=PcAllocateSceneryMatrices(1);
    if(local)
    {
        PcIdentityMatrix4(local);
        eRotateZ(local,local,static_cast<unsigned short>(
            static_cast<int>(static_cast<long double>(GetGeometryZAngle())*65536.0f)/360));
        local->v3.x=GetGeometryXPos();
        local->v3.y=GetGeometryYPos();
        local->v3.z=GetGeometryZPos();
        mGeometryModels.Render(view,local,render_flags);
    }
    gEmitterSystem.Update(RealTimeElapsed);
}

extern bTList<eSolid> SolidList;
void FEGeometryModels::Init(char* prefix) {
    mNumModels=0;
    const int prefixLength=bStrLen(prefix);
    eSolid* selected[32];
    for (eSolid* solid=SolidList.GetHead();solid!=SolidList.EndOfList();solid=solid->GetNext()) {
        if (!bStrNICmp(solid->Name,prefix,prefixLength)) selected[mNumModels++]=solid;
    }
    if (!mNumModels) return;
    mModels=new eModel[mNumModels];
    for (int index=0;index<mNumModels;++index) {
        mModels[index].Init(selected[index]->NameHash);
        const char* name=mModels[index].GetSolid()->Name;
        if (bStrIStr(name,"CAST_SHADOW_MAP")) mModelCastsShadowMapFlags|=1u<<index;
        if (bStrIStr(mModels[index].GetSolid()->Name,"CURRGEN")) mModelCurrGenOnly|=1u<<index;
        if (bStrIStr(mModels[index].GetSolid()->Name,"NEXTGEN")) mModelNextGenOnly|=1u<<index;
    }
}
void FEGeometryModels::UnInit() {
    delete[] mModels;
    mModels=nullptr;
    mModelCastsShadowMapFlags=0;
    mModelCurrGenOnly=0;
    mModelNextGenOnly=0;
}
