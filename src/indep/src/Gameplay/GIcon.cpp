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
    {0, 0x00000000u, 0x00000000u},
    {1, 0x9E535570u, 0xE1EB3B0Fu},
    {2, 0x3A583CA3u, 0x3CCB52C5u},
    {3, 0xC8E0972Eu, 0xC0087531u},
    {4, 0x734A6A5Eu, 0xB8E326BFu},
    {5, 0xCA67B527u, 0x5A4699BFu},
    {6, 0x3232E2F8u, 0x60BB33ECu},
    {7, 0x4C471D8Eu, 0x8A2709BEu},
    {8, 0x9E3223D3u, 0x6D018122u},
    {9, 0x85C25E95u, 0xBE1EF064u},
    {10, 0x868C2E14u, 0x6699D23Du},
    {11, 0xD2592F60u, 0xF9F71422u},
    {12, 0x00000000u, 0x7546C031u},
    {13, 0xC1FD605Bu, 0x60BB33ECu},
    {14, 0xC1FD605Bu, 0x60BB33ECu},
    {15, 0x00000000u, 0x00000000u}
};

#pragma optimize("y", off)
GIcon::GIcon(Type type, const UMath::Vector3& position, float rotation)
    : mType(static_cast<unsigned short>(type)), mFlags(0), mSectionID(-1),
      mCombSectionID(-1), mModel(0), mEmitter(0), mPosition(position)
{
    mRotation = static_cast<unsigned short>(static_cast<int>(rotation * 65536.0f) / 360);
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
    if (IsFlagSet(0x40))
    {
        ClearFlag(0x40);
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

void GIcon::NotifyEmitterGroupDelete(void* subscriber, EmitterGroup* emitter)
{
    GIcon* icon = static_cast<GIcon*>(subscriber);
    if (icon->mEmitter == emitter)
        icon->mEmitter = 0;
}

EmitterGroup* GIcon::CreateParticleEffect(unsigned int key)
{
    EmitterGroup* emitter = gEmitterSystem.CreateEmitterGroup(key, 0x08040000u);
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

// PC 005EA0F0; R24 independent native audit in evidence.
void GIcon::SnapToGround()
{
    if (!WGrid::Initialized() || IsFlagSet(0x20u) || mPosition.z != 0.0f) return;
    UMath::Vector3 posSwiz;
    posSwiz.x = -mPosition.y;
    posSwiz.y = mPosition.z;
    posSwiz.z = mPosition.x;
    float worldHeight = 0.0f;
    const bool heightValid = WCollisionMgr(0u, 3u).GetWorldHeightAtPointRigorous(posSwiz, worldHeight, 0);
    if (heightValid) {
        SetFlag(0x20u);
        mPosition.z = worldHeight;
        SetPosition();
    }
}

// PC005DE690..005DE703; named caller/constructor chain.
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
