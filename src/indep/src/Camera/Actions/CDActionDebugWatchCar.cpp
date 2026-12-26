#include "../../camera/CameraAI.hpp"
#include "../../../Tools/Inc/ConversionUtil.hpp"
#include "../../Generated/AttribSys/Classes/pvehicle.h"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"



class CDActionDebugWatchCar : public CameraAI::Action, public IDebugWatchCar, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director* director);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float val) ;
    void Update(float dT) ;
    void Reset() ;
    CDActionDebugWatchCar(CameraAI::Director* director);
    ~CDActionDebugWatchCar() ;
    bool GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity) ;
    ISimable* GetSimable() ;
    void ReleaseTarget(); void AquireTarget();
private:
    CameraMover* mMover; CameraAnchor* mAnchor;
    WorldConn::Reference mTarget; Attrib::StringKey mPrev; HSIMABLE mhSimable;
};


const Attrib::StringKey& CDActionDebugWatchCar::GetName() const
{ static Attrib::StringKey name("CDActionDebugWatchCar"); return name; }


#pragma optimize("y", off)
Attrib::StringKey CDActionDebugWatchCar::GetNext() const
{ if (CameraDebugWatchCar) return Attrib::StringKey(); return mPrev; }
#pragma optimize("", on)


CameraMover* CDActionDebugWatchCar::GetMover()
{ return mMover; }


void CDActionDebugWatchCar::SetSpecial(float value )
{ }


void CDActionDebugWatchCar::Reset()
{ }


ISimable* CDActionDebugWatchCar::GetSimable()
{ return ISimable::FindInstance(mhSimable); }


void CDActionDebugWatchCar::ReleaseTarget()
{ if (mTarget.IsValid()) { mhSimable=0; mTarget.Set(0); } }


void CDActionDebugWatchCar::Update(float dT)
{
    AquireTarget();
    if (mTarget.IsValid()) {
        mAnchor->SetWorldID(mTarget.GetWorldID());
        mAnchor->Update(dT,*mTarget.GetMatrix(),*mTarget.GetVelocity(),*mTarget.GetAcceleration());
    }
}

int mToggleCar;
eVehicleList mToggleCarList=VEHICLE_ALL;

void CDActionDebugWatchCar::AquireTarget()
{
    if (!mhSimable || !ISimable::FindInstance(mhSimable)) ReleaseTarget();
    if (mToggleCar<0 || static_cast<int>(mToggleCarList)<0 || mToggleCarList>=VEHICLE_MAX) return;
    const IVehicle::List& vehicles=IVehicle::GetList(mToggleCarList);
    if (vehicles.empty()) return;
    IVehicle* vehicle=vehicles[static_cast<unsigned int>(mToggleCar)%vehicles.size()];
    if (!vehicle) return;
    ISimable* simable=vehicle->GetSimable();
    if (simable->GetInstanceHandle()==mhSimable) return;
    const unsigned int worldID=simable->GetWorldID();
    if (!worldID) return;
    ReleaseTarget();
    const char* model=vehicle->GetVehicleAttributes().MODEL().mString;
    mAnchor->SetModel(static_cast<int>(bStringHash(model?model:"")));
    mTarget.Set(worldID);
    mhSimable=vehicle->GetSimable()->GetInstanceHandle();
}

CDActionDebugWatchCar::CDActionDebugWatchCar(CameraAI::Director* director)
    : IDebugWatchCar(this),mTarget(0),mPrev(director->GetAction()->GetName()),mhSimable(0)
{
    mAnchor=new (__FILE__, __LINE__) CameraAnchor(0);
    mMover=new ("CubicCameraMover", 0) CubicCameraMover(director->GetViewID(),mAnchor,3,false,false,false,true);
}

CDActionDebugWatchCar::~CDActionDebugWatchCar()
{
    ReleaseTarget();
    delete mMover;
    delete mAnchor;
}

CameraAI::Action* CDActionDebugWatchCar::Construct(CameraAI::Director* director)
{
    return director->GetAction()?new CDActionDebugWatchCar(director):0;
}

#pragma optimize("y", off)
#pragma auto_inline(off)
bool CDActionDebugWatchCar::GetTrafficBasis(UMath::Matrix4& matrix,UMath::Vector3& velocity)
{
    if(!mTarget.IsValid()) return false;
    ConversionUtil::RightToLeftMatrix4(*mTarget.GetMatrix(),matrix);
    ConversionUtil::RightToLeftVector3(*mTarget.GetVelocity(),velocity);
    return true;
}
#pragma auto_inline(on)
#pragma optimize("", on)

CameraAI::Action::Prototype _CDActionDebugWatchCar(UCrc32("CDActionDebugWatchCar"),&CDActionDebugWatchCar::Construct);
