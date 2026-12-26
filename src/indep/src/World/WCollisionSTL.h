#pragma once
#include "WCollision.h"
#include "WCollisionTri.h"
#include "../../libs/support/utility/UStandard.h"

struct _type_WCollisionVector;
struct _type_WCollisionWarnVector;
struct WCollisionBarrierListEntry;
struct WCollisionTri;
struct WCollisionTriBlock;
template<class T> class WCollisionVector : public UTL::Std::vector<T,_type_WCollisionVector> {};
template<class T,int Count> class WCollisionWarnVector : public UTL::Std::vector<T,_type_WCollisionWarnVector> {};
struct WCollisionTriBlock : public WCollisionVector<WCollisionTri> {};
struct WCollisionInstanceCacheList : public WCollisionWarnVector<const WCollisionInstance*,80> {};
struct WCollisionBarrierList : public WCollisionVector<WCollisionBarrierListEntry>
{

};
struct WCollisionObjectList : public WCollisionVector<const WCollisionObject*> {};
struct WCollisionTriList : public WCollisionVector<WCollisionTriBlock*>
{
    WCollisionTriList() : mCurrBlock(0) {}

    ~WCollisionTriList() { Clear(); }
    void AddTri(const WCollisionTri& tri); void Clear();
    unsigned int Size(); unsigned int Capacity();
private:
    WCollisionTriBlock* mCurrBlock;
};

#include "../../libs/support/utility/FastMem.h"
#include <new>

inline void WCollisionTriList::Clear()
{
    for(WCollisionTriBlock** i=this->data();i!=this->data()+this->size();++i)
    {
        WCollisionTriBlock* block=*i;
        if(block)
        {
            block->~WCollisionTriBlock();
            gFastMem.Free(block,static_cast<unsigned int>(sizeof(WCollisionTriBlock)),0);
        }
    }
    WCollisionVector<WCollisionTriBlock*>* storage=this;
    storage->~WCollisionVector();
    ::new(storage) WCollisionVector<WCollisionTriBlock*>;
    mCurrBlock=0;
}

inline void WCollisionTriList::AddTri(const WCollisionTri& tri)
{
    if(!mCurrBlock || mCurrBlock->size()==mCurrBlock->capacity())
    {
        void* memory=gFastMem.Alloc(static_cast<unsigned int>(sizeof(WCollisionTriBlock)),0);
        mCurrBlock=memory ? ::new(memory) WCollisionTriBlock : 0;
        mCurrBlock->reserve(21);
        this->push_back(mCurrBlock);
    }
    mCurrBlock->push_back(tri);
}
