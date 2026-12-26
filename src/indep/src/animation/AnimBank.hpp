#pragma once
#include "../../bware/inc/bList.hpp"
#include "../../bware/inc/bChunk.hpp"
#include <cstddef>

#include "../eagl4anim/eagl4supportdlopen.h"
#include "../eagl4anim/FnDefaultAnimBank.h"
namespace EAGL4Anim { class Skeleton; }
EAGL4::DynamicLoader* AnimBridgeNewDynamicLoader(char* name,char* data,int size);
void AnimBridgeDeleteDynamicLoader(EAGL4::DynamicLoader* pDynLoader);

class CAnimBank : public bTNode<CAnimBank> {
public:
    CAnimBank();
    virtual ~CAnimBank();
    EAGL4Anim::AnimMemoryMap* GetAnim(int bankID,int index);
    int Initialize(char* data,int size);
    void Cleanup();
    void PrintfAnimBankContents();
    EAGL4Anim::FnAnimBank* GetFnAnimBank() { return m_pFnAnimBanks; }
    EAGL4Anim::AnimBank* GetAnimBank() { return m_pAnimBank; }
private:
    int m_internalDynLoader;
    int m_maxBanks;
    EAGL4Anim::FnDefaultAnimBank* m_pFnAnimBanks;
    EAGL4Anim::AnimBank* m_pAnimBank;
    int* m_pBankIDs;
    EAGL4::DynamicLoader* m_pDynLoader;
    int m_DynLoaderSize;
    const char* m_pName;
    int m_numAnimEnumList;
    EAGL4Anim::AnimMemoryMap** m_pAnimEnumList;
    bool m_purge;
};
class CNFSAnimBank : public CAnimBank {
public:
    static void* operator new(std::size_t size,const char* allocationName);
    static void operator delete(void* memory);
    static void operator delete(void* memory, const char* allocationName) noexcept { operator delete(memory); }
    explicit CNFSAnimBank(bChunk* chunk);
    virtual ~CNFSAnimBank();
    bChunk* GetChunk();
protected:
    bChunk* Chunk;
};
extern bTList<CNFSAnimBank> g_loadedAnimBankList;
void InitAnimBankSlotPool();
void CloseAnimBankSlotPool();
void DumpAnimBanks();
int GetAnimFromBankByNamehash(unsigned int nameHash,EAGL4Anim::AnimBank** animBank,int* item_index);
