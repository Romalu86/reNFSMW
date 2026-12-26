#pragma once
#include "eagl4supportdef.h"
enum PRINTCHANNEL;
namespace EAGL4Anim {
class AnimBank;
class AnimMemoryMap;
class AnimStat {
public:
    int mNumEvals;
    int mNumDeltaSums;
    int mNumFrames;
    int mNumFnCreates;
    long mNumCycles;
    AnimStat() { mNumEvals=0; mNumDeltaSums=0; mNumFrames=0; mNumFnCreates=0; mNumCycles=0; }
    ~AnimStat() {}
    static void* operator new[](std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete[](void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
};
class BankStat {
public:
    BankStat() { mBankFileName=0; mNumLoads=0; mNumAnims=0; mNumAnimNameLookUps=0; mAnimStats=0; mBank=0; }
    ~BankStat();
    static void* operator new(std::size_t size) { return EAGL4Internal::EAGL4Malloc(size,0); }
    static void operator delete(void* ptr,std::size_t size) { EAGL4Internal::EAGL4Free(ptr,size); }
    void Init(AnimBank* ab,const char* name);
    bool IsTracking(AnimBank* ab,const char* name) const;
    AnimStat* GetAnimStat(AnimMemoryMap* a);
    void Dump() const;
    void Dump(PRINTCHANNEL channel) const;
    void Reset();
    void IncrementLoads(AnimBank* ab) { ++mNumLoads; mBank=ab; }
    void IncrementAnimNameLookUps();
    bool InMemory() { return mBank!=0; }
    void UnLoadBank() { mBank=0; }
private:
    char* mBankFileName;
    int mNumLoads;
    int mNumAnims;
    int mNumAnimNameLookUps;
    AnimStat* mAnimStats;
    AnimBank* mBank;
};
class AllStat {
public:
    static AllStat* mpStat;
    AllStat();
    ~AllStat();
    void TrackBank(AnimBank* ab,const char* name);
    void UnLoadBank(AnimBank* ab);
    BankStat* GetBankStat(AnimBank* ab,const char* name);
    AnimStat* GetAnimStat(AnimMemoryMap* a);
    void Dump() const;
    void Dump(PRINTCHANNEL channel) const;
    void Reset();
private:
    int mNumBanks;
    BankStat* mBankStats[100];
};
}
