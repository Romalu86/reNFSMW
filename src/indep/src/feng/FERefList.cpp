#include "../Identifiers/FrontEnd.hpp"
#include "FERefList.h"

FEMinNode *FERefList::RemNode(FEMinNode *node) {
    if (node != 0) {
        if (node == head) {
            head = node->next;
        }

        if (node == tail) {
            tail = node->prev;
        }

        if (node->prev != 0) {
            node->prev->next = node->next;
        }

        if (node->next != 0) {
            node->next->prev = node->prev;
        }

        node->next = reinterpret_cast<FEMinNode *>(FE_LIST_INVALID_NODE);
        node->prev = reinterpret_cast<FEMinNode *>(FE_LIST_INVALID_NODE);
        return node;
    }

    return 0;
}

unsigned int FERefList::GetNumElements() {
    unsigned int Count = 0;
    FEMinNode *pNode = GetHead();

    while (pNode != 0) {
        pNode = pNode->GetNext();
        Count++;
    }

    return Count;
}

bool FERefList::IsInList(FEMinNode* node) const
{
    bool found = false;
    for (FEMinNode* current=GetHead(); current; current=current->GetNext())
        if (current==node) { found = true; break; }
    return found;
}
int FERefList::ElementNumber(FEMinNode* node)
{
    int index=0;
    for (FEMinNode* current=GetHead(); current; current=current->GetNext(),++index)
        if (current==node) return index;
    return -1;
}
FEMinNode* FERefList::RemTail()
{
    FEMinNode* node=tail;
    if (node) RemNode(node);
    return node;
}
FEMinNode* FERefList::FindNode(unsigned int ordinalnumber) const
{
    unsigned int i=0;
    FEMinNode* node=GetHead();
    while (node && i<ordinalnumber) { node=node->GetNext(); ++i; }
    return node;
}
