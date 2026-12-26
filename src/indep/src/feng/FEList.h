#pragma once
#include "../Identifiers/FrontEnd.hpp"

char FEUpperCase(char character);
char FELowerCase(char character);
int FEStricmp(const char* first, const char* second);
bool FEStrInStr(const char* string, const char* substring);
unsigned int FEHash(const char* string);
unsigned int FEHashUpper(const char* string);

class FEMinList;
class FEMinNode
{
    friend class FEMinList;
    friend class FERefList;
protected:
    FEMinNode* next;
    FEMinNode* prev;
public:
    FEMinNode() : next(reinterpret_cast<FEMinNode*>(FE_LIST_INVALID_NODE)), prev(reinterpret_cast<FEMinNode*>(FE_LIST_INVALID_NODE)) {}
    FEMinNode(const FEMinNode& feMinNode);
    virtual ~FEMinNode() {}
    FEMinNode* GetNext() const { return next; }
    FEMinNode* GetPrev() const { return prev; }
};

class FENode : public FEMinNode
{
protected:
    char* name;
    unsigned int nameHash;
public:
    FENode();
    FENode(const FENode& feNode);
    virtual ~FENode();
    bool SetName(const char* string);
    const char* GetName() const { return name; }
    unsigned int GetNameHash() const { return nameHash; }
    FENode* GetNext() const { return static_cast<FENode*>(FEMinNode::GetNext()); }
    FENode* GetPrev() const { return static_cast<FENode*>(FEMinNode::GetPrev()); }
};

class FEMinList
{
    unsigned int numElements;
    bool IsInList(FEMinNode* node) const;
protected:
    FEMinNode* head;
    FEMinNode* tail;
public:
    FEMinList() { head=0; tail=0; numElements=0; }
    virtual ~FEMinList() { Purge(); }
    FEMinNode* RemHead();
    FEMinNode* RemTail();
    FEMinNode* RemNode(FEMinNode* node);
    FEMinNode* Unlink(FEMinNode* node);
    int ElementNumber(FEMinNode* node);
    FEMinNode* GetHead() const { return head; }
    FEMinNode* GetTail() const { return tail; }
    void AddHead(FEMinNode* node) { AddNode(0, node); }
    void AddTail(FEMinNode* node) { AddNode(tail, node); }
    void AddNode(FEMinNode* insertpoint, FEMinNode* node);
    void InsertAfter(FEMinNode* previous, FEMinNode* node);
    FEMinNode* FindNode(unsigned int ordinalnumber) const;
    void Swap(FEMinNode* first, FEMinNode* second);
    void Purge() { FEMinNode* node; while ((node = RemHead()) != 0) delete node; }
    bool IsListEmpty() const;
    unsigned int GetNumElements() const { return numElements; }
    void Sort(bool (*compare)(FEMinNode*, FEMinNode*));
};

class FEList : public FEMinList
{
public:
    FEList() {}
    virtual ~FEList() {}
    FENode* FindNode(const char* name) const;
    FENode* FindNode(const char* name, FENode* start) const;
    FENode* FindNode(unsigned int hash) const;
    void SortAlpha();
    FENode* GetHead() const { return static_cast<FENode*>(FEMinList::GetHead()); }
    FENode* GetTail() const { return static_cast<FENode*>(FEMinList::GetTail()); }
    FENode* RemHead() { return static_cast<FENode*>(FEMinList::RemHead()); }
    FENode* RemTail();
    FENode* RemNode(FEMinNode* node) { return static_cast<FENode*>(FEMinList::RemNode(node)); }
};

class FEHashNode;
class FEHashList;
class FEHashNodePtr : public FEMinNode
{
    FEHashNode* NodePtr;
public:
    FEHashNodePtr(FEHashNode* node) : NodePtr(node) {}
    virtual ~FEHashNodePtr() {}
    FEHashNode* GetNodePtr() { return NodePtr; }
};

class FEHashNode : public FEMinNode
{
    friend class FEHashList;
    char* Name;
    unsigned int Hash;
    FEHashNodePtr* myPtr;
public:
    FEHashNode();
    FEHashNode(FEHashNode& hashnode);
    virtual ~FEHashNode();
    bool SetName(const char* name);
    const char* GetName() const { return Name; }
    FEHashNode* GetNext() const;
    FEHashNode* GetPrev() const;
};

class FEHashList
{
    int TableSize;
    FEMinList* HashTable;
    FEMinList NodeList;
    void AddHashEntry(FEHashNode* node);
    void RemHashEntry(FEHashNode* node);
public:
    FEHashList();
    FEHashList(unsigned int NewTableSize);
    virtual ~FEHashList();
    void SetTableSize(int NewTableSize);
    int GetTableSize() const;
    void Purge();
    void AddHead(FEHashNode* node);
    void AddTail(FEHashNode* node);
    void AddNode(FEHashNode* insertPoint, FEHashNode* node);
    void RemNode(FEHashNode* node);
    FEHashNode* Find(const char* name);
    void Rename(FEHashNode* node, const char* NewName);
    unsigned int GetNumElements() const;
    FEHashNode* GetHead() const { return static_cast<FEHashNode*>(NodeList.GetHead()); }
    FEHashNode* GetTail() const;
};

inline FEMinNode* FEMinList::RemHead()
{
    FEMinNode* node = head;
    if (node)
        RemNode(node);
    return node;
}

inline FENode::FENode() : name(0), nameHash(0) {}

inline void FEMinList::InsertAfter(FEMinNode* previous, FEMinNode* node)
{
    if (!node)
        return;
    if (previous)
    {
        FEMinNode* next = previous->next;
        node->next = next;
        if (next)
            next->prev = node;
        node->prev = previous;
        previous->next = node;
    }
    else
    {
        FEMinNode* next = head;
        node->next = next;
        if (next)
            next->prev = node;
        node->prev = 0;
        head = node;
    }
    if (tail == previous)
        tail = node;
    ++numElements;
}

inline FEMinNode* FEMinList::Unlink(FEMinNode* node)
{
    if (node)
    {
        if (node == head)
            head = node->next;
        if (node == tail)
            tail = node->prev;
        if (node->prev)
            node->prev->next = node->next;
        if (node->next)
            node->next->prev = node->prev;
        node->next = reinterpret_cast<FEMinNode*>(FE_LIST_INVALID_NODE);
        node->prev = reinterpret_cast<FEMinNode*>(FE_LIST_INVALID_NODE);
        --numElements;
    }
    return node;
}
