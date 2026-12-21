#pragma once
#include "FEList.h"

template<class T, int N>
class FEPoolNode : public FEMinNode
{
public:
    T Pool[N];
    FEMinList Free;
    int Used;
    FEPoolNode() : Used(0)
    {
        for (int i = 0; i < N; ++i) Free.AddTail(&Pool[i]);
    }
    virtual ~FEPoolNode()
    {
        while (Free.GetNumElements() != 0) Free.RemHead();
    }
    bool Contains(T* node) { return node >= Pool && node < Pool + N; }
    FEPoolNode* GetNext() { return static_cast<FEPoolNode*>(FEMinNode::GetNext()); }
};

template<class T, int N>
class ObjectPool
{
    FEMinList Pools;
public:
    T* AllocSingle()
    {
        FEPoolNode<T, N>* pool = static_cast<FEPoolNode<T, N>*>(Pools.GetHead());
        while (pool && pool->Free.GetNumElements() == 0) pool = pool->GetNext();
        if (!pool)
        {
            pool = new FEPoolNode<T, N>;
            Pools.AddHead(pool);
        }
        T* node = static_cast<T*>(pool->Free.RemHead());
        ++pool->Used;
        return node;
    }
    void FreeSingle(T* node)
    {
        FEPoolNode<T, N>* pool = static_cast<FEPoolNode<T, N>*>(Pools.GetHead());
        while (pool)
        {
            if (pool->Contains(node))
            {
                pool->Free.AddTail(node);
                --pool->Used;
                if (pool->Used == 0)
                {
                    Pools.RemNode(pool);
                    delete pool;
                }
                return;
            }
            pool = pool->GetNext();
        }
    }
};
