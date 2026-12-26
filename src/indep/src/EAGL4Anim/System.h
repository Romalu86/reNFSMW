#pragma once
enum PRINTCHANNEL;
namespace EAGL4Anim {
class Initializer {
    friend void Init(unsigned int memorySize,bool enabled);
private:
    static void InitInternal(unsigned int memorySize,bool enableStats);
};
inline void Init(unsigned int memorySize,bool enableStats) { Initializer::InitInternal(memorySize,enableStats); }
void ResetStats();
void DumpStats();
void DumpStats(PRINTCHANNEL channel);
unsigned int GetMemoryUsage();
void ResetMemoryPool();
void ShutDown();
}
