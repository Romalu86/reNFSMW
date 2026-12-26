#include "../Identifiers/GameplayFlags.hpp"
#include "../Identifiers/Gameplay.hpp"
#include "../Identifiers/Graphics.hpp"
#include "GIcon.h"
#include "../World/common/WGrid.h"
#include "../world/WCollisionMgr.h"
#include "../world/WorldModel.hpp"
#include "../ecstasy/EmitterSystem.h"
#include "../ecstasy/eMath.hpp"
#include "../world/VisibleSection.hpp"
#include "../world/TrackStreamer.hpp"

static int sNumSpawned;

const GIcon::EffectInfo GIcon::kEffectInfo[] =
{
    {0, GAMEPLAY_SYMBOL_NO_ICON_RESOURCE, GAMEPLAY_SYMBOL_NO_ICON_RESOURCE},
    {1, GAMEPLAY_ICON_KEY_GEOMETRY_SPRINT, GAMEPLAY_ICON_KEY_PARTICLE_SPRINT},
    {2, GAMEPLAY_ICON_KEY_GEOMETRY_CIRCUIT, GAMEPLAY_ICON_KEY_PARTICLE_CIRCUIT},
    {3, GAMEPLAY_ICON_KEY_GEOMETRY_DRAG, GAMEPLAY_ICON_KEY_PARTICLE_DRAG},
    {4, GAMEPLAY_ICON_KEY_GEOMETRY_KNOCKOUT, GAMEPLAY_ICON_KEY_PARTICLE_LAP_KNOCKOUT},
    {5, GAMEPLAY_ICON_KEY_GEOMETRY_TOLLBOOTH, GAMEPLAY_ICON_KEY_PARTICLE_TOLLBOOTH},
    {6, GAMEPLAY_ICON_KEY_GEOMETRY_SPEED_TRAP, GAMEPLAY_ICON_KEY_PARTICLE_SPEED_TRAP},
    {7, GAMEPLAY_ICON_KEY_GEOMETRY_RIVAL, GAMEPLAY_ICON_KEY_PARTICLE_RIVAL},
    {8, GAMEPLAY_ICON_KEY_GEOMETRY_SAFEHOUSE, GAMEPLAY_ICON_KEY_PARTICLE_SAFEHOUSE},
    {9, GAMEPLAY_ICON_KEY_GEOMETRY_CAR_LOT, GAMEPLAY_ICON_KEY_PARTICLE_CAR_LOT},
    {10, GAMEPLAY_ICON_KEY_GEOMETRY_CHOP_SHOP, GAMEPLAY_ICON_KEY_PARTICLE_CHOP_SHOP},
    {11, GAMEPLAY_ICON_KEY_GEOMETRY_HIDING_SPOT, GAMEPLAY_ICON_KEY_PARTICLE_HIDING_SPOT},
    {12, GAMEPLAY_SYMBOL_NO_ICON_RESOURCE, GAMEPLAY_ICON_KEY_PARTICLE_PURSUIT_BREAKER},
    {13, GAMEPLAY_SYMBOL_CHECKPOINT_MODEL, GAMEPLAY_ICON_KEY_PARTICLE_SPEED_TRAP},
    {14, GAMEPLAY_SYMBOL_CHECKPOINT_MODEL, GAMEPLAY_ICON_KEY_PARTICLE_SPEED_TRAP},
    {15, GAMEPLAY_SYMBOL_NO_ICON_RESOURCE, GAMEPLAY_SYMBOL_NO_ICON_RESOURCE}
};

#pragma optimize("y", off)
GIcon::GIcon(Type type, const UMath::Vector3& position, float rotDeg)
    : mType(static_cast<unsigned short>(type)), mFlags(0), mSectionID(-1),
      mCombSectionID(-1), mModel(0), mEmitter(0), mPosition(position)
{
    mRotation = static_cast<unsigned short>(static_cast<int>(rotDeg * 65536.0f) / 360);
    FindSection();
}
#pragma optimize("", on)

GIcon::~GIcon()
{
    Unspawn();
    mPosition = UMath::Vector3::kZero;
    mRotation = 0;
    mType = 0;
    mFlags = 0;
    mModel = 0;
    mEmitter = 0;
    mSectionID = -1;
    mCombSectionID = -1;
}

void GIcon::Spawn()
{
    const EffectInfo& effect = kEffectInfo[mType];
    if (mType == kType_HidingSpot)
        SnapToGround();
    if (!mModel && effect.mModelHash)
        mModel = CreateGeometry(effect.mModelHash);
    if (!mEmitter && effect.mParticleHash)
        mEmitter = CreateParticleEffect(effect.mParticleHash);
    if (IsFlagClear(4))
        ++sNumSpawned;
    SetFlag(4);
    if (IsFlagSet(GAME_ICON_SHOW_ON_SPAWN))
    {
        ClearFlag(GAME_ICON_SHOW_ON_SPAWN);
        Show();
    }
}

void GIcon::Unspawn()
{
    Disable();
    ReleaseGeometry();
    ReleaseParticleEffect();
    if (IsFlagSet(4))
        --sNumSpawned;
    ClearFlag(4);
}

void GIcon::NotifyEmitterGroupDelete(void* subscriber, EmitterGroup* group)
{
    GIcon* icon = static_cast<GIcon*>(subscriber);
    if (icon->mEmitter == group)
        icon->mEmitter = 0;
}

EmitterGroup* GIcon::CreateParticleEffect(unsigned int particleHash)
{
    EmitterGroup* emitter = gEmitterSystem.CreateEmitterGroup(particleHash, EMITTER_FLAGS_GAMEPLAY_ICON);
    if (emitter)
    {
        emitter->SetAutoUpdate(true);
        emitter->SubscribeToDeletion(this, NotifyEmitterGroupDelete);
        emitter->Disable();
        gEmitterSystem.AddEmitterGroup(emitter);
    }
    return emitter;
}

void GIcon::ReleaseGeometry()
{
    if (mModel)
    {
        delete mModel;
        mModel = 0;
    }
}

void GIcon::ReleaseParticleEffect()
{
    if (mEmitter)
    {
        delete mEmitter;
        mEmitter = 0;
    }
}

#pragma inline_depth(0)
void GIcon::SetPosition()
{
    if (IsFlagSet(4))
    {
        bMatrix4 matrix = {{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
        eRotateZ(&matrix, &matrix, mRotation);
        matrix.v3.x = mPosition.x;
        matrix.v3.y = mPosition.y;
        matrix.v3.z = mPosition.z;
        matrix.v3.w = 1.0f;
        if (mModel)
        {
            mModel->SetMatrix(&matrix);
            if (IsFlagClear(8))
                mModel->SetEnabledFlag(false);
        }
        if (mEmitter)
            mEmitter->SetLocalWorld(&matrix);
    }
}
#pragma inline_depth()

void GIcon::Enable()
{
    if (IsFlagSet(4))
    {
        SetPosition();
        if (mModel)
        {
            mModel->SetAddLighting(true);
            mModel->SetEnabledFlag(true);
        }
        if (mEmitter)
            mEmitter->Enable();
        SetFlag(8);
    }
}

void GIcon::Disable()
{
    if (mModel)
        mModel->SetEnabledFlag(false);
    if (mEmitter)
        mEmitter->Disable();
    ClearFlag(8);
}

void GIcon::FindSection()
{
    if (mSectionID < 0 && TheVisibleSectionManager.IsLoaded())
    {
        bVector2 position(mPosition.x, mPosition.y);
        DrivableScenerySection* section = TheVisibleSectionManager.FindDrivableSection(&position);
        if (section)
        {
            mSectionID = section->SectionNumber;
            mCombSectionID = static_cast<short>(TheTrackStreamer.GetCombinedSectionNumber(mSectionID));
        }
    }
}

void GIcon::RefreshEffects()
{
    bool wasEnabled = GetIsEnabled();
    Disable();
    ReleaseParticleEffect();
    if (wasEnabled)
        Enable();
}

void GIcon::SnapToGround()
{
    if (!WGrid::Initialized() || IsFlagSet(GAME_ICON_GROUND_HEIGHT_CHECKED) || mPosition.z != 0.0f) return;
    UMath::Vector3 posSwiz;
    posSwiz.x = -mPosition.y;
    posSwiz.y = mPosition.z;
    posSwiz.z = mPosition.x;
    float worldHeight = 0.0f;
    const bool heightValid = WCollisionMgr(0u, 3u).GetWorldHeightAtPointRigorous(posSwiz, worldHeight, 0);
    if (heightValid) {
        SetFlag(GAME_ICON_GROUND_HEIGHT_CHECKED);
        mPosition.z = worldHeight;
        SetPosition();
    }
}

WorldModel* GIcon::CreateGeometry(unsigned int modelHash)
{
    WorldModel* model = new WorldModel(modelHash, 0, false);
    if (model)
    {
        model->SetEnabledFlag(false);
        model->pcFlag2D = false;
    }
    return model;
}
