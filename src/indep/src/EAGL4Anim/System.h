#pragma once
enum PRINTCHANNEL;
namespace EAGL4Anim {
class Initializer {
    friend void Init(unsigned int,bool);
private:
    static void InitInternal(unsigned int,bool);
};
inline void Init(unsigned int memorySize,bool enableStats) { Initializer::InitInternal(memorySize,enableStats); }
void ResetStats();
void DumpStats();
void DumpStats(PRINTCHANNEL);
unsigned int GetMemoryUsage();
void ResetMemoryPool();
void ShutDown();
}
