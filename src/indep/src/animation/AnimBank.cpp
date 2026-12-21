#include "AnimBank.hpp"
#include "../eagl4anim/eagl4supportdef.h"
#include <new>
#include "../../bware/inc/bSlotPool.hpp"
#include "../../bware/inc/bware.hpp"

#pragma bss_seg(".bss$090")
SlotPool* AnimBankSlotPool;
#pragma bss_seg()
#pragma bss_seg(".bss$145")
bool AnimBankSlotPoolInitialized;
#pragma bss_seg()
#pragma bss_seg(push, ".bss$W97")
bTList<CNFSAnimBank> g_loadedAnimBankList;
#pragma bss_seg(pop)

static_assert(sizeof(void*) != 4 || sizeof(EAGL4Anim::FnDefaultAnimBank) == 8,
              "native FnDefaultAnimBank allocation size");

// Original own GetNextAnimBank/GetFirstAnimBank scopes; native inline chain
// in CAnimBank::Initialize, 00448E08..00448E34.
EAGL4Anim::AnimBank* GetNextAnimBank(const EAGL4::DynamicLoader* loader, int& index)
{
    void* addr;
    if (loader->GetNextAddr(EAGL4::DynamicLoader::AnimBankType, index, addr))
        return static_cast<EAGL4Anim::AnimBank*>(addr);
    return 0;
}

EAGL4Anim::AnimBank* GetFirstAnimBank(const EAGL4::DynamicLoader* loader)
{
    int index = 0;
    return GetNextAnimBank(loader, index);
}

// PC 00448DB0..00448E4E. Both allocation boundaries are independently named.
int CAnimBank::Initialize(char* data, int size)
{
    m_pDynLoader=new ("EAGL4::DynamicLoader") EAGL4::DynamicLoader(data,size,0);
    m_DynLoaderSize = size;
    m_internalDynLoader = 1;
    m_pFnAnimBanks = ::new (__FILE__, __LINE__) EAGL4Anim::FnDefaultAnimBank;
    m_pAnimBank=GetFirstAnimBank(m_pDynLoader);
    m_pFnAnimBanks->Init(m_pAnimBank);
    m_pFnAnimBanks->GetNumAnims();
    return 0;
}

// PC 0044C430..0044C489. Keep the read after the virtual destructor: it may
// observe a changed m_pAnimBank even though that member was cleared first.
void CAnimBank::Cleanup()
{
    m_internalDynLoader = 0;
    m_DynLoaderSize = 0;
    m_maxBanks = 0;
    m_numAnimEnumList = 0;
    m_pAnimBank = 0;
    m_pName = 0;
    m_pAnimEnumList = 0;
    m_purge = false;
    delete m_pFnAnimBanks;
    if (m_pAnimBank)
        ::delete m_pAnimBank;
    if (m_pDynLoader) {
        delete m_pDynLoader;
    }
}

CAnimBank::CAnimBank()
{
    m_internalDynLoader = 0;
    m_pDynLoader = 0;
    m_DynLoaderSize = 0;
    m_pFnAnimBanks = 0;
    m_pAnimBank = 0;
    m_maxBanks = 0;
    m_pBankIDs = 0;
    m_pName = 0;
    m_numAnimEnumList = 0;
    m_pAnimEnumList = 0;
    m_purge = false;
}
CAnimBank::~CAnimBank() {}
CNFSAnimBank::CNFSAnimBank(bChunk* chunk) : CAnimBank(), Chunk(chunk) {}
CNFSAnimBank::~CNFSAnimBank() {}
bChunk* CNFSAnimBank::GetChunk() { return Chunk; }

EAGL4Anim::AnimMemoryMap* CAnimBank::GetAnim(int, int index)
{
    EAGL4Anim::FnAnimBank* bank = GetFnAnimBank();
    if (index >= bank->GetNumAnims())
        return 0;
    return bank->GetAnim(index);
}
void CAnimBank::PrintfAnimBankContents()
{
    if (m_pFnAnimBanks)
    {
        const int count = m_pFnAnimBanks->GetNumAnims();
        for (int index = 0; index < count; ++index)
            m_pFnAnimBanks->GetAnimName(index);
    }
}

void InitAnimBankSlotPool()
{
    if (!AnimBankSlotPoolInitialized)
    {
        AnimBankSlotPool = bNewSlotPool(60, 81, "Anim_CNFSAnimBank_SlotPool", 0);
        AnimBankSlotPoolInitialized = true;
    }
}
void CloseAnimBankSlotPool()
{
    bDeleteSlotPool(AnimBankSlotPool);
    AnimBankSlotPool = 0;
    AnimBankSlotPoolInitialized = false;
}
void* CNFSAnimBank::operator new(std::size_t, const char*)
{
    if (!AnimBankSlotPoolInitialized)
        InitAnimBankSlotPool();
    return bOMalloc(AnimBankSlotPool);
}
void CNFSAnimBank::operator delete(void* memory)
{
    bFree(AnimBankSlotPool, memory);
    const int total = bCountTotalSlots(AnimBankSlotPool);
    const int free = bCountFreeSlots(AnimBankSlotPool);
    if (free == total)
        CloseAnimBankSlotPool();
}
void DumpAnimBanks()
{
    for (CAnimBank* bank = g_loadedAnimBankList.GetHead();
         bank != g_loadedAnimBankList.EndOfList(); bank = bank->GetNext())
    {
        EAGL4Anim::AnimBank* animations = bank->GetAnimBank();
        if (!animations)
            continue;
        const int count = animations->GetNumAnims();
        for (int index = 0; index < count; ++index)
            bStringHash(animations->GetAnimName(index));
    }
}
int GetAnimFromBankByNamehash(unsigned int nameHash, EAGL4Anim::AnimBank** animationBank, int* itemIndex)
{
    for (CAnimBank* bank = g_loadedAnimBankList.GetHead();
         bank != g_loadedAnimBankList.EndOfList(); bank = bank->GetNext())
    {
        EAGL4Anim::AnimBank* animations = bank->GetAnimBank();
        if (!animations)
            continue;
        const int count = animations->GetNumAnims();
        for (int index = 0; index < count; ++index)
            if (nameHash == bStringHash(animations->GetAnimName(index)))
            {
                *animationBank = animations;
                *itemIndex = index;
                return 1;
            }
    }
    return 0;
}
int LoaderEAGLAnimations(bChunk* chunk)
{
    if (chunk->GetID() == 0x00E34010u) {
        if (chunk->GetAlignedSize(16) > 0)
        {
            CNFSAnimBank* bank = new ("NFS CNFSAnimBank") CNFSAnimBank(chunk);
            bank->Initialize(chunk->GetAlignedData(16), chunk->GetAlignedSize(16));
            g_loadedAnimBankList.AddTail(bank);
        }
        return 1;
    }
    return 0;
}
int UnloaderEAGLAnimations(bChunk* chunk)
{
    if (chunk->GetID() == 0x00E34010u) {
        for (CAnimBank* bank = g_loadedAnimBankList.GetHead();
             bank != g_loadedAnimBankList.EndOfList(); bank = bank->GetNext())
        {
            if (static_cast<CNFSAnimBank*>(bank)->GetChunk() == chunk)
            {
                bank->Cleanup();
                bank->Remove();
                delete bank;
                break;
            }
        }
        return 1;
    }
    return 0;
}
