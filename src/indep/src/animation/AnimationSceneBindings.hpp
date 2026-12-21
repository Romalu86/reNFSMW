#pragma once
#include "AnimScene.hpp"
#include "../world/SpaceNode.hpp"
// Host linkage for complete scene/character providers. This integration
// header's historical source placement is unproved; binding glue has0 credit.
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
