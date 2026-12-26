#pragma once
#include <cstddef>

class bNode
{
public:
    bNode* Next;
    bNode* Prev;

    bNode* GetNext() { return Next; }

    bNode* GetPrev() { return Prev; }
    bNode* AddAfter(bNode* insert_point);

    bNode* Remove()
    {
        bNode* next=Next;
        bNode* previous=Prev;
        previous->Next=next;
        next->Prev=previous;
        return this;
    }

    bNode* AddBefore(bNode* next)
    {
        bNode* previous=next->Prev;
        previous->Next=this;
        next->Prev=this;
        Prev=previous;
        Next=next;
        return this;
    }
};

class bList
{
public:
    bNode HeadNode;

    bList() { HeadNode.Next=&HeadNode; HeadNode.Prev=&HeadNode; }
    enum Initialization { DeferredInitialization };
    explicit bList(Initialization initialization) {}

    void InitList() { HeadNode.Next = &HeadNode; HeadNode.Prev = &HeadNode; }
    bNode* AddBefore(bNode* next, bNode* node) { return node->AddBefore(next); }
    bNode* AddAfter(bNode* previous, bNode* node) { return node->AddAfter(previous); }
    bNode* Remove(bNode* node) { return node->Remove(); }
    bNode* RemoveTail() { return HeadNode.Prev->Remove(); }

    bNode* GetHead() { return HeadNode.Next; }
    bNode* GetTail() { return HeadNode.Prev; }
    bNode* EndOfList() { return &HeadNode; }

    int IsEmpty() { return HeadNode.GetNext()==&HeadNode; }
    int CountElements() { return TraversebList(0); }

    bNode* AddTail(bNode* node)
    {
        bNode* previous=HeadNode.Prev;
        previous->Next=node;
        HeadNode.Prev=node;
        node->Prev=previous;
        node->Next=&HeadNode;
        return node;
    }

    bNode* RemoveHead()
    {
        bNode* listNode=HeadNode.Next;
        bNode* next=listNode->Next;
        bNode* previous=listNode->Prev;
        previous->Next=next;
        next->Prev=previous;
        return listNode;
    }

    bNode* AddHead(bNode* node);
    bNode* GetNextCircular(bNode* node);
    bNode* GetPrevCircular(bNode* node);
    bNode* GetNode(int ordinal_number);
    int TraversebList(bNode* match_node);
    void AddTail(bList* list);
    void AddHead(bList* list);
    bNode* AddSorted(int (*compare)(bNode*, bNode*), bNode* node);
    void Sort(int (*compare)(bNode*, bNode*));
    void MergeSort(int (*compare)(bNode*, bNode*));
};

template <class T> class bTNode : public bNode
{
public:
    T* GetNext() { return static_cast<T*>(bNode::GetNext()); }
    T* GetPrev() { return static_cast<T*>(bNode::GetPrev()); }
};
template <class T> class bTList : public bList
{
public:
    bTList() : bList() {}
    explicit bTList(bList::Initialization initialization) : bList(initialization) {}
    using bList::AddTail;
    using bList::Sort;

    void AddTail(bList* list) { bList::AddTail(list); }

    void Sort(int (*check_flip)(T*,T*))
    { bList::Sort(reinterpret_cast<int (*)(bNode*,bNode*)>(check_flip)); }
    T* EndOfList() { return static_cast<T*>(&HeadNode); }
    T* GetHead() { return static_cast<T*>(HeadNode.Next); }
    T* AddHead(bNode* node);
    T* AddTail(bNode* node);
    T* GetTail() { return static_cast<T*>(HeadNode.Prev); }
    T* GetNextCircular(bNode* node);
    T* GetPrevCircular(bNode* node);
    T* AddSorted(int (*compare)(T*,T*),T* node)
    {
        T* position=GetHead();
        while (position!=EndOfList()) {
            if (compare(node,position)==0) return static_cast<T*>(node->AddBefore(position));
            position=position->GetNext();
        }
        return static_cast<T*>(bList::AddTail(node));
    }

    void DeleteAllElements()
    {
        while (this->HeadNode.Next!=&this->HeadNode)
        {
            bNode* listNode=this->HeadNode.Next;
            listNode->Remove();
            delete static_cast<T*>(listNode);
        }
    }

    ~bTList()
    {
        while (HeadNode.Next!=&HeadNode)
        {
            bNode* listNode=HeadNode.Next;
            bNode* next=listNode->Next;
            bNode* previous=listNode->Prev;
            previous->Next=next;
            next->Prev=previous;
            delete static_cast<T*>(listNode);
        }
    }
};

class bPNode : public bTNode<bPNode>
{
public:
    void* Object;
    bPNode(void* object) { Object=object; }
    static void* operator new(std::size_t size) { return Malloc(); }
    void* GetObject() { return Object; }
    static void* Malloc();
    static void Free(void* object);

    static void operator delete(void* object) { Free(object); }
};

template <class T> class bPList : public bTList<bPNode>
{
public:
    void Remove(bNode* node)
    {
        node->Remove();
        bPNode::Free(node);
    }

    bPNode* AddHead(T* object)
    {
        bPNode* node=static_cast<bPNode*>(bPNode::Malloc());
        if (node) node->Object=object;
        bNode* next=this->HeadNode.Next;
        this->HeadNode.Next=node;
        next->Prev=node;
        node->Prev=&this->HeadNode;
        node->Next=next;
        return node;
    }

    bPNode* AddTail(T* object)
    {
        bPNode* node=static_cast<bPNode*>(bPNode::Malloc());
        if (node) node->Object=object;
        bNode* previous=this->HeadNode.Prev;
        previous->Next=node;
        this->HeadNode.Prev=node;
        node->Next=&this->HeadNode;
        node->Prev=previous;
        return node;
    }

    void RemoveTail()
    {
        bNode* listNode = this->HeadNode.Prev;
        listNode->Remove();
        bPNode::Free(listNode);
    }

    void RemoveHead()
    {
        bNode* listNode=this->HeadNode.Next;
        bNode* next=listNode->Next;
        bNode* previous=listNode->Prev;
        previous->Next=next;
        next->Prev=previous;
        bPNode::Free(listNode);
    }
};

void bPListInit(int numNodes);
void bPListClose();

inline bNode* bList::GetNextCircular(bNode* node) { node=node->Next;return node==&HeadNode?HeadNode.Next:node; }

inline bNode* bList::GetPrevCircular(bNode* node) { node=node->Prev;return node==&HeadNode?HeadNode.Prev:node; }

template<class T> inline T* bTList<T>::GetNextCircular(bNode* node) { return static_cast<T*>(bList::GetNextCircular(node)); }

template<class T> inline T* bTList<T>::GetPrevCircular(bNode* node) { return static_cast<T*>(bList::GetPrevCircular(node)); }

inline bNode* bNode::AddAfter(bNode* insert_point)
{
    bNode* new_next=insert_point->Next;
    insert_point->Next=this;
    new_next->Prev=this;
    Prev=insert_point;
    Next=new_next;
    return this;
}

inline bNode* bList::AddHead(bNode* node) { return node->AddAfter(&HeadNode); }

template<class T> inline T* bTList<T>::AddHead(bNode* node) { return static_cast<T*>(bList::AddHead(node)); }

template<class T> inline T* bTList<T>::AddTail(bNode* node) { return static_cast<T*>(bList::AddTail(node)); }

template<class T> class bSList;
template<class T> class bSNode
{
public:
    T* Next;
    T* GetNext() { return Next; }
};
template<class T> class bSList
{
    T* Head;
    T* Tail;
public:
    bSList() { Head=Tail=reinterpret_cast<T*>(this); }
    ~bSList() { while (!IsEmpty()) delete RemoveHead(); }
    void InitList();
    T* GetHead() { return Head; }
    T* GetTail();

    T* EndOfList() { return reinterpret_cast<T*>(this); }
    int IsEmpty() { return Head==reinterpret_cast<T*>(this); }
    T* AddTail(T* node)
    {
        T* prev_tail=Tail;
        Tail=node;
        prev_tail->Next=node;
        node->Next=reinterpret_cast<T*>(this);
        return node;
    }
    T* AddHead(T* headNode);
    T* RemoveHead()
    {
        T* remove_node=Head;
        Head=remove_node->GetNext();
        if (Tail==remove_node) Tail=reinterpret_cast<T*>(this);
        return remove_node;
    }
};
