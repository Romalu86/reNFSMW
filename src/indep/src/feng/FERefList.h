#pragma once
#include "FEList.h"
class FERefList
{
    bool bIsReference;
protected:
    union { FERefList* pRef; FEMinNode* head; };
    FEMinNode* tail;
private:
    bool IsInList(FEMinNode* node) const;
public:
    FERefList() { head=0; tail=0; bIsReference=false; }
    virtual ~FERefList() { if (!bIsReference) Purge(); }
    void ReferenceList(FERefList* pList);
    bool IsReference() const { return bIsReference; }
    FERefList* GetRefSource() { if (!bIsReference) return 0;
    return pRef; }
    FEMinNode* RemHead();
    FEMinNode* RemTail();
    FEMinNode* RemNode(FEMinNode* node);
    int ElementNumber(FEMinNode* node);
    FEMinNode* GetHead() const { if (bIsReference) return pRef->GetHead();
    return head; }
    FEMinNode* GetTail() const;
    void AddHead(FEMinNode* node) { AddNode(0,node); }
    void AddTail(FEMinNode* node) { AddNode(tail, node); }
    void AddNode(FEMinNode* insertpoint, FEMinNode* node);
    FEMinNode* FindNode(unsigned int ordinalnumber) const;
    void Purge()
    {
        FEMinNode* node = RemHead();
        while (node) { delete node; node = RemHead(); }
    }
    bool IsListEmpty() const;
    unsigned int GetNumElements();
};

inline void FERefList::AddNode(FEMinNode *insertpoint, FEMinNode *node) {
    if (node == 0) {
        return;
    }

    if (insertpoint != 0) {
        node->next = insertpoint->next;
        if (node->next != 0) {
            node->next->prev = node;
        }
        node->prev = insertpoint;
        insertpoint->next = node;
    } else {
        node->next = head;
        if (node->next != 0) {
            node->next->prev = node;
        }
        node->prev = 0;
        head = node;
    }

    if (tail == insertpoint) {
        tail = node;
    }
}

inline void FERefList::ReferenceList(FERefList *pList) {
    if (pList != 0) {
        if (!bIsReference) {
            Purge();
        }

        pRef = pList;
        bIsReference = true;
    } else {
        this->pRef = pList;
        this->tail = 0;
        this->bIsReference = false;
    }
}

inline FEMinNode *FERefList::RemHead() {
    FEMinNode *n = head;

    if (n != 0) {
        RemNode(n);
    }

    return n;
}
