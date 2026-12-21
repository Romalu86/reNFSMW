#include "../../camera/CameraAI.hpp"
#include "../../../Tools/Inc/ConversionUtil.hpp"
#include "../../ecstasy/eMath.hpp"
#include "../../frontend/FEJoyInput.hpp"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"

// Original FDR4 class declared in this source. Named fields are retained;
// complete historical container/base allocation ABI is not asserted.
class CDActionDebug : public CameraAI::Action, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director*);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float) ;
    void Update(float) ;
    void Reset() ;
    CDActionDebug(CameraAI::Director*);
    ~CDActionDebug() ;
    bool GetTrafficBasis(UMath::Matrix4&,UMath::Vector3&) ;
private:
    ActionQueue mActionQ; CameraMover* mMover;
    Attrib::StringKey mPrev; bool mDone;
};

// PC 00481810 | PS2 GetName__C13CDActionDebug
const Attrib::StringKey& CDActionDebug::GetName() const
{ static Attrib::StringKey name("CDActionDebug"); return name; }

// PC 00481890 | PS2 GetNext__C13CDActionDebug
Attrib::StringKey CDActionDebug::GetNext() const
{ if (mDone) return mPrev; return Attrib::StringKey(""); }

// PC 00481900 | PS2 GetMover__13CDActionDebug
CameraMover* CDActionDebug::GetMover()
{ return mMover; }

// PC 00481910 | PS2 SetSpecial__13CDActionDebugf
void CDActionDebug::SetSpecial(float value )
{ }

// PC 0046A860 | PS2 Reset__13CDActionDebug
void CDActionDebug::Reset()
{ }

CDActionDebug::CDActionDebug(CameraAI::Director* director)
    : mActionQ(0,0x98C7A2F5u,"CDActionDebug",false),mPrev(),mDone(false)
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

void CDActionDebug::Update(float)
{
    while(!mActionQ.IsEmpty()) {
        const ActionRef action=mActionQ.GetAction();
        if(!action.IsNull() && action.ID()==CAMERAACTION_DEBUG && !Tweak_EnableICEAuthoring) mDone=true;
        mActionQ.PopAction();
    }
}
