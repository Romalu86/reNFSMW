#include "../Identifiers/GameplayFlags.hpp"
#include "../Identifiers/Attributes.hpp"
#include "../Identifiers/Events.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Graphics.hpp"
#include <cstring>
#include "GTrigger.h"
#include "../interfaces/simables/ISimable.h"
#include "../Generated/Messages/MTriggerExit.h"
#include "../Generated/Messages/MTriggerEnter.h"
#include "../Generated/Messages/MTriggerInside.h"
#include "GActivity.h"
#include "GIcon.h"
#include "GManager.h"
#include "../world/WCollisionAssets.h"
#include "../ecstasy/EmitterSystem.h"
#include "../ecstasy/eMath.hpp"
#include "../../bware/inc/bMath.hpp"
#include <algorithm>

void GTrigger::ClearParticleEffects()
{
    for (unsigned int index = 0; index != 2; ++index)
    {
        if (mParticleEffect[index])
        {
            mParticleEffect[index]->UnSubscribe();
            delete mParticleEffect[index];
        }
    }
    std::memset(mParticleEffect,0,sizeof(mParticleEffect));
}

void GTrigger::EnableParticleEffects(bool enabled)
{
    for (unsigned int index = 0; index != 2; ++index)
        if (mParticleEffect[index])
        {
            if (enabled) mParticleEffect[index]->Enable();
            else mParticleEffect[index]->Disable();
        }
}

void GTrigger::NotifyEmitterGroupDelete(void* object, EmitterGroup* group)
{
    GTrigger* trigger = static_cast<GTrigger*>(object);
    if (trigger->mParticleEffect[0] == group) trigger->mParticleEffect[0] = 0;
    if (trigger->mParticleEffect[1] == group) trigger->mParticleEffect[1] = 0;
}

#pragma optimize("y", off)
void GTrigger::GetPosition(UMath::Vector3& result)
{
    mWorldTrigger.GetCenter(result);
}
#pragma optimize("", on)

GActivity* GTrigger::GetTargetActivity()
{
    static const unsigned int key = GAMEPLAY_ATTRIBUTE_KEY_TARGET_ACTIVITY;
    return static_cast<GActivity*>(GetConnectedInstance(key, 0));
}

void GTrigger::RefreshParticleEffects()
{
    ClearParticleEffects();
    CreateAllParticleEffects();
    EnableParticleEffects(mEnabled);
}

void GTrigger::Enable(bool setEnabled)
{
    if (!mTriggerEnabled && setEnabled)
    {
        WCollisionAssets::Get().AddTrigger(&mWorldTrigger);
        mTriggerEnabled = 1;
    }
    else if (mTriggerEnabled && !setEnabled)
    {
        WCollisionAssets::Get().RemoveTrigger(&mWorldTrigger);
        mTriggerEnabled = 0;
    }
    if (setEnabled)
    {
        mWorldTrigger.Enable();
        CreateAllParticleEffects();
    }
    else
    {
        mWorldTrigger.Disable();
        ClearParticleEffects();
    }
    mEnabled = setEnabled;
}

void GTrigger::ShowIcon()
{
    if (mIcon)
    {
        mIcon->Show();
        mIcon->ShowOnMap();
    }
}

void GTrigger::HideIcon()
{
    if (mIcon)
    {
        mIcon->Hide();
        mIcon->HideOnMap();
    }
}

void GTrigger::AddActivationReference()
{
    ++mActivationReferences;
    if (!mEnabled) Enable(true);
}

void GTrigger::RemoveActivationReference()
{
    if (mActivationReferences > 0) --mActivationReferences;
    if (mActivationReferences < 1) Enable(false);
}

#pragma optimize("s", on)
void GTrigger::MarkAsInside(ISimable* simable)
{
    SimObjList::iterator found=mSimObjInside.begin();
    while(found!=mSimObjInside.end() && *found!=simable) ++found;
    if(found==mSimObjInside.end()) mSimObjInside.push_back(simable);
}
#pragma optimize("", on)

void GTrigger::MarkAsOutside(ISimable* simable)
{
    SimObjList::iterator found = std::find(mSimObjInside.begin(), mSimObjInside.end(), simable);
    if (found != mSimObjInside.end()) mSimObjInside.erase(found);
}

GTrigger::~GTrigger()
{
    Disable();
    for (unsigned int index = 0; index != 2; ++index)
        if (mParticleEffect[index])
        {
            mParticleEffect[index]->UnSubscribe();
            delete mParticleEffect[index];
        }
    if (mIcon)
    {
        GManager::Get().FreeIcon(mIcon);
        mIcon = 0;
    }
}

EmitterGroup* GTrigger::CreateParticleEffect(const char* effectName, UMath::Vector3& pos)
{
    Attrib::StringKey key(effectName);
    EmitterGroup* group = gEmitterSystem.CreateEmitterGroup(key, EMITTER_FLAGS_GAMEPLAY_ICON);
    if (group)
    {
        __declspec(align(16)) bVector3 translated(pos.z, -pos.x, pos.y);
        __declspec(align(16)) bMatrix4 matrix;
        eCreateTranslationMatrix(&matrix, translated);
        group->SetLocalWorld(&matrix);
        group->SetAutoUpdate(true);
        group->SubscribeToDeletion(this, NotifyEmitterGroupDelete);
        group->Disable();
        gEmitterSystem.AddEmitterGroup(group);
    }
    return group;
}

bool GTrigger::IsInside(ISimable* simable)
{
    return std::find(mSimObjInside.begin(), mSimObjInside.end(), simable) != mSimObjInside.end();
}

void GTrigger::NotifySimableTrigger(ISimable* isim, int triggerStimulus)
{
    if (!isim) return;
    const bool triggerInside = triggerStimulus == 1;
    const bool wasInside = IsInside(isim);
    if (triggerStimulus == 2) {
        MarkAsOutside(isim);
        if (FireOnExit()) {
            HSIMABLE__* nativeElement = isim->GetInstanceHandle();
            GCollectionKey _Sender(this);
            MTriggerExit(_Sender, nativeElement).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        }
    }
    if (triggerInside) {
        if (!wasInside) {
            MarkAsInside(isim);
            HSIMABLE__* nativeElement = isim->GetInstanceHandle();
            GCollectionKey _Sender(this);
            MTriggerEnter(_Sender, nativeElement).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
        }
        HSIMABLE__* nativeElement = isim->GetInstanceHandle();
        GCollectionKey _Sender(this);
        MTriggerInside(_Sender, nativeElement).Post(UCrc32(GAME_MSG_GAME_MESSAGE_CHANNEL));
    }
}

void GTrigger::CreateAllParticleEffects()
{
    const char* effectName=ParticleEffect();
    if(!effectName || !*effectName)return;
    UMath::Vector3 pos;GetPosition(pos);
    const float flareSpacing=FlareSpacing();
    if(flareSpacing>0.0f)
    {
        UMath::Vector3 upVec,lateralVec,posLeft,posRight;
        upVec.x=0.0f;upVec.y=1.0f;upVec.z=0.0f;
        PcCrossVector3(reinterpret_cast<bVector3*>(&lateralVec),
            reinterpret_cast<const bVector3*>(&upVec),reinterpret_cast<const bVector3*>(&mDirection));
        lateralVec.x*=flareSpacing;lateralVec.y*=flareSpacing;lateralVec.z*=flareSpacing;
        PcScaleAddVector3(reinterpret_cast<bVector3*>(&posLeft),
            reinterpret_cast<const bVector3*>(&pos),reinterpret_cast<const bVector3*>(&lateralVec),-1.0f);
        PcScaleAddVector3(reinterpret_cast<bVector3*>(&posRight),
            reinterpret_cast<const bVector3*>(&pos),reinterpret_cast<const bVector3*>(&lateralVec),1.0f);
        mParticleEffect[0]=CreateParticleEffect(effectName,posLeft);
        mParticleEffect[1]=CreateParticleEffect(effectName,posRight);
    }
    else mParticleEffect[0]=CreateParticleEffect(effectName,pos);
}

void GTrigger::Reset()
{
    SimObjList().swap(mSimObjInside);
}

#include "GRaceDatabase.h"
#include "GManager.h"
#include "../Main/Event.h"
#include "../frontend/database/FEDatabase.hpp"
extern "C" void MATRIX4_multyrot(const UMath::Matrix4* m4, float angle, UMath::Matrix4* resultm);
float rsqrt(float x);

class EGTriggerInternal : public Event
{
public:
    struct StaticData : public Event::StaticData { unsigned int fTriggerKey; };
    EGTriggerInternal(unsigned int phSimable, int pTriggerStimulus, unsigned int pTriggerKey);
    virtual ~EGTriggerInternal();
    virtual const char* GetEventName() const;
private:
    unsigned int fhSimable;
    int fTriggerStimulus;
    unsigned int fTriggerKey;
};

GTrigger::GTrigger(const unsigned int& triggerKey)
    : GRuntimeInstance(triggerKey, kGameplayObjType_Trigger),
      mWorldTrigger(), mTriggerEnabled(0), mSimObjInside(),
      mIcon(0), mEnabled(false), mActivationReferences(0)
{
    mParticleEffect[0] = 0;
    mParticleEffect[1] = 0;
    UMath::Matrix4 rotMat = UMath::Matrix4::kIdentity;
    UMath::Vector3 initialVec;
    initialVec.x = 0.0f; initialVec.y = 0.0f; initialVec.z = 1.0f;
    MATRIX4_multyrot(&rotMat,
        static_cast<float>(static_cast<float>(Rotation()) * -0.0027777778450399637f), &rotMat);
    PcRotateVector3ByMatrix4(initialVec, rotMat, initialVec);
    mDirection = initialVec;
    mSimObjInside.reserve(8);
    const UMath::Vector3& evaluatedPosition = Position();
    UMath::Vector3 dim;
    const bool hasDimensions = Dimensions(dim);
    UMath::Vector3 posSwizzled;
    posSwizzled.x = -evaluatedPosition.y; posSwizzled.y = evaluatedPosition.z; posSwizzled.z = evaluatedPosition.x;
    UMath::Vector3 dimSwizzled;
    float radius;
    if (Radius(radius))
    {
        dimSwizzled.x = dimSwizzled.y = dimSwizzled.z = 2.0f * radius;
        mWorldTrigger.fShape = 3;
    }
    else if (hasDimensions)
    {
        dimSwizzled.x = dim.y; dimSwizzled.y = dim.z; dimSwizzled.z = dim.x;
        mWorldTrigger.fShape = 1;
        const float halfWidth = static_cast<float>(dimSwizzled.x) * 0.5f;
        const float halfLength = static_cast<float>(dimSwizzled.z) * 0.5f;
        radius = rsqrt(static_cast<float>(halfLength * halfLength + halfWidth * halfWidth));
    }
    else
    {
        dimSwizzled.x = Width(); dimSwizzled.y = 50.0f; dimSwizzled.z = 1.0f;
        mWorldTrigger.fShape = 1;
        const float halfWidth = static_cast<float>(dimSwizzled.x) * 0.5f;
        radius = rsqrt(static_cast<float>(halfWidth * halfWidth + 0.25f));
    }
    UMath::Matrix4 mat = UMath::Matrix4::kIdentity;
    MATRIX4_multyrot(&mat,
        static_cast<float>(static_cast<float>(Rotation()) * -0.0027777778450399637f), &mat);
    mWorldTrigger.fMatRow0Width = mat.v0;
    mWorldTrigger.fMatRow0Width.w = dimSwizzled.x;
    mWorldTrigger.fHeight = 2.0f * dimSwizzled.y;
    mWorldTrigger.fMatRow2Length = mat.v2;
    mWorldTrigger.fMatRow2Length.w = dimSwizzled.z;
    mWorldTrigger.fPosRadius.x = posSwizzled.x;
    mWorldTrigger.fPosRadius.y = posSwizzled.y;
    mWorldTrigger.fPosRadius.z = posSwizzled.z;
    mWorldTrigger.fPosRadius.w = radius;
    mWorldTrigger.fType = 1;
    mWorldTrigger.fFlags = WORLD_TRIGGER_FLAGS_GAMEPLAY_DEFAULTS;
    mWorldTrigger.fFingerprint = 0;
    if (OneShot()) mWorldTrigger.fFlags |= 2;
    mEventList.fNumEvents = 1;
    mEventStaticData.fEventID = WORLD_EVENT_KEY_EG_TRIGGER_INTERNAL;
    mEventStaticData.fEventSize = 8;
    mEventStaticData.fDataOffset = 16;
    EGTriggerInternal::StaticData* pTriggerData = reinterpret_cast<EGTriggerInternal::StaticData*>(mTriggerEventData);
    pTriggerData->fTriggerKey = GetCollection();
    mWorldTrigger.fEvents = &mEventList;
    bool showIconBasedOnBin = true;
    if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_ENGAGE_TRIGGER))
    {
        SetFlag(GAME_TRIGGER_ENGAGE);
        GRaceParameters* parms = GRaceDatabase::Get().GetRaceFromKey(TargetActivity());
        showIconBasedOnBin = false;
        if (parms)
        {
            GIcon::Type iconType = GIcon::kType_Invalid;
            if (parms->GetIsBossRace()) iconType = GIcon::kType_RaceRival;
            else
            {
                const unsigned int raceType = static_cast<unsigned int>(parms->GetRaceType());
                if (raceType <= 5) iconType = static_cast<GIcon::Type>(raceType + 1);
            }
            if (iconType != GIcon::kType_Invalid)
                mIcon = GManager::Get().AllocIcon(iconType, evaluatedPosition, 0.0f, false);
        }
    }
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_ZONE_CAR_LOT))
    {
        SetFlag(GAME_TRIGGER_CAR_LOT);
        mIcon = GManager::Get().AllocIcon(GIcon::kType_GateCarLot, evaluatedPosition, 0.0f, false);
    }
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_ZONE_CUSTOM_SHOP))
    {
        SetFlag(GAME_TRIGGER_CUSTOM_SHOP);
        mIcon = GManager::Get().AllocIcon(GIcon::kType_GateCustomShop, evaluatedPosition, 0.0f, false);
    }
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_ZONE_SAFEHOUSE))
    {
        SetFlag(GAME_TRIGGER_SAFEHOUSE);
        mIcon = GManager::Get().AllocIcon(GIcon::kType_GateSafehouse, evaluatedPosition, 0.0f, false);
    }
    else if (IsDerivedFromTemplate(GAMEPLAY_COLLECTION_KEY_SPEED_TRAP))
    {
        SetFlag(GAME_TRIGGER_SPEED_TRAP);
        if (OpenWorldSpeedTrap()) mIcon = GManager::Get().AllocIcon(GIcon::kType_SpeedTrap, evaluatedPosition, 0.0f, false);
        else
        {
            mIcon = GManager::Get().AllocIcon(GIcon::kType_Checkpoint, evaluatedPosition, 0.0f, false);
            showIconBasedOnBin = false;
        }
    }
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_FINISH_LINE)) SetFlag(GAME_TRIGGER_FINISH_LINE);
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_TIME_BONUS_CHECKPOINT)) SetFlag(GAME_TRIGGER_TIME_BONUS_CHECKPOINT_INT);
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_MONEY_BAG)) SetFlag(GAME_TRIGGER_MONEY_BAG);
    else if (IsDerivedFromTemplate(TRIGGER_TEMPLATE_KEY_AREA_UNLOCK_TRIGGER))
        mIcon = GManager::Get().AllocIcon(GIcon::type_Extra, evaluatedPosition, 0.0f, false);
    if (showIconBasedOnBin && mIcon && BinIndex() > 0)
    {
        const unsigned int currentBin = FEDatabase->GetCareerSettings()->CurrentBin;
        if (static_cast<int>(currentBin) <= BinIndex())
        {
            mIcon->Show();
            mIcon->ShowOnMap();
        }
    }
}
