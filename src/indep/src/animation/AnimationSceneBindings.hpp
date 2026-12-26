#pragma once
#include "AnimScene.hpp"
#include "../world/SpaceNode.hpp"

struct TextureInfo;
extern int RenderCharacterShadows;
extern TextureInfo* CharacterShadowTexture;
extern int NumWorldAnimEntities,MaxNumWorldAnimEntities;
extern int NumWorldAnimEntityTrees,MaxNumWorldAnimEntityTrees;
extern unsigned int skel_ROOT_hash;
class SlotPool;
extern SlotPool* AnimCtrlSlotPool;
namespace EAGL4Internal {
extern void* (*EAGL4Malloc)(unsigned int,const char*);
extern void (*EAGL4Free)(void*,unsigned int);
}
namespace AnimationSceneRuntime {
extern const int CharacterBoneIndices[4][5];
extern const char CarAnimationSkeletonNames[16][16];
extern int AnimationControllerFailureDiagnosticsEnabled;
struct Bindings;
}

namespace AnimationSceneRuntime {
struct Bindings {
    static bMatrix4& LocalMatrix(SpaceNode& node) { return node.LocalMatrix; }
};
}
