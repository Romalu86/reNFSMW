#include "../inc/bList.hpp"

// PC 0045D380..0045D39E. An out-of-range index returns the sentinel.
bNode* bList::GetNode(int number)
{
    bNode* node = HeadNode.Next;
    int index = 0;
    while (node != &HeadNode) {
        if (index == number) break;
        node = node->Next;
        ++index;
    }
    return node;
}

// PC 0045D3A0..0045D3C4. nullptr requests the element count.
int bList::TraversebList(bNode* match_node)
{
    bNode* node = HeadNode.Next;
    int number = 0;
    while (node != &HeadNode) {
        ++number;
        if (node == match_node) return number;
        node = node->Next;
    }
    if (match_node) number = 0;
    return number;
}

// PC 0045D3D0..0045D3F5.
void bList::AddTail(bList* list)
{
    bNode* first = list->HeadNode.Next;
    bNode* last = list->HeadNode.Prev;
    if (first != &list->HeadNode) {
        bNode* previous = HeadNode.Prev;
        last->Next = &HeadNode;
        first->Prev = previous;
        previous->Next = first;
        HeadNode.Prev = last;
        list->HeadNode.Next = &list->HeadNode;
        list->HeadNode.Prev = &list->HeadNode;
    }
}

// PC 0045D400..0045D424.
void bList::AddHead(bList* list)
{
    bNode* first = list->HeadNode.Next;
    bNode* last = list->HeadNode.Prev;
    if (first != &list->HeadNode) {
        bNode* following = HeadNode.Next;
        first->Prev = &HeadNode;
        last->Next = following;
        following->Prev = last;
        HeadNode.Next = first;
        list->HeadNode.Next = &list->HeadNode;
        list->HeadNode.Prev = &list->HeadNode;
    }
}

// PC 0045D430..0045D480. Zero means insert before the examined node.
bNode* bList::AddSorted(int (*compare)(bNode*, bNode*), bNode* node)
{
    bNode* position = HeadNode.Next;
    while (position != &HeadNode) {
        if (compare(node, position) == 0)
            return node->AddBefore(position);
        position = position->Next;
    }
    return AddTail(node);
}

// PC 00462830..0046288B. One adjacent pass precedes the merge pass.
void bList::Sort(int (*compare)(bNode*, bNode*))
{
    bNode* first = HeadNode.Next;
    bNode* second = first->Next;
    int swaps = 0;
    if (first == &HeadNode) return;
    while (first != &HeadNode && second != &HeadNode) {
        if (compare(first, second) == 0) {
            bNode* following = second->Next;
            bNode* previous = second->Prev;
            previous->Next = following;
            following->Prev = previous;
            previous = first->Prev;
            previous->Next = second;
            first->Prev = second;
            second->Prev = previous;
            second->Next = first;
            second = first->Next;
            ++swaps;
        } else {
            first = second;
            second = second->Next;
        }
    }
    if (swaps != 0) MergeSort(compare);
}

// PC 0045D490..0045D5E2. The callback's positive result selects the left run.
void bList::MergeSort(int (*compare)(bNode*, bNode*))
{
    bNode* head = HeadNode.Next;
    if (head == &HeadNode) return;
    head->Prev = HeadNode.Prev;
    HeadNode.Prev->Next = head;
    int runLength = 1;
    for (;;) {
        bNode* originalHead = head;
        bNode* left = head;
        bNode* outputHead = 0;
        bNode* tail = 0;
        int merges = 0;
        while (left != 0) {
            ++merges;
            bNode* right = left;
            int leftCount = 0;
            for (int i = 0; i < runLength; ++i) {
                right = right->Next;
                ++leftCount;
                if (right == originalHead) { right = 0; break; }
                if (right == 0) break;
            }
            int rightCount = runLength;
            while (leftCount > 0 || (rightCount > 0 && right != 0)) {
                bNode* selected;
                if (leftCount == 0) {
                    selected = right;
                    right = right->Next;
                    --rightCount;
                    if (right == originalHead) right = 0;
                } else if (rightCount == 0 || right == 0 || compare(left, right) > 0) {
                    selected = left;
                    left = left->Next;
                    --leftCount;
                    if (left == originalHead) left = 0;
                } else {
                    selected = right;
                    right = right->Next;
                    --rightCount;
                    if (right == originalHead) right = 0;
                }
                if (tail != 0) tail->Next = selected;
                else outputHead = selected;
                selected->Prev = tail;
                tail = selected;
            }
            left = right;
        }
        tail->Next = outputHead;
        outputHead->Prev = tail;
        if (merges <= 1) {
            outputHead->Prev = &HeadNode;
            HeadNode.Next = outputHead;
            HeadNode.Prev = tail;
            tail->Next = &HeadNode;
            return;
        }
        runLength = static_cast<int>(static_cast<unsigned int>(runLength) * 2u);
        head = outputHead;
    }
}

#include "../inc/bSlotPool.hpp"

// Original globals at PC 0090E648 and 0090E64C respectively.
SlotPool* bPNodeSlotPool;
int bPListWantToClose;

// PC 00466370..004663CC. PS2 bPListInit__Fi.
void bPListInit(int num_expected_bpnodes)
{
    if (bPNodeSlotPool != 0) return;
    SlotPool* pool = SlotPool::NewSlotPool(12, num_expected_bpnodes, "bPNode SlotPool", 0);
    if (!pool)
    {
        bPNodeSlotPool = pool;
        bPListWantToClose = 0;
        return;
    }
    if (TheSlotPoolManager.Initialized == 1) {
        bNode* tail = TheSlotPoolManager.SlotPoolList.HeadNode.Prev;
        tail->Next = pool;
        TheSlotPoolManager.SlotPoolList.HeadNode.Prev = pool;
        pool->Prev = tail;
        pool->Next = &TheSlotPoolManager.SlotPoolList.HeadNode;
    }
    bPNodeSlotPool = pool;
    bPListWantToClose = 0;
}

// PC 004663D0..00466400. PS2 bPListClose__Fv.
void bPListClose()
{
    if (bPNodeSlotPool != 0) {
        if (bPNodeSlotPool->NumAllocatedSlots == 0) {
            TheSlotPoolManager.DeleteSlotPool(bPNodeSlotPool);
            bPNodeSlotPool = 0;
        } else bPListWantToClose = 1;
    }
}

// PC 00466410..00466430 (tail JMP). PS2 Malloc__6bPNode.
void* bPNode::Malloc()
{
    if (bPNodeSlotPool == 0) bPListInit(256);
    return bPNodeSlotPool->Malloc();
}

// PC 00466440..00466499. PS2 Free__6bPNodePv.
void bPNode::Free(void* ptr)
{
    SlotPoolEntry* slot = static_cast<SlotPoolEntry*>(ptr);
    int count = bPNodeSlotPool->NumAllocatedSlots;
    slot->Next = bPNodeSlotPool->FreeSlots;
    bPNodeSlotPool->FreeSlots = slot;
    bPNodeSlotPool->NumAllocatedSlots = count - 1;
    if (bPListWantToClose != 0) {
        if (bPNodeSlotPool != 0) {
            if (bPNodeSlotPool->NumAllocatedSlots == 0) {
                TheSlotPoolManager.DeleteSlotPool(bPNodeSlotPool);
                bPNodeSlotPool = 0;
                return;
            }
            bPListWantToClose = 1;
        }
    }
}
