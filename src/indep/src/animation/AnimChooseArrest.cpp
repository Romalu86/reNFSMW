#include "../Sim/SimActivity.h"
#include "../Sim/SimTypes.h"
#include "../interfaces/simactivities/INIS.h"
#include "../interfaces/simables/IVehicle.h"
#include "../interfaces/simables/IAI.h"
#include "../Generated/Messages/MPerpBusted.h"
#include "../Gameplay/GRaceStatus.h"
#include "../world/WRoadNetwork.h"
#include "../Camera/ICE/ICEManager.hpp"
#include "../frontend/menuscreens/safehouse/quickrace/uiQRCarSelect.hpp"
#include "../Main/Event.h"
#include "../../bware/inc/bware.hpp"

float VU0_Atan2(float opposite,float adjacent);
extern "C" float rsqrt(float value);

void ChooseArrestAnimation(int* cameraTrack,char* sceneName,int strLen)
{
    int heatLevel=0;
    IVehicle* playerVehicle=IVehicle::First(VEHICLE_PLAYERS);
    if(playerVehicle) {
        IPerpetrator* perpetrator=playerVehicle->PcQueryInterface<IPerpetrator>();
        if(perpetrator) heatLevel=static_cast<int>(perpetrator->GetHeat());
    }
    int randPick=static_cast<int>(bRandom(0.99f)*8.0f);
    switch(heatLevel) {
    case 0:
    case 1:
        switch(randPick) {
        case 0:bStrNCpy(sceneName,"ArrestM01",strLen);break;
        case 1:bStrNCpy(sceneName,"ArrestM16",strLen);break;
        case 2:bStrNCpy(sceneName,"ArrestF02",strLen);break;
        case 3:bStrNCpy(sceneName,"ArrestF18",strLen);break;
        case 4:bStrNCpy(sceneName,"ArrestM01b",strLen);break;
        case 5:bStrNCpy(sceneName,"ArrestM16b",strLen);break;
        case 6:bStrNCpy(sceneName,"ArrestF02b",strLen);break;
        default:bStrNCpy(sceneName,"ArrestF18b",strLen);break;
        }
        break;
    case 2:
        switch(randPick) {
        case 0:case 1:bStrNCpy(sceneName,"ArrestM04",strLen);break;
        case 2:case 3:bStrNCpy(sceneName,"ArrestF23",strLen);break;
        case 4:case 5:bStrNCpy(sceneName,"ArrestM04b",strLen);break;
        default:bStrNCpy(sceneName,"ArrestF23b",strLen);break;
        }
        
    case 3:
        switch(randPick) {
        case 0:bStrNCpy(sceneName,"ArrestM07",strLen);break;
        case 1:bStrNCpy(sceneName,"ArrestM14",strLen);break;
        case 2:case 3:bStrNCpy(sceneName,"ArrestF14",strLen);break;
        case 4:bStrNCpy(sceneName,"ArrestM07b",strLen);break;
        case 5:bStrNCpy(sceneName,"ArrestM14b",strLen);break;
        default:bStrNCpy(sceneName,"ArrestF14b",strLen);break;
        }
        
    default:
        // The native switch falls through both preceding heat cases.
        switch(randPick) {
        case 0:bStrNCpy(sceneName,"ArrestM06",strLen);break;
        case 1:bStrNCpy(sceneName,"ArrestM19",strLen);break;
        case 2:bStrNCpy(sceneName,"ArrestF06",strLen);break;
        case 3:bStrNCpy(sceneName,"ArrestF07",strLen);break;
        case 4:bStrNCpy(sceneName,"ArrestM06b",strLen);break;
        case 5:bStrNCpy(sceneName,"ArrestM19b",strLen);break;
        case 6:bStrNCpy(sceneName,"ArrestF06b",strLen);break;
        default:bStrNCpy(sceneName,"ArrestF07b",strLen);break;
        }
        break;
    }
    TheICEManager.GetNumSceneCameraTrack(bStringHash(sceneName));
    *cameraTrack=0;
}

bool ChooseArrestLocation(UMath::Vector3& position,float& angle)
{
    IVehicle* playerVehicle=IVehicle::First(VEHICLE_PLAYERS);
    const ISimable* simable=playerVehicle->GetSimable();
    if(simable) {
        UMath::Matrix4 xform;
        simable->GetTransform(xform);
        UMath::Vector3 markerDir;
        std::memcpy(&markerDir,&xform.v0,sizeof(markerDir));
        angle=static_cast<float>(1.0f-VU0_Atan2(markerDir.x,markerDir.z)+0.25f);
        std::memcpy(&position,&xform.v3,sizeof(position));
        WRoadNav roadBlockNav;
        roadBlockNav.SetCookieTrail(true);
        roadBlockNav.SetPathType(WRoadNav::kPathCop);
        roadBlockNav.SetNavType(WRoadNav::kTypeDirection);
        roadBlockNav.InitAtPoint(position,markerDir,true,0.0f);
        if(!roadBlockNav.IsValid()) return false;
        UMath::Vector3 rightPos=roadBlockNav.GetRightPosition();
        UMath::Vector3 leftPos=roadBlockNav.GetLeftPosition();
        // PC 0044DB54..0044DBC9 rounds Y and Z before the half-scale.
        // Preserve the x87 X intermediate and spill scaled Z before X and Y.
        UMath::Vector3 centreOfRoad;
        centreOfRoad.x=leftPos.x+rightPos.x;
        centreOfRoad.y=leftPos.y+rightPos.y;
        centreOfRoad.z=leftPos.z+rightPos.z;
        UMath::Vector3 scaled;
        scaled.x=centreOfRoad.x*0.5f;
        scaled.y=centreOfRoad.y*0.5f;
        static_cast<volatile UMath::Vector3&>(scaled).z=centreOfRoad.z*0.5f;
        static_cast<volatile UMath::Vector3&>(centreOfRoad).z=static_cast<volatile UMath::Vector3&>(scaled).z;
        static_cast<volatile UMath::Vector3&>(centreOfRoad).x=scaled.x;
        static_cast<volatile UMath::Vector3&>(centreOfRoad).y=scaled.y;
        const float dx=leftPos.x-rightPos.x;
        const float dy=leftPos.y-rightPos.y;
        const float dz=leftPos.z-rightPos.z;
        const float lengthSquared=dz*dz+dy*dy+dx*dx;
        rsqrt(lengthSquared);
        position=centreOfRoad;
        return true;
    }
    return false;
}

bool GetNearestRoadCentre(UMath::Vector3& centre,const UMath::Vector3& pos)
{
    WRoadNav roadBlockNav;
    roadBlockNav.SetCookieTrail(true);
    roadBlockNav.SetPathType(WRoadNav::kPathCop);
    UMath::Vector3 markerDir=UMath::Vector3::kZero;
    roadBlockNav.SetNavType(WRoadNav::kTypeDirection);
    roadBlockNav.InitAtPoint(pos,markerDir,true,0.0f);
    if(!roadBlockNav.IsValid()) return false;
    UMath::Vector3 rightPos=roadBlockNav.GetRightPosition();
    UMath::Vector3 leftPos=roadBlockNav.GetLeftPosition();
    const float sumX=static_cast<float>(rightPos.x)+leftPos.x;
    const float sumY=static_cast<float>(static_cast<float>(rightPos.y)+leftPos.y);
    const float sumZ=static_cast<float>(static_cast<float>(rightPos.z)+leftPos.z);
    { const UMath::Vector3 value = {static_cast<float>(sumX*0.5f),sumY*0.5f,sumZ*0.5f}; centre = value; }
    return true;
}

class NISListenerActivity : public Sim::Activity,public INISLISTENER
{
public:
    NISListenerActivity();
    virtual ~NISListenerActivity();
    virtual void ArrestLevel(int level);
    void MessageBusted(const MPerpBusted& message);
    static Sim::IActivity* Construct(Sim::Param params);
private:
    Hermes::HHANDLER mMessageBusted;
};

#if defined(_MSC_VER) && defined(_M_IX86)
static_assert(sizeof(NISListenerActivity)==0x54,"Native NISListenerActivity layout");
#endif

NISListenerActivity::NISListenerActivity()
    : Sim::Activity(1),INISLISTENER(this)
{
    mMessageBusted=Hermes::Handler::PcCreateMember(
        this,&NISListenerActivity::MessageBusted,UCrc32(0xFEA34C0Au),0);
}

NISListenerActivity::~NISListenerActivity()
{
    if(mMessageBusted) Hermes::Handler::Destroy(mMessageBusted);
}

// Complete original release body: the level is not used by this build.
void NISListenerActivity::ArrestLevel(int level )
{
}

void NISListenerActivity::MessageBusted(const MPerpBusted& message )
{
    if(INIS::Exists()) return;
    if(!GRaceStatus::Get().GetRaceParameters())
        QRCarSelectBustedManager::SetPlayerBusted();
    int cameraTrack=0;
    char sceneName[32];
    ChooseArrestAnimation(&cameraTrack,sceneName,32);
    IVehicle* playerVehicle=IVehicle::First(VEHICLE_PLAYERS);
    UMath::Vector3 markerPos;
    float markerAngle;
    if(ChooseArrestLocation(markerPos,markerAngle)) {
        Sim::IActivity* activity=Sim::IActivity::CreateInstance(UCrc32("NISActivity"),Sim::Param());
        if(activity) {
            INIS* nis;
            activity->PcQueryInterface<INIS>(&nis);
            if(nis) {
                nis->AddCar(UCrc32("car1"),playerVehicle);
                nis->StartLocation(markerPos,markerAngle);
                nis->Load(CAnimChooser::Arrest,sceneName,cameraTrack,true);
            }
        }
    }
    else if(!GRaceStatus::Get().GetRaceParameters())
        new EQuitToFE(GARAGETYPE_CAREER_SAFEHOUSE,"Infractions.fng");
    else
        new EPause(0,1,0);
}

Sim::IActivity* NISListenerActivity::Construct(Sim::Param params )
{
    return new NISListenerActivity;
}

Sim::IActivity::Prototype _NISListenerActivity(UCrc32("NISListenerActivity"),&NISListenerActivity::Construct);
