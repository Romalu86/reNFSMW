#include "FESlotPool.h"
#include <cstdint>

unsigned char* FESlotNode::AllocBlock()
{
    if (SlotsUsed == 32)
        return 0;
    unsigned int index = 0;
    while (SlotMask[index] == 255)
        ++index;
    index <<= 3;
    while (SlotMask[index >> 3] & (1U << (index & 7)))
        ++index;
    ++SlotsUsed;
    SlotMask[index >> 3] |= static_cast<unsigned char>(1U << (index & 7));
    return pData + static_cast<unsigned int>(SlotSize) * index;
}

void FESlotNode::FreeBlock(unsigned char* block)
{
    unsigned int index = (reinterpret_cast<std::uintptr_t>(block) -
        reinterpret_cast<std::uintptr_t>(pData)) / SlotSize;
    --SlotsUsed;
    SlotMask[index >> 3] &= static_cast<unsigned char>(~(1U << (index & 7)));
}

unsigned char* FESlotPool::Alloc()
{
    FESlotNode* node = static_cast<FESlotNode*>(Slots.GetHead());
    while (node && node->IsFull())
        node = node->GetNext();
    if (!node)
    {
        node = new FESlotNode(static_cast<unsigned short>(SlotSize));
        if (node)
            Slots.InsertAfter(0, node);
    }
    return node->AllocBlock();
}

bool FESlotPool::Free(unsigned char* block)
{
    FESlotNode* node = static_cast<FESlotNode*>(Slots.GetHead());
    while (node && !node->Contains(block))
        node = node->GetNext();
    if (!node)
        return false;
    node->FreeBlock(block);
    if (node->IsEmpty())
    {
        Slots.RemNode(node);
        delete node;
    }
    return true;
}

unsigned char* FEMultiPool::Alloc(unsigned int size)
{
    if (!size)
        return 0;
    FESlotPool* pool = static_cast<FESlotPool*>(Pools.GetHead());
    while (pool && pool->SlotSize != size)
        pool = pool->GetNext();
    if (!pool)
    {
        pool = new FESlotPool(size);
        if (pool)
            Pools.AddHead(pool);
    }
    return pool->Alloc();
}

void FEMultiPool::Free(unsigned char* block)
{
    if (!block)
        return;
    FESlotPool* pool = static_cast<FESlotPool*>(Pools.GetHead());
    while (pool && !pool->Free(block))
        pool = pool->GetNext();
    // The PC dereferences pool even when no pool recognized block.
    if (pool->IsEmpty())
    {
        Pools.RemNode(pool);
        delete pool;
    }
}
