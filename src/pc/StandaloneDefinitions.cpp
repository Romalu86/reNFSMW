#include "../indep/tools/attribsys/runtime/attribsys.h"
#include "../indep/tools/attribsys/runtime/common/attribhashmap.h"
#include "../indep/src/Generated/AttribSys/classes/ecar.h"
#include "../indep/src/Generated/AttribSys/classes/camerainfo.h"
#include "../indep/src/Generated/AttribSys/classes/engineaudio.h"
#include "../indep/src/Generated/AttribSys/classes/turbosfx.h"
#include "../indep/src/Generated/AttribSys/classes/rigidbodyspecs.h"
#include "../indep/src/Generated/AttribSys/classes/chopperspecs.h"
#include "../indep/src/Generated/AttribSys/classes/damagespecs.h"
#include "../indep/src/Generated/AttribSys/classes/tires.h"
#include "../indep/src/Generated/AttribSys/classes/chassis.h"
#include "../indep/src/Generated/AttribSys/classes/brakes.h"
#include "../indep/src/Generated/AttribSys/classes/engine.h"
#include "../indep/src/Generated/AttribSys/classes/transmission.h"
#include "../indep/src/Generated/AttribSys/classes/induction.h"
#include "../indep/src/Generated/AttribSys/classes/nos.h"
#include "../indep/src/Generated/AttribSys/classes/speechtune.h"
#include "../indep/src/Generated/AttribSys/classes/pvehicle.h"
#include "../indep/libs/support/utility/UGroup.h"
#include "../indep/libs/support/utility/UGroup.hpp"
#include "../indep/libs/support/utility/UMath.h"
#include "../indep/src/World/Scenery.hpp"
#include "../indep/src/ecstasy/DefragFixer.hpp"
#include "../indep/src/ecstasy/EmitterSystem.h"
#include "../indep/src/feng/FEList.h"
#include "../indep/src/feng/FEMath.h"
#include "../indep/src/feng/FEMessageResponse.h"
#include "../indep/src/online/smartbitstream.hpp"
#include "../indep/src/feng/FEListBox.h"
#include "../indep/src/World/ScreenEffects.hpp"
#include "../indep/src/World/SpaceNode.hpp"
#include "../indep/src/Camera/ICE/ICEPoint.hpp"
#include "../indep/src/World/Clans.hpp"
#include "../indep/src/Camera/ICE/ICEReplay.hpp"
#include "../indep/src/Generated/AttribSys/classes/smackable.h"
#include "../indep/src/frontend/Database/FEDatabase.hpp"
#include "../indep/src/EAXSound/Stream/SpeechManager.hpp"
#include "../indep/src/World/WRoadNetwork.h"
#include "../indep/libs/support/utility/UVector.h"
#include "../indep/src/World/WCollision.h"
#include "../indep/src/World/WSurfaceTypes.h"
#include "../indep/src/frontend/MenuScreens/Common/feArrayScrollerMenu.hpp"
#include "../indep/src/frontend/MenuScreens/Common/feScrollerina.hpp"
#include "../indep/src/World/WCollisionMgr.h"
#include "../indep/src/animation/AnimDirectory.hpp"
#include "../indep/src/EAXSound/EAXCarState.hpp"
#include "../indep/src/frontend/MenuScreens/Memcard/uiMemcardBase.hpp"
#include "../indep/src/ecstasy/Ecstasy.hpp"
#include "../indep/src/ecstasy/Texture.hpp"
#include "../indep/src/ecstasy/eLight.hpp"
#include "../indep/src/ecstasy/eStreamingPack.hpp"
#include "../indep/src/frontend/MenuScreens/safehouse/Customize/CarCustomize.hpp"
#include "../indep/src/frontend/MenuScreens/safehouse/Customize/CustomizeManager.hpp"
#include "../indep/src/Generated/AttribSys/classes/effects.h"
#include "../indep/src/World/CarLoader.hpp"
#include "../indep/src/online/WebOfferUG2.hpp"
#include "../indep/src/EAGL4Anim/FnEventBlender.h"
#include "../indep/src/EAGL4Anim/FnRawPoseChannel.h"
#include "../indep/src/EAGL4Anim/MemoryPoolManager.h"
#include "../indep/src/EAGL4Anim/RawStateChan.h"
#include "../indep/src/EAGL4Anim/ClipSet.h"
#include "../indep/src/EAGL4Anim/DeltaF1.h"
#include "../indep/src/EAGL4Anim/DeltaF3.h"
#include "../indep/src/EAGL4Anim/DeltaQ.h"
#include "../indep/src/EAGL4Anim/DeltaQFast.h"
#include "../indep/src/EAGL4Anim/DeltaSingleQ.h"
#include "../indep/src/EAGL4Anim/Skeleton.h"
#include "../indep/src/frontend/MenuScreens/Memcard/uiMemcard.hpp"
#include "../indep/src/frontend/Database/OnlineDB.hpp"
#include "../indep/src/Gameplay/GRaceDatabase.h"
#include "../indep/src/World/FacePixelate.hpp"
#include "../indep/src/Misc/QuickSpline.hpp"
#include "../indep/src/Physics/Wheel.h"
#include "../indep/bware/inc/bChunk.hpp"
#include "../indep/src/EAXSound/SND_GEN/FE_AEMS.h"
#include "../indep/src/EAXSound/SndBase.hpp"
#include "../indep/src/EAXSound/SND_GEN/COP_SIREN_AEMS.h"
#include "../indep/src/EAXSound/SND_GEN/TURBO.h"
#include "../indep/src/EAXSound/SND_GEN/STITCH_AEMS.h"
#include "../indep/src/EAXSound/States/STATE_Base.hpp"
#include "../indep/src/EAXSound/eaxcar.hpp"
#include "../indep/bware/inc/bSlotPool.hpp"
namespace FunctionBindings {

namespace AttribArrayAllocateBinding {
using namespace Attrib;
__declspec(selectany) void * (*bindAttribArrayAllocate)(size_t, void *placement) = &Attrib::Array::operator new;
}

namespace ecarChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::ecar::*bindecarChange)(const Collection *collection)  = &Attrib::Gen::ecar::Change;
}

namespace camerainfoChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::camerainfo::*bindcamerainfoChange)(unsigned int key)  = &Attrib::Gen::camerainfo::Change;
}

namespace engineaudioChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::engineaudio::*bindengineaudioChange)(const Collection *collection)  = &Attrib::Gen::engineaudio::Change;
}

namespace turbosfxChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::turbosfx::*bindturbosfxChange)(const Collection *collection)  = &Attrib::Gen::turbosfx::Change;
}

namespace rigidbodyspecsChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::rigidbodyspecs::*bindrigidbodyspecsChange)(const Collection *collection)  = &Attrib::Gen::rigidbodyspecs::Change;
}

namespace chopperspecsChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::chopperspecs::*bindchopperspecsChange)(const Collection *collection)  = &Attrib::Gen::chopperspecs::Change;
}

namespace damagespecsChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::damagespecs::*binddamagespecsChange)(const Collection *collection)  = &Attrib::Gen::damagespecs::Change;
}

namespace tiresChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::tires::*bindtiresChange)(const Collection *collection)  = &Attrib::Gen::tires::Change;
}

namespace chassisChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::chassis::*bindchassisChange)(const Collection *collection)  = &Attrib::Gen::chassis::Change;
}

namespace brakesChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::brakes::*bindbrakesChange)(const Collection *collection)  = &Attrib::Gen::brakes::Change;
}

namespace engineChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::engine::*bindengineChange)(const Collection *collection)  = &Attrib::Gen::engine::Change;
}

namespace transmissionChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::transmission::*bindtransmissionChange)(const Collection *collection)  = &Attrib::Gen::transmission::Change;
}

namespace inductionChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::induction::*bindinductionChange)(const Collection *collection)  = &Attrib::Gen::induction::Change;
}

namespace nosChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::nos::*bindnosChange)(const Collection *collection)  = &Attrib::Gen::nos::Change;
}

namespace speechtuneChangeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::speechtune::*bindspeechtuneChange)(const Collection *collection)  = &Attrib::Gen::speechtune::Change;
}

namespace pvehicleChangeWithDefaultBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::pvehicle::*bindpvehicleChangeWithDefault)(unsigned int key)  = &Attrib::Gen::pvehicle::ChangeWithDefault;
}

namespace UGroupGroupCountBinding {
__declspec(selectany) unsigned int (UGroup::*bindUGroupGroupCount)() const = &UGroup::GroupCount;
}

namespace UGroupDataCountBinding {
__declspec(selectany) unsigned int (UGroup::*bindUGroupDataCount)() const = &UGroup::DataCount;
}

namespace UMathSetYRotBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathSetYRot)(Matrix4& m, float angle) = &UMath::SetYRot;
}

namespace UMathRotateTranslateBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathRotateTranslate)(const Vector3& v, const Vector4& q, const Vector4& translation, Vector3& result) = &UMath::RotateTranslate;
}

namespace UMathRotateBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathRotate)(const Vector3& v, const Vector4& q, Vector3& result) = &UMath::Rotate;
}

namespace UMathSlerpBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathSlerp)(const Quaternion& a, const Quaternion& b, float t, Quaternion& result) = &UMath::Slerp;
}

namespace UMathExtractXAxisBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathExtractXAxis)(const Quaternion& q, Vector3& result) = &UMath::ExtractXAxis;
}

namespace UMathExtractZAxisBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathExtractZAxis)(const Quaternion& q, Vector3& result) = &UMath::ExtractZAxis;
}

namespace UMathSetZRotBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathSetZRot)(Matrix4& m, float angle) = &UMath::SetZRot;
}

namespace SceneryGroupGetMemoryImageSizeBinding {
__declspec(selectany) int (SceneryGroup::*bindSceneryGroupGetMemoryImageSize)()  = &SceneryGroup::GetMemoryImageSize;
}

namespace SceneryGroupGetNumObjectsBinding {
__declspec(selectany) int (SceneryGroup::*bindSceneryGroupGetNumObjects)()  = &SceneryGroup::GetNumObjects;
}

namespace DefragFixerInitBinding {
__declspec(selectany) void (DefragFixer::*bindDefragFixerInit)()  = &DefragFixer::Init;
}

namespace EmitterIsOneShotBinding {
__declspec(selectany) bool (Emitter::*bindEmitterIsOneShot)() const = &Emitter::IsOneShot;
}

namespace EmitterGetEmitterDataBinding {
__declspec(selectany) EmitterDataAttribWrapper* (Emitter::*bindEmitterGetEmitterData)()  = &Emitter::GetEmitterData;
}

namespace EmitterGroupGetFarClipBinding {
__declspec(selectany) float (EmitterGroup::*bindEmitterGroupGetFarClip)() const = &EmitterGroup::GetFarClip;
}

namespace EmitterGroupClearLoadedFlagBinding {
__declspec(selectany) void (EmitterGroup::*bindEmitterGroupClearLoadedFlag)()  = &EmitterGroup::ClearLoadedFlag;
}

namespace EmitterGroupSetLoadedFlagBinding {
__declspec(selectany) void (EmitterGroup::*bindEmitterGroupSetLoadedFlag)()  = &EmitterGroup::SetLoadedFlag;
}

namespace EmitterSystemGetNumParticlesBinding {
__declspec(selectany) int (EmitterSystem::*bindEmitterSystemGetNumParticles)()  = &EmitterSystem::GetNumParticles;
}

namespace EmitterSystemGetNumEmittersBinding {
__declspec(selectany) int (EmitterSystem::*bindEmitterSystemGetNumEmitters)()  = &EmitterSystem::GetNumEmitters;
}

namespace EmitterSystemGetNumEmitterGroupsBinding {
__declspec(selectany) int (EmitterSystem::*bindEmitterSystemGetNumEmitterGroups)()  = &EmitterSystem::GetNumEmitterGroups;
}

namespace FEHashNodeGetNameBinding {
__declspec(selectany) const char* (FEHashNode::*bindFEHashNodeGetName)() const = &FEHashNode::GetName;
}

namespace FEVector3AddBinding {
__declspec(selectany) FEVector3 (FEVector3::*bindFEVector3Add)(const FEVector3&) const = &FEVector3::operator+;
}

namespace FEVector3MultiplyAssignBinding {
__declspec(selectany) FEVector3& (FEVector3::*bindFEVector3MultiplyAssign)(float)  = &FEVector3::operator*=;
}

namespace FEResponseSpawnsPackageByMessageBinding {
__declspec(selectany) bool (*bindFEResponseSpawnsPackageByMessage)(unsigned int) = &FEResponse::SpawnsPackage;
}

namespace FEResponseSpawnsPackageForResponseBinding {
__declspec(selectany) bool (FEResponse::*bindFEResponseSpawnsPackageForResponse)() const = &FEResponse::SpawnsPackage;
}

namespace SmartBitStreamGetQuantizedIntBinding {
__declspec(selectany) void (SmartBitStream::*bindSmartBitStreamGetQuantizedInt)(int& value,IntQuantizer& quantizer)  = &SmartBitStream::GetQuantizedInt;
}

namespace SmartBitStreamGetBoolBinding {
__declspec(selectany) void (SmartBitStream::*bindSmartBitStreamGetBool)(bool& value)  = &SmartBitStream::GetBool;
}

namespace SmartBitStreamGetByteBinding {
__declspec(selectany) void (SmartBitStream::*bindSmartBitStreamGetByte)(unsigned char& value)  = &SmartBitStream::GetByte;
}

namespace FEListBoxGetCurrentColumnDataBinding {
__declspec(selectany) const FEListEntryData* (FEListBox::*bindFEListBoxGetCurrentColumnData)() const = &FEListBox::GetCurrentColumnData;
}

namespace FEListBoxGetCurrentRowDataBinding {
__declspec(selectany) const FEListEntryData* (FEListBox::*bindFEListBoxGetCurrentRowData)() const = &FEListBox::GetCurrentRowData;
}

namespace ScreenEffectDBSetDATABinding {
__declspec(selectany) void (ScreenEffectDB::*bindScreenEffectDBSetDATA)(ScreenEffectType,float,int)  = &ScreenEffectDB::SetDATA;
}

namespace SpaceNodeReleaseBinding {
__declspec(selectany) void (*bindSpaceNodeRelease)(void*) = &SpaceNode::operator delete;
}

namespace ICECubic1DGetValBinding {
using namespace ICE;
__declspec(selectany) float (ICE::Cubic1D::*bindICECubic1DGetVal)() const = &ICE::Cubic1D::GetVal;
}

namespace ICECubic1DGetdValBinding {
using namespace ICE;
__declspec(selectany) float (ICE::Cubic1D::*bindICECubic1DGetdVal)() const = &ICE::Cubic1D::GetdVal;
}

namespace ClanExpandBoundingBoxBinding {
__declspec(selectany) void (Clan::*bindClanExpandBoundingBox)(bVector3*,bVector3*)  = &Clan::ExpandBoundingBox;
}

namespace ICEReplayAddRecentlyUsedBinding {
__declspec(selectany) void (*bindICEReplayAddRecentlyUsed)(ICETrack* track) = &ICEReplay::AddRecentlyUsed;
}

namespace smackableCollectionNameBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char*& (Attrib::Gen::smackable::*bindsmackableCollectionName)() const = &Attrib::Gen::smackable::CollectionName;
}

namespace cFrontendDatabaseGetMultiplayerProfileBinding {
__declspec(selectany) UserProfile* (cFrontendDatabase::*bindcFrontendDatabaseGetMultiplayerProfile)(int player)  = &cFrontendDatabase::GetMultiplayerProfile;
}

namespace SMSMessageIsValidBinding {
__declspec(selectany) bool (SMSMessage::*bindSMSMessageIsValid)()  = &SMSMessage::IsValid;
}

namespace cFrontendDatabaseIsAutoSaveBinding {
__declspec(selectany) bool (cFrontendDatabase::*bindcFrontendDatabaseIsAutoSave)()  = &cFrontendDatabase::IsAutoSave;
}

namespace CareerSettingsSetAwardedBKRewardBinding {
__declspec(selectany) void (CareerSettings::*bindCareerSettingsSetAwardedBKReward)()  = &CareerSettings::SetAwardedBKReward;
}

namespace SpeechManagerGetChannelBinding {
using namespace Speech;
__declspec(selectany) int (*bindSpeechManagerGetChannel)(SpeechModuleIndex idx) = &Speech::Manager::GetChannel;
}

namespace SpeechManagerSetSpeechModeBinding {
using namespace Speech;
__declspec(selectany) void (*bindSpeechManagerSetSpeechMode)(SPEECH_MODE mode) = &Speech::Manager::SetSpeechMode;
}

namespace WRoadNavGetVehicleBinding {
__declspec(selectany) AIVehicle* (WRoadNav::*bindWRoadNavGetVehicle)()  = &WRoadNav::GetVehicle;
}

namespace NavCookieGetSegmentParameterBinding {
__declspec(selectany) float (NavCookie::*bindNavCookieGetSegmentParameter)() const = &NavCookie::GetSegmentParameter;
}

namespace WRoadNavGetRoadIndBinding {
__declspec(selectany) short (WRoadNav::*bindWRoadNavGetRoadInd)() const = &WRoadNav::GetRoadInd;
}

namespace WRoadNetworkGetSegRoadIndBinding {
__declspec(selectany) short (WRoadNetwork::*bindWRoadNetworkGetSegRoadInd)(int)  = &WRoadNetwork::GetSegRoadInd;
}

namespace WRoadNavDetermineDragLaneBinding {
__declspec(selectany) void (WRoadNav::*bindWRoadNavDetermineDragLane)()  = &WRoadNav::DetermineDragLane;
}

namespace WRoadNavSetStartEndPosBinding {
__declspec(selectany) void (WRoadNav::*bindWRoadNavSetStartEndPos)(const WRoadSegment&,float)  = &WRoadNav::SetStartEndPos;
}

namespace UVector3DotBinding {
__declspec(selectany) float (UVector3::*bindUVector3Dot)(const UMath::Vector3&) const = &UVector3::Dot;
}

namespace UVector3MultiplyAssignBinding {
__declspec(selectany) void (UVector3::*bindUVector3MultiplyAssign)(float)  = &UVector3::operator*=;
}

namespace UVector3SubtractAssignBinding {
__declspec(selectany) void (UVector3::*bindUVector3SubtractAssign)(const UMath::Vector3&)  = &UVector3::operator-=;
}

namespace WCollisionInstanceIsYVecNotUpBinding {
__declspec(selectany) bool (WCollisionInstance::*bindWCollisionInstanceIsYVecNotUp)() const = &WCollisionInstance::IsYVecNotUp;
}

namespace WCollisionBarrierNextBinding {
__declspec(selectany) const WCollisionBarrier* (WCollisionBarrier::*bindWCollisionBarrierNext)() const = &WCollisionBarrier::Next;
}

namespace WCollisionBarrierGetHeightBinding {
__declspec(selectany) float (WCollisionBarrier::*bindWCollisionBarrierGetHeight)() const = &WCollisionBarrier::GetHeight;
}

namespace WCollisionBarrierGetWidthBinding {
__declspec(selectany) float (WCollisionBarrier::*bindWCollisionBarrierGetWidth)() const = &WCollisionBarrier::GetWidth;
}

namespace WCollisionStripNumTrisBinding {
__declspec(selectany) unsigned int (WCollisionStrip::*bindWCollisionStripNumTris)() const = &WCollisionStrip::NumTris;
}

namespace WCollisionBarrierGetCenterBinding {
__declspec(selectany) void (WCollisionBarrier::*bindWCollisionBarrierGetCenter)(UMath::Vector4&) const = &WCollisionBarrier::GetCenter;
}

namespace WSurfaceHasFlagBinding {
__declspec(selectany) bool (WSurface::*bindWSurfaceHasFlag)(unsigned char) const = &WSurface::HasFlag;
}

namespace ArrayScrollerScrollLeftBinding {
__declspec(selectany) void (ArrayScroller::*bindArrayScrollerScrollLeft)()  = &ArrayScroller::ScrollLeft;
}

namespace ArrayScrollerScrollRightBinding {
__declspec(selectany) void (ArrayScroller::*bindArrayScrollerScrollRight)()  = &ArrayScroller::ScrollRight;
}

namespace ScrollerinaScrollViewNextBinding {
__declspec(selectany) void (Scrollerina::*bindScrollerinaScrollViewNext)()  = &Scrollerina::ScrollViewNext;
}

namespace ScrollerinaScrollViewPrevBinding {
__declspec(selectany) void (Scrollerina::*bindScrollerinaScrollViewPrev)()  = &Scrollerina::ScrollViewPrev;
}

namespace WCollisionMgrInstancePassesExclusionBinding {
__declspec(selectany) bool (WCollisionMgr::*bindWCollisionMgrInstancePassesExclusion)(const WCollisionInstance&) const = &WCollisionMgr::InstancePassesExclusion;
}

namespace WCollisionMgrStripPassesExclusionBinding {
__declspec(selectany) bool (WCollisionMgr::*bindWCollisionMgrStripPassesExclusion)(const WCollisionStrip&) const = &WCollisionMgr::StripPassesExclusion;
}

namespace AnimDirectoryGetSceneLoadInfoBinding {
__declspec(selectany) AnimSceneLoadInfo* (AnimDirectory::*bindAnimDirectoryGetSceneLoadInfo)(int)  = &AnimDirectory::GetSceneLoadInfo;
}

namespace EAX_CarStateIsEngineBlownBinding {
__declspec(selectany) bool (EAX_CarState::*bindEAX_CarStateIsEngineBlown)()  = &EAX_CarState::IsEngineBlown;
}

namespace EAX_CarStateGetMaxTurboTorqueBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetMaxTurboTorque)()  = &EAX_CarState::GetMaxTurboTorque;
}

namespace EAX_CarStateGetNosPercentageLeftBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetNosPercentageLeft)()  = &EAX_CarState::GetNosPercentageLeft;
}

namespace EAX_CarStateGetShiftDownRPMBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetShiftDownRPM)(Gear gear)  = &EAX_CarState::GetShiftDownRPM;
}

namespace EAX_CarStateGetTheoreticalTopSpeedBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetTheoreticalTopSpeed)()  = &EAX_CarState::GetTheoreticalTopSpeed;
}

namespace EAX_CarStateGetYawBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetYaw)()  = &EAX_CarState::GetYaw;
}

namespace EAX_CarStateGetZero60TimeBinding {
__declspec(selectany) float (EAX_CarState::*bindEAX_CarStateGetZero60Time)()  = &EAX_CarState::GetZero60Time;
}

namespace UIMemcardBaseIsExpectingInputBinding {
__declspec(selectany) bool (UIMemcardBase::*bindUIMemcardBaseIsExpectingInput)()  = &UIMemcardBase::IsExpectingInput;
}

namespace LoadedTableIsLoadedBinding {
__declspec(selectany) int (LoadedTable::*bindLoadedTableIsLoaded)(unsigned int)  = &LoadedTable::IsLoaded;
}

namespace LoadedTableGetPtrBinding {
__declspec(selectany) unsigned char* (LoadedTable::*bindLoadedTableGetPtr)(unsigned int)  = &LoadedTable::GetPtr;
}

namespace LoadedTableSetLoadedBinding {
__declspec(selectany) void (LoadedTable::*bindLoadedTableSetLoaded)(unsigned int)  = &LoadedTable::SetLoaded;
}

namespace LoadedTableSetUnloadedBinding {
__declspec(selectany) void (LoadedTable::*bindLoadedTableSetUnloaded)(unsigned int)  = &LoadedTable::SetUnloaded;
}

namespace TexturePackGetTexturePackHeaderBinding {
__declspec(selectany) TexturePackHeader* (TexturePack::*bindTexturePackGetTexturePackHeader)()  = &TexturePack::GetTexturePackHeader;
}

namespace TexturePackGetNumTexturesBinding {
__declspec(selectany) int (TexturePack::*bindTexturePackGetNumTextures)()  = &TexturePack::GetNumTextures;
}

namespace TexturePackGetTextureDataSizeBinding {
__declspec(selectany) int (TexturePack::*bindTexturePackGetTextureDataSize)()  = &TexturePack::GetTextureDataSize;
}

namespace TexturePackSetTextureDataSizeBinding {
__declspec(selectany) void (TexturePack::*bindTexturePackSetTextureDataSize)(int)  = &TexturePack::SetTextureDataSize;
}

namespace TextureAnimPackAllocateBinding {
__declspec(selectany) void* (*bindTextureAnimPackAllocate)(unsigned int) = &TextureAnimPack::operator new;
}

namespace TexturePackAllocateBinding {
__declspec(selectany) void* (*bindTexturePackAllocate)(unsigned int) = &TexturePack::operator new;
}

namespace eLightGetDirectionBinding {
__declspec(selectany) bVector3* (eLight::*bindeLightGetDirection)()  = &eLight::GetDirection;
}

namespace eLightGetPositionBinding {
__declspec(selectany) bVector3* (eLight::*bindeLightGetPosition)()  = &eLight::GetPosition;
}

namespace eLightFlareGetDirectionBinding {
__declspec(selectany) bVector3* (eLightFlare::*bindeLightFlareGetDirection)()  = &eLightFlare::GetDirection;
}

namespace eLightGetNameBinding {
__declspec(selectany) char* (eLight::*bindeLightGetName)()  = &eLight::GetName;
}

namespace eLightGetFarStartBinding {
__declspec(selectany) float (eLight::*bindeLightGetFarStart)()  = &eLight::GetFarStart;
}

namespace eLightGetIntensityBinding {
__declspec(selectany) float (eLight::*bindeLightGetIntensity)()  = &eLight::GetIntensity;
}

namespace eLightGetSizeBinding {
__declspec(selectany) float (eLight::*bindeLightGetSize)()  = &eLight::GetSize;
}

namespace eLightGetAttenuationTypeBinding {
__declspec(selectany) int (eLight::*bindeLightGetAttenuationType)()  = &eLight::GetAttenuationType;
}

namespace eLightGetStateBinding {
__declspec(selectany) int (eLight::*bindeLightGetState)()  = &eLight::GetState;
}

namespace eLightGetTypeBinding {
__declspec(selectany) int (eLight::*bindeLightGetType)()  = &eLight::GetType;
}

namespace eLightGetColourBinding {
__declspec(selectany) unsigned int (eLight::*bindeLightGetColour)()  = &eLight::GetColour;
}

namespace eLightFlarePackHeaderEndianSwapBinding {
__declspec(selectany) void (eLightFlarePackHeader::*bindeLightFlarePackHeaderEndianSwap)()  = &eLightFlarePackHeader::EndianSwap;
}

namespace eLightPackEndianSwapBinding {
__declspec(selectany) void (eLightPack::*bindeLightPackEndianSwap)()  = &eLightPack::EndianSwap;
}

namespace eStreamPackLoaderRegisterLoadStreamingEntryBinding {
__declspec(selectany) void (eStreamPackLoader::*bindeStreamPackLoaderRegisterLoadStreamingEntry)(eStreamingEntry*)  = &eStreamPackLoader::RegisterLoadStreamingEntry;
}

namespace eStreamPackLoaderRegisterUnloadStreamingEntryBinding {
__declspec(selectany) void (eStreamPackLoader::*bindeStreamPackLoaderRegisterUnloadStreamingEntry)(eStreamingEntry*)  = &eStreamPackLoader::RegisterUnloadStreamingEntry;
}

namespace eStreamingPackRegisterLoadStreamingEntryBinding {
__declspec(selectany) void (eStreamingPack::*bindeStreamingPackRegisterLoadStreamingEntry)(eStreamingEntry*)  = &eStreamingPack::RegisterLoadStreamingEntry;
}

namespace eStreamingPackRegisterUnloadStreamingEntryBinding {
__declspec(selectany) void (eStreamingPack::*bindeStreamingPackRegisterUnloadStreamingEntry)(eStreamingEntry*)  = &eStreamingPack::RegisterUnloadStreamingEntry;
}

namespace eStreamingPackAllocateBinding {
__declspec(selectany) void* (*bindeStreamingPackAllocate)(unsigned int) = &eStreamingPack::operator new;
}

namespace CustomizationScreenHelperDrawMetersBinding {
__declspec(selectany) void (CustomizationScreenHelper::*bindCustomizationScreenHelperDrawMeters)()  = &CustomizationScreenHelper::DrawMeters;
}

namespace CarCustomizeManagerSetInBackRoomBinding {
__declspec(selectany) void (CarCustomizeManager::*bindCarCustomizeManagerSetInBackRoom)(bool value)  = &CarCustomizeManager::SetInBackRoom;
}

namespace CarCustomizeManagerSetInPartsBinding {
__declspec(selectany) void (CarCustomizeManager::*bindCarCustomizeManagerSetInParts)(bool value)  = &CarCustomizeManager::SetInParts;
}

namespace CarCustomizeManagerSetInPerformanceBinding {
__declspec(selectany) void (CarCustomizeManager::*bindCarCustomizeManagerSetInPerformance)(bool value)  = &CarCustomizeManager::SetInPerformance;
}

namespace effectsCollectionNameBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char* const& (Attrib::Gen::effects::*bindeffectsCollectionName)() const = &Attrib::Gen::effects::CollectionName;
}

namespace CarLoaderFreeUserMemoryBinding {
__declspec(selectany) void (CarLoader::*bindCarLoaderFreeUserMemory)(void* memory)  = &CarLoader::FreeUserMemory;
}

namespace CUIWebOfferStartMakeDialogButtonHashBinding {
__declspec(selectany) unsigned int (*bindCUIWebOfferStartMakeDialogButtonHash)(int button) = &CUIWebOfferStart::MakeDialogButtonHash;
}

namespace EAGL4AnimFnEventBlenderAllocateBinding {
using namespace EAGL4Anim;
__declspec(selectany) void* (*bindEAGL4AnimFnEventBlenderAllocate)(std::size_t,void*) = &EAGL4Anim::FnEventBlender::operator new;
}

namespace EAGL4AnimFnRawPoseChannelAllocateBinding {
using namespace EAGL4Anim;
__declspec(selectany) void* (*bindEAGL4AnimFnRawPoseChannelAllocate)(std::size_t,void*) = &EAGL4Anim::FnRawPoseChannel::operator new;
}

namespace EAGL4AnimMemoryPoolManagerReleaseBinding {
using namespace EAGL4Anim;
__declspec(selectany) void (*bindEAGL4AnimMemoryPoolManagerRelease)(void*,std::size_t) = &EAGL4Anim::MemoryPoolManager::operator delete;
}

namespace EAGL4AnimFnRawStateChanAllocateBinding {
using namespace EAGL4Anim;
__declspec(selectany) void* (*bindEAGL4AnimFnRawStateChanAllocate)(std::size_t,void*) = &EAGL4Anim::FnRawStateChan::operator new;
}

namespace EAGL4AnimClipSetGetClipBinding {
using namespace EAGL4Anim;
__declspec(selectany) EAGL4Anim::Clip* (EAGL4Anim::ClipSet::*bindEAGL4AnimClipSetGetClip)(int) const = &EAGL4Anim::ClipSet::GetClip;
}

namespace EAGL4AnimDeltaF1GetFrameDeltaSizeBinding {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaF1::*bindEAGL4AnimDeltaF1GetFrameDeltaSize)() const = &EAGL4Anim::DeltaF1::GetFrameDeltaSize;
}

namespace EAGL4AnimDeltaF1GetNumBonesBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short (EAGL4Anim::DeltaF1::*bindEAGL4AnimDeltaF1GetNumBones)() const = &EAGL4Anim::DeltaF1::GetNumBones;
}

namespace EAGL4AnimDeltaF1GetDofIndicesBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short* (EAGL4Anim::DeltaF1::*bindEAGL4AnimDeltaF1GetDofIndices)()  = &EAGL4Anim::DeltaF1::GetDofIndices;
}

namespace EAGL4AnimDeltaF3GetFrameDeltaSizeBinding {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaF3::*bindEAGL4AnimDeltaF3GetFrameDeltaSize)() const = &EAGL4Anim::DeltaF3::GetFrameDeltaSize;
}

namespace EAGL4AnimDeltaF3GetNumBonesBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short (EAGL4Anim::DeltaF3::*bindEAGL4AnimDeltaF3GetNumBones)() const = &EAGL4Anim::DeltaF3::GetNumBones;
}

namespace EAGL4AnimDeltaF3GetDofIndicesBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short* (EAGL4Anim::DeltaF3::*bindEAGL4AnimDeltaF3GetDofIndices)()  = &EAGL4Anim::DeltaF3::GetDofIndices;
}

namespace EAGL4AnimDeltaQGetBinLengthModMaskBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaQ::*bindEAGL4AnimDeltaQGetBinLengthModMask)() const = &EAGL4Anim::DeltaQ::GetBinLengthModMask;
}

namespace EAGL4AnimDeltaQFastGetBinLengthModMaskBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaQFast::*bindEAGL4AnimDeltaQFastGetBinLengthModMask)() const = &EAGL4Anim::DeltaQFast::GetBinLengthModMask;
}

namespace EAGL4AnimDeltaSingleQGetBinLengthModMaskBinding {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaSingleQ::*bindEAGL4AnimDeltaSingleQGetBinLengthModMask)() const = &EAGL4Anim::DeltaSingleQ::GetBinLengthModMask;
}

namespace EAGL4AnimSkeletonPoseBinding {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::Skeleton::*bindEAGL4AnimSkeletonPose)(float*,EAGL4::Transform*)  = &EAGL4Anim::Skeleton::Pose;
}

namespace EAGL4AnimSkeletonPoseSkinBinding {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::Skeleton::*bindEAGL4AnimSkeletonPoseSkin)(EAGL4::Transform*,EAGL4::Transform*)  = &EAGL4Anim::Skeleton::PoseSkin;
}

namespace UIMemcardMainSetPopupWindowBinding {
__declspec(selectany) void (UIMemcardMain::*bindUIMemcardMainSetPopupWindow)(UIMemcardList*)  = &UIMemcardMain::SetPopupWindow;
}

namespace cOnlineSettingsSetGamePasswordBinding {
__declspec(selectany) void (cOnlineSettings::*bindcOnlineSettingsSetGamePassword)(const char*)  = &cOnlineSettings::SetGamePassword;
}

namespace GRaceDatabaseGetRaceFromNameBinding {
__declspec(selectany) GRaceParameters* (GRaceDatabase::*bindGRaceDatabaseGetRaceFromName)(const char* nativeRaceName)  = &GRaceDatabase::GetRaceFromName;
}

namespace GRaceDatabaseIsQuickRaceCompleteBinding {
__declspec(selectany) bool (GRaceDatabase::*bindGRaceDatabaseIsQuickRaceComplete)(unsigned int nativeEventHash)  = &GRaceDatabase::IsQuickRaceComplete;
}

namespace GRaceDatabaseGetDDayStartRaceBinding {
__declspec(selectany) const char* (GRaceDatabase::*bindGRaceDatabaseGetDDayStartRace)() const = &GRaceDatabase::GetDDayStartRace;
}

namespace GRaceDatabaseGetDDayEndRaceBinding {
__declspec(selectany) const char* (GRaceDatabase::*bindGRaceDatabaseGetDDayEndRace)() const = &GRaceDatabase::GetDDayEndRace;
}

namespace GRaceDatabaseGetFinalBossRaceBinding {
__declspec(selectany) const char* (GRaceDatabase::*bindGRaceDatabaseGetFinalBossRace)() const = &GRaceDatabase::GetFinalBossRace;
}

namespace FacePixelationUpdateBinding {
__declspec(selectany) void (FacePixelation::*bindFacePixelationUpdate)(float x,float y)  = &FacePixelation::Update;
}

namespace engineaudioCollectionNameBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char*& (Attrib::Gen::engineaudio::*bindengineaudioCollectionName)() const = &Attrib::Gen::engineaudio::CollectionName;
}

namespace QuickSplineGetEndPointTypeBinding {
__declspec(selectany) QuickSplineEndPointType (QuickSpline::*bindQuickSplineGetEndPointType)()  = &QuickSpline::GetEndPointType;
}

namespace QuickSplineGetNumControlPointsBinding {
__declspec(selectany) int (QuickSpline::*bindQuickSplineGetNumControlPoints)()  = &QuickSpline::GetNumControlPoints;
}

namespace QuickSplineGetMaxParamBinding {
__declspec(selectany) float (QuickSpline::*bindQuickSplineGetMaxParam)()  = &QuickSpline::GetMaxParam;
}

namespace QuickSplineGetMinParamBinding {
__declspec(selectany) float (QuickSpline::*bindQuickSplineGetMinParam)()  = &QuickSpline::GetMinParam;
}

namespace AttribHashMapReserveBinding {
using namespace Attrib;
__declspec(selectany) void (Attrib::HashMap::*bindAttribHashMapReserve)(unsigned int count)  = &Attrib::HashMap::Reserve;
}

namespace AttribHashMapCountBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*bindAttribHashMapCount)() const = &Attrib::HashMap::Count;
}

namespace AttribHashMapCapacityBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*bindAttribHashMapCapacity)() const = &Attrib::HashMap::Capacity;
}

namespace AttribHashMapKeyShiftBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*bindAttribHashMapKeyShift)() const = &Attrib::HashMap::KeyShift;
}

namespace WheelGetWorldArmBinding {
__declspec(selectany) const UMath::Vector3& (Wheel::*bindWheelGetWorldArm)() const = &Wheel::GetWorldArm;
}

namespace bChunkIsNestedChunkBinding {
__declspec(selectany) int (bChunk::*bindbChunkIsNestedChunk)()  = &bChunk::IsNestedChunk;
}

namespace AttribTypeDescGetNameBinding {
using namespace Attrib;
__declspec(selectany) const char* (Attrib::TypeDesc::*bindAttribTypeDescGetName)() const = &Attrib::TypeDesc::GetName;
}

namespace AttribTypeDescGetHandlerBinding {
using namespace Attrib;
__declspec(selectany) Attrib::ITypeHandler* (Attrib::TypeDesc::*bindAttribTypeDescGetHandler)() const = &Attrib::TypeDesc::GetHandler;
}

namespace AttribDefinitionGetKeyBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*bindAttribDefinitionGetKey)() const = &Attrib::Definition::GetKey;
}

namespace AttribDefinitionGetSizeBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*bindAttribDefinitionGetSize)() const = &Attrib::Definition::GetSize;
}

namespace AttribDefinitionGetMaxCountBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*bindAttribDefinitionGetMaxCount)() const = &Attrib::Definition::GetMaxCount;
}

namespace CsisPcPlayFrontEndSampleRsSetIdBinding {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*bindCsisPcPlayFrontEndSampleRsSetId)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetId;
}

namespace CsisPcPlayFrontEndSampleRsSetVolumeBinding {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*bindCsisPcPlayFrontEndSampleRsSetVolume)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetVolume;
}

namespace CsisPcPlayFrontEndSampleRsSetPitchBinding {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*bindCsisPcPlayFrontEndSampleRsSetPitch)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetPitch;
}

namespace CsisPcPlayFrontEndSampleRsSetAzimuthBinding {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*bindCsisPcPlayFrontEndSampleRsSetAzimuth)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetAzimuth;
}

namespace SndBaseGetOutputPtrBinding {
__declspec(selectany) int* (SndBase::*bindSndBaseGetOutputPtr)(int index)  = &SndBase::GetOutputPtr;
}

namespace CsisPcRegisterSirenBindingsBinding {
using namespace Csis;
__declspec(selectany) Csis::Result (*bindCsisPcRegisterSirenBindings)() = &Csis::PcRegisterSirenBindings;
}

namespace CsisPcRegisterTurboBindingsBinding {
using namespace Csis;
__declspec(selectany) Csis::Result (*bindCsisPcRegisterTurboBindings)() = &Csis::PcRegisterTurboBindings;
}

namespace CsisPcRegisterStitchBindingsBinding {
using namespace Csis;
__declspec(selectany) Csis::Result (*bindCsisPcRegisterStitchBindings)() = &Csis::PcRegisterStitchBindings;
}

namespace CSTATE_BaseGetStaticStateInfoBinding {
__declspec(selectany) CSTATE_Base::StateInfo* (*bindCSTATE_BaseGetStaticStateInfo)() = &CSTATE_Base::GetStaticStateInfo;
}

namespace EAXCarGetStaticStateInfoBinding {
__declspec(selectany) CSTATE_Base::StateInfo* (*bindEAXCarGetStaticStateInfo)() = &EAXCar::GetStaticStateInfo;
}

namespace ScenerySectionHeaderGetSceneryInfoBinding {
__declspec(selectany) SceneryInfo* (ScenerySectionHeader::*bindScenerySectionHeaderGetSceneryInfo)(int index)  = &ScenerySectionHeader::GetSceneryInfo;
}

namespace ScenerySectionHeaderGetSceneryInstanceNumberBinding {
__declspec(selectany) int (ScenerySectionHeader::*bindScenerySectionHeaderGetSceneryInstanceNumber)(SceneryInstance* instance)  = &ScenerySectionHeader::GetSceneryInstanceNumber;
}

namespace tPrecullerInfoIsVisibleBinding {
__declspec(selectany) int (tPrecullerInfo::*bindtPrecullerInfoIsVisible)(int section)  = &tPrecullerInfo::IsVisible;
}

namespace AttribArrayIsReferencesBinding {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Array::*bindAttribArrayIsReferences)() const = &Attrib::Array::IsReferences;
}

namespace AttribArrayGetTypeIndexBinding {
using namespace Attrib;
__declspec(selectany) unsigned short (Attrib::Array::*bindAttribArrayGetTypeIndex)() const = &Attrib::Array::GetTypeIndex;
}

namespace AttribNodeGetFlagBinding {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*bindAttribNodeGetFlag)(unsigned int mask) const = &Attrib::Node::GetFlag;
}

namespace AttribNodeRequiresReleaseBinding {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*bindAttribNodeRequiresRelease)() const = &Attrib::Node::RequiresRelease;
}

namespace AttribNodeIsLocatableBinding {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*bindAttribNodeIsLocatable)() const = &Attrib::Node::IsLocatable;
}

namespace AttribNodeMaxSearchBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Node::*bindAttribNodeMaxSearch)() const = &Attrib::Node::MaxSearch;
}

namespace UMathMultXRotBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathMultXRot)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultXRot;
}

namespace UMathMultYRotBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathMultYRot)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultYRot;
}

namespace UMathMultZRotBinding {
using namespace UMath;
__declspec(selectany) void (*bindUMathMultZRot)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultZRot;
}

namespace SlotPoolHasOverflowedBinding {
__declspec(selectany) int (SlotPool::*bindSlotPoolHasOverflowed)()  = &SlotPool::HasOverflowed;
}
}

#include "../indep/src/ecstasy/EmitterSystem.h"
#include "../indep/src/frontend/Database/FEDatabase.hpp"
#include "../indep/src/EAXSound/EAXCarState.hpp"
#include "../indep/src/EAGL4Anim/DeltaF1.h"
#include "../indep/src/EAGL4Anim/DeltaQ.h"
#include "../indep/src/EAGL4Anim/DeltaQFast.h"
#include "../indep/src/EAGL4Anim/DeltaSingleQ.h"
#include "../indep/tools/attribsys/runtime/attribsys.h"
#include "../indep/tools/attribsys/runtime/common/attribhashmap.h"
#include "../indep/bware/inc/bMemoryAllocator.hpp"
#include "../indep/src/feng/FEScript.h"
#include "../indep/src/feng/ObjectPool.h"
#include "../indep/src/frontend/fenginterfaces/FEngInterfaceFEObjects.hpp"
#include "../indep/libs/support/utility/UCrc.h"
#include "../indep/bware/inc/bMath.hpp"
#include "../indep/libs/support/utility/UGroup.h"
#include "../indep/libs/support/utility/UGroup.hpp"
#include "../indep/src/Sim/SimObject.h"
#include "../indep/libs/support/utility/UListable.h"
#include "../indep/src/Interfaces/Simables/ISimable.h"
#include "../indep/libs/support/utility/UCollections.h"
#include "../indep/src/Input/ActionQueue.h"
#include "../indep/libs/support/utility/UQueue.h"
namespace AdditionalBindings {

namespace EmitterGroupIsLoadedBinding {
__declspec(selectany) bool (EmitterGroup::*bindEmitterGroupIsLoaded)() const = &EmitterGroup::IsLoaded;
}

namespace EmitterGroupIsFlagSetBinding {
__declspec(selectany) bool (EmitterGroup::*bindEmitterGroupIsFlagSet)(unsigned int mask)  = &EmitterGroup::IsFlagSet;
}

namespace CareerSettingsHasBeenAwardedBKRewardBinding {
__declspec(selectany) bool (CareerSettings::*bindCareerSettingsHasBeenAwardedBKReward)()  = &CareerSettings::HasBeenAwardedBKReward;
}

namespace SMSMessageIsReadBinding {
__declspec(selectany) bool (SMSMessage::*bindSMSMessageIsRead)()  = &SMSMessage::IsRead;
}

namespace cFrontendDatabaseIsModeSelectModeBinding {
__declspec(selectany) bool (cFrontendDatabase::*bindcFrontendDatabaseIsModeSelectMode)()  = &cFrontendDatabase::IsModeSelectMode;
}

namespace EAX_CarStateIsAICarBinding {
__declspec(selectany) bool (EAX_CarState::*bindEAX_CarStateIsAICar)()  = &EAX_CarState::IsAICar;
}

namespace EAX_CarStateIsCopCarBinding {
__declspec(selectany) bool (EAX_CarState::*bindEAX_CarStateIsCopCar)()  = &EAX_CarState::IsCopCar;
}

namespace EAGL4AnimDeltaF1UnQuantizeDeltaBinding {
using namespace EAGL4Anim;
__declspec(selectany) float (EAGL4Anim::DeltaF1::*bindEAGL4AnimDeltaF1UnQuantizeDelta)(const DeltaF1MinRange&,unsigned char) const = &EAGL4Anim::DeltaF1::UnQuantizeDelta;
}

namespace EAGL4AnimDeltaF1UnQuantizePhysicalBinding {
using namespace EAGL4Anim;
__declspec(selectany) float (EAGL4Anim::DeltaF1::*bindEAGL4AnimDeltaF1UnQuantizePhysical)(const DeltaF1MinRange&,unsigned short) const = &EAGL4Anim::DeltaF1::UnQuantizePhysical;
}

namespace EAGL4AnimDeltaQGetNumFramesBinding {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaQ::*bindEAGL4AnimDeltaQGetNumFrames)() const = &EAGL4Anim::DeltaQ::GetNumFrames;
}

namespace EAGL4AnimDeltaQFastGetNumFramesBinding {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaQFast::*bindEAGL4AnimDeltaQFastGetNumFrames)() const = &EAGL4Anim::DeltaQFast::GetNumFrames;
}

namespace EAGL4AnimDeltaSingleQGetNumFramesBinding {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaSingleQ::*bindEAGL4AnimDeltaSingleQGetNumFrames)() const = &EAGL4Anim::DeltaSingleQ::GetNumFrames;
}

namespace AttribArrayGetElementSizeBinding {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Array::*bindAttribArrayGetElementSize)() const = &Attrib::Array::GetElementSize;
}

namespace bMemoryAllocatorSetMemoryPoolBinding {
__declspec(selectany) void (bMemoryAllocator::*bindbMemoryAllocatorSetMemoryPool)(int) = &bMemoryAllocator::SetMemoryPool;
}

namespace AttribAttributeGetfloatBinding {
__declspec(selectany) const float& (Attrib::Attribute::*bindAttribAttributeGetfloat)(unsigned int) const = &Attrib::Attribute::Get<float>;
}

namespace EmitterGroupGetEmittersBinding {
__declspec(selectany) bTList<Emitter>& (EmitterGroup::*bindEmitterGroupGetEmitters)() = &EmitterGroup::GetEmitters;
}

namespace EmitterSystemGetTriggersBinding {
__declspec(selectany) bTList<WorldFXTrigger>* (EmitterSystem::*bindEmitterSystemGetTriggers)() = &EmitterSystem::GetTriggers;
}

namespace FEPoolNodeFEScript32GetNextBinding {
__declspec(selectany) FEPoolNode<FEScript,32>* (FEPoolNode<FEScript,32>::*bindFEPoolNodeFEScript32GetNext)() = &FEPoolNode<FEScript,32>::GetNext;
}

namespace FEngSetColorBinding {
__declspec(selectany) void (*bindFEngSetColor)(const char*,unsigned int,unsigned int) = &FEngSetColor;
}

namespace NotEqualBinding {
__declspec(selectany) bool (*bindNotEqual)(const UCrc32&,const char*) = &operator!=;
}

namespace EqualBinding {
__declspec(selectany) bool (*bindEqual)(const char*,const UCrc32&) = &operator==;
}

namespace bQuaternionToMatrixBinding {
__declspec(selectany) void (*bindbQuaternionToMatrix)(bMatrix4*,const bQuaternion*) = &bQuaternionToMatrix;
}

namespace ComposeDataGroupTagBinding {
__declspec(selectany) unsigned int (*bindComposeDataGroupTag)(unsigned int,unsigned int) = &ComposeDataGroupTag;
}

namespace ExtractDataGroupIndexBinding {
__declspec(selectany) unsigned int (*bindExtractDataGroupIndex)(unsigned int) = &ExtractDataGroupIndex;
}

namespace ExtractDataGroupTypeBinding {
__declspec(selectany) unsigned int (*bindExtractDataGroupType)(unsigned int) = &ExtractDataGroupType;
}

namespace UTLCollectionsCountableSimObjectCountBinding {
__declspec(selectany) int (*bindUTLCollectionsCountableSimObjectCount)() = &UTL::Collections::Countable<Sim::Object>::Count;
}

namespace UTLCollectionsInstanceableHSIMABLEISimable160InstanceCountBinding {
__declspec(selectany) unsigned int (*bindUTLCollectionsInstanceableHSIMABLEISimable160InstanceCount)() = &UTL::Collections::Instanceable<HSIMABLE,ISimable,160>::InstanceCount;
}

namespace UCircularQueueActionData50AtBinding {
__declspec(selectany) ActionData& (UCircularQueue<ActionData,50>::*bindUCircularQueueActionData50At)(int) = &UCircularQueue<ActionData,50>::operator[];
}
}

#include "../indep/src/Gameplay/GInfractionManager.h"
#include "../indep/src/Misc/Table.hpp"
#include "../indep/src/feng/FEListBox.h"
#include "../indep/src/feng/FEMsgTargetList.h"
#include "../indep/src/feng/FETypeNode.h"
#include "../indep/src/Generated/AttribSys/classes/ecar.h"
#include "../indep/src/frontend/MemoryCard/MemoryCardHelper.hpp"
#include "../indep/src/frontend/MemoryCard/MemoryCardImp.hpp"
#include "../indep/src/frontend/MenuScreens/safehouse/Customize/CustomizeManager.hpp"
#include "../indep/src/frontend/FEManager.hpp"
#include "../indep/src/Camera/CameraMover.hpp"
#include "../indep/libs/support/miscellaneous/CARP.h"
#include "../indep/libs/support/miscellaneous/StringRegistry.h"
namespace SharedBindings {

namespace GInfractionManagerGetRacingSpeedLimitBinding {
__declspec(selectany) float (GInfractionManager::*bindGInfractionManagerGetRacingSpeedLimit)()  = &GInfractionManager::GetRacingSpeedLimit;
}

namespace GInfractionManagerGetRecklessSpeedThresholdBinding {
__declspec(selectany) float (GInfractionManager::*bindGInfractionManagerGetRecklessSpeedThreshold)()  = &GInfractionManager::GetRecklessSpeedThreshold;
}

namespace GInfractionManagerGetSpeedLimitBinding {
__declspec(selectany) float (GInfractionManager::*bindGInfractionManagerGetSpeedLimit)()  = &GInfractionManager::GetSpeedLimit;
}

namespace GInfractionManagerGetInfractionsBinding {
__declspec(selectany) unsigned int (GInfractionManager::*bindGInfractionManagerGetInfractions)()  = &GInfractionManager::GetInfractions;
}

namespace PidErrorGetErrorDerivativeBinding {
__declspec(selectany) float (PidError::*bindPidErrorGetErrorDerivative)()  = &PidError::GetErrorDerivative;
}

namespace FEListBoxCellSetUVBinding {
__declspec(selectany) FERect& (FEListBoxCell::*bindFEListBoxCellSetUV)()  = &FEListBoxCell::SetUV;
}

namespace FEListBoxCellGetUVBinding {
__declspec(selectany) const FERect& (FEListBoxCell::*bindFEListBoxCellGetUV)() const = &FEListBoxCell::GetUV;
}

namespace FEMsgTargetListGetTargetBinding {
__declspec(selectany) FEObject* (FEMsgTargetList::*bindFEMsgTargetListGetTarget)(unsigned int)  = &FEMsgTargetList::GetTarget;
}

namespace FEMsgTargetListGetCountBinding {
__declspec(selectany) unsigned int (FEMsgTargetList::*bindFEMsgTargetListGetCount)() const = &FEMsgTargetList::GetCount;
}

namespace FEMsgTargetListGetMsgIDBinding {
__declspec(selectany) unsigned int (FEMsgTargetList::*bindFEMsgTargetListGetMsgID)() const = &FEMsgTargetList::GetMsgID;
}

namespace FEMsgTargetListSetMsgIDBinding {
__declspec(selectany) void (FEMsgTargetList::*bindFEMsgTargetListSetMsgID)(unsigned int)  = &FEMsgTargetList::SetMsgID;
}

namespace FETypeNodeGetNextBinding {
__declspec(selectany) FETypeNode* (FETypeNode::*bindFETypeNodeGetNext)()  = &FETypeNode::GetNext;
}

namespace FEFieldNodeGetTypeBinding {
__declspec(selectany) int (FEFieldNode::*bindFEFieldNodeGetType)() const = &FEFieldNode::GetType;
}

namespace FEFieldNodeGetOffsetBinding {
__declspec(selectany) unsigned int (FEFieldNode::*bindFEFieldNodeGetOffset)() const = &FEFieldNode::GetOffset;
}

namespace FETypeNodeSetIDBinding {
__declspec(selectany) void (FETypeNode::*bindFETypeNodeSetID)(unsigned int)  = &FETypeNode::SetID;
}

namespace ecarBodyDiveBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*bindecarBodyDive)() const = &Attrib::Gen::ecar::BodyDive;
}

namespace ecarBodyRollBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*bindecarBodyRoll)() const = &Attrib::Gen::ecar::BodyRoll;
}

namespace ecarBodySquatBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*bindecarBodySquat)() const = &Attrib::Gen::ecar::BodySquat;
}

namespace ecarCamberFrontBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const float& (Attrib::Gen::ecar::*bindecarCamberFront)() const = &Attrib::Gen::ecar::CamberFront;
}

namespace IJoyHelperJLogCardIdBinding {
__declspec(selectany) void (IJoyHelper::*bindIJoyHelperJLogCardId)(RealmcIface::CardId& value)  = &IJoyHelper::JLog;
}

namespace IJoyHelperJLogCardStatusBinding {
__declspec(selectany) void (IJoyHelper::*bindIJoyHelperJLogCardStatus)(RealmcIface::CardStatus& value)  = &IJoyHelper::JLog;
}

namespace MemoryCardImpGetSaveInfoBinding {
__declspec(selectany) RealmcIface::SaveInfo* (MemoryCardImp::*bindMemoryCardImpGetSaveInfo)()  = &MemoryCardImp::GetSaveInfo;
}

namespace MemoryCardImpGetSaveReqArrayBinding {
__declspec(selectany) RealmcIface::SaveReq** (MemoryCardImp::*bindMemoryCardImpGetSaveReqArray)()  = &MemoryCardImp::GetSaveReqArray;
}

namespace CarCustomizeManagerIsInPartsBinding {
__declspec(selectany) bool (CarCustomizeManager::*bindCarCustomizeManagerIsInParts)()  = &CarCustomizeManager::IsInParts;
}

namespace CarCustomizeManagerIsInPerformanceBinding {
__declspec(selectany) bool (CarCustomizeManager::*bindCarCustomizeManagerIsInPerformance)()  = &CarCustomizeManager::IsInPerformance;
}

namespace CarCustomizeManagerGetTuningCarBinding {
__declspec(selectany) const FECarRecord* (CarCustomizeManager::*bindCarCustomizeManagerGetTuningCar)()  = &CarCustomizeManager::GetTuningCar;
}

namespace CarCustomizeManagerGetPreviewRecordBinding {
__declspec(selectany) const FECustomizationRecord* (CarCustomizeManager::*bindCarCustomizeManagerGetPreviewRecord)()  = &CarCustomizeManager::GetPreviewRecord;
}

namespace FEManagerIsAllowingControllerErrorBinding {
__declspec(selectany) bool (FEManager::*bindFEManagerIsAllowingControllerError)()  = &FEManager::IsAllowingControllerError;
}

namespace FEManagerAllowControllerErrorBinding {
__declspec(selectany) void (FEManager::*bindFEManagerAllowControllerError)(bool b)  = &FEManager::AllowControllerError;
}

namespace FEManagerSetEATraxFirstButtonBinding {
__declspec(selectany) void (FEManager::*bindFEManagerSetEATraxFirstButton)(bool onOff)  = &FEManager::SetEATraxFirstButton;
}

namespace FEManagerSuppressControllerErrorBinding {
__declspec(selectany) void (FEManager::*bindFEManagerSuppressControllerError)(bool b)  = &FEManager::SuppressControllerError;
}

namespace CameraAnchorGetGeometryOrientationBinding {
__declspec(selectany) bMatrix4* (CameraAnchor::*bindCameraAnchorGetGeometryOrientation)()  = &CameraAnchor::GetGeometryOrientation;
}

namespace CameraAnchorGetForwardVectorBinding {
__declspec(selectany) bVector3* (CameraAnchor::*bindCameraAnchorGetForwardVector)()  = &CameraAnchor::GetForwardVector;
}

namespace CameraAnchorGetLeftVectorBinding {
__declspec(selectany) bVector3* (CameraAnchor::*bindCameraAnchorGetLeftVector)()  = &CameraAnchor::GetLeftVector;
}

namespace CameraAnchorGetVelocityBinding {
__declspec(selectany) bVector3* (CameraAnchor::*bindCameraAnchorGetVelocity)()  = &CameraAnchor::GetVelocity;
}

namespace CameraAnchorIsUpsideDownBinding {
__declspec(selectany) bool (CameraAnchor::*bindCameraAnchorIsUpsideDown)()  = &CameraAnchor::IsUpsideDown;
}

namespace CameraAnchorGetTopSpeedBinding {
__declspec(selectany) float (CameraAnchor::*bindCameraAnchorGetTopSpeed)() const = &CameraAnchor::GetTopSpeed;
}

namespace CARPEventListEventBinding {
using namespace CARP;
__declspec(selectany) CARP::EventStaticData* (CARP::EventList::*bindCARPEventListEvent)()  = &CARP::EventList::Event;
}

namespace StringPoolGetStringKeyBinding {
__declspec(selectany) const Attrib::StringKey& (StringPool::*bindStringPoolGetStringKey)(const char* str)  = &StringPool::GetStringKey;
}
}

#include "../indep/src/Generated/AttribSys/classes/gameplay.h"
#include "../indep/src/Camera/Camera.hpp"
#include "../indep/src/EAGL4Anim/DeltaF3.h"
namespace ObjectBindings {

namespace gameplaybytecodeBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) bool (Attrib::Gen::gameplay::*bindgameplaybytecode)(Attrib::Blob&) const = &Attrib::Gen::gameplay::bytecode;
}

namespace CameraSetNoiseAmplitude2Binding {
__declspec(selectany) void (Camera::*bindCameraSetNoiseAmplitude2)(bVector4* value)  = &Camera::SetNoiseAmplitude2;
}

namespace CameraSetNoiseFrequency2Binding {
__declspec(selectany) void (Camera::*bindCameraSetNoiseFrequency2)(bVector4* value)  = &Camera::SetNoiseFrequency2;
}

namespace EAGL4AnimDeltaF3UnQuantizePhysicalBinding {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::DeltaF3::*bindEAGL4AnimDeltaF3UnQuantizePhysical)(const DeltaF3MinRange&,const unsigned short*,UMath::Vector3&) const = &EAGL4Anim::DeltaF3::UnQuantizePhysical;
}

namespace gameplayFilterBlocksBinding {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) bool (Attrib::Gen::gameplay::*bindgameplayFilterBlocks)(Attrib::Blob& nativeOutput, unsigned int nativeIndex) const = &Attrib::Gen::gameplay::FilterBlocks;
}
}
