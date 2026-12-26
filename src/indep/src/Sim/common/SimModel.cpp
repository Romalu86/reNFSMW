#include "../../Identifiers/Gameplay.hpp"
#include "../SimModel.h"
#include "../../Physics/Bounds.h"
#include "../Simulation.h"
#include "../../Main/EventDynamicData.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../../tools/attribsys/runtime/attribsys.h"

Sim::Model::Model(IModel* parent, const CollisionGeometry::Bounds* geometry,
    UCrc32 nodename, std::size_t numinterfaces)
    : Object(static_cast<unsigned int>(numinterfaces)+4), IAttachable(this),
      IModel(this), EventSequencer::IContext(this),
      mParent(parent),mRoot(0),mNodeName(nodename),mGeometry(geometry),mSimable(0),
      mAttachments(0),mDistanceToView(0.0f),mInView(false),mIsRoot(parent==0),
      mSequencer(0),mChildren(),mService(0),mCausality(0),mCauseTime(0.0f),mEffects()
{
    if(parent) {
        mCausality=parent->GetCausality();
        mCauseTime=parent->GetCausalityTime();
        Attach(parent);
        for(IModel* root=parent;root;root=root->GetParentModel()) mRoot=root;
    }
}

Sim::Model::~Model()
{
    if(mAttachments) { delete mAttachments; mAttachments=0; }
    if(mService) { CloseService(mService); mService=0; }
    if(mSequencer) { mSequencer->Release(); mSequencer=0; }
    mEffects.DeleteAllElements();
}

bool Sim::Model::Attach(UTL::COM::IUnknown* pOther)
{
    if(!mAttachments) mAttachments=new Attachments(this);
    return mAttachments->Attach(pOther);
}

void Sim::Model::PlayEffect(UCrc32 id,const Attrib::Collection* effect,
    const UMath::Vector3& position,const UMath::Vector3& magnitude,bool relative)
{
    if(id.GetValue()==UCrc32::kNull.GetValue()) return;
    Effect* selected=0;
    for(Sim::Effect* e=mEffects.GetHead();e!=mEffects.EndOfList();e=e->GetNext()) {
        Effect* item=static_cast<Effect*>(e);
        if(item->Identifire.GetValue()==id.GetValue()) { selected=item; break; }
    }
    if(!selected) {
        selected=new Effect(id,GetWorldID(),GetAttributes().GetConstCollection());
        mEffects.AddTail(selected);
    }
    selected->Set(effect,position,magnitude,0,relative,0);
}

void Sim::Model::GetLinearVelocity(UMath::Vector3& velocity) const
{
    if (mSimable)
        mSimable->GetLinearVelocity(velocity);
    else
        velocity = UMath::Vector3::kZero;
}

void Sim::Model::GetAngularVelocity(UMath::Vector3& velocity) const
{
    if (mSimable)
        mSimable->GetAngularVelocity(velocity);
    else
        velocity = UMath::Vector3::kZero;
}

bool Sim::Model::SetDynamicData(const EventSequencer::System* system , EventDynamicData* data)
{
    data->fWorldID = GetWorldID();
    data->fhModel = reinterpret_cast<unsigned int>(GetInstanceHandle());
    UMath::Matrix4 transform;
    GetTransform(transform);
    data->fPosition = transform.v3;
    data->fVector = transform.v2;
    GetLinearVelocity(reinterpret_cast<UMath::Vector3&>(data->fVelocity));
    GetAngularVelocity(reinterpret_cast<UMath::Vector3&>(data->fAngularVelocity));
    if (mSimable)
        data->fhSimable = reinterpret_cast<unsigned int>(mSimable->GetInstanceHandle());
    return true;
}

namespace Sim { namespace Internal { extern "C" float mTime; } }

void Sim::Model::StartSequencer(UCrc32 name)
{
    if (!mSequencer && name.GetValue() != 0)
        mSequencer = EventSequencer::Create(this, this, name, Sim::Internal::mTime, 1.0f);
}

void Sim::Model::ReleaseSequencer()
{
    if (mSequencer)
    {
        mSequencer->Release();
        mSequencer = 0;
    }
}

WUID Sim::Model::GetWorldID() const
{
    return reinterpret_cast<unsigned int>(GetInstanceHandle()) | WORLD_ID_BIT_SIMULATION_MODEL;
}

void Sim::Model::EndSimulation()
{
    if (mSimable)
    {
        Detach(mSimable);
        mSimable = 0;
    }
}

void Sim::Model::EndDraw()
{
    if (mService)
    {
        CloseService(mService);
        mService = 0;
        OnEndDraw();
        mInView = false;
        mDistanceToView = 0.0f;
    }
}

bool Sim::Model::Detach(UTL::COM::IUnknown* pOther)
{
    return mAttachments ? mAttachments->Detach(pOther) : false;
}

bool Sim::Model::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments ? mAttachments->IsAttached(pOther) : false;
}

const IAttachable::List* Sim::Model::GetAttachments() const
{
    return mAttachments ? &mAttachments->GetList() : 0;
}

void Sim::Model::ReleaseModel()
{
    ReleaseChildModels();
    EndDraw();
    EndSimulation();
    ReleaseGC();
}

bool Sim::Model::OnService(HSIMSERVICE service, Packet* packet)
{
    return service == mService && !IsDirty() ? OnDraw(packet) : false;
}

#pragma optimize("y", off)
IModel::Enumerator* Sim::Model::EnumerateChildren(Enumerator* enumerator) const
{
    for (Children::const_iterator it = mChildren.begin(); it != mChildren.end(); ++it)
        if (!enumerator->OnModel(*it))
            break;
    return enumerator;
}
#pragma optimize("", on)

bool Sim::Model::IsHidden() const
{
    return mService == 0;
}

void Sim::Model::HideModel()
{
    EndDraw();
    EndSimulation();
}

void Sim::Model::BeginDraw(UCrc32 service, Packet* what)
{
    if (!mService)
    {
        mService = OpenService(service, what);
        OnBeginDraw();
    }
}

void Sim::Model::OnDetached(IAttachable* pOther)
{
    if(UTL::COM::Comparator(mSimable)(pOther)) {
        OnEndSimulation();
        mSimable=0;
    }
    if(UTL::COM::Comparator(mParent)(pOther)) {
        ReleaseModel();
        mParent=0;
    }
    for(Children::iterator iter=mChildren.begin();iter!=mChildren.end();++iter) {
        IModel* imodel=*iter;
        if(UTL::COM::Comparator(pOther)(imodel)) {
            mChildren.erase(iter);
            return;
        }
    }
}

IModel* Sim::Model::GetChildModel(UCrc32 name) const
{
    if(name.GetValue()==UCrc32::kNull.GetValue()) return 0;
    for(Children::const_iterator iter=mChildren.begin();iter!=mChildren.end();++iter) {
        IModel* imodel=*iter;
        if(imodel->GetPartName().GetValue()==name.GetValue()) return imodel;
    }
    return 0;
}

void Sim::Model::StopEffect(UCrc32 identifire)
{
    for(Sim::Effect* e=mEffects.GetHead();e!=mEffects.EndOfList();e=e->GetNext()) {
        if(static_cast<Effect*>(e)->Identifire.GetValue()==identifire.GetValue()) {
            e->Remove();
            delete e;
            return;
        }
    }
}

void Sim::Model::StopEffects()
{
    mEffects.DeleteAllElements();
}

void Sim::Model::OnAttached(IAttachable* pOther)
{
    if (!mSimable) {
        ISimable* simable=pOther->PcQueryInterface<ISimable>();
        if (simable) {
            mSimable=simable;
            OnBeginSimulation();
        }
    }
    IModel* child=pOther->PcQueryInterface<IModel>();
    if (child && child->GetParentModel()==static_cast<IModel*>(this)) {
        if (mGeometry && mChildren.capacity()<mGeometry->fNumChildren)
            mChildren.reserve(mGeometry->fNumChildren);
        mChildren.push_back(child);
    }
}

void Sim::Model::ReleaseChildModels()
{
    Children children(mChildren);
    for (Children::iterator it=children.begin();it!=children.end();++it)
        (*it)->ReleaseModel();
    Children empty;
    empty.swap(mChildren);
}
