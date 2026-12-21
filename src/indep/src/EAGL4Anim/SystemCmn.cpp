#include "../eagl4anim/System.h"
#include "../eagl4anim/FnAnimFactory.h"
#include "../eagl4anim/MemoryPoolManager.h"
#include "../eagl4anim/ScratchBuffer.h"
#include "../eagl4anim/eagl4AnimBank.h"
#include "../eagl4anim/eagl4supportdlopen.h"

namespace EAGL4Anim {
FnAnimFactory* FnAnimFactory::mpFactory;
void Initializer::InitInternal(unsigned int memorySize,bool enableStats )
{
    MemoryPoolManager::Startup();
    MemoryPoolManager::Init(memorySize);
    FnAnimFactory::mpFactory=new FnAnimFactory;
    EAGL4::DynamicLoader::gConsPool.AddType(EAGL4::DynamicLoader::AnimBankType,AnimBank::Constructor,AnimBank::Destructor);
}
unsigned int GetMemoryUsage() { return MemoryPoolManager::GetMemoryPoolUsage(); }
void ResetMemoryPool() { MemoryPoolManager::ResetPool(); }
void ShutDown()
{
    EAGL4::DynamicLoader::gConsPool.RemoveType(EAGL4::DynamicLoader::AnimBankType);
    ScratchBuffer::FreeScratchBuffers();
    delete FnAnimFactory::mpFactory;
    MemoryPoolManager::Cleanup();
    MemoryPoolManager::Shutdown();
}
}
