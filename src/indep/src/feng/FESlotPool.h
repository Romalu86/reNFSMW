#include <new>
#pragma once
#include "FEList.h"

class FESlotNode : public FEMinNode
{
    unsigned short SlotSize;
    unsigned short SlotsUsed;
    unsigned char SlotMask[4];
    unsigned char* pData;
public:
    FESlotNode(unsigned short size)
        : SlotSize(size), SlotsUsed(0), pData(0)
    {
        pData = new unsigned char[static_cast<unsigned int>(SlotSize) * 32];
        SlotMask[0] = SlotMask[1] = SlotMask[2] = SlotMask[3] = 0;
    }
    virtual ~FESlotNode() { delete[] pData; }
    unsigned char* AllocBlock();
    void FreeBlock(unsigned char* block);
    bool Contains(unsigned char* block)
    {
        return block >= pData && block < pData + static_cast<unsigned int>(SlotSize) * 32;
    }
    bool IsEmpty() { return SlotsUsed == 0; }
    bool IsFull() { return SlotsUsed == 32; }
    FESlotNode* GetNext() { return static_cast<FESlotNode*>(FEMinNode::GetNext()); }
};

class FESlotPool : public FEMinNode
{
    FEMinList Slots;
public:
    unsigned int SlotSize;
    FESlotPool(unsigned int size) : SlotSize(size) {}
    virtual ~FESlotPool() {}
    unsigned char* Alloc();
    bool Free(unsigned char* block);
    bool Contains(unsigned char* block);
    bool IsEmpty() { return Slots.GetNumElements() == 0; }
    FESlotPool* GetNext() { return static_cast<FESlotPool*>(FEMinNode::GetNext()); }
};

class FEMultiPool
{
    FEMinList Pools;
public:
    ~FEMultiPool() {}
    unsigned char* Alloc(unsigned int size);
    void Free(unsigned char* block);
};
