#include "../../Identifiers/EngineLimits.hpp"
#include "../../Identifiers/Gameplay.hpp"
#include "../../camera/CameraMover.hpp"
#include "../../../../pc/src/ecstasy/eViewPlat.hpp"
void bRefreshTweaker();

#include "../../Input/ActionQueue.h"
bVector3 DebugWorldCameraMover::Eye(20.0f,20.0f,100.0f,0.0f);
bVector3 DebugWorldCameraMover::Look(0.0f,0.0f,0.0f,0.0f);
int DebugWorldCameraMover::TurboOn=0;
int DebugWorldCameraMover::SuperTurboOn=0;

static float PcDebugCameraNearZ=0.5f;

DebugWorldCameraMover::DebugWorldCameraMover(int view_id,const bVector3* start_position,const bVector3* start_direction,JoystickPort jp)
    : CameraMover(view_id,CM_DEBUG_WORLD),JoyPort(jp)
{
    HeightInc=0.0f; ForwardInc=0.0f; ForwardAnalogInc=0.0f; StrafeInc=0.0f;
    TurnHInc=0; TurnVInc=0;
    TurboOn=0; SuperTurboOn=0;
    const float eye_x=start_position->x,eye_y=start_position->y,eye_z=start_position->z;
    Eye.x=eye_x; Eye.z=eye_z; Eye.y=eye_y;
    const float look_x=start_direction->x,look_y=start_direction->y,look_z=start_direction->z;
    Look.z=look_z; Look.x=look_x; Look.y=look_y;
    PrevNearZ=pCamera->GetNearZ();
    pCamera->SetNearZ(PcDebugCameraNearZ);
    mActionQ=new ActionQueue(JoyPort,WORLD_SERVICE_KEY_DEBUG_ACTION_QUEUE,"DebugWorld",false);
}

DebugWorldCameraMover::~DebugWorldCameraMover()
{
    if (mActionQ) {
        pCamera->SetNearZ(PrevNearZ);
        delete mActionQ;
        mActionQ=0;
    }
}

#include "../../Misc/Table.hpp"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../interfaces/simables/IRigidBody.h"

GraphEntry<float> fDebugCameraInputData[5]={
    {0.0f,0.0f},
    {0.30000001192092896f,0.029999999329447746f},
    {0.6000000238418579f,0.15000000596046448f},
    {0.8999999761581421f,0.4000000059604645f},
    {1.0f,1.0f}
};
tGraph<float> gDebugCameraInputGraph(fDebugCameraInputData,5);

void DebugWorldCameraMover::JoyHandler()
{
    if (!mActionQ || mActionQ->IsEmpty()) return;
    do {
        ActionRef aRef=mActionQ->GetAction();
        float data=gDebugCameraInputGraph.GetValue(aRef.Data());
        float strafeInput=data;
        switch (aRef.ID()) {
        case DEBUGACTION_MOVE_UP:
            HeightInc=static_cast<float>(static_cast<float>(data)*10.0f); break;
        case DEBUGACTION_MOVE_DOWN:
            HeightInc=static_cast<float>(static_cast<float>(data)*-10.0f); break;
        case DEBUGACTION_MOVE_LEFT: case DEBUGACTION_MOVE_D_LEFT:
            strafeInput=static_cast<float>(static_cast<float>(data)*-1.0f);

        case DEBUGACTION_MOVE_RIGHT: case DEBUGACTION_MOVE_D_RIGHT:
            StrafeInc=static_cast<float>(static_cast<float>(strafeInput)*-20.0f); break;
        case DEBUGACTION_MOVE_BACK:
            strafeInput=static_cast<float>(static_cast<float>(data)*-1.0f);

        case DEBUGACTION_MOVE_FORWARD:
            ForwardAnalogInc=static_cast<float>(static_cast<float>(strafeInput)*20.0f); break;
        case DEBUGACTION_MOVE_D_BACK:
            strafeInput=static_cast<float>(static_cast<float>(data)*-1.0f);

        case DEBUGACTION_MOVE_D_FORWARD:
            ForwardInc=static_cast<float>(static_cast<float>(strafeInput)*-1.0f*20.0f); break;
        case DEBUGACTION_LOOK_DOWN: case DEBUGACTION_LOOK_D_DOWN:
            strafeInput=static_cast<float>(static_cast<float>(data)*-1.0f);

        case DEBUGACTION_LOOK_UP: case DEBUGACTION_LOOK_D_UP:
            TurnVInc=static_cast<short>(static_cast<long long>(static_cast<float>(strafeInput)*-1.0f*20000.0f)); break;
        case DEBUGACTION_LOOK_LEFT: case DEBUGACTION_LOOK_D_LEFT:
            strafeInput=static_cast<float>(static_cast<float>(data)*-1.0f);

        case DEBUGACTION_LOOK_RIGHT: case DEBUGACTION_LOOK_D_RIGHT:
            TurnHInc=static_cast<short>(static_cast<long long>(static_cast<float>(strafeInput)*-20000.0f)); break;
        case DEBUGACTION_TURBO: TurboOn=(data!=0.0f); break;
        case DEBUGACTION_SUPER_TURBO: SuperTurboOn=(data!=0.0f); break;
        case DEBUGACTION_DROPCAR: {
            const bVector3* position=pCamera->GetPosition();
            float x=position->x,y=position->y,z=position->z;
            UMath::Vector3 simpos;
            simpos.x=-y; simpos.y=z; simpos.z=x;
            IPlayer* player=IPlayer::First(PLAYER_LOCAL);
            if (player) {
                ISimable* sim=player->GetSimable();
                if (sim) {
                    WCollisionMgr manager(0,3);
                    manager.GetWorldHeightAtPoint(simpos,simpos.y,0);
                    simpos.y=static_cast<float>(static_cast<float>(simpos.y)+3.0f);
                    sim->GetRigidBody()->SetPosition(simpos);
                }
            }
            break;
        }
        default: break;
        }
        mActionQ->PopAction();
    } while (!mActionQ->IsEmpty());
}

float DebugWorldCameraMover::TurboSpeed=3.059999942779541f;
float DebugWorldCameraMover::SuperTurboSpeed=7.159999847412109f;
bVector3 gDebugCameraTweakableEye;
bVector3 gDebugCameraTweakableLook;
bool gDebugCameraSetEye;
bool gDebugCameraSetLook;
bVector3 JumpToPosition;

void DebugWorldCameraMover::SetEye(const bVector3& eye)
{
    Eye.x=eye.x;
    Eye.y=eye.y;
    Eye.z=eye.z;
}

void DebugWorldCameraMover::SetLook(const bVector3& look)
{
    Look.x=look.x;
    Look.y=look.y;
    Look.z=look.z;
}

#pragma inline_depth(0)
void DebugWorldCameraMover::Update(float elapsed)
{
    if (JumpToPosition.y!=0.0f)
    {
        JumpToPosition.z+=3.0f;
        bVector3 offset(Eye.x-Look.x, Eye.y-Look.y, Eye.z-Look.z, 0.0f);
        PcNormalizeVector3Scaled(&offset,&offset,10.0f);
        Look.x=JumpToPosition.x;
        Look.y=JumpToPosition.y;
        Look.z=JumpToPosition.z;
        Eye.x=JumpToPosition.x+offset.x;
        Eye.y=JumpToPosition.y+offset.y;
        Eye.z=JumpToPosition.z+offset.z;
        JumpToPosition.x=JumpToPosition.y=JumpToPosition.z=0.0f;
        bRefreshTweaker();
    }
    if (gDebugCameraSetEye)
    {
        Eye.x=gDebugCameraTweakableEye.z;
        Eye.y=-gDebugCameraTweakableEye.x;
        Eye.z=gDebugCameraTweakableEye.y;
        gDebugCameraSetEye=false;
    }
    if (gDebugCameraSetLook)
    {
        Look.x=gDebugCameraTweakableLook.z;
        Look.y=-gDebugCameraTweakableLook.x;
        Look.z=gDebugCameraTweakableLook.y;
        gDebugCameraSetLook=false;
    }
    JoyHandler();
    const bVector3 direction(Look.x-Eye.x, Look.y-Eye.y, Look.z-Eye.z, 0.0f);
    unsigned short horizontal=bFixATan(static_cast<int>(static_cast<float>(direction.x)*65536.0f),
        static_cast<int>(static_cast<float>(direction.y)*65536.0f));
    const float speed=SuperTurboOn?SuperTurboSpeed:(TurboOn?TurboSpeed:1.0f);
    if (TurnHInc || TurnVInc || HeightInc!=0.0f)
    {
        horizontal=static_cast<unsigned short>(horizontal+static_cast<int>(static_cast<float>(TurnHInc)*elapsed));
        unsigned short vertical=bFixATan(static_cast<int>(std::sqrt(
            static_cast<float>(direction.x)*direction.x+static_cast<float>(direction.z)*direction.z)*65536.0f),
            static_cast<int>(static_cast<float>(direction.z)*65536.0f));
        vertical=static_cast<unsigned short>(vertical+static_cast<int>(static_cast<float>(TurnVInc)*elapsed));
        if (vertical>DEBUG_CAMERA_UPPER_PITCH_LIMIT && vertical<B_ANGLE_HALF_TURN_INT) vertical=DEBUG_CAMERA_UPPER_PITCH_LIMIT;
        else if (vertical<DEBUG_CAMERA_LOWER_PITCH_LIMIT && vertical>=B_ANGLE_HALF_TURN_INT) vertical=DEBUG_CAMERA_LOWER_PITCH_LIMIT;
        Eye.z=static_cast<float>(Eye.z+static_cast<float>(speed)*HeightInc*elapsed);
        const float cosine=bCos(vertical);
        Look.x=static_cast<float>(Eye.x+static_cast<float>(bCos(horizontal))*cosine*20.0f);
        Look.y=static_cast<float>(Eye.y+static_cast<float>(bSin(horizontal))*cosine*20.0f);
        Look.z=static_cast<float>(Eye.z+static_cast<float>(bSin(vertical))*20.0f);
    }
    if (ForwardInc!=0.0f)
    {
        const float amount=static_cast<float>(speed)*ForwardInc*elapsed;
        const bVector3& cameraDirection=*pCamera->GetDirection();
        const float x=static_cast<float>(amount*cameraDirection.x);
        const float y=static_cast<float>(amount*cameraDirection.y);
        Eye.x+=x; Eye.y+=y;
        Look.x+=x; Look.y+=y;
    }
    else if (ForwardAnalogInc!=0.0f)
    {
        const float amount=static_cast<float>(speed)*elapsed*ForwardAnalogInc;
        const bVector3& cameraDirection=*pCamera->GetDirection();
        const float x=static_cast<float>(amount*cameraDirection.x);
        const float y=static_cast<float>(amount*cameraDirection.y);
        const float z=static_cast<float>(amount*cameraDirection.z);
        Eye.x+=x; Eye.y+=y; Eye.z+=z;
        Look.x+=x; Look.y+=y; Look.z+=z;
    }
    if (StrafeInc!=0.0f)
    {
        const float amount=static_cast<float>(static_cast<float>(speed)*elapsed*StrafeInc);
        const unsigned short side=static_cast<unsigned short>(horizontal+B_ANGLE_QUARTER_TURN);
        const float y=static_cast<float>(static_cast<float>(bSin(side))*amount);
        const float x=static_cast<float>(static_cast<float>(bCos(side))*amount);
        Eye.x+=x; Eye.y+=y;
        Look.x+=x; Look.y+=y;
    }
    bVector3 up;
    ComputeBankedUpVector(&up,&Eye,&Look,0);
    bMatrix4 matrix;
    BuildGraphicsLookAtMatrix(&matrix,&Eye,&Look,&up);
    pCamera->SetFieldOfView(DEBUG_CAMERA_FIELD_OF_VIEW);
    pCamera->SetCameraMatrix(matrix,elapsed);
}
#pragma inline_depth()
