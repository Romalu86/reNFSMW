#pragma once
#include "GraphicsCulling.hpp"
#include "eViewPlat.hpp"
#include <d3d9.h>

struct GrandSceneryCullInfo;
typedef UTL::Std::NativeVector<ShadowBoundingBox,UTL::Std::StlAllocator<ShadowBoundingBox> > ShadowBoxVector;
extern ShadowBoxVector shadowCasterBounds,shadowReceiverBounds;
extern ShadowCullingFrustum shadowReceiverFrustum;
extern bMatrix4 shadowFrustumProjection;
extern unsigned int shadowCascadeSettings[15];
extern int currentShadowCascade,useMergedShadowMeshes;
extern bool shadowCascadeActive;
extern int DrawCars,DrawCarShadow;
extern unsigned int lastShadowCameraWorldID;
extern int pcSceneryRenderVariant;
extern D3DXVECTOR3 shadowMainCameraPosition,shadowCameraPosition;

void ConfigureShadowViewCamera(int cascadeIndex);
void RenderShadowCascade(eView* mainView,GrandSceneryCullInfo* scenery,int cascadeIndex,int unused);
void RenderShadowMaps(eView* mainView,GrandSceneryCullInfo* scenery);
