#include "DrawVehicle.h"
#include "../../Sim/SimEffect.h"
#include "../../generated/attribsys/classes/effects.h"
#include "../../Render/RenderConn.h"
#include "../../Sim/Simulation.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../interfaces/simables/ICollisionBody.h"
#include "../../generated/attribsys/classes/pvehicle.h"

class IAIHelicopter;
class IVehicle;
class ICollisionBody;
// Original class and named members; complete native factory allocates0x10C.
class DrawHeli : public DrawVehicle
{
public:
    typedef DrawVehicle Base;
    static Behavior* Construct(const BehaviorParams& params);
protected:
    explicit DrawHeli(const BehaviorParams& params);
    virtual ~DrawHeli();
    virtual void HidePart(const UCrc32& name ) {}
    virtual void ShowPart(const UCrc32& name ) {}
    virtual bool IsPartVisible(const UCrc32& name ) const { return true; }
    virtual bool InView() const { return mInView; }
    virtual bool IsRenderable() const
    { return CheckService(mRenderService) == Sim::CONNSTATUS_READY; }
    virtual float DistanceToView() const { return mDistanceToView; }
    virtual void Reset() {}
    virtual void OnTaskSimulate(float dT ) {}
    virtual bool OnService(HSIMSERVICE service, Sim::Packet* packet);
    virtual void OnBehaviorChange(const UCrc32& mechanic);
    virtual bool OnTask(HSIMTASK task, float dT);
    void OnService(RenderConn::Pkt_Heli_Service& packet);
private:
    HSIMSERVICE mRenderService;
    Sim::Effect mEffect;
    Attrib::Gen::effects mWash;
    HSIMTASK mWashTask;
    bool mInView;
    float mDistanceToView;
    IAIHelicopter* mIAIHelicopter;
    IVehicle* mIVehicle;
    ICollisionBody* mCollisionBody;
};

DrawHeli::DrawHeli(const BehaviorParams& params)
    : DrawVehicle(params),mRenderService(0),mEffect(0,0),
      mWash(Attrib::StringToKey("heliwash"),0,0),mInView(false),mDistanceToView(0.0f)
{
    const char* model=GetVehicle()->GetVehicleAttributes().MODEL().GetString();
    if(!model) model="";
    RenderConn::Pkt_Heli_Open packet(model,GetOwner()->GetWorldID(),GetVehicle()->IsSpooled());
    mWashTask=AddTask(UCrc32("Physics"),1.0f,0.0f,Sim::TASK_FRAME_VARIABLE);
    Sim::ProfileTask(mWashTask,"HeliWash");
    mRenderService=OpenService(UCrc32(0x804C146Eu),&packet);
    mIVehicle=GetOwner()->PcQueryInterface<IVehicle>();
    mCollisionBody=GetOwner()->PcQueryInterface<ICollisionBody>();
}
Behavior* DrawHeli::Construct(const BehaviorParams& params) { return new DrawHeli(params); }
static_assert(sizeof(DrawHeli)==0x10C,"PC helicopter-draw complete allocation extent");

DrawHeli::~DrawHeli()
{
    RemoveTask(mWashTask);
    CloseService(mRenderService);
}

bool DrawHeli::OnService(HSIMSERVICE service, Sim::Packet* packet)
{
    if (service != mRenderService)
        return false;
    if (!IsHidden())
    {
        OnService(*static_cast<RenderConn::Pkt_Heli_Service*>(packet));
        return true;
    }
    mInView = false;
    return false;
}

#include "../../interfaces/simables/IHelicopter.h"
#include "../../World/WWorldPos.h"
#include "../../../bware/inc/bMath.hpp"

bool DrawHeli::OnTask(HSIMTASK task,float dT)
{
    (void)dT;
    if (task!=mWashTask) return false;
    if (IsHidden() || !mCollisionBody) {
        mEffect.Stop();
        return true;
    }
    const WWorldPos world=GetOwner()->GetWPos();
    if (world.OnValidFace()) {
        UMath::Vector3 position=GetVehicle()->GetPosition();
        const float elevation=GetOwner()->GetWPos().HeightAtPoint(position);
        const float height=position.y-elevation;
        position.y=elevation;
        const UMath::Vector4& normal=mCollisionBody->GetGroundNormal();
        const float strength=1.0f-PcClampedRangeFraction(height,5.0f,30.0f);
        if (strength>0.0f) {
            UMath::Vector3 magnitude={normal.x*strength,normal.y*strength,normal.z*strength};
            mEffect.Pause(false);
            mEffect.Set(mWash.GetConstCollection(),position,magnitude,0,false,0);
            return true;
        }
    }
    mEffect.Pause(true);
    return true;
}

void DrawHeli::OnBehaviorChange(const UCrc32& mechanic)
{
    if (mechanic.GetValue()==BEHAVIOR_MECHANIC_RIGIDBODY.GetHash32())
        mCollisionBody=GetOwner()->PcQueryInterface<ICollisionBody>();
}

void DrawHeli::OnService(RenderConn::Pkt_Heli_Service& packet)
{
    mInView=packet.InView();
    mDistanceToView=packet.DistanceToView();
    if (mIVehicle) {
        mIAIHelicopter=mIVehicle->PcQueryInterface<IAIHelicopter>();
        if (mIAIHelicopter) {
            packet.SetShadowScale(mIAIHelicopter->GetShadowScale());
            packet.SetDustStormIntensity(mIAIHelicopter->GetDustStormIntensity());
        }
    }
}

Behavior::Prototype __DrawHeli(UCrc32("DrawHeli"),&DrawHeli::Construct);
