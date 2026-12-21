#include "attribsys.h"
#include "../../misc/mwattribusertypes.h"
#include "../../EAXSound/CARSFX/SFXObj_EnumAttributes.hpp"
#include "../../AI/aireflectedtypes.h"
#include "../../Generated/attribsys/classes/aud_stitch_loop.h"
#include "../../Generated/attribsys/classes/fecooling.h"
#include "../../Generated/attribsys/classes/gameplay.h"
#include "../../Generated/attribsys/classes/infractions.h"
#include "../../Generated/attribsys/classes/milestonetypes.h"
#include "../../Generated/attribsys/classes/pursuitescalation.h"
#include "../../generated/attribsys/classes/aud_moment_strm.h"
#include "../../generated/attribsys/classes/audioimpact.h"
#include "../../generated/attribsys/classes/audiosystem.h"
#include "../../generated/attribsys/classes/brakes.h"
#include "../../generated/attribsys/classes/camerainfo.h"
#include "../../generated/attribsys/classes/chassis.h"
#include "../../generated/attribsys/classes/chopperspecs.h"
#include "../../generated/attribsys/classes/controller.h"
#include "../../generated/attribsys/classes/damagespecs.h"
#include "../../generated/attribsys/classes/ecar.h"
#include "../../generated/attribsys/classes/effects.h"
#include "../../generated/attribsys/classes/emittergroup.h"
#include "../../generated/attribsys/classes/engine.h"
#include "../../generated/attribsys/classes/engineaudio.h"
#include "../../generated/attribsys/classes/frontend.h"
#include "../../generated/attribsys/classes/induction.h"
#include "../../generated/attribsys/classes/light_flares_cg.h"
#include "../../generated/attribsys/classes/nos.h"
#include "../../generated/attribsys/classes/presetride.h"
#include "../../generated/attribsys/classes/pursuitlevels.h"
#include "../../generated/attribsys/classes/pvehicle.h"
#include "../../generated/attribsys/classes/rigidbodyspecs.h"
#include "../../generated/attribsys/classes/simsurface.h"
#include "../../generated/attribsys/classes/smackable.h"
#include "../../generated/attribsys/classes/speech.h"
#include "../../generated/attribsys/classes/speechtune.h"
#include "../../generated/attribsys/classes/system.h"
#include "../../generated/attribsys/classes/tires.h"
#include "../../generated/attribsys/classes/trafficpattern.h"
#include "../../generated/attribsys/classes/transmission.h"
#include "../../generated/attribsys/classes/turbosfx.h"
#include "../../generated/attribsys/classes/visuallook.h"
#include "../../generated/attribsys/classes/visuallookeffect.h"
#include "../../generated/attribsys/classes/world.h"

namespace Attrib {

#pragma bss_seg(".bss$296")
__declspec(align(32)) unsigned char gDefaultDataArea[2048];
#pragma bss_seg()

// The default accessor and generated fallbacks share this zero-initialized area.
void* DefaultDataArea(unsigned int bytes ) {
    return gDefaultDataArea;
}

class Attrib_RefSpec_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626A00.
void *Attrib_RefSpec_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00626A10.
void *Attrib_RefSpec_TypeHandler::Clone(void *obj) {
    return new RefSpec(*static_cast<RefSpec *>(obj));
}

// PC 00626AD0.
void Attrib_RefSpec_TypeHandler::Clean(void *obj) {
    static_cast<RefSpec *>(obj)->Clean();
}

// PC 00626AE0.
void Attrib_RefSpec_TypeHandler::Release(void *obj) {
    static_cast<RefSpec *>(obj)->Clean();
}

class CollisionStream_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626B00.
void *CollisionStream_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00633940.
void *CollisionStream_TypeHandler::Clone(void *obj) {
    return new ::CollisionStream(*static_cast<::CollisionStream *>(obj));
}

// PC 00626B10.
void CollisionStream_TypeHandler::Clean(void *obj) {
    static_cast<::CollisionStream *>(obj)->StreamMoment.Clean();
}

// PC 00626B20.
void CollisionStream_TypeHandler::Release(void *obj) {
    static_cast<::CollisionStream *>(obj)->StreamMoment.Clean();
}

class EffectLinkageRecord_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626B40.
void *EffectLinkageRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 006339A0.
void *EffectLinkageRecord_TypeHandler::Clone(void *obj) {
    return new ::EffectLinkageRecord(*static_cast<::EffectLinkageRecord *>(obj));
}

// PC 00626B50.
void EffectLinkageRecord_TypeHandler::Clean(void *obj) {
    static_cast<::EffectLinkageRecord *>(obj)->mSurface.Clean();
    static_cast<::EffectLinkageRecord *>(obj)->mEffect.Clean();
}

// PC 00626B70.
void EffectLinkageRecord_TypeHandler::Release(void *obj) {
    static_cast<::EffectLinkageRecord *>(obj)->mSurface.Clean();
    static_cast<::EffectLinkageRecord *>(obj)->mEffect.Clean();
}

class TireEffectRecord_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626BA0.
void *TireEffectRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00633A60.
void *TireEffectRecord_TypeHandler::Clone(void *obj) {
    return new ::TireEffectRecord(*static_cast<::TireEffectRecord *>(obj));
}

// PC 00626BB0.
void TireEffectRecord_TypeHandler::Clean(void *obj) {
    static_cast<::TireEffectRecord *>(obj)->mEmitter.Clean();
}

// PC 00626BC0.
void TireEffectRecord_TypeHandler::Release(void *obj) {
    static_cast<::TireEffectRecord *>(obj)->mEmitter.Clean();
}

class TrafficPatternRecord_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626BE0.
void *TrafficPatternRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00633AC0.
void *TrafficPatternRecord_TypeHandler::Clone(void *obj) {
    return new ::TrafficPatternRecord(*static_cast<::TrafficPatternRecord *>(obj));
}

// PC 00626BF0.
void TrafficPatternRecord_TypeHandler::Clean(void *obj) {
    static_cast<::TrafficPatternRecord *>(obj)->Vehicle.Clean();
}

// PC 00626C00.
void TrafficPatternRecord_TypeHandler::Release(void *obj) {
    static_cast<::TrafficPatternRecord *>(obj)->Vehicle.Clean();
}

class UpgradeSpecs_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00626C20.
void *UpgradeSpecs_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00633B30.
void *UpgradeSpecs_TypeHandler::Clone(void *obj) {
    return new ::UpgradeSpecs(*static_cast<::UpgradeSpecs *>(obj));
}

// PC 00626C30.
void UpgradeSpecs_TypeHandler::Clean(void *obj) {
    static_cast<::UpgradeSpecs *>(obj)->Item.Clean();
}

// PC 00626C40.
void UpgradeSpecs_TypeHandler::Release(void *obj) {
    static_cast<::UpgradeSpecs *>(obj)->Item.Clean();
}

class AICollisionReactionRecord_TypeHandler : public ITypeHandler {
public:
    void *Retain(void *obj);
    void *Clone(void *obj);
    void Clean(void *obj);
    void Release(void *obj);
};

// PC 00633BA0.
void *AICollisionReactionRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

// PC 00633BD0.
void *AICollisionReactionRecord_TypeHandler::Clone(void *obj) {
    return new ::AICollisionReactionRecord(*static_cast<::AICollisionReactionRecord *>(obj));
}

// PC 00633BB0.
void AICollisionReactionRecord_TypeHandler::Clean(void *obj) {
    static_cast<::AICollisionReactionRecord *>(obj)->Reaction.Clean();
}

// PC 00633BC0.
void AICollisionReactionRecord_TypeHandler::Release(void *obj) {
    static_cast<::AICollisionReactionRecord *>(obj)->Reaction.Clean();
}

// PC objects 008F7D28..008F7D40. Their installed four-slot tables point to
// the corresponding methods above. Instance spellings remain provisional.
static AICollisionReactionRecord_TypeHandler CollisionReactionTypeHandler;
static Attrib_RefSpec_TypeHandler ReferenceTypeHandler;
static CollisionStream_TypeHandler CollisionStreamTypeHandler;
static EffectLinkageRecord_TypeHandler EffectLinkageTypeHandler;
static TireEffectRecord_TypeHandler TireEffectTypeHandler;
static TrafficPatternRecord_TypeHandler TrafficPatternTypeHandler;
static UpgradeSpecs_TypeHandler UpgradeSpecsTypeHandler;

// PC 008F66E0 /008F66E4 /008F6704. Preserve the observed table order.
#pragma data_seg(".data$043")
unsigned int kTypeHandlerCount = 7u;
#pragma data_seg()
unsigned int kTypeHandlerIds[] = {
    0x2B936EB7u, 0xAA229CD7u, 0x341F03A0u, 0x600994C4u,
    0x681D219Cu, 0x5FDE6463u, 0x57D382C9u
};
ITypeHandler* kTypeHandlers[] = {
    &ReferenceTypeHandler, &CollisionReactionTypeHandler,
    &EffectLinkageTypeHandler, &TrafficPatternTypeHandler,
    &TireEffectTypeHandler, &UpgradeSpecsTypeHandler, &CollisionStreamTypeHandler
};

// PC 00626C50.
ITypeHandler *TypeDesc::Lookup(unsigned int t) {
    unsigned int index = 0;
    while (index < kTypeHandlerCount) {
        unsigned int value = kTypeHandlerIds[index];
        if (value == t)
            break;
        index = 2u * index + 1u + (value < t ? 1u : 0u);
    }
    return index < kTypeHandlerCount ? kTypeHandlers[index] : 0;
}

// Type names use the public key-conversion operation.
unsigned int TypeDesc::NameToType(const char *name) {
    return StringToKey(name);
}

}
