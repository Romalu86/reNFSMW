#include "../eagl4anim/FnAnim.h"
#include "../eagl4anim/AnimMemoryMap.h"
namespace EAGL4Anim {
FnAnimMemoryMap::FnAnimMemoryMap() : mpAnim(0) {}
FnAnimMemoryMap::~FnAnimMemoryMap() {}
void FnAnimMemoryMap::SetAnimMemoryMap(AnimMemoryMap* anim) { mpAnim=anim; }
AnimMemoryMap* FnAnimMemoryMap::GetAnimMemoryMap() { return mpAnim; }
const AnimMemoryMap* FnAnimMemoryMap::GetAnimMemoryMap() const { return mpAnim; }
unsigned short FnAnimMemoryMap::GetTargetCheckSum() const { return mpAnim->GetTargetCheckSum(); }
}
