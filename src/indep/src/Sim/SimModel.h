#pragma once
#include "SimObject.h"
#include "SimAttachable.h"
#include "SimEffect.h"
#include "../interfaces/simmodels/IModel.h"
#include "../../bware/inc/bList.hpp"
struct _type_SimModelChildren;
namespace Sim {
// Original named members; native construction and every inherited base establish
// the complete0x94-byte PC model representation.
class Model : public Object, public IAttachable, public IModel,
              public EventSequencer::IContext,
              public UTL::Collections::GarbageNode<Model,2296> {
public:
    // Original SimModel.h nested class; native Identifire is at+58.
    // The inherited0x58-byte effect plus identifier has native extent0x5C.
    struct Effect : public Sim::Effect
    {
        Effect(UCrc32,unsigned int,const Attrib::Collection*);
        UCrc32 Identifire;
    };
    typedef UTL::Std::vector<IModel*,_type_SimModelChildren> Children;
    Model(IModel*,const CollisionGeometry::Bounds*,UCrc32,std::size_t);
    virtual ~Model();
    virtual bool SetDynamicData(const EventSequencer::System*,EventDynamicData*);
    virtual bool Attach(UTL::COM::IUnknown*);
    virtual bool Detach(UTL::COM::IUnknown*);
    virtual bool IsAttached(const UTL::COM::IUnknown*) const;
    virtual void OnAttached(IAttachable*);
    virtual void OnDetached(IAttachable*);
    virtual const IAttachable::List* GetAttachments() const;
    virtual void GetLinearVelocity(UMath::Vector3&) const;
    virtual void GetAngularVelocity(UMath::Vector3&) const;
    virtual IModel* SpawnModel(UCrc32,UCrc32,UCrc32);
    virtual EventSequencer::IEngine* GetEventSequencer();
    virtual bool InView() const;
    virtual float DistanceToView() const;
    virtual UCrc32 GetPartName() const;
    virtual bool IsHidden() const;
    virtual IModel* GetChildModel(UCrc32) const;
    virtual IModel* GetRootModel() const;
    virtual IModel* GetParentModel() const;
    virtual WUID GetWorldID() const;
    virtual const CollisionGeometry::Bounds* GetCollisionGeometry() const;
    virtual void ReleaseModel();
    virtual ISimable* GetSimable() const;
    virtual void ReleaseChildModels();
    virtual bool IsRootModel() const;
    virtual void HideModel();
    virtual void HidePart(const UCrc32&);
    virtual void ShowPart(const UCrc32&);
    virtual bool IsPartVisible(const UCrc32&) const;
    virtual void PlayEffect(UCrc32,const Attrib::Collection*,const UMath::Vector3&,const UMath::Vector3&,bool);
    virtual void StopEffect(UCrc32);
    virtual void StopEffects();
    virtual void SetCausality(HCAUSE,float);
    virtual HCAUSE GetCausality() const;
    virtual float GetCausalityTime() const;
    virtual Enumerator* EnumerateChildren(Enumerator*) const;
protected:
    void StartSequencer(UCrc32);
    void ReleaseSequencer();
    void BeginDraw(UCrc32,Packet*);
    void EndDraw();
    void EndSimulation();
    void UpdateVisibility(bool,float);
    bool IsRendering() const;
    bool IsSimulating() const;
    virtual void OnBeginSimulation();
    virtual void OnEndSimulation();
    virtual void OnBeginDraw();
    virtual bool OnDraw(Packet*)=0;
    virtual void OnEndDraw();
    virtual bool OnService(HSIMSERVICE,Packet*);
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


inline void Sim::Model::HidePart(const UCrc32& name )
{
    
}


inline void Sim::Model::ShowPart(const UCrc32& name )
{
    
}


inline bool Sim::Model::IsPartVisible(const UCrc32& name ) const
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

inline void Sim::Model::UpdateVisibility(bool inView, float distance)
{
    mInView = inView;
    mDistanceToView = distance;
}

// Complete original own getters, native flag-producing inline uses in WakeUp.
inline bool Sim::Model::IsRendering() const { return mService!=0; }
inline bool Sim::Model::IsSimulating() const { return mSimable!=0; }

// Original SimModel.h lines167/169; native inline body006F46E6..006F46FC.
inline Sim::Model::Effect::Effect(UCrc32 id,unsigned int pcOwner,const Attrib::Collection* pcParticipant)
    : Sim::Effect(pcOwner,pcParticipant),Identifire(id)
{
}
