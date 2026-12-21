#pragma once
#include "../VehicleBehaviors.h"
#include "../../interfaces/simables/IRenderable.h"
#include "../../interfaces/simables/ISimable.h"
#include "../../Sim/SimAttachable.h"
#include "../../Sim/SimModel.h"
#include "../../Sim/SimEffect.h"
#include "../../interfaces/simmodels/ITriggerableModel.h"
#include "../../generated/attribsys/classes/smackable.h"
#include "../../physics/SmackableTrigger.h"
// Original inheritance and named members; full native construction/destruction
// and the complete derived allocations establish this0x84-byte base.
class DrawVehicle : public VehicleBehavior, public IRenderable, public IModel, private IAttachable
{
public:
    DrawVehicle(const BehaviorParams&);
    virtual ~DrawVehicle();
    virtual HMODEL GetModelHandle() const;
    virtual const IModel* GetModel() const;
    virtual IModel* GetModel();
    virtual bool IsHidden() const;
    virtual void OnProcessFrame(float);
    virtual void GetLinearVelocity(UMath::Vector3&) const;
    virtual void GetAngularVelocity(UMath::Vector3&) const;
    virtual void GetTransform(UMath::Matrix4&) const;
    virtual void ReleaseChildModels();
    virtual UCrc32 GetName() const;
    virtual UCrc32 GetPartName() const;
    virtual WUID GetWorldID() const;
    virtual const CollisionGeometry::Bounds* GetCollisionGeometry() const;
    virtual const Attrib::Instance& GetAttributes() const;
    virtual void ReleaseModel();
    virtual ISimable* GetSimable() const;
    virtual IModel* GetChildModel(UCrc32) const;
    virtual IModel* GetRootModel() const;
    virtual IModel* GetParentModel() const;
    virtual IModel* SpawnModel(UCrc32,UCrc32,UCrc32);
    virtual bool IsRootModel() const;
    virtual void HideModel();
    virtual EventSequencer::IEngine* GetEventSequencer();
    virtual void PlayEffect(UCrc32,const Attrib::Collection*,const UMath::Vector3&,const UMath::Vector3&,bool);
    virtual void StopEffect(UCrc32);
    virtual void StopEffects();
    virtual void SetCausality(HCAUSE,float);
    virtual HCAUSE GetCausality() const;
    virtual float GetCausalityTime() const;
    virtual Enumerator* EnumerateChildren(Enumerator*) const;
    virtual bool Attach(UTL::COM::IUnknown*);
    virtual bool Detach(UTL::COM::IUnknown*);
    virtual bool IsAttached(const UTL::COM::IUnknown*) const;
    virtual void OnAttached(IAttachable*);
    virtual void OnDetached(IAttachable*);
    virtual const IAttachable::List* GetAttachments() const;
private:
    class Part : public Sim::Model, public ITriggerableModel
    {
    public:
        Part(IModel* parent, unsigned int vehicleID,
            const CollisionGeometry::Bounds* geometry, const Attrib::Collection* spec,
            UCrc32 partName);
        virtual ~Part();
        virtual void GetTransform(UMath::Matrix4& transform) const;
        virtual void PlaceTrigger(const UMath::Matrix4& matrix, bool enable);
        virtual const Attrib::Instance& GetAttributes() const { return mAttributes; }
        virtual void OnProcessFrame(float dT);
        virtual void OnBeginSimulation();
        virtual void OnBeginDraw();
        virtual bool OnDraw(Sim::Packet* packet);
        virtual void OnEndDraw();
    private:
        enum State { S_NONE=0, S_DRAW=1, S_HIDE=2, S_TRIGGER=3 };
        void SetState(State state);
        void CreateTrigger(const UMath::Matrix4& matrix);
        void RemoveTrigger();
        State mState;
        SmackableTrigger* mTrigger;
        Attrib::Gen::smackable mAttributes;
        bool mOffScreenTask;
        float mOffScreenTime;
        WUID mVehicleID;
    };
    struct Effect : public Sim::Effect
    {
        UCrc32 Identifire;
        Effect(UCrc32 identifier, WUID owner, const Attrib::Collection* parent)
            : Sim::Effect(owner, parent), Identifire(identifier) {}
    };
    typedef UTL::Std::list<Effect*,_type_list> EffectList;
    CollisionGeometry::Bounds* mGeometry;
    Sim::Attachments* mAttachments;
    EffectList mEffects;
    HCAUSE mCausality;
    float mCausalityTime;
};

// PC006B90C0; original own DrawVehicle.h definition.
inline HMODEL DrawVehicle::GetModelHandle() const
{
    return GetInstanceHandle();
}

// PC006B8F30; original own DrawVehicle.h definition.
inline const IModel* DrawVehicle::GetModel() const
{
    return this;
}

// PC006B8F20; original own DrawVehicle.h definition.
inline IModel* DrawVehicle::GetModel()
{
    return this;
}

// PC006B8F40; original own DrawVehicle.h definition.
inline void DrawVehicle::OnProcessFrame(float)
{
    
}

// PC006B8F50; original own DrawVehicle.h definition.
inline void DrawVehicle::GetLinearVelocity(UMath::Vector3& velocity) const
{
    GetOwner()->GetLinearVelocity(velocity);
}

// PC006B8F60; original own DrawVehicle.h definition.
inline void DrawVehicle::GetAngularVelocity(UMath::Vector3& velocity) const
{
    GetOwner()->GetAngularVelocity(velocity);
}

// PC006B8F70; original own DrawVehicle.h definition.
inline void DrawVehicle::GetTransform(UMath::Matrix4& transform) const
{
    GetOwner()->GetTransform(transform);
}

// PC006B8F80; original own DrawVehicle.h definition.
inline UCrc32 DrawVehicle::GetPartName() const
{
    return UCrc32::kNull;
}

// PC006B8F90; original own DrawVehicle.h definition.
inline WUID DrawVehicle::GetWorldID() const
{
    return GetOwner()->GetWorldID();
}

// PC006B8FA0; original own DrawVehicle.h definition.
inline const CollisionGeometry::Bounds* DrawVehicle::GetCollisionGeometry() const
{
    return mGeometry;
}

// PC006B8FB0; original own DrawVehicle.h definition.
inline const Attrib::Instance& DrawVehicle::GetAttributes() const
{
    return GetOwner()->GetAttributes();
}

// PC006B8FC0; original own DrawVehicle.h definition.
inline ISimable* DrawVehicle::GetSimable() const
{
    return GetOwner();
}

// PC006B8FD0; original own DrawVehicle.h definition.
inline IModel* DrawVehicle::GetRootModel() const
{
    return const_cast<DrawVehicle*>(this);
}

// PC006B8FE0; original own DrawVehicle.h definition.
inline IModel* DrawVehicle::GetParentModel() const
{
    return 0;
}

// PC006B8FF0; original own DrawVehicle.h definition.
inline bool DrawVehicle::IsRootModel() const
{
    return true;
}

// PC006B9000; original own DrawVehicle.h definition.
inline EventSequencer::IEngine* DrawVehicle::GetEventSequencer()
{
    return GetOwner()->GetEventSequencer();
}

// PC006B9010; original own DrawVehicle.h definition.
inline float DrawVehicle::GetCausalityTime() const
{
    return mCausalityTime;
}

// PC006B9020; original own DrawVehicle.h definition.
inline bool DrawVehicle::Attach(UTL::COM::IUnknown* pOther)
{
    return mAttachments->Attach(pOther);
}

// PC006B9030; original own DrawVehicle.h definition.
inline bool DrawVehicle::Detach(UTL::COM::IUnknown* pOther)
{
    return mAttachments->Detach(pOther);
}

// PC006B9040; original own DrawVehicle.h definition.
inline bool DrawVehicle::IsAttached(const UTL::COM::IUnknown* pOther) const
{
    return mAttachments->IsAttached(pOther);
}

// PC006B9050; original own DrawVehicle.h definition.
inline void DrawVehicle::OnAttached(IAttachable*)
{
    
}

// PC006B9060; original own DrawVehicle.h definition.
inline void DrawVehicle::OnDetached(IAttachable*)
{
    
}

// PC006B9070; original own DrawVehicle.h definition.
inline const IAttachable::List* DrawVehicle::GetAttachments() const
{
    return &mAttachments->GetList();
}
