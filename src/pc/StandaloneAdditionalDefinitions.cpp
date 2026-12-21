// Source-only forced emission of original C++ definitions.
// Compile-only typed pointer factories have no dynamic initialization and are never called.
// The current /OPT:NOREF build keeps these adapters outside the F progress count.
#include "../indep/src/Gameplay/GRaceStatus.h"
#include "../indep/src/World/SpaceNode.hpp"
#include "../indep/src/Camera/CameraAI.hpp"
#include "../indep/src/Physics/Behaviors/SimpleRigidBody.h"
#include "../indep/src/ecstasy/Texture.hpp"
#include "../indep/src/EAXSound/SoundCollision.hpp"
#include "../indep/src/Camera/CameraMover.hpp"
#include "../indep/bware/inc/bFunk.hpp"
#include "../indep/src/EAXSound/CSISAllocator.h"
#include "../indep/src/World/Skids.hpp"
#include "../indep/src/World/WorldModel.hpp"
#include "../indep/src/World/WCollider.h"

// F04472 0x604020; original standalone member body.
namespace VC71Stage18Emission {
typedef void (GRaceStatus::*F04472_type)();
__declspec(noinline) F04472_type F04472_anchor() { return &GRaceStatus::ClearTrafficPattern; }
}
// F04970 0x7369c0; original standalone member body.
namespace VC71Stage18Emission {
typedef SpaceNode* (SpaceNode::*F04970_type)();
__declspec(noinline) F04970_type F04970_anchor() { return &SpaceNode::GetParent; }
}
// F09852 0x467810; original standalone member body.
namespace VC71Stage18Emission {
typedef bool (CameraAI::Director::*F09852_type)();
__declspec(noinline) F09852_type F09852_anchor() { return &CameraAI::Director::IsCinematicMomement; }
}
// F09854 0x467820; original standalone member body.
namespace VC71Stage18Emission {
typedef float (CameraAI::Director::*F09854_type)();
__declspec(noinline) F09854_type F09854_anchor() { return &CameraAI::Director::GetCinematicSlowdown; }
}
// F11951 0x696a70; original standalone member body.
namespace VC71Stage18Emission {
typedef bool (SimpleRigidBody::*F11951_type)(unsigned int flags) const;
__declspec(noinline) F11951_type F11951_anchor() { return &SimpleRigidBody::CheckAnyFlags; }
}
// F12288 0x4fab10; original standalone member body.
namespace VC71Stage18Emission {
typedef char* (TextureInfo::*F12288_type)();
__declspec(noinline) F12288_type F12288_anchor() { return &TextureInfo::GetName; }
}
// F12293 0x4fab40; original standalone member body.
namespace VC71Stage18Emission {
typedef void (TextureInfo::*F12293_type)(float);
__declspec(noinline) F12293_type F12293_anchor() { return &TextureInfo::SetOffsetS; }
}
// F12294 0x4fab60; original standalone member body.
namespace VC71Stage18Emission {
typedef void (TextureInfo::*F12294_type)(float);
__declspec(noinline) F12294_type F12294_anchor() { return &TextureInfo::SetOffsetT; }
}
// F12295 0x4fab80; original standalone member body.
namespace VC71Stage18Emission {
typedef void (TextureInfo::*F12295_type)(float);
__declspec(noinline) F12295_type F12295_anchor() { return &TextureInfo::SetScaleS; }
}
// F12296 0x4faba0; original standalone member body.
namespace VC71Stage18Emission {
typedef void (TextureInfo::*F12296_type)(float);
__declspec(noinline) F12296_type F12296_anchor() { return &TextureInfo::SetScaleT; }
}
// F14354 0x4aaf70; original standalone member body.
namespace VC71Stage18Emission {
typedef const char* (Sound::CollisionEvent::*F14354_type)() const;
__declspec(noinline) F14354_type F14354_anchor() { return &Sound::CollisionEvent::GetCSISEffect; }
}
// F16185 0x468010; original standalone member body.
namespace VC71Stage18Emission {
typedef bVector3* (CameraMover::*F16185_type)();
__declspec(noinline) F16185_type F16185_anchor() { return &CameraMover::GetDirection; }
}
// F00207 0x45cbf0; original standalone member body.
namespace VC71Stage18Emission {
typedef unsigned int (bFunkServer::*F00207_type)();
__declspec(noinline) F00207_type F00207_anchor() { return &bFunkServer::GetNameHash; }
}
// F00208 0x45cc00; original standalone member body.
namespace VC71Stage18Emission {
typedef char* (bFunkServer::*F00208_type)();
__declspec(noinline) F00208_type F00208_anchor() { return &bFunkServer::GetName; }
}
// F16254 0x6fede0; original standalone member body.
namespace VC71Stage18Emission {
typedef void (*F16254_type)(void*);
__declspec(noinline) F16254_type F16254_anchor() { return &CSISAllocatorMemFree; }
}
// F16255 0x6fedd0; original standalone member body.
namespace VC71Stage18Emission {
typedef void* (*F16255_type)(unsigned int);
__declspec(noinline) F16255_type F16255_anchor() { return &CSISAllocatorMemAlloc; }
}

struct VC71Stage18EmissionAccess {
    typedef int (SkidSet::*F04949_type)();
    static F04949_type F04949_anchor();
    typedef const ModelHeirarchy* (WorldModel::*F04999_type)() const;
    static F04999_type F04999_anchor();
    typedef void (WCollider::*F08681_type)();
    static F08681_type F08681_anchor();
    typedef void (WCollider::*F08682_type)();
    static F08682_type F08682_anchor();
};
VC71Stage18EmissionAccess::F04949_type VC71Stage18EmissionAccess::F04949_anchor() { return &SkidSet::GetTerrainType; }
VC71Stage18EmissionAccess::F04999_type VC71Stage18EmissionAccess::F04999_anchor() { return &WorldModel::GetHeirarchy; }
VC71Stage18EmissionAccess::F08681_type VC71Stage18EmissionAccess::F08681_anchor() { return &WCollider::AddRef; }
VC71Stage18EmissionAccess::F08682_type VC71Stage18EmissionAccess::F08682_anchor() { return &WCollider::RemoveRef; }

// Additional original C++ body F12289; original standalone range.
#include "../indep/src/ecstasy/Texture.hpp"

namespace VC71Stage18Emission {
typedef int (TextureInfo::*F12289_type)();
__declspec(noinline) F12289_type F12289_anchor() { return &TextureInfo::IsLoaded; }
}

// Additional original C++ body F04489; original standalone range.
#include "../indep/src/Misc/Table.hpp"

namespace VC71Stage18Emission {
typedef float (PidError::*F04489_type)();
__declspec(noinline) F04489_type F04489_anchor() { return &PidError::GetErrorIntegral; }
}

// Additional original C++ body F04708; original standalone range.
#include "../indep/src/feng/FETypeNode.h"

namespace VC71Stage18Emission {
typedef FEFieldNode* (FETypeNode::*F04708_type)(int);
__declspec(noinline) F04708_type F04708_anchor() { return &FETypeNode::GetField; }
}

// Additional original standalone C++ definition F03780.
#include <new>
#include "../indep/src/Misc/Joylog.hpp"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F03780 {
typedef int (JoylogBuffer::*Type)(); Type F03780_anchor() { return &JoylogBuffer::GetTotalSize; }
}
#pragma inline_depth()

// Additional original standalone C++ definition F21086.
#include <new>
#include "../indep/libs/support/miscellaneous/PackedBinaryTree.h"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F21086 {
typedef unsigned int (*Type)(unsigned int); Type F21086_anchor() { return &LowBitMask; }
}
#pragma inline_depth()

// Additional original standalone C++ definition F09065.
#include <new>
#include "../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F09065 {
void F09065_anchor(ScrollerDatumNode* p) { p->ScrollerDatumNode::~ScrollerDatumNode(); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F16636.
#include <new>
#include "../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F16636 {
void F16636_anchor(ScrollerSlotNode* p) { p->ScrollerSlotNode::~ScrollerSlotNode(); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F11742.
#include <new>
#include "../indep/src/frontend/MenuScreens/loading/FEBootFlowManager.hpp"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F11742 {
void F11742_anchor(BootFlowScreen* p) { p->BootFlowScreen::~BootFlowScreen(); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F17803.
#include <new>
#include "../indep/src/frontend/MenuScreens/safehouse/Online/GameRoomSubMenus.hpp"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F17803 {
void F17803_anchor(SelectableMode* p) { p->SelectableMode::~SelectableMode(); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F12760.
#include <new>
#include "../indep/src/speech/SpeechCache.h"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F12760 {
void F12760_anchor(Speech::SpchSampleMap* p, unsigned int n) { ::new(p) Speech::SpchSampleMap(n); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F20025.
#include <new>
#include "../indep/tools/attribsys/runtime/common/attribprivate.h"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F20025 {
void F20025_anchor(Attrib::ClassPrivate::CollectionHashMap* p, unsigned int n) { ::new(p) Attrib::ClassPrivate::CollectionHashMap(n); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F20072.
#include <new>
#include "../indep/tools/attribsys/runtime/common/attribprivate.h"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F20072 {
void F20072_anchor(Attrib::ClassTable* p, unsigned int n) { ::new(p) Attrib::ClassTable(n); }
}
#pragma inline_depth()

// Additional original standalone C++ definition F09261.
#include <new>
#include "../indep/src/Physics/dynamics/inertia.h"
#pragma inline_depth(0)
namespace VC71Stage18EmissionExtra_F09261 {
void F09261_anchor(Dynamics::Inertia::ParallelAxis* p,float a,float b,float c,float d) { ::new(p) Dynamics::Inertia::ParallelAxis(a,b,c,d); }
}
#pragma inline_depth()

// Native PC boundaries 006CBA50 / 0065FA00. Their original empty bodies
// stay outside the file callers so VC7.1 preserves the original real calls.
// Original source ownership is unconfirmed; these remain F19009/F19030.
int PcFileOpenFailureResult(int status )
{
    return 0;
}

void PcFileSearchPathChanged()
{
}
