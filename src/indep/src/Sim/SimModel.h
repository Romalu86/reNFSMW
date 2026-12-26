#pragma once
#include "SimObject.h"
#include "SimAttachable.h"
#include "SimEffect.h"
#include "../interfaces/simmodels/IModel.h"
#include "../../bware/inc/bList.hpp"
struct _type_SimModelChildren;
namespace Sim {

class Model : public Object, public IAttachable, public IModel,
              public EventSequencer::IContext,
              public UTL::Collections::GarbageNode<Model,2296> {
public:

    struct Effect : public Sim::Effect
    {
        Effect(UCrc32 id,unsigned int pcOwner,const Attrib::Collection* pcParticipant);
        UCrc32 Identifire;
    };
    typedef UTL::Std::vector<IModel*,_type_SimModelChildren> Children;
    Model(IModel* parent,const CollisionGeometry::Bounds* geometry,UCrc32 nodename,std::size_t numinterfaces);
    virtual ~Model();
    virtual bool SetDynamicData(const EventSequencer::System* system,EventDynamicData* data);
    virtual bool Attach(UTL::COM::IUnknown* pOther);
    virtual bool Detach(UTL::COM::IUnknown* pOther);
    virtual bool IsAttached(const UTL::COM::IUnknown* pOther) const;
    virtual void OnAttached(IAttachable* pOther);
    virtual void OnDetached(IAttachable* pOther);
    virtual const IAttachable::List* GetAttachments() const;
    virtual void GetLinearVelocity(UMath::Vector3& velocity) const;
    virtual void GetAngularVelocity(UMath::Vector3& velocity) const;
    virtual IModel* SpawnModel(UCrc32 rendernode,UCrc32 collisionnode,UCrc32 attributes);
    virtual EventSequencer::IEngine* GetEventSequencer();
    virtual bool InView() const;
    virtual float DistanceToView() const;
    virtual UCrc32 GetPartName() const;
    virtual bool IsHidden() const;
    virtual IModel* GetChildModel(UCrc32 name) const;
    virtual IModel* GetRootModel() const;
    virtual IModel* GetParentModel() const;
    virtual WUID GetWorldID() const;
    virtual const CollisionGeometry::Bounds* GetCollisionGeometry() const;
    virtual void ReleaseModel();
    virtual ISimable* GetSimable() const;
    virtual void ReleaseChildModels();
    virtual bool IsRootModel() const;
    virtual void HideModel();
    virtual void HidePart(const UCrc32& nodename);
    virtual void ShowPart(const UCrc32& nodename);
    virtual bool IsPartVisible(const UCrc32& nodename) const;
    virtual void PlayEffect(UCrc32 id,const Attrib::Collection* effect,const UMath::Vector3& position,const UMath::Vector3& magnitude,bool relative);
    virtual void StopEffect(UCrc32 identifire);
    virtual void StopEffects();
    virtual void SetCausality(HCAUSE from,float timeValue);
    virtual HCAUSE GetCausality() const;
    virtual float GetCausalityTime() const;
    virtual Enumerator* EnumerateChildren(Enumerator* enumerator) const;
protected:
    void StartSequencer(UCrc32 name);
    void ReleaseSequencer();
    void BeginDraw(UCrc32 service,Packet* what);
    void EndDraw();
    void EndSimulation();
    void UpdateVisibility(bool visible,float distance);
    bool IsRendering() const;
    bool IsSimulating() const;
    virtual void OnBeginSimulation();
    virtual void OnEndSimulation();
    virtual void OnBeginDraw();
    virtual bool OnDraw(Packet* packet)=0;
    virtual void OnEndDraw();
    virtual bool OnService(HSIMSERVICE hCon,Packet* pkt);
private:
    IModel* mParent;
    IModel* mRoot;
    UCrc32 mNodeName;
    const CollisionGeometry::Bounds* mGeometry;
    ISimable* mSimable;
    Attachments* mAttachments;
    float mDistanceToView;
    bool mInView;
    const bool mIsRoot;
    EventSequencer::IEngine* mSequencer;
    Children mChildren;
    HSIMSERVICE mService;
    HCAUSE mCausality;
    float mCauseTime;
    bTList<Effect> mEffects;
};
}

inline EventSequencer::IEngine* Sim::Model::GetEventSequencer()
{
    return mSequencer;
}

inline bool Sim::Model::InView() const
{
    return mInView;
}

inline float Sim::Model::DistanceToView() const
{
    return mDistanceToView;
}

inline UCrc32 Sim::Model::GetPartName() const
{
    return mNodeName;
}

inline IModel* Sim::Model::GetRootModel() const
{
    return mRoot ? mRoot : const_cast<Model*>(this);
}

inline IModel* Sim::Model::GetParentModel() const
{
    return mParent;
}

inline ISimable* Sim::Model::GetSimable() const
{
    return mSimable;
}

inline bool Sim::Model::IsRootModel() const
{
    return mIsRoot;
}

inline void Sim::Model::SetCausality(HCAUSE from, float time)
{
    mCausality = from;
    mCauseTime = time;
}

inline HCAUSE Sim::Model::GetCausality() const
{
    return mCausality;
}

inline float Sim::Model::GetCausalityTime() const
{
    return mCauseTime;
}

inline const CollisionGeometry::Bounds* Sim::Model::GetCollisionGeometry() const
{
    return mGeometry;
}

inline IModel* Sim::Model::SpawnModel(UCrc32 rendernode , UCrc32 collisionnode , UCrc32 attributes )
{
    return 0;
}

inline void Sim::Model::HidePart(const UCrc32& nodename )
{

}

inline void Sim::Model::ShowPart(const UCrc32& nodename )
{

}

inline bool Sim::Model::IsPartVisible(const UCrc32& nodename ) const
{
    return false;
}

inline void Sim::Model::OnBeginSimulation()
{

}

inline void Sim::Model::OnEndSimulation()
{

}

inline void Sim::Model::OnBeginDraw()
{

}

inline void Sim::Model::OnEndDraw()
{

}

inline void Sim::Model::UpdateVisibility(bool visible, float distance)
{
    mInView = visible;
    mDistanceToView = distance;
}

inline bool Sim::Model::IsRendering() const { return mService!=0; }
inline bool Sim::Model::IsSimulating() const { return mSimable!=0; }

inline Sim::Model::Effect::Effect(UCrc32 id,unsigned int pcOwner,const Attrib::Collection* pcParticipant)
    : Sim::Effect(pcOwner,pcParticipant),Identifire(id)
{
}
