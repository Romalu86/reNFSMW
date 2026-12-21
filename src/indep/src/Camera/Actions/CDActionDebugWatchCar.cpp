#include "../../camera/CameraAI.hpp"
#include "../../../Tools/Inc/ConversionUtil.hpp"
#include "../../Generated/AttribSys/Classes/pvehicle.h"
#include "../../Sim/SimAttachable.h"
#include "../../World/WorldConn.h"
#include "../../interfaces/simentities/IPlayer.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simactivities/ITrafficMgr.h"

// Original FDR4 class declared in this source. Named fields are retained;
// complete historical container/base allocation ABI is not asserted.
class CDActionDebugWatchCar : public CameraAI::Action, public IDebugWatchCar, public ITrafficCenter
{
public:
    static CameraAI::Action* Construct(CameraAI::Director*);
    const Attrib::StringKey& GetName() const ;
    Attrib::StringKey GetNext() const ;
    CameraMover* GetMover() ;
    void SetSpecial(float) ;
    void Update(float) ;
    void Reset() ;
    CDActionDebugWatchCar(CameraAI::Director*);
    ~CDActionDebugWatchCar() ;
    bool GetTrafficBasis(UMath::Matrix4&,UMath::Vector3&) ;
    ISimable* GetSimable() ;
    void ReleaseTarget(); void AquireTarget();
private:
    CameraMover* mMover; CameraAnchor* mAnchor;
    WorldConn::Reference mTarget; Attrib::StringKey mPrev; HSIMABLE mhSimable;
};

// PC 00481AC0 | PS2 GetName__C21CDActionDebugWatchCar
const Attrib::StringKey& CDActionDebugWatchCar::GetName() const
{ static Attrib::StringKey name("CDActionDebugWatchCar"); return name; }

// PC 00481B40 | PS2 GetNext__C21CDActionDebugWatchCar
#pragma optimize("y", off)
Attrib::StringKey CDActionDebugWatchCar::GetNext() const
{ if (CameraDebugWatchCar) return Attrib::StringKey(); return mPrev; }
#pragma optimize("", on)

// PC 00481B90 | PS2 GetMover__21CDActionDebugWatchCar
CameraMover* CDActionDebugWatchCar::GetMover()
{ return mMover; }

// PC 00481BA0 | PS2 SetSpecial__21CDActionDebugWatchCarf
void CDActionDebugWatchCar::SetSpecial(float value )
{ }

// PC 0046AA90 | PS2 Reset__21CDActionDebugWatchCar
void CDActionDebugWatchCar::Reset()
{ }

// PC 0047A880 | PS2 GetSimable__21CDActionDebugWatchCar
ISimable* CDActionDebugWatchCar::GetSimable()
{ return ISimable::FindInstance(mhSimable); }

// PC 0046AAA0 | PS2 ReleaseTarget__21CDActionDebugWatchCar
void CDActionDebugWatchCar::ReleaseTarget()
{ if (mTarget.IsValid()) { mhSimable=0; mTarget.Set(0); } }

// PC 0047A9C0 | PS2 Update__21CDActionDebugWatchCarf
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
