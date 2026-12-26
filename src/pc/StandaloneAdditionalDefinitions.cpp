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

namespace MemberBindings {
typedef void (GRaceStatus::*GRaceStatusClearTrafficPatternMethod)();
__declspec(noinline) GRaceStatusClearTrafficPatternMethod GetGRaceStatusClearTrafficPatternMethod() { return &GRaceStatus::ClearTrafficPattern; }
}

namespace MemberBindings {
typedef SpaceNode* (SpaceNode::*SpaceNodeGetParentMethod)();
__declspec(noinline) SpaceNodeGetParentMethod GetSpaceNodeGetParentMethod() { return &SpaceNode::GetParent; }
}

namespace MemberBindings {
typedef bool (CameraAI::Director::*CameraAIDirectorIsCinematicMomementMethod)();
__declspec(noinline) CameraAIDirectorIsCinematicMomementMethod GetCameraAIDirectorIsCinematicMomementMethod() { return &CameraAI::Director::IsCinematicMomement; }
}

namespace MemberBindings {
typedef float (CameraAI::Director::*CameraAIDirectorGetCinematicSlowdownMethod)();
__declspec(noinline) CameraAIDirectorGetCinematicSlowdownMethod GetCameraAIDirectorGetCinematicSlowdownMethod() { return &CameraAI::Director::GetCinematicSlowdown; }
}

namespace MemberBindings {
typedef bool (SimpleRigidBody::*SimpleRigidBodyCheckAnyFlagsMethod)(unsigned int flags) const;
__declspec(noinline) SimpleRigidBodyCheckAnyFlagsMethod GetSimpleRigidBodyCheckAnyFlagsMethod() { return &SimpleRigidBody::CheckAnyFlags; }
}

namespace MemberBindings {
typedef char* (TextureInfo::*TextureInfoGetNameMethod)();
__declspec(noinline) TextureInfoGetNameMethod GetTextureInfoGetNameMethod() { return &TextureInfo::GetName; }
}

namespace MemberBindings {
typedef void (TextureInfo::*TextureInfoSetOffsetSMethod)(float);
__declspec(noinline) TextureInfoSetOffsetSMethod GetTextureInfoSetOffsetSMethod() { return &TextureInfo::SetOffsetS; }
}

namespace MemberBindings {
typedef void (TextureInfo::*TextureInfoSetOffsetTMethod)(float);
__declspec(noinline) TextureInfoSetOffsetTMethod GetTextureInfoSetOffsetTMethod() { return &TextureInfo::SetOffsetT; }
}

namespace MemberBindings {
typedef void (TextureInfo::*TextureInfoSetScaleSMethod)(float);
__declspec(noinline) TextureInfoSetScaleSMethod GetTextureInfoSetScaleSMethod() { return &TextureInfo::SetScaleS; }
}

namespace MemberBindings {
typedef void (TextureInfo::*TextureInfoSetScaleTMethod)(float);
__declspec(noinline) TextureInfoSetScaleTMethod GetTextureInfoSetScaleTMethod() { return &TextureInfo::SetScaleT; }
}

namespace MemberBindings {
typedef const char* (Sound::CollisionEvent::*SoundCollisionEventGetCSISEffectMethod)() const;
__declspec(noinline) SoundCollisionEventGetCSISEffectMethod GetSoundCollisionEventGetCSISEffectMethod() { return &Sound::CollisionEvent::GetCSISEffect; }
}

namespace MemberBindings {
typedef bVector3* (CameraMover::*CameraMoverGetDirectionMethod)();
__declspec(noinline) CameraMoverGetDirectionMethod GetCameraMoverGetDirectionMethod() { return &CameraMover::GetDirection; }
}

namespace MemberBindings {
typedef unsigned int (bFunkServer::*bFunkServerGetNameHashMethod)();
__declspec(noinline) bFunkServerGetNameHashMethod GetbFunkServerGetNameHashMethod() { return &bFunkServer::GetNameHash; }
}

namespace MemberBindings {
typedef char* (bFunkServer::*bFunkServerGetNameMethod)();
__declspec(noinline) bFunkServerGetNameMethod GetbFunkServerGetNameMethod() { return &bFunkServer::GetName; }
}

namespace MemberBindings {
typedef void (*CSISAllocatorMemFreeMethod)(void*);
__declspec(noinline) CSISAllocatorMemFreeMethod GetCSISAllocatorMemFreeMethod() { return &CSISAllocatorMemFree; }
}

namespace MemberBindings {
typedef void* (*CSISAllocatorMemAllocMethod)(unsigned int);
__declspec(noinline) CSISAllocatorMemAllocMethod GetCSISAllocatorMemAllocMethod() { return &CSISAllocatorMemAlloc; }
}

struct WorldMemberBindings {
    typedef int (SkidSet::*SkidSetGetTerrainTypeMethod)();
    static SkidSetGetTerrainTypeMethod GetSkidSetGetTerrainTypeMethod();
    typedef const ModelHeirarchy* (WorldModel::*WorldModelGetHeirarchyMethod)() const;
    static WorldModelGetHeirarchyMethod GetWorldModelGetHeirarchyMethod();
    typedef void (WCollider::*WColliderAddRefMethod)();
    static WColliderAddRefMethod GetWColliderAddRefMethod();
    typedef void (WCollider::*WColliderRemoveRefMethod)();
    static WColliderRemoveRefMethod GetWColliderRemoveRefMethod();
};
WorldMemberBindings::SkidSetGetTerrainTypeMethod WorldMemberBindings::GetSkidSetGetTerrainTypeMethod() { return &SkidSet::GetTerrainType; }
WorldMemberBindings::WorldModelGetHeirarchyMethod WorldMemberBindings::GetWorldModelGetHeirarchyMethod() { return &WorldModel::GetHeirarchy; }
WorldMemberBindings::WColliderAddRefMethod WorldMemberBindings::GetWColliderAddRefMethod() { return &WCollider::AddRef; }
WorldMemberBindings::WColliderRemoveRefMethod WorldMemberBindings::GetWColliderRemoveRefMethod() { return &WCollider::RemoveRef; }

#include "../indep/src/ecstasy/Texture.hpp"

namespace MemberBindings {
typedef int (TextureInfo::*TextureInfoIsLoadedMethod)();
__declspec(noinline) TextureInfoIsLoadedMethod GetTextureInfoIsLoadedMethod() { return &TextureInfo::IsLoaded; }
}

#include "../indep/src/Misc/Table.hpp"

namespace MemberBindings {
typedef float (PidError::*PidErrorGetErrorIntegralMethod)();
__declspec(noinline) PidErrorGetErrorIntegralMethod GetPidErrorGetErrorIntegralMethod() { return &PidError::GetErrorIntegral; }
}

#include "../indep/src/feng/FETypeNode.h"

namespace MemberBindings {
typedef FEFieldNode* (FETypeNode::*FETypeNodeGetFieldMethod)(int);
__declspec(noinline) FETypeNodeGetFieldMethod GetFETypeNodeGetFieldMethod() { return &FETypeNode::GetField; }
}

#include <new>
#include "../indep/src/Misc/Joylog.hpp"
#pragma inline_depth(0)
namespace JoylogBufferGetTotalSizeBinding {
typedef int (JoylogBuffer::*Type)(); Type GetJoylogBufferGetTotalSizeMethod() { return &JoylogBuffer::GetTotalSize; }
}
#pragma inline_depth()

#include <new>
#include "../indep/libs/support/miscellaneous/PackedBinaryTree.h"
#pragma inline_depth(0)
namespace LowBitMaskBinding {
typedef unsigned int (*Type)(unsigned int); Type GetLowBitMaskMethod() { return &LowBitMask; }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#pragma inline_depth(0)
namespace DestroyScrollerDatumNodeBinding {
void DestroyScrollerDatumNode(ScrollerDatumNode* p) { p->ScrollerDatumNode::~ScrollerDatumNode(); }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#pragma inline_depth(0)
namespace DestroyScrollerSlotNodeBinding {
void DestroyScrollerSlotNode(ScrollerSlotNode* p) { p->ScrollerSlotNode::~ScrollerSlotNode(); }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/frontend/MenuScreens/loading/FEBootFlowManager.hpp"
#pragma inline_depth(0)
namespace DestroyBootFlowScreenBinding {
void DestroyBootFlowScreen(BootFlowScreen* p) { p->BootFlowScreen::~BootFlowScreen(); }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/frontend/MenuScreens/safehouse/Online/GameRoomSubMenus.hpp"
#pragma inline_depth(0)
namespace DestroySelectableModeBinding {
void DestroySelectableMode(SelectableMode* p) { p->SelectableMode::~SelectableMode(); }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/speech/SpeechCache.h"
#pragma inline_depth(0)
namespace ConstructSpeechSpchSampleMapBinding {
void ConstructSpeechSpchSampleMap(Speech::SpchSampleMap* p, unsigned int n) { ::new(p) Speech::SpchSampleMap(n); }
}
#pragma inline_depth()

#include <new>
#include "../indep/tools/attribsys/runtime/common/attribprivate.h"
#pragma inline_depth(0)
namespace ConstructAttribClassPrivateCollectionHashMapBinding {
void ConstructAttribClassPrivateCollectionHashMap(Attrib::ClassPrivate::CollectionHashMap* p, unsigned int n) { ::new(p) Attrib::ClassPrivate::CollectionHashMap(n); }
}
#pragma inline_depth()

#include <new>
#include "../indep/tools/attribsys/runtime/common/attribprivate.h"
#pragma inline_depth(0)
namespace ConstructAttribClassTableBinding {
void ConstructAttribClassTable(Attrib::ClassTable* p, unsigned int n) { ::new(p) Attrib::ClassTable(n); }
}
#pragma inline_depth()

#include <new>
#include "../indep/src/Physics/dynamics/inertia.h"
#pragma inline_depth(0)
namespace ConstructDynamicsInertiaParallelAxisBinding {
void ConstructDynamicsInertiaParallelAxis(Dynamics::Inertia::ParallelAxis* p,float a,float b,float c,float d) { ::new(p) Dynamics::Inertia::ParallelAxis(a,b,c,d); }
}
#pragma inline_depth()

int PcFileOpenFailureResult(int status )
{
    return 0;
}

void PcFileSearchPathChanged()
{
}
