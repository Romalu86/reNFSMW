// Compile-time definition emission. All anchors are unreferenced COMDAT data.
// The production link retains only proven native functions through /INCLUDE.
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
namespace VC71OriginalDefinitions {
// F00007 0x00451190..0x00451195; original standalone C++ definition.
namespace F00007 {
using namespace Attrib;
__declspec(selectany) void * (*F00007_typed)(size_t, void *placement) = &Attrib::Array::operator new;
}
// F00494 0x00467D50..0x00467D55; original standalone C++ definition.
namespace F00494 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::ecar::*F00494_typed)(const Collection *collection)  = &Attrib::Gen::ecar::Change;
}
// F00500 0x00470860..0x00470881; original standalone C++ definition.
namespace F00500 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::camerainfo::*F00500_typed)(unsigned int key)  = &Attrib::Gen::camerainfo::Change;
}
// F00504 0x004AB3F0..0x004AB3F5; original standalone C++ definition.
namespace F00504 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::engineaudio::*F00504_typed)(const Collection *collection)  = &Attrib::Gen::engineaudio::Change;
}
// F00511 0x004D5870..0x004D5875; original standalone C++ definition.
namespace F00511 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::turbosfx::*F00511_typed)(const Collection *collection)  = &Attrib::Gen::turbosfx::Change;
}
// F01118 0x00669BE0..0x00669BE5; original standalone C++ definition.
namespace F01118 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::rigidbodyspecs::*F01118_typed)(const Collection *collection)  = &Attrib::Gen::rigidbodyspecs::Change;
}
// F01122 0x0068AC40..0x0068AC45; original standalone C++ definition.
namespace F01122 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::chopperspecs::*F01122_typed)(const Collection *collection)  = &Attrib::Gen::chopperspecs::Change;
}
// F01124 0x0068ACC0..0x0068ACC5; original standalone C++ definition.
namespace F01124 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::damagespecs::*F01124_typed)(const Collection *collection)  = &Attrib::Gen::damagespecs::Change;
}
// F01126 0x0068ADE0..0x0068ADE5; original standalone C++ definition.
namespace F01126 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::tires::*F01126_typed)(const Collection *collection)  = &Attrib::Gen::tires::Change;
}
// F01128 0x0068AE80..0x0068AE85; original standalone C++ definition.
namespace F01128 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::chassis::*F01128_typed)(const Collection *collection)  = &Attrib::Gen::chassis::Change;
}
// F01130 0x0068AFB0..0x0068AFB5; original standalone C++ definition.
namespace F01130 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::brakes::*F01130_typed)(const Collection *collection)  = &Attrib::Gen::brakes::Change;
}
// F01132 0x0068B000..0x0068B005; original standalone C++ definition.
namespace F01132 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::engine::*F01132_typed)(const Collection *collection)  = &Attrib::Gen::engine::Change;
}
// F01134 0x0068B060..0x0068B065; original standalone C++ definition.
namespace F01134 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::transmission::*F01134_typed)(const Collection *collection)  = &Attrib::Gen::transmission::Change;
}
// F01136 0x0068B160..0x0068B165; original standalone C++ definition.
namespace F01136 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::induction::*F01136_typed)(const Collection *collection)  = &Attrib::Gen::induction::Change;
}
// F01138 0x0068B1A0..0x0068B1A5; original standalone C++ definition.
namespace F01138 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::nos::*F01138_typed)(const Collection *collection)  = &Attrib::Gen::nos::Change;
}
// F01169 0x006FE700..0x006FE705; original standalone C++ definition.
namespace F01169 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::speechtune::*F01169_typed)(const Collection *collection)  = &Attrib::Gen::speechtune::Change;
}
// F01171 0x00703FD0..0x00703FF1; original standalone C++ definition.
namespace F01171 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) void (Attrib::Gen::pvehicle::*F01171_typed)(unsigned int key)  = &Attrib::Gen::pvehicle::ChangeWithDefault;
}
// F01293 0x005C7790..0x005C7797; original standalone C++ definition.
namespace F01293 {
__declspec(selectany) unsigned int (UGroup::*F01293_typed)() const = &UGroup::GroupCount;
}
// F01294 0x005C77A0..0x005C77A4; original standalone C++ definition.
namespace F01294 {
__declspec(selectany) unsigned int (UGroup::*F01294_typed)() const = &UGroup::DataCount;
}
// F02308 0x00401C50..0x00401C55; original standalone C++ definition.
namespace F02308 {
using namespace UMath;
__declspec(selectany) void (*F02308_typed)(Matrix4& m, float angle) = &UMath::SetYRot;
}
// F02338 0x004868C0..0x004868DD; original standalone C++ definition.
namespace F02338 {
using namespace UMath;
__declspec(selectany) void (*F02338_typed)(const Vector3& v, const Vector4& q, const Vector4& translation, Vector3& result) = &UMath::RotateTranslate;
}
// F02339 0x004868E0..0x004868F8; original standalone C++ definition.
namespace F02339 {
using namespace UMath;
__declspec(selectany) void (*F02339_typed)(const Vector3& v, const Vector4& q, Vector3& result) = &UMath::Rotate;
}
// F02449 0x005D3C20..0x005D3C3D; original standalone C++ definition.
namespace F02449 {
using namespace UMath;
__declspec(selectany) void (*F02449_typed)(const Quaternion& a, const Quaternion& b, float t, Quaternion& result) = &UMath::Slerp;
}
// F02624 0x0068A130..0x0068A135; original standalone C++ definition.
namespace F02624 {
using namespace UMath;
__declspec(selectany) void (*F02624_typed)(const Quaternion& q, Vector3& result) = &UMath::ExtractXAxis;
}
// F02625 0x0068A140..0x0068A145; original standalone C++ definition.
namespace F02625 {
using namespace UMath;
__declspec(selectany) void (*F02625_typed)(const Quaternion& q, Vector3& result) = &UMath::ExtractZAxis;
}
// F02626 0x006E7A70..0x006E7A75; original standalone C++ definition.
namespace F02626 {
using namespace UMath;
__declspec(selectany) void (*F02626_typed)(Matrix4& m, float angle) = &UMath::SetZRot;
}
// F03288 0x00722D40..0x00722D4C; original standalone C++ definition.
namespace F03288 {
__declspec(selectany) int (SceneryGroup::*F03288_typed)()  = &SceneryGroup::GetMemoryImageSize;
}
// F03289 0x00722D50..0x00722D55; original standalone C++ definition.
namespace F03289 {
__declspec(selectany) int (SceneryGroup::*F03289_typed)()  = &SceneryGroup::GetNumObjects;
}
// F03347 0x004FB5E0..0x004FB5EB; original standalone C++ definition.
namespace F03347 {
__declspec(selectany) void (DefragFixer::*F03347_typed)()  = &DefragFixer::Init;
}
// F03379 0x004FDC00..0x004FDC07; original standalone C++ definition.
namespace F03379 {
__declspec(selectany) bool (Emitter::*F03379_typed)() const = &Emitter::IsOneShot;
}
// F03387 0x004FDCB0..0x004FDCB4; original standalone C++ definition.
namespace F03387 {
__declspec(selectany) EmitterDataAttribWrapper* (Emitter::*F03387_typed)()  = &Emitter::GetEmitterData;
}
// F03396 0x004FDDC0..0x004FDDC4; original standalone C++ definition.
namespace F03396 {
__declspec(selectany) float (EmitterGroup::*F03396_typed)() const = &EmitterGroup::GetFarClip;
}
// F03400 0x004FDE10..0x004FDE15; original standalone C++ definition.
namespace F03400 {
__declspec(selectany) void (EmitterGroup::*F03400_typed)()  = &EmitterGroup::ClearLoadedFlag;
}
// F03401 0x004FDE20..0x004FDE25; original standalone C++ definition.
namespace F03401 {
__declspec(selectany) void (EmitterGroup::*F03401_typed)()  = &EmitterGroup::SetLoadedFlag;
}
// F03410 0x004FDED0..0x004FDED3; original standalone C++ definition.
namespace F03410 {
__declspec(selectany) int (EmitterSystem::*F03410_typed)()  = &EmitterSystem::GetNumParticles;
}
// F03412 0x004FDF00..0x004FDF07; original standalone C++ definition.
namespace F03412 {
__declspec(selectany) int (EmitterSystem::*F03412_typed)()  = &EmitterSystem::GetNumEmitters;
}
// F03413 0x004FDF10..0x004FDF17; original standalone C++ definition.
namespace F03413 {
__declspec(selectany) int (EmitterSystem::*F03413_typed)()  = &EmitterSystem::GetNumEmitterGroups;
}
// F03489 0x005AD3E0..0x005AD3E4; original standalone C++ definition.
namespace F03489 {
__declspec(selectany) const char* (FEHashNode::*F03489_typed)() const = &FEHashNode::GetName;
}
// F03936 0x005AD000..0x005AD023; original standalone C++ definition.
namespace F03936 {
__declspec(selectany) FEVector3 (FEVector3::*F03936_typed)(const FEVector3&) const = &FEVector3::operator+;
}
// F03940 0x005AD090..0x005AD0B1; original standalone C++ definition.
namespace F03940 {
__declspec(selectany) FEVector3& (FEVector3::*F03940_typed)(float)  = &FEVector3::operator*=;
}
// F03967 0x005AD690..0x005AD6B9; original standalone C++ definition.
namespace F03967 {
__declspec(selectany) bool (*F03967_typed)(unsigned int) = &FEResponse::SpawnsPackage;
}
// F03969 0x005AD6E0..0x005AD707; original standalone C++ definition.
namespace F03969 {
__declspec(selectany) bool (FEResponse::*F03969_typed)() const = &FEResponse::SpawnsPackage;
}
// F04324 0x00732F90..0x00732FC6; original standalone C++ definition.
namespace F04324 {
__declspec(selectany) void (SmartBitStream::*F04324_typed)(int& value,IntQuantizer& quantizer)  = &SmartBitStream::GetQuantizedInt;
}
// F04327 0x00733010..0x00733037; original standalone C++ definition.
namespace F04327 {
__declspec(selectany) void (SmartBitStream::*F04327_typed)(bool& value)  = &SmartBitStream::GetBool;
}
// F04330 0x00733080..0x007330A2; original standalone C++ definition.
namespace F04330 {
__declspec(selectany) void (SmartBitStream::*F04330_typed)(unsigned char& value)  = &SmartBitStream::GetByte;
}
// F04617 0x005ADBD0..0x005ADBE0; original standalone C++ definition.
namespace F04617 {
__declspec(selectany) const FEListEntryData* (FEListBox::*F04617_typed)() const = &FEListBox::GetCurrentColumnData;
}
// F04618 0x005ADBE0..0x005ADBF0; original standalone C++ definition.
namespace F04618 {
__declspec(selectany) const FEListEntryData* (FEListBox::*F04618_typed)() const = &FEListBox::GetCurrentRowData;
}
// F04931 0x00725250..0x00725269; original standalone C++ definition.
namespace F04931 {
__declspec(selectany) void (ScreenEffectDB::*F04931_typed)(ScreenEffectType,float,int)  = &ScreenEffectDB::SetDATA;
}
// F04980 0x007369A0..0x007369B5; original standalone C++ definition.
namespace F04980 {
__declspec(selectany) void (*F04980_typed)(void*) = &SpaceNode::operator delete;
}
// F05160 0x0046A1D0..0x0046A1D3; original standalone C++ definition.
namespace F05160 {
using namespace ICE;
__declspec(selectany) float (ICE::Cubic1D::*F05160_typed)() const = &ICE::Cubic1D::GetVal;
}
// F05161 0x0046A1E0..0x0046A1E4; original standalone C++ definition.
namespace F05161 {
using namespace ICE;
__declspec(selectany) float (ICE::Cubic1D::*F05161_typed)() const = &ICE::Cubic1D::GetdVal;
}
// F05537 0x00721EC0..0x00721EDD; original standalone C++ definition.
namespace F05537 {
__declspec(selectany) void (Clan::*F05537_typed)(bVector3*,bVector3*)  = &Clan::ExpandBoundingBox;
}
// F05674 0x0046E120..0x0046E146; original standalone C++ definition.
namespace F05674 {
__declspec(selectany) void (*F05674_typed)(ICETrack* track) = &ICEReplay::AddRecentlyUsed;
}
// F06734 0x00669AB0..0x00669AB7; original standalone C++ definition.
namespace F06734 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char*& (Attrib::Gen::smackable::*F06734_typed)() const = &Attrib::Gen::smackable::CollectionName;
}
// F07450 0x0050E430..0x0050E43B; original standalone C++ definition.
namespace F07450 {
__declspec(selectany) UserProfile* (cFrontendDatabase::*F07450_typed)(int player)  = &cFrontendDatabase::GetMultiplayerProfile;
}
// F07463 0x0050E2E0..0x0050E2EB; original standalone C++ definition.
namespace F07463 {
__declspec(selectany) bool (SMSMessage::*F07463_typed)()  = &SMSMessage::IsValid;
}
// F07464 0x0050E580..0x0050E587; original standalone C++ definition.
namespace F07464 {
__declspec(selectany) bool (cFrontendDatabase::*F07464_typed)()  = &cFrontendDatabase::IsAutoSave;
}
// F07484 0x00566070..0x00566078; original standalone C++ definition.
namespace F07484 {
__declspec(selectany) void (CareerSettings::*F07484_typed)()  = &CareerSettings::SetAwardedBKReward;
}
// F08053 0x006FED90..0x006FEDA0; original standalone C++ definition.
namespace F08053 {
using namespace Speech;
__declspec(selectany) int (*F08053_typed)(SpeechModuleIndex idx) = &Speech::Manager::GetChannel;
}
// F08055 0x006FED80..0x006FED8A; original standalone C++ definition.
namespace F08055 {
using namespace Speech;
__declspec(selectany) void (*F08055_typed)(SPEECH_MODE mode) = &Speech::Manager::SetSpeechMode;
}
// F08342 0x00764CA0..0x00764CA7; original standalone C++ definition.
namespace F08342 {
__declspec(selectany) AIVehicle* (WRoadNav::*F08342_typed)()  = &WRoadNav::GetVehicle;
}
// F08376 0x00764C80..0x00764C93; original standalone C++ definition.
namespace F08376 {
__declspec(selectany) float (NavCookie::*F08376_typed)() const = &NavCookie::GetSegmentParameter;
}
// F08384 0x00764D00..0x00764D16; original standalone C++ definition.
namespace F08384 {
__declspec(selectany) short (WRoadNav::*F08384_typed)() const = &WRoadNav::GetRoadInd;
}
// F08386 0x004044A0..0x004044B5; original standalone C++ definition.
namespace F08386 {
__declspec(selectany) short (WRoadNetwork::*F08386_typed)(int)  = &WRoadNetwork::GetSegRoadInd;
}
// F08392 0x00404790..0x00404798; original standalone C++ definition.
namespace F08392 {
__declspec(selectany) void (WRoadNav::*F08392_typed)()  = &WRoadNav::DetermineDragLane;
}
// F08402 0x00773AC0..0x00773AE7; original standalone C++ definition.
namespace F08402 {
__declspec(selectany) void (WRoadNav::*F08402_typed)(const WRoadSegment&,float)  = &WRoadNav::SetStartEndPos;
}
// F08414 0x00486A80..0x00486A9B; original standalone C++ definition.
namespace F08414 {
__declspec(selectany) float (UVector3::*F08414_typed)(const UMath::Vector3&) const = &UVector3::Dot;
}
// F08418 0x00486B00..0x00486B1F; original standalone C++ definition.
namespace F08418 {
__declspec(selectany) void (UVector3::*F08418_typed)(float)  = &UVector3::operator*=;
}
// F08419 0x00486B20..0x00486B3F; original standalone C++ definition.
namespace F08419 {
__declspec(selectany) void (UVector3::*F08419_typed)(const UMath::Vector3&)  = &UVector3::operator-=;
}
// F08687 0x007629A0..0x007629A9; original standalone C++ definition.
namespace F08687 {
__declspec(selectany) bool (WCollisionInstance::*F08687_typed)() const = &WCollisionInstance::IsYVecNotUp;
}
// F08690 0x00762740..0x00762744; original standalone C++ definition.
namespace F08690 {
__declspec(selectany) const WCollisionBarrier* (WCollisionBarrier::*F08690_typed)() const = &WCollisionBarrier::Next;
}
// F08694 0x00762950..0x00762966; original standalone C++ definition.
namespace F08694 {
__declspec(selectany) float (WCollisionBarrier::*F08694_typed)() const = &WCollisionBarrier::GetHeight;
}
// F08696 0x00762920..0x00762944; original standalone C++ definition.
namespace F08696 {
__declspec(selectany) float (WCollisionBarrier::*F08696_typed)() const = &WCollisionBarrier::GetWidth;
}
// F08700 0x00762710..0x00762718; original standalone C++ definition.
namespace F08700 {
__declspec(selectany) unsigned int (WCollisionStrip::*F08700_typed)() const = &WCollisionStrip::NumTris;
}
// F08703 0x007628E0..0x00762912; original standalone C++ definition.
namespace F08703 {
__declspec(selectany) void (WCollisionBarrier::*F08703_typed)(UMath::Vector4&) const = &WCollisionBarrier::GetCenter;
}
// F08712 0x007624E0..0x007624F0; original standalone C++ definition.
namespace F08712 {
__declspec(selectany) bool (WSurface::*F08712_typed)(unsigned char) const = &WSurface::HasFlag;
}
// F08967 0x00594A60..0x00594A68; original standalone C++ definition.
namespace F08967 {
__declspec(selectany) void (ArrayScroller::*F08967_typed)()  = &ArrayScroller::ScrollLeft;
}
// F08968 0x00594A70..0x00594A78; original standalone C++ definition.
namespace F08968 {
__declspec(selectany) void (ArrayScroller::*F08968_typed)()  = &ArrayScroller::ScrollRight;
}
// F09086 0x005A34C0..0x005A34C8; original standalone C++ definition.
namespace F09086 {
__declspec(selectany) void (Scrollerina::*F09086_typed)()  = &Scrollerina::ScrollViewNext;
}
// F09087 0x005A34D0..0x005A34D8; original standalone C++ definition.
namespace F09087 {
__declspec(selectany) void (Scrollerina::*F09087_typed)()  = &Scrollerina::ScrollViewPrev;
}
// F09498 0x00762AE0..0x00762AF2; original standalone C++ definition.
namespace F09498 {
__declspec(selectany) bool (WCollisionMgr::*F09498_typed)(const WCollisionInstance&) const = &WCollisionMgr::InstancePassesExclusion;
}
// F09499 0x00762AC0..0x00762AD2; original standalone C++ definition.
namespace F09499 {
__declspec(selectany) bool (WCollisionMgr::*F09499_typed)(const WCollisionStrip&) const = &WCollisionMgr::StripPassesExclusion;
}
// F11003 0x004461C0..0x004461CB; original standalone C++ definition.
namespace F11003 {
__declspec(selectany) AnimSceneLoadInfo* (AnimDirectory::*F11003_typed)(int)  = &AnimDirectory::GetSceneLoadInfo;
}
// F11349 0x004ABA30..0x004ABA3F; original standalone C++ definition.
namespace F11349 {
__declspec(selectany) bool (EAX_CarState::*F11349_typed)()  = &EAX_CarState::IsEngineBlown;
}
// F11369 0x004D25F0..0x004D25F7; original standalone C++ definition.
namespace F11369 {
__declspec(selectany) float (EAX_CarState::*F11369_typed)()  = &EAX_CarState::GetMaxTurboTorque;
}
// F11370 0x004D2680..0x004D2687; original standalone C++ definition.
namespace F11370 {
__declspec(selectany) float (EAX_CarState::*F11370_typed)()  = &EAX_CarState::GetNosPercentageLeft;
}
// F11372 0x004AB770..0x004AB779; original standalone C++ definition.
namespace F11372 {
__declspec(selectany) float (EAX_CarState::*F11372_typed)(Gear gear)  = &EAX_CarState::GetShiftDownRPM;
}
// F11373 0x004AB760..0x004AB767; original standalone C++ definition.
namespace F11373 {
__declspec(selectany) float (EAX_CarState::*F11373_typed)()  = &EAX_CarState::GetTheoreticalTopSpeed;
}
// F11380 0x004D26B0..0x004D26B7; original standalone C++ definition.
namespace F11380 {
__declspec(selectany) float (EAX_CarState::*F11380_typed)()  = &EAX_CarState::GetYaw;
}
// F11381 0x004AB750..0x004AB757; original standalone C++ definition.
namespace F11381 {
__declspec(selectany) float (EAX_CarState::*F11381_typed)()  = &EAX_CarState::GetZero60Time;
}
// F11626 0x00517C00..0x00517C04; original standalone C++ definition.
namespace F11626 {
__declspec(selectany) bool (UIMemcardBase::*F11626_typed)()  = &UIMemcardBase::IsExpectingInput;
}
// F12283 0x00500970..0x00500981; original standalone C++ definition.
namespace F12283 {
__declspec(selectany) int (LoadedTable::*F12283_typed)(unsigned int)  = &LoadedTable::IsLoaded;
}
// F12284 0x004FA6A0..0x004FA6B0; original standalone C++ definition.
namespace F12284 {
__declspec(selectany) unsigned char* (LoadedTable::*F12284_typed)(unsigned int)  = &LoadedTable::GetPtr;
}
// F12285 0x00500990..0x005009A4; original standalone C++ definition.
namespace F12285 {
__declspec(selectany) void (LoadedTable::*F12285_typed)(unsigned int)  = &LoadedTable::SetLoaded;
}
// F12286 0x005009B0..0x005009C4; original standalone C++ definition.
namespace F12286 {
__declspec(selectany) void (LoadedTable::*F12286_typed)(unsigned int)  = &LoadedTable::SetUnloaded;
}
// F12287 0x004FAAF0..0x004FAAF4; original standalone C++ definition.
namespace F12287 {
__declspec(selectany) TexturePackHeader* (TexturePack::*F12287_typed)()  = &TexturePack::GetTexturePackHeader;
}
// F12290 0x004FAAC0..0x004FAAC4; original standalone C++ definition.
namespace F12290 {
__declspec(selectany) int (TexturePack::*F12290_typed)()  = &TexturePack::GetNumTextures;
}
// F12291 0x004FAAE0..0x004FAAE4; original standalone C++ definition.
namespace F12291 {
__declspec(selectany) int (TexturePack::*F12291_typed)()  = &TexturePack::GetTextureDataSize;
}
// F12297 0x004FAAD0..0x004FAADA; original standalone C++ definition.
namespace F12297 {
__declspec(selectany) void (TexturePack::*F12297_typed)(int)  = &TexturePack::SetTextureDataSize;
}
// F12299 0x004FABF0..0x004FABFE; original standalone C++ definition.
namespace F12299 {
__declspec(selectany) void* (*F12299_typed)(unsigned int) = &TextureAnimPack::operator new;
}
// F12300 0x004FAA80..0x004FAA8E; original standalone C++ definition.
namespace F12300 {
__declspec(selectany) void* (*F12300_typed)(unsigned int) = &TexturePack::operator new;
}
// F12302 0x004FA870..0x004FA874; original standalone C++ definition.
namespace F12302 {
__declspec(selectany) bVector3* (eLight::*F12302_typed)()  = &eLight::GetDirection;
}
// F12303 0x004FA860..0x004FA864; original standalone C++ definition.
namespace F12303 {
__declspec(selectany) bVector3* (eLight::*F12303_typed)()  = &eLight::GetPosition;
}
// F12304 0x004FA910..0x004FA914; original standalone C++ definition.
namespace F12304 {
__declspec(selectany) bVector3* (eLightFlare::*F12304_typed)()  = &eLightFlare::GetDirection;
}
// F12306 0x004FA820..0x004FA824; original standalone C++ definition.
namespace F12306 {
__declspec(selectany) char* (eLight::*F12306_typed)()  = &eLight::GetName;
}
// F12308 0x004FA8B0..0x004FA8B4; original standalone C++ definition.
namespace F12308 {
__declspec(selectany) float (eLight::*F12308_typed)()  = &eLight::GetFarStart;
}
// F12309 0x004FA8A0..0x004FA8A4; original standalone C++ definition.
namespace F12309 {
__declspec(selectany) float (eLight::*F12309_typed)()  = &eLight::GetIntensity;
}
// F12310 0x004FA890..0x004FA894; original standalone C++ definition.
namespace F12310 {
__declspec(selectany) float (eLight::*F12310_typed)()  = &eLight::GetSize;
}
// F12311 0x004FA840..0x004FA845; original standalone C++ definition.
namespace F12311 {
__declspec(selectany) int (eLight::*F12311_typed)()  = &eLight::GetAttenuationType;
}
// F12312 0x004FA850..0x004FA855; original standalone C++ definition.
namespace F12312 {
__declspec(selectany) int (eLight::*F12312_typed)()  = &eLight::GetState;
}
// F12313 0x004FA830..0x004FA835; original standalone C++ definition.
namespace F12313 {
__declspec(selectany) int (eLight::*F12313_typed)()  = &eLight::GetType;
}
// F12314 0x004FA880..0x004FA884; original standalone C++ definition.
namespace F12314 {
__declspec(selectany) unsigned int (eLight::*F12314_typed)()  = &eLight::GetColour;
}
// F12316 0x004FA930..0x004FA93C; original standalone C++ definition.
namespace F12316 {
__declspec(selectany) void (eLightFlarePackHeader::*F12316_typed)()  = &eLightFlarePackHeader::EndianSwap;
}
// F12317 0x004FA8D0..0x004FA8DC; original standalone C++ definition.
namespace F12317 {
__declspec(selectany) void (eLightPack::*F12317_typed)()  = &eLightPack::EndianSwap;
}
// F12318 0x004FB160..0x004FB174; original standalone C++ definition.
namespace F12318 {
__declspec(selectany) void (eStreamPackLoader::*F12318_typed)(eStreamingEntry*)  = &eStreamPackLoader::RegisterLoadStreamingEntry;
}
// F12319 0x004FB180..0x004FB194; original standalone C++ definition.
namespace F12319 {
__declspec(selectany) void (eStreamPackLoader::*F12319_typed)(eStreamingEntry*)  = &eStreamPackLoader::RegisterUnloadStreamingEntry;
}
// F12320 0x004FB120..0x004FB134; original standalone C++ definition.
namespace F12320 {
__declspec(selectany) void (eStreamingPack::*F12320_typed)(eStreamingEntry*)  = &eStreamingPack::RegisterLoadStreamingEntry;
}
// F12321 0x004FB140..0x004FB154; original standalone C++ definition.
namespace F12321 {
__declspec(selectany) void (eStreamingPack::*F12321_typed)(eStreamingEntry*)  = &eStreamingPack::RegisterUnloadStreamingEntry;
}
// F12322 0x004FB0F0..0x004FB0FE; original standalone C++ definition.
namespace F12322 {
__declspec(selectany) void* (*F12322_typed)(unsigned int) = &eStreamingPack::operator new;
}
// F12411 0x007AA290..0x007AA298; original standalone C++ definition.
namespace F12411 {
__declspec(selectany) void (CustomizationScreenHelper::*F12411_typed)()  = &CustomizationScreenHelper::DrawMeters;
}
// F12547 0x007A49A0..0x007A49AE; original standalone C++ definition.
namespace F12547 {
__declspec(selectany) void (CarCustomizeManager::*F12547_typed)(bool value)  = &CarCustomizeManager::SetInBackRoom;
}
// F12548 0x007A49F0..0x007A49FE; original standalone C++ definition.
namespace F12548 {
__declspec(selectany) void (CarCustomizeManager::*F12548_typed)(bool value)  = &CarCustomizeManager::SetInParts;
}
// F12549 0x007A49D0..0x007A49DE; original standalone C++ definition.
namespace F12549 {
__declspec(selectany) void (CarCustomizeManager::*F12549_typed)(bool value)  = &CarCustomizeManager::SetInPerformance;
}
// F12653 0x007686D0..0x007686D7; original standalone C++ definition.
namespace F12653 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char* const& (Attrib::Gen::effects::*F12653_typed)() const = &Attrib::Gen::effects::CollectionName;
}
// F12766 0x004471E0..0x004471EE; original standalone C++ definition.
namespace F12766 {
__declspec(selectany) void (CarLoader::*F12766_typed)(void* memory)  = &CarLoader::FreeUserMemory;
}
// F13647 0x0078D6A0..0x0078D6AA; original standalone C++ definition.
namespace F13647 {
__declspec(selectany) unsigned int (*F13647_typed)(int button) = &CUIWebOfferStart::MakeDialogButtonHash;
}
// F14130 0x00498D20..0x00498D25; original standalone C++ definition.
namespace F14130 {
using namespace EAGL4Anim;
__declspec(selectany) void* (*F14130_typed)(std::size_t,void*) = &EAGL4Anim::FnEventBlender::operator new;
}
// F14159 0x00499870..0x00499875; original standalone C++ definition.
namespace F14159 {
using namespace EAGL4Anim;
__declspec(selectany) void* (*F14159_typed)(std::size_t,void*) = &EAGL4Anim::FnRawPoseChannel::operator new;
}
// F14179 0x0048D520..0x0048D526; original standalone C++ definition.
namespace F14179 {
using namespace EAGL4Anim;
__declspec(selectany) void (*F14179_typed)(void*,std::size_t) = &EAGL4Anim::MemoryPoolManager::operator delete;
}
// F14218 0x0049CDF0..0x0049CDF5; original standalone C++ definition.
namespace F14218 {
using namespace EAGL4Anim;
__declspec(selectany) void* (*F14218_typed)(std::size_t,void*) = &EAGL4Anim::FnRawStateChan::operator new;
}
// F15209 0x0048F0A0..0x0048F0AB; original standalone C++ definition.
namespace F15209 {
using namespace EAGL4Anim;
__declspec(selectany) EAGL4Anim::Clip* (EAGL4Anim::ClipSet::*F15209_typed)(int) const = &EAGL4Anim::ClipSet::GetClip;
}
// F15258 0x00494EB0..0x00494EB5; original standalone C++ definition.
namespace F15258 {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaF1::*F15258_typed)() const = &EAGL4Anim::DeltaF1::GetFrameDeltaSize;
}
// F15264 0x00494E60..0x00494E65; original standalone C++ definition.
namespace F15264 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short (EAGL4Anim::DeltaF1::*F15264_typed)() const = &EAGL4Anim::DeltaF1::GetNumBones;
}
// F15267 0x00494EC0..0x00494EC4; original standalone C++ definition.
namespace F15267 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short* (EAGL4Anim::DeltaF1::*F15267_typed)()  = &EAGL4Anim::DeltaF1::GetDofIndices;
}
// F15271 0x00495AE0..0x00495AE8; original standalone C++ definition.
namespace F15271 {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaF3::*F15271_typed)() const = &EAGL4Anim::DeltaF3::GetFrameDeltaSize;
}
// F15277 0x00495A90..0x00495A95; original standalone C++ definition.
namespace F15277 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short (EAGL4Anim::DeltaF3::*F15277_typed)() const = &EAGL4Anim::DeltaF3::GetNumBones;
}
// F15280 0x00495AF0..0x00495AF4; original standalone C++ definition.
namespace F15280 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned short* (EAGL4Anim::DeltaF3::*F15280_typed)()  = &EAGL4Anim::DeltaF3::GetDofIndices;
}
// F15290 0x00494A20..0x00494A34; original standalone C++ definition.
namespace F15290 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaQ::*F15290_typed)() const = &EAGL4Anim::DeltaQ::GetBinLengthModMask;
}
// F15302 0x00496F10..0x00496F24; original standalone C++ definition.
namespace F15302 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaQFast::*F15302_typed)() const = &EAGL4Anim::DeltaQFast::GetBinLengthModMask;
}
// F15311 0x00494DE0..0x00494DF4; original standalone C++ definition.
namespace F15311 {
using namespace EAGL4Anim;
__declspec(selectany) unsigned int (EAGL4Anim::DeltaSingleQ::*F15311_typed)() const = &EAGL4Anim::DeltaSingleQ::GetBinLengthModMask;
}
// F15365 0x004A1130..0x004A1144; original standalone C++ definition.
namespace F15365 {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::Skeleton::*F15365_typed)(float*,EAGL4::Transform*)  = &EAGL4Anim::Skeleton::Pose;
}
// F15366 0x004A1150..0x004A1164; original standalone C++ definition.
namespace F15366 {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::Skeleton::*F15366_typed)(EAGL4::Transform*,EAGL4::Transform*)  = &EAGL4Anim::Skeleton::PoseSkin;
}
// F15635 0x00517C20..0x00517C2A; original standalone C++ definition.
namespace F15635 {
__declspec(selectany) void (UIMemcardMain::*F15635_typed)(UIMemcardList*)  = &UIMemcardMain::SetPopupWindow;
}
// F16537 0x0050E140..0x0050E156; original standalone C++ definition.
namespace F16537 {
__declspec(selectany) void (cOnlineSettings::*F16537_typed)(const char*)  = &cOnlineSettings::SetGamePassword;
}
// F17328 0x0050DF70..0x0050DF8C; original standalone C++ definition.
namespace F17328 {
__declspec(selectany) GRaceParameters* (GRaceDatabase::*F17328_typed)(const char* nativeRaceName)  = &GRaceDatabase::GetRaceFromName;
}
// F17330 0x00565D80..0x00565D8F; original standalone C++ definition.
namespace F17330 {
__declspec(selectany) bool (GRaceDatabase::*F17330_typed)(unsigned int nativeEventHash)  = &GRaceDatabase::IsQuickRaceComplete;
}
// F17334 0x00565DC0..0x00565DC6; original standalone C++ definition.
namespace F17334 {
__declspec(selectany) const char* (GRaceDatabase::*F17334_typed)() const = &GRaceDatabase::GetDDayStartRace;
}
// F17335 0x0050DFA0..0x0050DFA6; original standalone C++ definition.
namespace F17335 {
__declspec(selectany) const char* (GRaceDatabase::*F17335_typed)() const = &GRaceDatabase::GetDDayEndRace;
}
// F17336 0x00565DD0..0x00565DD6; original standalone C++ definition.
namespace F17336 {
__declspec(selectany) const char* (GRaceDatabase::*F17336_typed)() const = &GRaceDatabase::GetFinalBossRace;
}
// F17944 0x0073D020..0x0073D031; original standalone C++ definition.
namespace F17944 {
__declspec(selectany) void (FacePixelation::*F17944_typed)(float x,float y)  = &FacePixelation::Update;
}
// F18271 0x004D24B0..0x004D24B7; original standalone C++ definition.
namespace F18271 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const char*& (Attrib::Gen::engineaudio::*F18271_typed)() const = &Attrib::Gen::engineaudio::CollectionName;
}
// F18910 0x00648FC0..0x00648FC4; original standalone C++ definition.
namespace F18910 {
__declspec(selectany) QuickSplineEndPointType (QuickSpline::*F18910_typed)()  = &QuickSpline::GetEndPointType;
}
// F18911 0x00648FD0..0x00648FD5; original standalone C++ definition.
namespace F18911 {
__declspec(selectany) int (QuickSpline::*F18911_typed)()  = &QuickSpline::GetNumControlPoints;
}
// F18912 0x00648FE0..0x00648FE4; original standalone C++ definition.
namespace F18912 {
__declspec(selectany) float (QuickSpline::*F18912_typed)()  = &QuickSpline::GetMaxParam;
}
// F18913 0x00648FF0..0x00648FF4; original standalone C++ definition.
namespace F18913 {
__declspec(selectany) float (QuickSpline::*F18913_typed)()  = &QuickSpline::GetMinParam;
}
// F18987 0x00456B60..0x00456B75; original standalone C++ definition.
namespace F18987 {
using namespace Attrib;
__declspec(selectany) void (Attrib::HashMap::*F18987_typed)(unsigned int count)  = &Attrib::HashMap::Reserve;
}
// F19003 0x00451420..0x00451424; original standalone C++ definition.
namespace F19003 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*F19003_typed)() const = &Attrib::HashMap::Count;
}
// F19004 0x00451460..0x00451464; original standalone C++ definition.
namespace F19004 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*F19004_typed)() const = &Attrib::HashMap::Capacity;
}
// F19005 0x00451470..0x00451475; original standalone C++ definition.
namespace F19005 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::HashMap::*F19005_typed)() const = &Attrib::HashMap::KeyShift;
}
// F19156 0x0068D2A0..0x0068D2A4; original standalone C++ definition.
namespace F19156 {
__declspec(selectany) const UMath::Vector3& (Wheel::*F19156_typed)() const = &Wheel::GetWorldArm;
}
// F19243 0x0045CA00..0x0045CA08; original standalone C++ definition.
namespace F19243 {
__declspec(selectany) int (bChunk::*F19243_typed)()  = &bChunk::IsNestedChunk;
}
// F19260 0x00450FD0..0x00450FD4; original standalone C++ definition.
namespace F19260 {
using namespace Attrib;
__declspec(selectany) const char* (Attrib::TypeDesc::*F19260_typed)() const = &Attrib::TypeDesc::GetName;
}
// F19263 0x00451000..0x00451004; original standalone C++ definition.
namespace F19263 {
using namespace Attrib;
__declspec(selectany) Attrib::ITypeHandler* (Attrib::TypeDesc::*F19263_typed)() const = &Attrib::TypeDesc::GetHandler;
}
// F19267 0x00450EF0..0x00450EF3; original standalone C++ definition.
namespace F19267 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*F19267_typed)() const = &Attrib::Definition::GetKey;
}
// F19268 0x00450F10..0x00450F15; original standalone C++ definition.
namespace F19268 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*F19268_typed)() const = &Attrib::Definition::GetSize;
}
// F19269 0x00450F20..0x00450F25; original standalone C++ definition.
namespace F19269 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Definition::*F19269_typed)() const = &Attrib::Definition::GetMaxCount;
}
// F19403 0x004AC7A0..0x004AC7C2; original standalone C++ definition.
namespace F19403 {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*F19403_typed)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetId;
}
// F19404 0x004AC7E0..0x004AC802; original standalone C++ definition.
namespace F19404 {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*F19404_typed)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetVolume;
}
// F19405 0x004AC810..0x004AC832; original standalone C++ definition.
namespace F19405 {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*F19405_typed)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetPitch;
}
// F19406 0x004AC840..0x004AC862; original standalone C++ definition.
namespace F19406 {
using namespace Csis;
__declspec(selectany) void (Csis::PcPlayFrontEndSampleRs::*F19406_typed)(int value)  = &Csis::PcPlayFrontEndSampleRs::SetAzimuth;
}
// F19429 0x004AC3B0..0x004AC3BD; original standalone C++ definition.
namespace F19429 {
__declspec(selectany) int* (SndBase::*F19429_typed)(int index)  = &SndBase::GetOutputPtr;
}
// F19434 0x004AD5A0..0x004AD5C5; original standalone C++ definition.
namespace F19434 {
using namespace Csis;
__declspec(selectany) Csis::Result (*F19434_typed)() = &Csis::PcRegisterSirenBindings;
}
// F19435 0x004AD5D0..0x004AD5E0; original standalone C++ definition.
namespace F19435 {
using namespace Csis;
__declspec(selectany) Csis::Result (*F19435_typed)() = &Csis::PcRegisterTurboBindings;
}
// F19436 0x004AD650..0x004AD686; original standalone C++ definition.
namespace F19436 {
using namespace Csis;
__declspec(selectany) Csis::Result (*F19436_typed)() = &Csis::PcRegisterStitchBindings;
}
// F19439 0x004D2950..0x004D2956; original standalone C++ definition.
namespace F19439 {
__declspec(selectany) CSTATE_Base::StateInfo* (*F19439_typed)() = &CSTATE_Base::GetStaticStateInfo;
}
// F19440 0x004D59A0..0x004D59A6; original standalone C++ definition.
namespace F19440 {
__declspec(selectany) CSTATE_Base::StateInfo* (*F19440_typed)() = &EAXCar::GetStaticStateInfo;
}
// F19546 0x00722D80..0x00722D90; original standalone C++ definition.
namespace F19546 {
__declspec(selectany) SceneryInfo* (ScenerySectionHeader::*F19546_typed)(int index)  = &ScenerySectionHeader::GetSceneryInfo;
}
// F19547 0x00722D90..0x00722D9D; original standalone C++ definition.
namespace F19547 {
__declspec(selectany) int (ScenerySectionHeader::*F19547_typed)(SceneryInstance* instance)  = &ScenerySectionHeader::GetSceneryInstanceNumber;
}
// F19550 0x00722C00..0x00722C26; original standalone C++ definition.
namespace F19550 {
__declspec(selectany) int (tPrecullerInfo::*F19550_typed)(int section)  = &tPrecullerInfo::IsVisible;
}
// F19769 0x00451120..0x0045112A; original standalone C++ definition.
namespace F19769 {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Array::*F19769_typed)() const = &Attrib::Array::IsReferences;
}
// F19770 0x00451130..0x0045113C; original standalone C++ definition.
namespace F19770 {
using namespace Attrib;
__declspec(selectany) unsigned short (Attrib::Array::*F19770_typed)() const = &Attrib::Array::GetTypeIndex;
}
// F19774 0x004511B0..0x004511C0; original standalone C++ definition.
namespace F19774 {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*F19774_typed)(unsigned int mask) const = &Attrib::Node::GetFlag;
}
// F19776 0x00451200..0x00451209; original standalone C++ definition.
namespace F19776 {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*F19776_typed)() const = &Attrib::Node::RequiresRelease;
}
// F19779 0x00451240..0x0045124E; original standalone C++ definition.
namespace F19779 {
using namespace Attrib;
__declspec(selectany) bool (Attrib::Node::*F19779_typed)() const = &Attrib::Node::IsLocatable;
}
// F19786 0x00451310..0x00451315; original standalone C++ definition.
namespace F19786 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Node::*F19786_typed)() const = &Attrib::Node::MaxSearch;
}
// F21081 0x0068A190..0x0068A195; original standalone C++ definition.
namespace F21081 {
using namespace UMath;
__declspec(selectany) void (*F21081_typed)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultXRot;
}
// F21082 0x005D9380..0x005D9385; original standalone C++ definition.
namespace F21082 {
using namespace UMath;
__declspec(selectany) void (*F21082_typed)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultYRot;
}
// F21083 0x0068A1A0..0x0068A1A5; original standalone C++ definition.
namespace F21083 {
using namespace UMath;
__declspec(selectany) void (*F21083_typed)(const Matrix4& matrix, float angle, Matrix4& result) = &UMath::MultZRot;
}
// F21120 0x004FA660..0x004FA672; original standalone C++ definition.
namespace F21120 {
__declspec(selectany) int (SlotPool::*F21120_typed)()  = &SlotPool::HasOverflowed;
}
}

// Compile-time definition emission; anchor data is removed via COFF LNK_REMOVE.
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
namespace VC71OriginalDefinitions2 {
// F03402 0x4fde30..0x4fde39; original standalone definition.
namespace F03402 {
__declspec(selectany) bool (EmitterGroup::*F03402_typed)() const = &EmitterGroup::IsLoaded;
}
// F03407 0x4fde80..0x4fde92; original standalone definition.
namespace F03407 {
__declspec(selectany) bool (EmitterGroup::*F03407_typed)(unsigned int mask)  = &EmitterGroup::IsFlagSet;
}
// F07452 0x566060..0x566069; original standalone definition.
namespace F07452 {
__declspec(selectany) bool (CareerSettings::*F07452_typed)()  = &CareerSettings::HasBeenAwardedBKReward;
}
// F07461 0x50e2d0..0x50e2d9; original standalone definition.
namespace F07461 {
__declspec(selectany) bool (SMSMessage::*F07461_typed)()  = &SMSMessage::IsRead;
}
// F07470 0x566120..0x56612c; original standalone definition.
namespace F07470 {
__declspec(selectany) bool (cFrontendDatabase::*F07470_typed)()  = &cFrontendDatabase::IsModeSelectMode;
}
// F11347 0x4ab790..0x4ab79b; original standalone definition.
namespace F11347 {
__declspec(selectany) bool (EAX_CarState::*F11347_typed)()  = &EAX_CarState::IsAICar;
}
// F11348 0x4d2620..0x4d262b; original standalone definition.
namespace F11348 {
__declspec(selectany) bool (EAX_CarState::*F11348_typed)()  = &EAX_CarState::IsCopCar;
}
// F15254 0x494f80..0x494f9a; original standalone definition.
namespace F15254 {
using namespace EAGL4Anim;
__declspec(selectany) float (EAGL4Anim::DeltaF1::*F15254_typed)(const DeltaF1MinRange&,unsigned char) const = &EAGL4Anim::DeltaF1::UnQuantizeDelta;
}
// F15255 0x494f60..0x494f79; original standalone definition.
namespace F15255 {
using namespace EAGL4Anim;
__declspec(selectany) float (EAGL4Anim::DeltaF1::*F15255_typed)(const DeltaF1MinRange&,unsigned short) const = &EAGL4Anim::DeltaF1::UnQuantizePhysical;
}
// F15286 0x494a60..0x494a77; original standalone definition.
namespace F15286 {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaQ::*F15286_typed)() const = &EAGL4Anim::DeltaQ::GetNumFrames;
}
// F15298 0x496f50..0x496f67; original standalone definition.
namespace F15298 {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaQFast::*F15298_typed)() const = &EAGL4Anim::DeltaQFast::GetNumFrames;
}
// F15309 0x494e40..0x494e57; original standalone definition.
namespace F15309 {
using namespace EAGL4Anim;
__declspec(selectany) int (EAGL4Anim::DeltaSingleQ::*F15309_typed)() const = &EAGL4Anim::DeltaSingleQ::GetNumFrames;
}
// F19772 0x451150..0x451163; original standalone definition.
namespace F19772 {
using namespace Attrib;
__declspec(selectany) unsigned int (Attrib::Array::*F19772_typed)() const = &Attrib::Array::GetElementSize;
}
// F00321 0x460760..0x46076a; original standalone definition.
namespace F00321 {
__declspec(selectany) void (bMemoryAllocator::*F00321_typed)(int) = &bMemoryAllocator::SetMemoryPool;
}
// F00524 0x609980..0x6099ac; original standalone definition.
namespace F00524 {
__declspec(selectany) const float& (Attrib::Attribute::*F00524_typed)(unsigned int) const = &Attrib::Attribute::Get<float>;
}
// F03409 0x4fdeb0..0x4fdeb4; original standalone definition.
namespace F03409 {
__declspec(selectany) bTList<Emitter>& (EmitterGroup::*F03409_typed)() = &EmitterGroup::GetEmitters;
}
// F03411 0x4fdef0..0x4fdef7; original standalone definition.
namespace F03411 {
__declspec(selectany) bTList<WorldFXTrigger>* (EmitterSystem::*F03411_typed)() = &EmitterSystem::GetTriggers;
}
// F04022 0x5b3770..0x5b3774; original standalone definition.
namespace F04022 {
__declspec(selectany) FEPoolNode<FEScript,32>* (FEPoolNode<FEScript,32>::*F04022_typed)() = &FEPoolNode<FEScript,32>::GetNext;
}
// F05860 0x564c90..0x564cb1; original standalone definition.
namespace F05860 {
__declspec(selectany) void (*F05860_typed)(const char*,unsigned int,unsigned int) = &FEngSetColor;
}
// F18758 0x402480..0x40249f; original standalone definition.
namespace F18758 {
__declspec(selectany) bool (*F18758_typed)(const UCrc32&,const char*) = &operator!=;
}
// F18759 0x4024a0..0x4024bf; original standalone definition.
namespace F18759 {
__declspec(selectany) bool (*F18759_typed)(const char*,const UCrc32&) = &operator==;
}
// F21075 0x4700c0..0x4700cf; original standalone definition.
namespace F21075 {
__declspec(selectany) void (*F21075_typed)(bMatrix4*,const bQuaternion*) = &bQuaternionToMatrix;
}
// F21104 0x5c7640..0x5c7655; original standalone definition.
namespace F21104 {
__declspec(selectany) unsigned int (*F21104_typed)(unsigned int,unsigned int) = &ComposeDataGroupTag;
}
// F21105 0x5c7660..0x5c766a; original standalone definition.
namespace F21105 {
__declspec(selectany) unsigned int (*F21105_typed)(unsigned int) = &ExtractDataGroupIndex;
}
// F21106 0x5c7670..0x5c767f; original standalone definition.
namespace F21106 {
__declspec(selectany) unsigned int (*F21106_typed)(unsigned int) = &ExtractDataGroupType;
}
// F02627 0x6eabb0..0x6eabb6; original standalone definition.
namespace F02627 {
__declspec(selectany) int (*F02627_typed)() = &UTL::Collections::Countable<Sim::Object>::Count;
}
// F02637 0x6ef630..0x6ef636; original standalone definition.
namespace F02637 {
__declspec(selectany) unsigned int (*F02637_typed)() = &UTL::Collections::Instanceable<HSIMABLE,ISimable,160>::InstanceCount;
}
// F03099 0x628fa0..0x628fb6; original standalone definition.
namespace F03099 {
__declspec(selectany) ActionData& (UCircularQueue<ActionData,50>::*F03099_typed)(int) = &UCircularQueue<ActionData,50>::operator[];
}
}

// Compile-time definition emission; anchor data is removed via COFF LNK_REMOVE.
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
namespace VC71OriginalDefinitions3 {
// F04412 0x006E98E0..0x006E98E7; original standalone definition.
namespace F04412 {
__declspec(selectany) float (GInfractionManager::*F04412_typed)()  = &GInfractionManager::GetRacingSpeedLimit;
}
// F04413 0x006E98C0..0x006E98C7; original standalone definition.
namespace F04413 {
__declspec(selectany) float (GInfractionManager::*F04413_typed)()  = &GInfractionManager::GetRecklessSpeedThreshold;
}
// F04414 0x006E98D0..0x006E98D7; original standalone definition.
namespace F04414 {
__declspec(selectany) float (GInfractionManager::*F04414_typed)()  = &GInfractionManager::GetSpeedLimit;
}
// F04416 0x00406110..0x00406113; original standalone definition.
namespace F04416 {
__declspec(selectany) unsigned int (GInfractionManager::*F04416_typed)()  = &GInfractionManager::GetInfractions;
}
// F04488 0x00403F70..0x00403F74; original standalone definition.
namespace F04488 {
__declspec(selectany) float (PidError::*F04488_typed)()  = &PidError::GetErrorDerivative;
}
// F04612 0x005ADAA0..0x005ADAA4; original standalone definition.
namespace F04612 {
__declspec(selectany) FERect& (FEListBoxCell::*F04612_typed)()  = &FEListBoxCell::SetUV;
}
// F04620 0x005ADA90..0x005ADA94; original standalone definition.
namespace F04620 {
__declspec(selectany) const FERect& (FEListBoxCell::*F04620_typed)() const = &FEListBoxCell::GetUV;
}
// F04637 0x005AD850..0x005AD85D; original standalone definition.
namespace F04637 {
__declspec(selectany) FEObject* (FEMsgTargetList::*F04637_typed)(unsigned int)  = &FEMsgTargetList::GetTarget;
}
// F04638 0x005AD840..0x005AD844; original standalone definition.
namespace F04638 {
__declspec(selectany) unsigned int (FEMsgTargetList::*F04638_typed)() const = &FEMsgTargetList::GetCount;
}
// F04639 0x005AD830..0x005AD833; original standalone definition.
namespace F04639 {
__declspec(selectany) unsigned int (FEMsgTargetList::*F04639_typed)() const = &FEMsgTargetList::GetMsgID;
}
// F04640 0x005AD820..0x005AD829; original standalone definition.
namespace F04640 {
__declspec(selectany) void (FEMsgTargetList::*F04640_typed)(unsigned int)  = &FEMsgTargetList::SetMsgID;
}
// F04711 0x005B06D0..0x005B06D4; original standalone definition.
namespace F04711 {
__declspec(selectany) FETypeNode* (FETypeNode::*F04711_typed)()  = &FETypeNode::GetNext;
}
// F04712 0x005B05A0..0x005B05A4; original standalone definition.
namespace F04712 {
__declspec(selectany) int (FEFieldNode::*F04712_typed)() const = &FEFieldNode::GetType;
}
// F04713 0x005B05E0..0x005B05E4; original standalone definition.
namespace F04713 {
__declspec(selectany) unsigned int (FEFieldNode::*F04713_typed)() const = &FEFieldNode::GetOffset;
}
// F04720 0x005B06C0..0x005B06CA; original standalone definition.
namespace F04720 {
__declspec(selectany) void (FETypeNode::*F04720_typed)(unsigned int)  = &FETypeNode::SetID;
}
// F05909 0x00732850..0x00732859; original standalone definition.
namespace F05909 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*F05909_typed)() const = &Attrib::Gen::ecar::BodyDive;
}
// F05910 0x00732860..0x00732869; original standalone definition.
namespace F05910 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*F05910_typed)() const = &Attrib::Gen::ecar::BodyRoll;
}
// F05911 0x00732870..0x00732879; original standalone definition.
namespace F05911 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const CarBodyMotion& (Attrib::Gen::ecar::*F05911_typed)() const = &Attrib::Gen::ecar::BodySquat;
}
// F05920 0x00732880..0x00732889; original standalone definition.
namespace F05920 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) const float& (Attrib::Gen::ecar::*F05920_typed)() const = &Attrib::Gen::ecar::CamberFront;
}
// F11564 0x00517D40..0x00517D5A; original standalone definition.
namespace F11564 {
__declspec(selectany) void (IJoyHelper::*F11564_typed)(RealmcIface::CardId& value)  = &IJoyHelper::JLog;
}
// F11565 0x00517D60..0x00517D7A; original standalone definition.
namespace F11565 {
__declspec(selectany) void (IJoyHelper::*F11565_typed)(RealmcIface::CardStatus& value)  = &IJoyHelper::JLog;
}
// F11574 0x00517C60..0x00517C64; original standalone definition.
namespace F11574 {
__declspec(selectany) RealmcIface::SaveInfo* (MemoryCardImp::*F11574_typed)()  = &MemoryCardImp::GetSaveInfo;
}
// F11575 0x00517C70..0x00517C73; original standalone definition.
namespace F11575 {
__declspec(selectany) RealmcIface::SaveReq** (MemoryCardImp::*F11575_typed)()  = &MemoryCardImp::GetSaveReqArray;
}
// F12540 0x007A4A00..0x007A4A05; original standalone definition.
namespace F12540 {
__declspec(selectany) bool (CarCustomizeManager::*F12540_typed)()  = &CarCustomizeManager::IsInParts;
}
// F12541 0x007A49E0..0x007A49E5; original standalone definition.
namespace F12541 {
__declspec(selectany) bool (CarCustomizeManager::*F12541_typed)()  = &CarCustomizeManager::IsInPerformance;
}
// F12542 0x007A4A20..0x007A4A24; original standalone definition.
namespace F12542 {
__declspec(selectany) const FECarRecord* (CarCustomizeManager::*F12542_typed)()  = &CarCustomizeManager::GetTuningCar;
}
// F12543 0x007A4A10..0x007A4A14; original standalone definition.
namespace F12543 {
__declspec(selectany) const FECustomizationRecord* (CarCustomizeManager::*F12543_typed)()  = &CarCustomizeManager::GetPreviewRecord;
}
// F14409 0x0050EA60..0x0050EA64; original standalone definition.
namespace F14409 {
__declspec(selectany) bool (FEManager::*F14409_typed)()  = &FEManager::IsAllowingControllerError;
}
// F14411 0x0050EA50..0x0050EA5A; original standalone definition.
namespace F14411 {
__declspec(selectany) void (FEManager::*F14411_typed)(bool b)  = &FEManager::AllowControllerError;
}
// F14413 0x0050EA00..0x0050EA0A; original standalone definition.
namespace F14413 {
__declspec(selectany) void (FEManager::*F14413_typed)(bool onOff)  = &FEManager::SetEATraxFirstButton;
}
// F14414 0x0050EA40..0x0050EA49; original standalone definition.
namespace F14414 {
__declspec(selectany) void (FEManager::*F14414_typed)(bool b)  = &FEManager::SuppressControllerError;
}
// F16181 0x00468180..0x00468184; original standalone definition.
namespace F16181 {
__declspec(selectany) bMatrix4* (CameraAnchor::*F16181_typed)()  = &CameraAnchor::GetGeometryOrientation;
}
// F16182 0x00468150..0x00468154; original standalone definition.
namespace F16182 {
__declspec(selectany) bVector3* (CameraAnchor::*F16182_typed)()  = &CameraAnchor::GetForwardVector;
}
// F16183 0x00468140..0x00468144; original standalone definition.
namespace F16183 {
__declspec(selectany) bVector3* (CameraAnchor::*F16183_typed)()  = &CameraAnchor::GetLeftVector;
}
// F16184 0x00468110..0x00468113; original standalone definition.
namespace F16184 {
__declspec(selectany) bVector3* (CameraAnchor::*F16184_typed)()  = &CameraAnchor::GetVelocity;
}
// F16192 0x00468190..0x004681A9; original standalone definition.
namespace F16192 {
__declspec(selectany) bool (CameraAnchor::*F16192_typed)()  = &CameraAnchor::IsUpsideDown;
}
// F16193 0x004681E0..0x004681E4; original standalone definition.
namespace F16193 {
__declspec(selectany) float (CameraAnchor::*F16193_typed)() const = &CameraAnchor::GetTopSpeed;
}
// F21090 0x005CBA40..0x005CBA44; original standalone definition.
namespace F21090 {
using namespace CARP;
__declspec(selectany) CARP::EventStaticData* (CARP::EventList::*F21090_typed)()  = &CARP::EventList::Event;
}
// F21091 0x005D86B0..0x005D86EE; original standalone definition.
namespace F21091 {
__declspec(selectany) const Attrib::StringKey& (StringPool::*F21091_typed)(const char* str)  = &StringPool::GetStringKey;
}
}

// Compile-time definition emission; anchor data is removed via COFF LNK_REMOVE.
#include "../indep/src/Generated/AttribSys/classes/gameplay.h"
#include "../indep/src/Camera/Camera.hpp"
#include "../indep/src/EAGL4Anim/DeltaF3.h"
namespace VC71OriginalDefinitions4 {
// F02871 0x5d9860..0x5d9888; original standalone definition.
namespace F02871 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) bool (Attrib::Gen::gameplay::*F02871_typed)(Attrib::Blob&) const = &Attrib::Gen::gameplay::bytecode;
}
// F04526 0x466ea0..0x466ed0; original standalone definition.
namespace F04526 {
__declspec(selectany) void (Camera::*F04526_typed)(bVector4* value)  = &Camera::SetNoiseAmplitude2;
}
// F04530 0x466e40..0x466e70; original standalone definition.
namespace F04530 {
__declspec(selectany) void (Camera::*F04530_typed)(bVector4* value)  = &Camera::SetNoiseFrequency2;
}
// F15282 0x495b90..0x495bdd; original standalone definition.
namespace F15282 {
using namespace EAGL4Anim;
__declspec(selectany) void (EAGL4Anim::DeltaF3::*F15282_typed)(const DeltaF3MinRange&,const unsigned short*,UMath::Vector3&) const = &EAGL4Anim::DeltaF3::UnQuantizePhysical;
}
// F17453 0x5d9c50..0x5d9c7b; original standalone definition.
namespace F17453 {
using namespace Attrib;
using namespace Attrib::Gen;
__declspec(selectany) bool (Attrib::Gen::gameplay::*F17453_typed)(Attrib::Blob& nativeOutput, unsigned int nativeIndex) const = &Attrib::Gen::gameplay::FilterBlocks;
}
}
