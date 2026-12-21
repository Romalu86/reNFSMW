#pragma once
#include "../../libs/support/utility/UCOM.h"
#include "../../libs/support/utility/UMath.h"
#include "../../bware/inc/bList.hpp"
#include "../interfaces/IServiceable.h"

namespace Attrib { class Collection; struct StringKey; }
namespace Sim {
// Original bases and members. The historical COM-vector ABI is still partial;
// PC mPosition+20, mService+3C, mPaused+4C, mTracking+4D, mOwner+50.
class Effect : public UTL::COM::Object, public bTNode<Effect>, public IServiceable
{
public:
    Effect(unsigned int owner, const Attrib::Collection* participant);
    virtual ~Effect() { Stop(); }
    static const Attrib::Collection* GetEffect(const Attrib::StringKey& key);
    static void Fire(const Attrib::Collection* effect,
        const UMath::Vector3& position, const UMath::Vector3& magnitude,
        unsigned int owner, const Attrib::Collection* participant,
        const Attrib::Collection* context, unsigned int actee);
    void Stop();
    void Set(const Attrib::Collection* effect, const UMath::Vector3& position,
        const UMath::Vector3& magnitude, const Attrib::Collection* context,
        bool relative, unsigned int actee);
    void Pause(bool pause) { mPaused = pause; }
    bool IsPaused() const { return mPaused; }
    virtual bool OnService(HSIMSERVICE service, Packet* packet);
private:
    UMath::Vector3 mPosition;
    float mTime;
    UMath::Vector3 mMagnitude;
    HSIMSERVICE mService;
    const Attrib::Collection* mParticipant;
    const Attrib::Collection* mContext;
    const Attrib::Collection* mEffect;
    bool mPaused;
    bool mTracking;
    unsigned int mOwner;
    unsigned int mActee;
};
}
