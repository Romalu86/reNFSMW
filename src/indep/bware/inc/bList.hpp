#pragma once
#include <cstddef>

// PC list nodes have pointers at +0 and +4. The list embeds its sentinel at +0.
class bNode
{
public:
    bNode* Next;
    bNode* Prev;
    // PC 00402960..00402963; PS2 bList.hpp inline source line 45.
    bNode* GetNext() { return Next; }
    // Native previous-link getter, PC 004621E0..004621E4.
    bNode* GetPrev() { return Prev; }
    bNode* AddAfter(bNode*);
    // PC 00402970..0040297D; PS2 bList.hpp inline source lines 50..54.
    bNode* Remove()
    {
        bNode* next=Next;
        bNode* previous=Prev;
        previous->Next=next;
        next->Prev=previous;
        return this;
    }
    // PC 00402980..00402996; PS2 bList.hpp inline source lines 77..82.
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

    // PC 004029A0..004029A8. Concrete PS2 N_SOL 0x00C36F5C,
    // $LM347 0x00C36F68 (original bList.hpp line 133).
    bList() { HeadNode.Next=&HeadNode; HeadNode.Prev=&HeadNode; }
    enum Initialization { DeferredInitialization };
    explicit bList(Initialization) {}

    // R26 native explicit list operations, distinct from node-only methods.
    void InitList() { HeadNode.Next = &HeadNode; HeadNode.Prev = &HeadNode; }
    bNode* AddBefore(bNode* next, bNode* node) { return node->AddBefore(next); }
    bNode* AddAfter(bNode* previous, bNode* node) { return node->AddAfter(previous); }
    bNode* Remove(bNode* node) { return node->Remove(); }
    bNode* RemoveTail() { return HeadNode.Prev->Remove(); }

    // Original declarations; native getter family 004621D0..00462213.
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
        bNode* node=HeadNode.Next;
        bNode* next=node->Next;
        bNode* previous=node->Prev;
        previous->Next=next;
        next->Prev=previous;
        return node;
    }

    bNode* AddHead(bNode*);
    bNode* GetNextCircular(bNode* node);
    bNode* GetPrevCircular(bNode* node);
    bNode* GetNode(int number);
    int TraversebList(bNode* node);
    void AddTail(bList* list);
    void AddHead(bList* list);
    bNode* AddSorted(int (*compare)(bNode*, bNode*), bNode* node);
    void Sort(int (*compare)(bNode*, bNode*));
    void MergeSort(int (*compare)(bNode*, bNode*));
};

// Original template names; no additional data beyond the PC node/list layout.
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
    // Native queued-file adapter 00654DC0 jumps to the base list splice.
    void AddTail(bList* list) { bList::AddTail(list); }
    // Original authored template, own Sort<DebugCar> scope33:01AC72E4.
    void Sort(int (*check_flip)(T*,T*))
    { bList::Sort(reinterpret_cast<int (*)(bNode*,bNode*)>(check_flip)); }
    T* EndOfList() { return static_cast<T*>(&HeadNode); }
    T* GetHead() { return static_cast<T*>(HeadNode.Next); }
    T* AddHead(bNode*);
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
    // PC EmitterParticle instance 00506480; original bList.hpp line237
    // in the PS2 Emitter destructor. One source template definition.
    void DeleteAllElements()
    {
        while (this->HeadNode.Next!=&this->HeadNode)
        {
            bNode* node=this->HeadNode.Next;
            node->Remove();
            delete static_cast<T*>(node);
        }
    }
    // One original template definition. The PC class-specific destructor and
    // operator delete remain selected by C++ delete, including nonzero bNode
    // base offsets. PS2 procedure _$_t6bTList1Z14eStreamingPack at 0x00D358D8.
    // PC instances 00506340, 00754660, 00754590, 0074C760, 0074C720.
    ~bTList()
    {
        while (HeadNode.Next!=&HeadNode)
        {
            bNode* node=HeadNode.Next;
            bNode* next=node->Next;
            bNode* previous=node->Prev;
            previous->Next=next;
            next->Prev=previous;
            delete static_cast<T*>(node);
        }
    }
};

class bPNode : public bTNode<bPNode>
{
public:
    void* Object;
    bPNode(void* object) { Object=object; }
    static void* operator new(std::size_t) { return Malloc(); }
    void* GetObject() { return Object; }
    static void* Malloc();
    static void Free(void* object);
    // Original __dl__6bPNodePv; this call is inline in PC list removal.
    static void operator delete(void* object) { Free(object); }
};

// Original bPList definition. N_SOL/LM evidence in RebuildSolidTextureFixupInfo:
// 0x00C42B00 / 0x00C42B0C, bList.hpp line 439; raw method type at 0x00845C30.
template <class T> class bPList : public bTList<bPNode>
{
public:
    void Remove(bNode* node)
    {
        node->Remove();
        bPNode::Free(node);
    }
    // PC 00504380..005043B5 and 005043C0..005043F5, two template instances.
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
    // PC SkidSet instance 0072B2F0; original bList.hpp line 440.
    // One source template definition, irrespective of concrete instances.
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
    // One authored generic method; PC44D660/44D6A0 are two instances.
    void RemoveTail()
    {
        bNode* node = this->HeadNode.Prev;
        node->Remove();
        bPNode::Free(node);
    }
    // Original RemoveHead__t6bPList1Z13eTextureEntry, 0x00D34F60.
    // Inline PC body spans 00506CA6..00506CB8 and 00506CD1..00506CE3.
    void RemoveHead()
    {
        bNode* node=this->HeadNode.Next;
        bNode* next=node->Next;
        bNode* previous=node->Prev;
        previous->Next=next;
        next->Prev=previous;
        bPNode::Free(node);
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

// Original singly linked templates, FDR30 017F2AE4/017F2D18.
// Concrete PC CarEmitterPosition instance: node4, list8, self sentinel.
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
    // Native CarEmitterPosition list sentinel getter, PC 0073EEE0..0073EEE3.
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
    T* AddHead(T*);
    T* RemoveHead()
    {
        T* remove_node=Head;
        Head=remove_node->GetNext();
        if (Tail==remove_node) Tail=reinterpret_cast<T*>(this);
        return remove_node;
    }
};
