#include "../inc/bList.hpp"

bNode* bList::GetNode(int ordinal_number)
{
    bNode* node = HeadNode.Next;
    int index = 0;
    while (node != &HeadNode) {
        if (index == ordinal_number) break;
        node = node->Next;
        ++index;
    }
    return node;
}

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

void bList::AddTail(bList* list)
{
    bNode* listNode = list->HeadNode.Next;
    bNode* last = list->HeadNode.Prev;
    if (listNode != &list->HeadNode) {
        bNode* previous = HeadNode.Prev;
        last->Next = &HeadNode;
        listNode->Prev = previous;
        previous->Next = listNode;
        HeadNode.Prev = last;
        list->HeadNode.Next = &list->HeadNode;
        list->HeadNode.Prev = &list->HeadNode;
    }
}

void bList::AddHead(bList* list)
{
    bNode* listNode = list->HeadNode.Next;
    bNode* last = list->HeadNode.Prev;
    if (listNode != &list->HeadNode) {
        bNode* following = HeadNode.Next;
        listNode->Prev = &HeadNode;
        last->Next = following;
        following->Prev = last;
        HeadNode.Next = listNode;
        list->HeadNode.Next = &list->HeadNode;
        list->HeadNode.Prev = &list->HeadNode;
    }
}

bNode* bList::AddSorted(int (*check_flip)(bNode*, bNode*), bNode* node)
{
    bNode* position = HeadNode.Next;
    while (position != &HeadNode) {
        if (check_flip(node, position) == 0)
            return node->AddBefore(position);
        position = position->Next;
    }
    return AddTail(node);
}

void bList::Sort(int (*check_flip)(bNode*, bNode*))
{
    bNode* listNode = HeadNode.Next;
    bNode* second = listNode->Next;
    int swaps = 0;
    if (listNode == &HeadNode) return;
    while (listNode != &HeadNode && second != &HeadNode) {
        if (check_flip(listNode, second) == 0) {
            bNode* following = second->Next;
            bNode* previous = second->Prev;
            previous->Next = following;
            following->Prev = previous;
            previous = listNode->Prev;
            previous->Next = second;
            listNode->Prev = second;
            second->Prev = previous;
            second->Next = listNode;
            second = listNode->Next;
            ++swaps;
        } else {
            listNode = second;
            second = second->Next;
        }
    }
    if (swaps != 0) MergeSort(check_flip);
}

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

SlotPool* bPNodeSlotPool;
int bPListWantToClose;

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

void bPListClose()
{
    if (bPNodeSlotPool != 0) {
        if (bPNodeSlotPool->NumAllocatedSlots == 0) {
            TheSlotPoolManager.DeleteSlotPool(bPNodeSlotPool);
            bPNodeSlotPool = 0;
        } else bPListWantToClose = 1;
    }
}

void* bPNode::Malloc()
{
    if (bPNodeSlotPool == 0) bPListInit(256);
    return bPNodeSlotPool->Malloc();
}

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
