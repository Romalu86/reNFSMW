#include "DrawVehicle.h"
#include "../Bounds.h"
#include "../SmokeableInfo.hpp"
#include "../PhysicsObject.h"
#include "../../interfaces/simables/IVehicle.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../Render/RenderConn.h"
#include "../../../tools/attribsys/runtime/attribhash.h"

// PC006B9E70..006B9FDE; original DrawVehicle.cpp constructor.
DrawVehicle::DrawVehicle(const BehaviorParams& bp)
    : VehicleBehavior(bp,2),IRenderable(bp.fowner),IModel(this),
      IAttachable(this),mGeometry(0),mAttachments(new Sim::Attachments(this)),
      mEffects(),mCausality(0),mCausalityTime(0.0f)
{
    CollisionGeometry::IBoundable* boundable=
        GetOwner()->PcQueryInterface<CollisionGeometry::IBoundable>();
    if(boundable)
        mGeometry=const_cast<CollisionGeometry::Bounds*>(boundable->GetGeometryNode());
}

// PC00693900; original DrawVehicle.cpp own scope.
void DrawVehicle::SetCausality(HCAUSE from,float time)
{
    mCausality=from; mCausalityTime=time;
}

// PC00693920; original DrawVehicle.cpp own scope.
HCAUSE DrawVehicle::GetCausality() const
{
    return mCausality;
}

// PC00693940; original DrawVehicle.cpp own scope.
UCrc32 DrawVehicle::GetName() const
{
    return UCrc32(GetVehicle()->GetVehicleAttributes().MODEL().GetHash32());
}

// PC00693930; original DrawVehicle.cpp own scope.
void DrawVehicle::ReleaseModel()
{
    ReleaseChildModels();
}

// PC00693960; original DrawVehicle.cpp own scope.
bool DrawVehicle::IsHidden() const
{
    return !GetVehicle()->IsActive();
}

// PC00693980; original DrawVehicle.cpp own scope.
void DrawVehicle::HideModel()
{
    GetVehicle()->Deactivate();
}

int Vehicle_Part_Count = 0;

#pragma optimize("s", on)
void DrawVehicle::ReleaseChildModels()
{
    delete mAttachments;
    mAttachments=new Sim::Attachments(this);
}
#pragma optimize("", on)

void DrawVehicle::PlayEffect(UCrc32 id,const Attrib::Collection* effect,
    const UMath::Vector3& position,const UMath::Vector3& magnitude,bool relative)
{
    if(id.GetValue()==UCrc32::kNull.GetValue()) return;
    Effect* selected=0;
    for(EffectList::iterator it=mEffects.begin();it!=mEffects.end();++it) {
        if((*it)->Identifire.GetValue()==id.GetValue()) { selected=*it; break; }
    }
    if(!selected) {
        selected=new Effect(id,GetWorldID(),GetAttributes().GetConstCollection());
        mEffects.push_back(selected);
    }
    selected->Set(effect,position,magnitude,0,relative,0);
}

DrawVehicle::Part::Part(IModel* parent, unsigned int vehicleID,
    const CollisionGeometry::Bounds* geoms, const Attrib::Collection* spec,
    UCrc32 partname)
    : Sim::Model(parent, geoms, partname, 2), ITriggerableModel(this),
      mTrigger(0), mAttributes(spec, 0, 0)
{
    mOffScreenTask = false;
    mOffScreenTime = 0.0f;
    mVehicleID = vehicleID;
    ++Vehicle_Part_Count;
}

DrawVehicle::Part::~Part()
{
    RemoveTrigger();
    if (mOffScreenTask)
    {
        mOffScreenTask = false;
        mOffScreenTime = 0.0f;
    }
    --Vehicle_Part_Count;
}

void DrawVehicle::Part::GetTransform(UMath::Matrix4& transform) const
{
    ISimable* simable = GetSimable();
    if (simable)
        simable->GetTransform(transform);
    else if (mTrigger)
        mTrigger->GetObjectMatrix(transform);
    else
        transform = UMath::Matrix4::kIdentity;
}

void DrawVehicle::Part::OnProcessFrame(float dT)
{
    if (mOffScreenTask)
    {
        const float allowed = mAttributes.KILL_OFF_SCREEN();
        if (allowed > 0.0f)
        {
            if (!InView())
                mOffScreenTime += dT;
            else
                mOffScreenTime = 0.0f;
            if (mOffScreenTime > allowed)
                ReleaseModel();
        }
    }
}

void DrawVehicle::Part::RemoveTrigger()
{
    if (mTrigger)
    {
        delete mTrigger;
        mTrigger = 0;
    }
}

void DrawVehicle::Part::CreateTrigger(const UMath::Matrix4& matrix)
{
    UMath::Vector3 dimensions;
    GetCollisionGeometry()->GetHalfDimensions(dimensions);
    const float square = (dimensions.z * dimensions.z + dimensions.y * dimensions.y)
        + dimensions.x * dimensions.x;
    if (square <= 0.0f)
        RemoveTrigger();
    else if (!mTrigger)
        mTrigger = new SmackableTrigger(GetInstanceHandle(), false, matrix, dimensions, 0);
    else
    {
        mTrigger->Move(matrix, dimensions, false);
        mTrigger->Enable();
    }
}

void DrawVehicle::Part::OnBeginSimulation()
{
    if (mTrigger)
        mTrigger->Disable();
    RenderConn::Pkt_VehicleFragment_Open packet(GetWorldID(), mVehicleID,
        GetPartName(), GetCollisionGeometry()->fNameHash);
    BeginDraw(UCrc32(0x804C146Eu), &packet);
    if (!mOffScreenTask && mAttributes.KILL_OFF_SCREEN() > 0.0f)
    {
        mOffScreenTask = true;
        mOffScreenTime = 0.0f;
    }
    StartSequencer(UCrc32(mAttributes.EventSequencer().GetHash32()));
}

bool DrawVehicle::Part::OnDraw(Sim::Packet* packet)
{
    RenderConn::Pkt_VehicleFragment_Service* fragment =
        static_cast<RenderConn::Pkt_VehicleFragment_Service*>(packet);
    UpdateVisibility(fragment->InView(), fragment->DistanceToView());
    return true;
}

void DrawVehicle::Part::OnBeginDraw() {}

void DrawVehicle::Part::OnEndDraw()
{
    RemoveTrigger();
    if (mOffScreenTask)
        mOffScreenTask = false;
    ReleaseSequencer();
    StopEffects();
}

void DrawVehicle::Part::PlaceTrigger(const UMath::Matrix4& matrix, bool enable)
{
    CreateTrigger(matrix);
    if (!enable && mTrigger)
        mTrigger->Disable();
}

void DrawVehicle::StopEffects()
{
    for (EffectList::iterator it = mEffects.begin(); it != mEffects.end(); ++it)
        delete *it;
    mEffects.clear();
}

void DrawVehicle::StopEffect(UCrc32 identifire)
{
    for (EffectList::iterator iter = mEffects.begin(); iter != mEffects.end(); ++iter)
    {
        Effect* e=*iter;
        if (e->Identifire.GetValue() == identifire.GetValue())
        {
            delete e;
            mEffects.erase(iter);
            return;
        }
    }
}

DrawVehicle::~DrawVehicle()
{
    delete mAttachments;
    for(EffectList::iterator iter=mEffects.begin();iter!=mEffects.end();++iter)
        delete *iter;
}

// PC006B03E0..006B0479; complete operation, original binding provisional.
IModel::Enumerator* DrawVehicle::EnumerateChildren(IModel::Enumerator* enumerator) const
{
    const IAttachable::List* attachements = GetAttachments();
    if (!attachements)
        return enumerator;
    for (IAttachable::List::const_iterator iter = attachements->begin(); iter != attachements->end(); ++iter)
    {
        IAttachable* ia = *iter;
        IModel* model;
        ia->PcQueryInterface<IModel>(&model);
        if (model && UTL::COM::Comparator(static_cast<const IModel*>(this))(model->GetParentModel()))
        {
            if (!enumerator->OnModel(model))
                break;
        }
    }
    return enumerator;
}

// PC006B0480..006B04F3; complete operation, original binding provisional.
IModel* DrawVehicle::GetChildModel(UCrc32 name) const
{
    if (name == UCrc32::kNull)
        return 0;
    const IAttachable::List* attachements = GetAttachments();
    if (!attachements)
        return 0;
    for (IAttachable::List::const_iterator iter = attachements->begin(); iter != attachements->end(); ++iter)
    {
        IAttachable* ia = *iter;
        IModel* model;
        ia->PcQueryInterface<IModel>(&model);
        if (model && model->GetPartName() == name)
            return model;
    }
    return 0;
}

IModel* DrawVehicle::SpawnModel(UCrc32 renderNode,UCrc32 collisionNode,UCrc32 attributes)
{
    static_assert(sizeof(Part)==0xC4,"PC detached vehicle part allocation extent");
    if (Vehicle_Part_Count>120 || IModel::Count()>2296 || !mGeometry) return 0;
    const CollisionGeometry::Bounds* child=mGeometry->fCollection->GetChild(mGeometry,collisionNode);
    if (!child) return 0;
    const Attrib::Collection* specs=SmokeableSpawner::FindAttributes(attributes);
    if (!specs) return 0;
    return new Part(this,GetOwner()->GetWorldID(),child,specs,renderNode);
}
