#include "MovieRuntime.hpp"
namespace MovieRuntime {
RealShape::Shape* MovieNativeShape;
TextureInfo* MovieNativeTextureInfo;
int MovieConversionFormat=1;
}
void RCMP::AV_PLAYER::operator delete(void* memory) { RCMP::rcmp_sys.FreeMemFunc(memory); }
RCMP::RCMP_SYSTEM::RCMP_SYSTEM():AllocMemFunc(0),FreeMemFunc(0) {}
RCMP::RCMP_SYSTEM::~RCMP_SYSTEM() {}
RCMP::RCMP_SYSTEM RCMP::rcmp_sys;
static_assert(sizeof(RCMP::RCMP_SYSTEM)==16,"Movie allocator system layout");
