#pragma once
#include "GRuntimeInstance.h"
#include "../world/WTrigger.h"
#include "../../libs/support/utility/UStandard.h"
class ISimable; class GIcon; class GActivity; class EmitterGroup;
struct _type_ID_SimObjList;
typedef UTL::Std::vector<ISimable*, _type_ID_SimObjList> SimObjList;

typedef unsigned int WGridNodeElemTag;
class GTrigger : public GRuntimeInstance
{
public:
    explicit GTrigger(const unsigned int& key);
    ~GTrigger() ;
    GameplayObjType GetType() const ;
    void NotifySimableTrigger(ISimable* isim, int triggerStimulus);
    void GetPosition(UMath::Vector3& result);
    void Update(float deltaTime);
    void AddActivationReference();
    void RemoveActivationReference();
    GActivity* GetTargetActivity();
    void Enable(bool setEnabled);
    void Disable();
    void Reset();
    void ShowIcon();
    void HideIcon();
    void EnableParticleEffects(bool enabled);
    void RefreshParticleEffects();
    const UMath::Vector3& GetDirection() const;
    float GetRadius();
    bool IsEnabled() const;
    GIcon* GetIcon() const { return mIcon; }
private:
    void MarkAsInside(ISimable* simable);
    void MarkAsOutside(ISimable* simable);
    bool IsInside(ISimable* simable);
    EmitterGroup* CreateParticleEffect(const char* effectName, UMath::Vector3& pos);
    void CreateAllParticleEffects();
    void ClearParticleEffects();
    static void NotifyEmitterGroupDelete(void* object, EmitterGroup* group);
    WTrigger mWorldTrigger;
    UMath::Vector3 mDirection;
    WGridNodeElemTag mTriggerEnabled;
    SimObjList mSimObjInside;
    CARP::EventList mEventList;
    CARP::EventStaticData mEventStaticData;
    char mTriggerEventData[16];
    EmitterGroup* mParticleEffect[2];
    GIcon* mIcon;
    bool mEnabled;
    int mActivationReferences;
};

inline GameplayObjType GTrigger::GetType() const
{
    return kGameplayObjType_Trigger;
}

inline void GTrigger::Disable()
{
    Enable(false);
}

inline bool GTrigger::IsEnabled() const
{
    return mTriggerEnabled != 0;
}

inline const UMath::Vector3& GTrigger::GetDirection() const
{
    return mDirection;
}
