#include "../../Identifiers/Gameplay.hpp"
#include "../../camera/CameraAI.hpp"
#include "../../../Tools/Inc/ConversionUtil.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../frontend/FEJoyInput.hpp"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"

class CDActionDebug : public CameraAI::Action, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director* director);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float val) ;
    void Update(float dT) ;
    void Reset() ;
    CDActionDebug(CameraAI::Director* director);
    ~CDActionDebug() ;
    bool GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity) ;
private:
    ActionQueue mActionQ; CameraMover* mMover;
    Attrib::StringKey mPrev; bool mDone;
};

const Attrib::StringKey& CDActionDebug::GetName() const
{ static Attrib::StringKey name("CDActionDebug"); return name; }

Attrib::StringKey CDActionDebug::GetNext() const
{ if (mDone) return mPrev; return Attrib::StringKey(""); }

CameraMover* CDActionDebug::GetMover()
{ return mMover; }

void CDActionDebug::SetSpecial(float value )
{ }

void CDActionDebug::Reset()
{ }

CDActionDebug::CDActionDebug(CameraAI::Director* director)
    : mActionQ(0,WORLD_SERVICE_KEY_DEBUG_ACTION_QUEUE,"CDActionDebug",false),mPrev(),mDone(false)
{
    bVector3 eye(0.0f, 0.0f, 1.0f, 0.0f);
    bVector3 look(0.0f, 0.0f, 1.0f, 0.0f);
    if(CameraAI::Action* previous=director->GetAction()) {
        mPrev=previous->GetName();
        if(CameraMover* mover=previous->GetMover()) {
            Camera* camera=mover->GetCamera();
            eye=*camera->GetPosition();
            PcScaleAddVector3(&look,camera->GetPosition(),camera->GetDirection(),20.0f);
        }
    }
    mMover=new ("DebugWorldCameraMover", 0) DebugWorldCameraMover(director->GetViewID(),&eye,&look,JOYSTICK_PORT1);
}

CDActionDebug::~CDActionDebug()
{
    delete mMover;
}

CameraAI::Action* CDActionDebug::Construct(CameraAI::Director* director)
{
    return new CDActionDebug(director);
}

bool CDActionDebug::GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity)
{
    Camera* camera=mMover->GetCamera();
    bMatrix4 transform;
    eInvertTransformationMatrix(&transform,camera->GetCameraMatrix());
    ConversionUtil::RightToLeftMatrix4(transform,matrix);
    ConversionUtil::RightToLeftVector3(*camera->GetVelocityPosition(),velocity);
    return true;
}

CameraAI::Action::Prototype _CDActionDebug(UCrc32("CDActionDebug"),&CDActionDebug::Construct);

void CDActionDebug::Update(float dT)
{
    while(!mActionQ.IsEmpty()) {
        const ActionRef action=mActionQ.GetAction();
        if(!action.IsNull() && action.ID()==CAMERAACTION_DEBUG && !Tweak_EnableICEAuthoring) mDone=true;
        mActionQ.PopAction();
    }
}
