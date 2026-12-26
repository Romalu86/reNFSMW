#include "../../Identifiers/Attributes.hpp"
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

void *Attrib_RefSpec_TypeHandler::Retain(void *obj) {
    return obj;
}

void *Attrib_RefSpec_TypeHandler::Clone(void *obj) {
    return new RefSpec(*static_cast<RefSpec *>(obj));
}

void Attrib_RefSpec_TypeHandler::Clean(void *obj) {
    static_cast<RefSpec *>(obj)->Clean();
}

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

void *CollisionStream_TypeHandler::Retain(void *obj) {
    return obj;
}

void *CollisionStream_TypeHandler::Clone(void *obj) {
    return new ::CollisionStream(*static_cast<::CollisionStream *>(obj));
}

void CollisionStream_TypeHandler::Clean(void *obj) {
    static_cast<::CollisionStream *>(obj)->StreamMoment.Clean();
}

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

void *EffectLinkageRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

void *EffectLinkageRecord_TypeHandler::Clone(void *obj) {
    return new ::EffectLinkageRecord(*static_cast<::EffectLinkageRecord *>(obj));
}

void EffectLinkageRecord_TypeHandler::Clean(void *obj) {
    static_cast<::EffectLinkageRecord *>(obj)->mSurface.Clean();
    static_cast<::EffectLinkageRecord *>(obj)->mEffect.Clean();
}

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

void *TireEffectRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

void *TireEffectRecord_TypeHandler::Clone(void *obj) {
    return new ::TireEffectRecord(*static_cast<::TireEffectRecord *>(obj));
}

void TireEffectRecord_TypeHandler::Clean(void *obj) {
    static_cast<::TireEffectRecord *>(obj)->mEmitter.Clean();
}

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

void *TrafficPatternRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

void *TrafficPatternRecord_TypeHandler::Clone(void *obj) {
    return new ::TrafficPatternRecord(*static_cast<::TrafficPatternRecord *>(obj));
}

void TrafficPatternRecord_TypeHandler::Clean(void *obj) {
    static_cast<::TrafficPatternRecord *>(obj)->Vehicle.Clean();
}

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

void *UpgradeSpecs_TypeHandler::Retain(void *obj) {
    return obj;
}

void *UpgradeSpecs_TypeHandler::Clone(void *obj) {
    return new ::UpgradeSpecs(*static_cast<::UpgradeSpecs *>(obj));
}

void UpgradeSpecs_TypeHandler::Clean(void *obj) {
    static_cast<::UpgradeSpecs *>(obj)->Item.Clean();
}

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

void *AICollisionReactionRecord_TypeHandler::Retain(void *obj) {
    return obj;
}

void *AICollisionReactionRecord_TypeHandler::Clone(void *obj) {
    return new ::AICollisionReactionRecord(*static_cast<::AICollisionReactionRecord *>(obj));
}

void AICollisionReactionRecord_TypeHandler::Clean(void *obj) {
    static_cast<::AICollisionReactionRecord *>(obj)->Reaction.Clean();
}

void AICollisionReactionRecord_TypeHandler::Release(void *obj) {
    static_cast<::AICollisionReactionRecord *>(obj)->Reaction.Clean();
}

static AICollisionReactionRecord_TypeHandler CollisionReactionTypeHandler;
static Attrib_RefSpec_TypeHandler ReferenceTypeHandler;
static CollisionStream_TypeHandler CollisionStreamTypeHandler;
static EffectLinkageRecord_TypeHandler EffectLinkageTypeHandler;
static TireEffectRecord_TypeHandler TireEffectTypeHandler;
static TrafficPatternRecord_TypeHandler TrafficPatternTypeHandler;
static UpgradeSpecs_TypeHandler UpgradeSpecsTypeHandler;

#pragma data_seg(".data$043")
unsigned int kTypeHandlerCount = 7u;
#pragma data_seg()
unsigned int kTypeHandlerIds[] = {
    ATTRIBUTE_TYPE_KEY_REFERENCE, ATTRIBUTE_TYPE_KEY_AI_COLLISION_REACTION_RECORD, ATTRIBUTE_TYPE_KEY_EFFECT_LINKAGE_RECORD, ATTRIBUTE_TYPE_KEY_TRAFFIC_PATTERN_RECORD,
    ATTRIBUTE_TYPE_KEY_TIRE_EFFECT_RECORD, ATTRIBUTE_TYPE_KEY_UPGRADE_SPECS, ATTRIBUTE_TYPE_KEY_COLLISION_STREAM
};
ITypeHandler* kTypeHandlers[] = {
    &ReferenceTypeHandler, &CollisionReactionTypeHandler,
    &EffectLinkageTypeHandler, &TrafficPatternTypeHandler,
    &TireEffectTypeHandler, &UpgradeSpecsTypeHandler, &CollisionStreamTypeHandler
};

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

unsigned int TypeDesc::NameToType(const char *name) {
    return StringToKey(name);
}

}
