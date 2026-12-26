#include "../../Identifiers/Gameplay.hpp"
#include "../SimEffect.h"
#include "../SimServer.h"
#include "../../World/WorldConn.h"

namespace Sim {
Effect::Effect(unsigned int owner, const Attrib::Collection* participant)
    : UTL::COM::Object(1), IServiceable(this),
      mPosition(UMath::Vector3::kZero), mTime(0.0f),
      mMagnitude(UMath::Vector3::kZero), mService(0),
      mParticipant(participant), mContext(0), mEffect(0),
      mPaused(false), mTracking(false), mOwner(owner), mActee(0)
{
}

void Effect::Fire(const Attrib::Collection* effect,
    const UMath::Vector3& position, const UMath::Vector3& magnitude,
    unsigned int owner, const Attrib::Collection* participant,
    const Attrib::Collection* context, unsigned int actee)
{
    if (effect)
    {
        WorldConn::Pkt_Effect_Send packet(effect, position, magnitude,
            owner, participant, context, actee);
        SendService(UCrc32(WORLD_SERVICE_KEY_WORLD), &packet);
    }
}

void Effect::Stop()
{
    if (mService)
    {
        CloseService(mService);
        mService = 0;
        mEffect = 0;
    }
}

bool Effect::OnService(HSIMSERVICE service, Packet* packet)
{
    if (service != mService || mPaused)
        return false;
    WorldConn::Pkt_Effect_Service* effect =
        static_cast<WorldConn::Pkt_Effect_Service*>(packet);
    effect->SetPosition(mPosition);
    effect->SetMagnitude(mMagnitude);
    effect->SetTracking(mTracking);
    return true;
}

void Effect::Set(const Attrib::Collection* effect,
    const UMath::Vector3& position, const UMath::Vector3& magnitude,
    const Attrib::Collection* context, bool relative, unsigned int actee)
{
    if (relative && !mOwner)
        relative = false;
    if (!effect)
    {
        Stop();
        return;
    }
    if (mService && (effect != mEffect || context != mContext || actee != mActee))
        Stop();
    mPosition = position;
    mMagnitude = magnitude;
    mTracking = relative;
    mEffect = effect;
    mContext = context;
    mActee = actee;
    if (!mService)
    {
        WorldConn::Pkt_Effect_Open packet(effect, mOwner, mParticipant, context, actee);
        mService = OpenService(UCrc32(WORLD_SERVICE_KEY_WORLD), this, &packet);
    }
}
}
